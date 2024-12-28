#include "bsqtfrc.h"

#include "bsmddreceiver.h"
#include "xbox/bsxbox.h"

XTransfererC::XTransfererC(XBufInner* pbox, BSMDDReceiver* pReceiver, 
                           int normalcode, int reinitcode, int finishcode, bool initfirst, 
                          QObject *parent): 
  QThread(parent), m_beInitFirst(initfirst), m_bFinish(false), to_INS_reinit(false), 
  m_nSelfFinishMode(SFM_NEVER), m_msreinit(150), m_mswaitreinit(1500),
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode), m_STS_attempts(-1), m_aligndelay(-1),
  m_pReceiver(pReceiver), m_pBox(pbox), 
  m_pConCtrl(nullptr), m_pcc_prev(PCC_NOTHING), 
  m_pConState(nullptr), m_pcs_prev(PDR_DATAERR_INSNAKETIMEOUT)
{
  LOG_CLASSINIT("XTFRC", 2);
  moveToThread(this);
}

void XTransfererC::setBoxes(XBallOuter* pboxctrl, XBallInner* pboxstate)
{
  m_pConCtrl = pboxctrl;
  m_pConState = pboxstate;
}

void  XTransfererC::run()
{
  PDR_RESULT  errcode = m_beInitFirst? PDR_SOCKERR_NEEDREINIT : PDR_NORMAL;
  INIT_MODE  initmode = m_beInitFirst == true? IM_FORCED : IM_DEFAULT;
  
  int snaketosnaketimeout=0;
  int	dsize, resultcode;
  char*	databuffer(nullptr);
  bool  dataunlocked = false;
  int   sts_attemts = 0;
  int   messagecode = PDR_SOCKERR_BADINIT;
  
  while (errcode != PDR_SOCKEX_FINISHED && !m_bFinish)
  {
    if (m_pConCtrl)
    {
      XRet ret = m_pConCtrl->outerAcquire();
      int pcc = ret.i2omsg;
      m_pConCtrl->outerRelease();
      if (pcc != m_pcc_prev)  // PCC_NOTHING
      {
        if (pcc == PCC_CLOSE)
        {
          m_pReceiver->closeReceiver();
          errcode = PDR_SOCKEX_CLOSED;
        }
        else if (pcc == PCC_ABORT)
        {
          m_pReceiver->closeReceiver(true);
          errcode = PDR_SOCKEX_ABORTED;
        }
        else if (pcc == PCC_RECONNECT)
        {
          errcode = PDR_SOCKERR_NEEDWAITREINIT;
          initmode = IM_FORCED;
        }
        else if (pcc == PCC_RECONNECT_PARALLEL)
        {
          errcode = PDR_SOCKERR_NEEDREINIT;
          initmode = IM_PARALLEL;
        }
        else if (pcc == PCC_FINISH)
        {
          errcode = PDR_SOCKEX_FINISHED;
        }
        m_pcc_prev = pcc;
        messagecode = errcode;
      }
    }
    
    if (errcode == PDR_NORMAL)    // recvalifying after receiveData
    {
      bool anyDataReceived = false;
      if (!dataunlocked)
        m_pBox->innerGetMemory(&databuffer);
      dataunlocked = true;
      errcode = m_pReceiver->receiveData(&resultcode, databuffer, &dsize);
      messagecode = errcode;
      
      switch (errcode)
      {
      case PDR_SOCKERR_BADINIT: errcode = PDR_SOCKEX_FINISHED; break;
      case PDR_SOCKERR_NEEDREINIT: case PDR_SOCKERR_NEEDWAITREINIT: break;
      case PDR_NORMAL:  m_pBox->innerToOuter(m_codenormal, dsize); dataunlocked = false; anyDataReceived = true; break;
      case PDR_SHORT:  errcode = PDR_NORMAL; m_pBox->innerToOuter(m_codenormal, dsize); dataunlocked = false; anyDataReceived = true; break;
      case PDR_SWITCH:  errcode = PDR_NORMAL; m_pBox->innerToOuter(m_codereinit, dsize); dataunlocked = false; anyDataReceived = true; break;
      case PDR_DATAERR_SNAKETOSNAKETIMEOUT:
      {
        if (snaketosnaketimeout++ > 20)
        {
          L3G_("Snake-To-Snake timeout x20\n");
          snaketosnaketimeout = 0;
        }
        if (m_STS_attempts >= 0 && ++sts_attemts >= m_STS_attempts)
          errcode = PDR_SOCKERR_NEEDREINIT;
        else
          errcode = PDR_NORMAL;
//        errcode = to_STS_reinit? PDR_SOCKERR_NEEDREINIT : PDR_NORMAL;   // dont unlock!
        break;
      }
      case PDR_DATAERR_INSNAKETIMEOUT:
      {
        L2G_("In-Snake timeout. Calling drop data package..\n");
        m_pReceiver->dropDataPackage();
        errcode = to_INS_reinit? PDR_SOCKERR_NEEDREINIT : PDR_NORMAL;   // dont unlock
        if (to_INS_reinit == false)         messagecode = PDR_NORMAL;
        break;
      }
      case PDR_DATAERR_BADHEADER: L1G_("Bad header!\n");  m_pReceiver->dropDataPackage(); errcode = PDR_SOCKERR_NEEDMANUALREINIT; break;
      case PDR_DATAERR_BADDATA: L1G_("Bad data!\n");  m_pReceiver->dropDataPackage(); errcode = PDR_SOCKERR_NEEDREINIT; break;
      default: break;
      } //switch
      
      if (anyDataReceived)
      {
        sts_attemts = 0;
        if (m_aligndelay >= 0)
        {
          if (m_aligndelay == 0)
            QThread::yieldCurrentThread();
          else 
            this->msleep(m_aligndelay);
        }
      }
      
      if (m_nSelfFinishMode == SFM_DIS_AFTERCONNECT || (m_nSelfFinishMode == SFM_DIS_AFTERDATA && anyDataReceived))
        messagecode = errcode = PDR_SOCKEX_FINISHED;
    } // if errcode == PDR_NORMAL
    else
    {
      // Without receive only: PDR_SOCKEX_FINISHED / PDR_SOCKEX_CLOSED / PDR_SOCKEX_ABORTED +
      // After receive only: PDR_NORMAL / PDR_SOCKEX_FINISHED / PDR_SOCKERR_NEEDREINIT / PDR_SOCKERR_NEEDWAITREINIT
      
      if (dataunlocked && m_codereinit != m_codenormal)
      {
        m_pBox->innerToOuter(m_codereinit); 
        dataunlocked = false;
      }
      if      (errcode == PDR_SOCKEX_CLOSED || errcode == PDR_SOCKEX_ABORTED)      msleep(200);
      else if (errcode == PDR_SOCKERR_NEEDREINIT || errcode == PDR_SOCKERR_NEEDWAITREINIT)
      {
        if (errcode == PDR_SOCKERR_NEEDREINIT)
        {
          L2G_("Thread need to be reinitialized.. Starting reinitialization..\n");
          if (m_msreinit)
            msleep(m_msreinit);
        }
        else if (errcode == PDR_SOCKERR_NEEDWAITREINIT)
        {
          L2G_("Thread need to be waitreinitialized.. Starting wait and reinitialization..\n");
          if (m_mswaitreinit)
            msleep(m_mswaitreinit);
        }
        errcode = m_pReceiver->initReceiver(initmode);
        initmode = IM_DEFAULT;
        if (errcode == PDR_SOCKERR_BADINIT)
          errcode = PDR_SOCKEX_FINISHED;
        messagecode = errcode;
      }
      else if (errcode == PDR_SOCKERR_NEEDMANUALREINIT)
      {
        m_pReceiver->closeReceiver();
        initmode = IM_DEFAULT;
        errcode = PDR_SOCKEX_CLOSED;
        messagecode = errcode;
      }
      else if (errcode == PDR_SOCKEX_FINISHED)
      {
      }
    }
    
    if (m_pConState)
    {
      if (m_pcs_prev != messagecode)
      {
        m_pConState->innerAcquire();
        m_pConState->innerRelease(messagecode);
        m_pcs_prev = messagecode;
      }
    }
  } // while
  m_pReceiver->terminate();
  m_pReceiver->closeReceiver();
  if (m_pConState)
  {
    m_pConState->innerAcquire();
    m_pConState->innerRelease(PDR_SOCKEX_FINISHED);
  }
  if (m_codefinish != m_codenormal)
  {
    if (!dataunlocked)
    {
      m_pBox->innerGetMemory(&databuffer);
      dataunlocked = true;
    }
  }
  
  if (dataunlocked)
    m_pBox->innerToOuter(m_codefinish);
  
  if (errcode == PDR_SOCKERR_BADINIT)
    L1G_("Terminated.. (bad-inited)\n");
  else
    L1G_("Terminated..\n");
}

void XTransfererC::terminate()
{
  m_bFinish = true;
}
