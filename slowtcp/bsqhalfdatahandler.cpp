#include "BSqHalfDataHandler.h"

#include "cfloat"
#include <limits.h>
#include <climits>

#include <QDebug>
#include <QDateTime>

BSTHalfDataHandler::BSTHalfDataHandler(BSDplxBase* dplxsock, int mode, unsigned short port, int mstolisten, PRec* prec1, BSWaker *waker1, PRec *prec2, BSWaker *waker2, QObject *parent) :
  BSTHandlerRUN(parent), m_pDplx(dplxsock), ml_mstoconnect(mstolisten), ml_mstolisten(mstolisten), m_bInterrupted(false), ml_state(STATE_INIT), m_mode(mode)
{
  ml_port = port;
  m_beServer = true;
  
  if (m_mode == BSTHalfDataHandler::HCH_SENDER || m_mode == BSTHalfDataHandler::HCH_SNDRCV || m_mode == BSTHalfDataHandler::HCH_1SNDRCV)
  {
    m_precSender = prec1;
    m_pWakerSender = waker1;
    m_precReceiver = prec2;
    m_pWakerReceiver = waker2;
    m_modeswitch[0] = BSTHalfDataHandler::HCH_SENDER;
    m_modeswitch[1] = BSTHalfDataHandler::HCH_RECEIVER;
  }
  else if (m_mode == BSTHalfDataHandler::HCH_RECEIVER || m_mode == BSTHalfDataHandler::HCH_RCVSND || m_mode == BSTHalfDataHandler::HCH_1RCVSND)
  {
    m_precSender = prec2;
    m_pWakerSender = waker2;
    m_precReceiver = prec1;
    m_pWakerReceiver = waker1;
    m_modeswitch[0] = BSTHalfDataHandler::HCH_RECEIVER;
    m_modeswitch[1] = BSTHalfDataHandler::HCH_SENDER;
  }
  
  m_sockmem = 8192;
  m_mstimeout_s2s = 30000;
  m_mstimeout_ins = 100;
  LOG_CLASSINIT("0.5data", 1);
}

BSTHalfDataHandler::BSTHalfDataHandler(BSDplxBase* dplxsock, int mode, const char* address, int port, int mstowait, int mstoconnect, PRec* prec1, BSWaker *waker1, PRec* prec2, BSWaker *waker2, QObject *parent):
  BSTHandlerRUN(parent), m_pDplx(dplxsock), ml_mstoconnect(mstoconnect), ml_mstolisten(mstowait), m_bInterrupted(false), ml_state(STATE_INIT), m_mode(mode)
{
  strcpy(ml_address, address);
  ml_port = port;
  m_beServer = false;
  
  if (m_mode == BSTHalfDataHandler::HCH_SENDER || m_mode == BSTHalfDataHandler::HCH_SNDRCV || m_mode == BSTHalfDataHandler::HCH_1SNDRCV)
  {
    m_precSender = prec1;
    m_pWakerSender = waker1;
    m_precReceiver = prec2;
    m_pWakerReceiver = waker2;
    m_modeswitch[0] = BSTHalfDataHandler::HCH_SENDER;
    m_modeswitch[1] = BSTHalfDataHandler::HCH_RECEIVER;
  }
  else if (m_mode == BSTHalfDataHandler::HCH_RECEIVER || m_mode == BSTHalfDataHandler::HCH_RCVSND || m_mode == BSTHalfDataHandler::HCH_1RCVSND)
  {
    m_precSender = prec2;
    m_pWakerSender = waker2;
    m_precReceiver = prec1;
    m_pWakerReceiver = waker1;
    m_modeswitch[0] = BSTHalfDataHandler::HCH_RECEIVER;
    m_modeswitch[1] = BSTHalfDataHandler::HCH_SENDER;
  }
  m_sockmem = 8192;
  m_mstimeout_s2s = 30000;
  m_mstimeout_ins = 100;
  LOG_CLASSINIT("0.5data", 1);
}

void BSTHalfDataHandler::setSocketOptions(unsigned int sockmem, unsigned int msreadtimeout_s2s, unsigned int msreadtimeout_ins)
{
  m_sockmem = sockmem;
  m_mstimeout_s2s = msreadtimeout_s2s;
  m_mstimeout_ins = msreadtimeout_ins;
}

void BSTHalfDataHandler::setSocketOptions(unsigned int sockmem)
{
  m_sockmem = sockmem;
}

void BSTHalfDataHandler::run()
{
  int   modeswitcher = 0;
  while (!m_bFinished)
  {
    if (ml_state == STATE_INIT || ml_state == STATE_WAITINIT)
    {
      PDR_RESULT result;
      m_pDplx->close();
      
      if (ml_state == STATE_WAITINIT)
        msleep(ml_mstoconnect);
      
      if (m_beServer == true)
      {
        L2G_("server starting..\n");
        result = m_pDplx->initServer(ml_port, ml_mstolisten, this, m_sockmem);
      }
      else
      {
        L2G_("client starting..\n");
        result = m_pDplx->initClient(ml_address, ml_mstolisten, ml_port, this, m_sockmem);
      } 
      
      ml_state = pdr2state(result);
      if (ml_state == STATE_WORK)
      {
        L1G_("socket created. Processing commands..\n");
        m_pWaker0CON1DIS->wake(0, 1);
        modeswitcher = 0;
      }
    }
    else if (ml_state == STATE_WORK || ml_state == STATE_TIMEDOUT)
    {
      if (m_modeswitch[modeswitcher] == BSTHalfDataHandler::HCH_RECEIVER)
      {
        PDR_RESULT result = recRead(m_precReceiver);
        ml_state = pdr2state(result);
        
        /// process
        if (ml_state == STATE_WORK)
          m_pWakerReceiver->wake((int)result);
      }
      else if (m_modeswitch[modeswitcher] == BSTHalfDataHandler::HCH_SENDER)
      {
        if (!m_bInterrupted)
        {
          if (m_pWakerSender->wait(333, NULL) == false)
            ml_state = m_pDplx->socketConnected()? STATE_TIMEDOUT : STATE_INIT;
          else
            ml_state = STATE_WORK;
        }
        else
          L1G_("!!! interrupt recovery !!!");

        /// process
        if (ml_state == STATE_WORK)
        {
          PDR_RESULT result = recWrite(m_precSender);
          ml_state = pdr2state(result);
          m_bInterrupted = ml_state != STATE_WORK;
        }
      }
      
      /// ... processed
      if (ml_state == STATE_WORK)
      {
        if (m_mode == BSTHalfDataHandler::HCH_SNDRCV || m_mode == BSTHalfDataHandler::HCH_RCVSND)
          modeswitcher = modeswitcher == 0? 1 : 0;
        else if (m_mode == BSTHalfDataHandler::HCH_1SNDRCV || m_mode == BSTHalfDataHandler::HCH_1RCVSND)
          modeswitcher = 1;
      }
      else if (ml_state != STATE_TIMEDOUT)
        m_pWaker0CON1DIS->wake(1, 1);
    }
    else if (ml_state == STATE_FINISH)
    {
      m_bFinished = true;
    }
  }
  m_pDplx->close();
  L1G_("thread finished\n");
}

int BSTHalfDataHandler::pdr2state(PDR_RESULT pdr)
{
  if (pdr == PDR_NORMAL)
  {
    return STATE_WORK;
  }
  if (pdr == PDR_SOCKERR_NEEDREINIT || pdr == PDR_SOCKERR_BADINIT)
  {
    return STATE_INIT;
  }
  if (pdr == PDR_SOCKERR_NEEDWAITREINIT)
  {
    return STATE_WAITINIT;
  }
  if (pdr == PDR_DATAERR_SNAKETOSNAKETIMEOUT)
  {
    return STATE_TIMEDOUT;
  }
  if (pdr == PDR_DATAERR_INSNAKETIMEOUT)
  {
    L2G_("databreak\n");
    return STATE_INIT;
  }
  return STATE_FINISH;
}

#include "walkers/BSPrecRecursive.h"
struct RecOpRead
{
  PDR_RESULT    result;
  unsigned int  rcall;
  BSDplxBase    *pdplx;
  unsigned int  mstimeout_s2s, mstimeout_ins;
  bool  operator()(char* ptr, unsigned int size, const PRec*, PRPPRECWHERE)
  {
    result = pdplx->readData(ptr, size, mstimeout_s2s, mstimeout_ins);
    rcall++;
    return result != PDR_NORMAL;
  }
};

PDR_RESULT            BSTHalfDataHandler::recRead(PRec *prec)
{
  RecOpRead ror = { PDR_NORMAL, 0, m_pDplx, m_mstimeout_s2s, m_mstimeout_ins };
  PRecRecursive(ror, prec);
//  if (ror.result == PDR_SOCKERR_NEEDREINIT || ror.result == PDR_SOCKERR_NEEDWAITREINIT)
//    return ror.result;
  if (ror.result == PDR_DATAERR_SNAKETOSNAKETIMEOUT || ror.result == PDR_DATAERR_INSNAKETIMEOUT)
    return ror.rcall == 1? ror.result : PDR_DATAERR_INSNAKETIMEOUT;
  return ror.result;
}

struct RecOpWrite
{
  PDR_RESULT    result;
  BSDplxBase    *pdplx;
  bool  operator()(char* ptr, unsigned int size, const PRec*, PRPPRECWHERE)
  {
    result = pdplx->writeData(ptr, size);
    return result != PDR_NORMAL;
  }
};

PDR_RESULT            BSTHalfDataHandler::recWrite(PRec *prec)
{
  RecOpWrite row = { PDR_NORMAL, m_pDplx };
  PRecRecursive(row, prec);
  return row.result;
}
