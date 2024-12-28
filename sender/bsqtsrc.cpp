#include "bsqtsrc.h"

#include "bssizesendertcp.h"
#include "xbox/bsxbox.h"

XTSender::XTSender(XBufOuter* pbox, BSMDDSender* psender, int normalcode, int reinitcode, int finishcode, 
                   bool initfirst, QObject *parent): 
  QThread(parent), m_beInitFirst(initfirst), m_bFinish(false),
  m_nSelfFinishMode(SFM_NEVER), m_nWaitReinit(1000),
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode), m_aligndelay(-1),
  m_pSender(psender), m_pBox(pbox), 
//  m_pConCtrl(nullptr), m_pcc_prev(PCC_NOTHING), 
  m_pConState(nullptr), m_pcs_prev(PDR_DATAERR_INSNAKETIMEOUT)
{
  LOG_CLASSINIT("XTsender", 2);
  moveToThread(this);
}

void XTSender::setBoxes(/*XBallOuter* pboxctrl, */XBallInner* pboxstate)
{
//  m_pConCtrl = pboxctrl;
  m_pConState = pboxstate;
}

void  XTSender::run()
{
  PDR_RESULT  errcode = m_beInitFirst? PDR_SOCKERR_NEEDREINIT : PDR_NORMAL;
  INIT_MODE  initmode = m_beInitFirst == true? IM_FORCED : IM_DEFAULT;
  
  int	dsize, resultcode;
  char*	databuffer(nullptr);
  bool  dataunlocked = false;
  int   sts_attemts = 0;
  int   messagecode = PDR_SOCKERR_BADINIT;
  
  while (errcode != PDR_SOCKEX_FINISHED && !m_bFinish)
  {
//    if (m_pConCtrl)
//    {
//      int pcc = m_pConCtrl->outerAcquire();
//      m_pConCtrl->outerRelease();
//      if (pcc != m_pcc_prev)  // PCC_NOTHING
//      {
//        if (pcc == PCC_CLOSE)
//        {
//          m_pSender->closeSender();
//          errcode = PDR_SOCKEX_CLOSED;
//        }
//        else if (pcc == PCC_ABORT)
//        {
//          m_pSender->closeSender(true);
//          errcode = PDR_SOCKEX_ABORTED;
//        }
//        else if (pcc == PCC_RECONNECT)
//        {
//          errcode = PDR_SOCKERR_NEEDWAITREINIT;
//          initmode = IM_FORCED;
//        }
//        else if (pcc == PCC_RECONNECT_PARALLEL)
//        {
//          errcode = PDR_SOCKERR_NEEDREINIT;
//          initmode = IM_PARALLEL;
//        }
//        else if (pcc == PCC_FINISH)
//        {
//          errcode = PDR_SOCKEX_FINISHED;
//        }
//        m_pcc_prev = pcc;
//        messagecode = errcode;
//      }
//    }
    
    if (errcode == PDR_NORMAL)    // recvalifying after sendData
    {
      XRet ret = m_pBox->outerGetMemory(&databuffer);
      if (ret.i2omsg != m_codenormal)
      {
        m_pBox->outerReleaseMemory();
        if (ret.i2omsg == m_codefinish)
          errcode = PDR_SOCKEX_FINISHED;
        else if (ret.i2omsg == m_codereinit)
          errcode = PDR_SOCKERR_NEEDREINIT;
      }
      else
      {
        errcode = m_pSender->sendData(databuffer);
        m_pBox->outerReleaseMemory();
        
        bool anyDataReceived = false;
        switch (errcode)
        {
        case PDR_SOCKERR_BADINIT: errcode = PDR_SOCKEX_FINISHED; break;
        case PDR_SOCKERR_NEEDREINIT: case PDR_SOCKERR_NEEDWAITREINIT: break;
        case PDR_NORMAL:  anyDataReceived = true; break;
        case PDR_SHORT:  errcode = PDR_NORMAL; anyDataReceived = true; break;
        case PDR_SWITCH:  errcode = PDR_NORMAL; anyDataReceived = true; break;
        case PDR_DATAERR_SNAKETOSNAKETIMEOUT: case PDR_DATAERR_INSNAKETIMEOUT: break;
        case PDR_DATAERR_BADHEADER: L1G_("Bad header!\n");  errcode = PDR_SOCKERR_NEEDREINIT; break;
        case PDR_DATAERR_BADDATA: L1G_("Bad data!\n");  errcode = PDR_SOCKERR_NEEDREINIT; break;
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
        
        messagecode = errcode;
        if (m_nSelfFinishMode == SFM_DIS_AFTERCONNECT || (m_nSelfFinishMode == SFM_DIS_AFTERDATA && anyDataReceived))
          messagecode = errcode = PDR_SOCKEX_FINISHED;
      } // else
    } // if errcode == PDR_NORMAL
    else
    {
      // Without receive only: PDR_SOCKEX_FINISHED / PDR_SOCKEX_CLOSED / PDR_SOCKEX_ABORTED +
      // After receive only: PDR_NORMAL / PDR_SOCKEX_FINISHED / PDR_SOCKERR_NEEDREINIT / PDR_SOCKERR_NEEDWAITREINIT
      
      if      (errcode == PDR_SOCKEX_CLOSED || errcode == PDR_SOCKEX_ABORTED)      msleep(200);
      else if (errcode == PDR_SOCKERR_NEEDREINIT || errcode == PDR_SOCKERR_NEEDWAITREINIT)
      {
        if (errcode == PDR_SOCKERR_NEEDREINIT)
        {
          L2G_("Thread need to be reinitialized.. Starting reinitialization..\n");
        }
        else if (errcode == PDR_SOCKERR_NEEDWAITREINIT)
        {
          L2G_("Thread need to be waitreinitialized.. Starting wait and reinitialization..\n");
          msleep(m_nWaitReinit);
        }
        errcode = m_pSender->initSender(initmode);
        initmode = IM_DEFAULT;
        if (errcode == PDR_SOCKERR_BADINIT)
          errcode = PDR_SOCKEX_FINISHED;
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
  m_pSender->closeSender();
  if (m_pConState)
  {
    m_pConState->innerAcquire();
    m_pConState->innerRelease(PDR_SOCKEX_FINISHED);
  }
  if (errcode == PDR_SOCKERR_BADINIT)
    L1G_("Terminated.. (bad-inited)\n");
  else
    L1G_("Terminated..\n");
}

void XTSender::terminate()
{
  m_bFinish = true;
}
