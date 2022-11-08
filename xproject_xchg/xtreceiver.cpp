#include "xtreceiver.h"
#include "xbox/bsxbox.h"

#if !defined NO_XTRECEIVER_PRINT && !defined NO_XTRECEIVER_PRINT_TIMEOUTS
#include <QDebug>
#endif

XTReceiver::XTReceiver(const char* logname, XBufInner* pbox, XElementaryReceiver* pReceiver, 
                           int normalcode, int reinitcode, int finishcode, bool initfirst, 
                          QObject *parent): 
  QThread(parent), m_beInitFirst(initfirst), m_bFinish(false), to_INS_reinit(false), 
  m_nSelfFinishMode(SFM_NEVER), m_nWaitReinit(1000),
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode), m_STS_attempts(-1), m_aligndelay(-1),
  m_pReceiver(pReceiver), m_pBox(pbox), 
  m_pConCtrl(nullptr), m_pcc_prev(XCC_NOTHING), 
  m_pConState(nullptr), m_pcs_prev(XCR_DATAERR_INSNAKETIMEOUT)
{
  char* plog = &m_logprefix[0];
  for (int i=0; logname[i] != '\0' && i<31; i++)
    *plog++ = logname[i];
  *plog++ = ':';
  *plog++ = ' ';
  *plog = '\0';
  moveToThread(this);
}

void XTReceiver::setBoxes(XBallOuter* pboxctrl, XBallInner* pboxstate)
{
  m_pConCtrl = pboxctrl;
  m_pConState = pboxstate;
}

void  XTReceiver::run()
{
  XCHG_RESULT  errcode = m_beInitFirst? XCR_SOCKERR_NEEDREINIT : XCR_NORMAL;
  XCHG_INIT_MODE  initmode = m_beInitFirst == true? XIM_FORCED : XIM_DEFAULT;
  
  int snaketosnaketimeout=0;
  int	dsize;
  char*	databuffer(nullptr);
  bool  dataunlocked = false;
  int   sts_attemts = 0;
  int   messagecode = XCR_SOCKERR_BADINIT;
  
  while (errcode != XCR_SOCKEX_FINISHED && !m_bFinish)
  {
    if (m_pConCtrl)
    {
      int pcc = m_pConCtrl->outerAcquire();
      m_pConCtrl->outerRelease();
      if (pcc != m_pcc_prev)  // XCC_NOTHING
      {
        if (pcc == XCC_CLOSE)
        {
          m_pReceiver->close();
          errcode = XCR_SOCKEX_CLOSED;
        }
        else if (pcc == XCC_ABORT)
        {
          m_pReceiver->close(true);
          errcode = XCR_SOCKEX_ABORTED;
        }
        else if (pcc == XCC_RECONNECT)
        {
          errcode = XCR_SOCKERR_NEEDWAITREINIT;
          initmode = XIM_FORCED;
        }
        else if (pcc == XCC_RECONNECT_PARALLEL)
        {
          errcode = XCR_SOCKERR_NEEDREINIT;
          initmode = XIM_PARALLEL;
        }
        else if (pcc == XCC_FINISH)
        {
          errcode = XCR_SOCKEX_FINISHED;
        }
        m_pcc_prev = pcc;
        messagecode = errcode;
      }
    }
    
    if (errcode == XCR_NORMAL)    // recvalifying after receiveData
    {
      bool anyDataReceived = false;
      if (!dataunlocked)
        m_pBox->innerGetMemory(&databuffer);
      dataunlocked = true;
      errcode = m_pReceiver->receiveData(databuffer, &dsize);
      messagecode = errcode;
      
      switch (errcode)
      {
      case XCR_SOCKERR_BADINIT: errcode = XCR_SOCKEX_FINISHED; break;
      case XCR_SOCKERR_NEEDREINIT: case XCR_SOCKERR_NEEDWAITREINIT: break;
      case XCR_NORMAL:  m_pBox->innerToOuter(m_codenormal, dsize); dataunlocked = false; anyDataReceived = true; break;
      case XCR_SWITCH:  errcode = XCR_NORMAL; m_pBox->innerToOuter(m_codereinit, dsize); dataunlocked = false; anyDataReceived = true; break;
      case XCR_DATAERR_SNAKETOSNAKETIMEOUT:
      {
        if (snaketosnaketimeout++ > 20)
        {
#ifndef NO_XTRECEIVER_PRINT_TIMEOUTS
          qDebug()<<m_logprefix<<"data-to-data timeout x20";
#endif
          snaketosnaketimeout = 0;
        }
        if (m_STS_attempts >= 0 && ++sts_attemts >= m_STS_attempts)
          errcode = XCR_SOCKERR_NEEDREINIT;
        else
          errcode = XCR_NORMAL;
//        errcode = to_STS_reinit? XCR_SOCKERR_NEEDREINIT : XCR_NORMAL;   // dont unlock!
        break;
      }
      case XCR_DATAERR_INSNAKETIMEOUT:
      {
#ifndef NO_XTRECEIVER_PRINT
          qDebug()<<m_logprefix<<"timeout in data. Calling dropDataPackage..";
#endif
        m_pReceiver->dropDataPackage();
        errcode = to_INS_reinit? XCR_SOCKERR_NEEDREINIT : XCR_NORMAL;   // dont unlock
        if (to_INS_reinit == false)         messagecode = XCR_NORMAL;
        break;
      }
      case XCR_DATAERR_BADHEADER: 
#ifndef NO_XTRECEIVER_PRINT
        qDebug()<<m_logprefix<<"Bad header. Reinitializing..";
#endif
        m_pReceiver->dropDataPackage();
        errcode = XCR_SOCKERR_NEEDREINIT; 
        break;
      case XCR_DATAERR_BADDATA:
#ifndef NO_XTRECEIVER_PRINT
        qDebug()<<m_logprefix<<"Bad data. Reinitializing..";
#endif
        m_pReceiver->dropDataPackage();
        errcode = XCR_SOCKERR_NEEDREINIT;
        break;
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
        messagecode = errcode = XCR_SOCKEX_FINISHED;
    } // if errcode == XCR_NORMAL
    else
    {
      // Without receive only: XCR_SOCKEX_FINISHED / XCR_SOCKEX_CLOSED / XCR_SOCKEX_ABORTED +
      // After receive only: XCR_NORMAL / XCR_SOCKEX_FINISHED / XCR_SOCKERR_NEEDREINIT / XCR_SOCKERR_NEEDWAITREINIT
      
      if (dataunlocked && m_codereinit != m_codenormal)
      {
        m_pBox->innerToOuter(m_codereinit); 
        dataunlocked = false;
      }
      if      (errcode == XCR_SOCKEX_CLOSED || errcode == XCR_SOCKEX_ABORTED)      msleep(200);
      else if (errcode == XCR_SOCKERR_NEEDREINIT || errcode == XCR_SOCKERR_NEEDWAITREINIT)
      {
        if (errcode == XCR_SOCKERR_NEEDREINIT)
        {
#ifndef NO_XTRECEIVER_PRINT
          qDebug()<<m_logprefix<<"Thread need to be reinitialized.. Starting reinitialization..";
#endif
        }
        else if (errcode == XCR_SOCKERR_NEEDWAITREINIT)
        {
#ifndef NO_XTRECEIVER_PRINT
          qDebug()<<m_logprefix<<"Thread need to be waitreinitialized.. Starting wait and reinitialization..";
#endif
          msleep(m_nWaitReinit);
        }
        errcode = m_pReceiver->init(initmode);
        initmode = XIM_DEFAULT;
        if (errcode == XCR_SOCKERR_BADINIT)
          errcode = XCR_SOCKEX_FINISHED;
        messagecode = errcode;
        
        if (errcode == XCR_NORMAL)
          qDebug()<<m_logprefix<<"Connection established";
      }
      else if (errcode == XCR_SOCKEX_FINISHED)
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
  m_pReceiver->close();
  if (m_pConState)
  {
    m_pConState->innerAcquire();
    m_pConState->innerRelease(XCR_SOCKEX_FINISHED);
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
  
#ifndef NO_XTRECEIVER_PRINT
  if (errcode == XCR_SOCKERR_BADINIT)
    qDebug()<<m_logprefix<<"Terminated.. (bad-inited)";
  else
    qDebug()<<m_logprefix<<"Terminated..";
#endif
}

void XTReceiver::terminate()
{
  m_bFinish = true;
}
