#include "xtsender.h"
#include "xbox/bsxbox.h"

#if !defined NO_XTSENDER_PRINT && !defined NO_XTSENDER_PRINT_TIMEOUTS
#include <QDebug>
#endif


XTSender::XTSender(const char* logname, XBufOuter* pbox, XElementarySender* psender, int normalcode, int reinitcode, int finishcode, 
                   bool initfirst, QObject *parent): 
  QThread(parent), m_beInitFirst(initfirst), m_bFinish(false),
  m_nSelfFinishMode(SFM_NEVER), m_nWaitReinit(1000),
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode), m_aligndelay(-1),
  m_pSender(psender), m_pBox(pbox), 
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

void XTSender::setBoxes(XBallOuter* pboxctrl, XBallInner* pboxstate)
{
  m_pConCtrl = pboxctrl;
  m_pConState = pboxstate;
}

void  XTSender::run()
{
  XCHG_RESULT  errcode = m_beInitFirst? XCR_SOCKERR_NEEDREINIT : XCR_NORMAL;
  XCHG_INIT_MODE  initmode = m_beInitFirst == true? XIM_FORCED : XIM_DEFAULT;
  
  char*	databuffer(nullptr);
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
          m_pSender->close();
          errcode = XCR_SOCKEX_CLOSED;
        }
        else if (pcc == XCC_ABORT)
        {
          m_pSender->close(true);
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
      int i2oFlags = m_pBox->outerGetMemory(&databuffer);
      if (i2oFlags == m_codenormal)
        errcode = m_pSender->sendData(databuffer);
      else if (i2oFlags == m_codefinish)
        errcode = XCR_SOCKEX_FINISHED;
      
      m_pBox->outerReleaseMemory();
      if (i2oFlags == m_codereinit)
        continue;
      
      messagecode = errcode;
      bool normalWay = false;
      switch (errcode)
      {
      case XCR_SOCKERR_BADINIT: errcode = XCR_SOCKEX_FINISHED; break;
      case XCR_SOCKERR_NEEDREINIT: case XCR_SOCKERR_NEEDWAITREINIT: break;
      case XCR_NORMAL:  case XCR_SWITCH: case XCR_DATAERR_SNAKETOSNAKETIMEOUT: case XCR_DATAERR_INSNAKETIMEOUT: normalWay = true; break;
      case XCR_DATAERR_BADHEADER: 
#ifndef NO_XTSENDER_PRINT
        qDebug()<<m_logprefix<<"Bad header. Reinitializing..";
#endif
        errcode = XCR_SOCKERR_NEEDREINIT; 
        break;
      case XCR_DATAERR_BADDATA:
#ifndef NO_XTSENDER_PRINT
        qDebug()<<m_logprefix<<"Bad data. Reinitializing..";
#endif
        errcode = XCR_SOCKERR_NEEDREINIT;
        break;
      default: break;
      } //switch
      
      if (normalWay)
      {
        if (m_aligndelay >= 0)
        {
          if (m_aligndelay == 0)
            QThread::yieldCurrentThread();
          else 
            this->msleep(m_aligndelay);
        }
      }
      
      if (m_nSelfFinishMode == SFM_DIS_AFTERCONNECT || (m_nSelfFinishMode == SFM_DIS_AFTERSEND && normalWay))
        messagecode = errcode = XCR_SOCKEX_FINISHED;
    } // if errcode == XCR_NORMAL
    else
    {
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
        errcode = m_pSender->init();
        initmode = XIM_DEFAULT;
        if (errcode == XCR_SOCKERR_BADINIT)
          errcode = XCR_SOCKEX_FINISHED;
        messagecode = errcode;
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
  m_pSender->close();
  if (m_pConState)
  {
    m_pConState->innerAcquire();
    m_pConState->innerRelease(XCR_SOCKEX_FINISHED);
  }
  
#ifndef NO_XTRECEIVER_PRINT
  if (errcode == XCR_SOCKERR_BADINIT)
    qDebug()<<m_logprefix<<"Terminated.. (bad-inited)";
  else
    qDebug()<<m_logprefix<<"Terminated..";
#endif
}

void XTSender::terminate()
{
  m_bFinish = true;
}


/*****************************************************************************************************************/
/*****************************************************************************************************************/
/*****************************************************************************************************************/
/*****************************************************************************************************************/



XTSenderS::XTSenderS(const char* logname, XBufOuter* pbox, XElementarySender* psender, int normalcode, int reinitcode, int finishcode, 
                   bool initfirst, QObject *parent): 
  QThread(parent), m_beInitFirst(initfirst), m_bFinish(false),
  m_nSelfFinishMode(SFM_NEVER), m_nWaitReinit(1000),
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode), m_aligndelay(-1),
  m_pSender(psender), m_pBox(pbox), 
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

void XTSenderS::setBoxes(XBallInner* pboxstate)
{
  m_pConState = pboxstate;
}

void  XTSenderS::run()
{
  XCHG_RESULT  errcode = m_beInitFirst? XCR_SOCKERR_NEEDREINIT : XCR_NORMAL;
  XCHG_INIT_MODE  initmode = m_beInitFirst == true? XIM_FORCED : XIM_DEFAULT;
  
  char*	databuffer(nullptr);
  int   messagecode = XCR_SOCKERR_BADINIT;
  
  while (errcode != XCR_SOCKEX_FINISHED && !m_bFinish)
  {
    if (errcode == XCR_NORMAL)    // recvalifying after receiveData
    {
      int i2oFlags = m_pBox->outerGetMemory(&databuffer);
      if (i2oFlags == m_codenormal)
        errcode = m_pSender->sendData(databuffer);
      else if (i2oFlags == m_codefinish)
        errcode = XCR_SOCKEX_FINISHED;
      
      m_pBox->outerReleaseMemory();
      if (i2oFlags == m_codereinit)
        continue;
      
      messagecode = errcode;
      bool normalWay = false;
      switch (errcode)
      {
      case XCR_SOCKERR_BADINIT: errcode = XCR_SOCKEX_FINISHED; break;
      case XCR_SOCKERR_NEEDREINIT: case XCR_SOCKERR_NEEDWAITREINIT: break;
      case XCR_NORMAL:  case XCR_SWITCH: case XCR_DATAERR_SNAKETOSNAKETIMEOUT: case XCR_DATAERR_INSNAKETIMEOUT: normalWay = true; break;
      case XCR_DATAERR_BADHEADER: 
#ifndef NO_XTSENDER_PRINT
        qDebug()<<m_logprefix<<"Bad header. Reinitializing..";
#endif
        errcode = XCR_SOCKERR_NEEDREINIT; 
        break;
      case XCR_DATAERR_BADDATA:
#ifndef NO_XTSENDER_PRINT
        qDebug()<<m_logprefix<<"Bad data. Reinitializing..";
#endif
        errcode = XCR_SOCKERR_NEEDREINIT;
        break;
      default: break;
      } //switch
      
      if (normalWay)
      {
        if (m_aligndelay >= 0)
        {
          if (m_aligndelay == 0)
            QThread::yieldCurrentThread();
          else 
            this->msleep(m_aligndelay);
        }
      }
      
      if (m_nSelfFinishMode == SFM_DIS_AFTERCONNECT || (m_nSelfFinishMode == SFM_DIS_AFTERSEND && normalWay))
        messagecode = errcode = XCR_SOCKEX_FINISHED;
    } // if errcode == XCR_NORMAL
    else
    {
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
        errcode = m_pSender->init();
        initmode = XIM_DEFAULT;
        if (errcode == XCR_SOCKERR_BADINIT)
          errcode = XCR_SOCKEX_FINISHED;
        messagecode = errcode;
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
  m_pSender->close();
  if (m_pConState)
  {
    m_pConState->innerAcquire();
    m_pConState->innerRelease(XCR_SOCKEX_FINISHED);
  }
  
#ifndef NO_XTRECEIVER_PRINT
  if (errcode == XCR_SOCKERR_BADINIT)
    qDebug()<<m_logprefix<<"Terminated.. (bad-inited)";
  else
    qDebug()<<m_logprefix<<"Terminated..";
#endif
}

void XTSenderS::terminate()
{
  m_bFinish = true;
}
