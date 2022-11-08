#include "BSquPinger.h"
#include <oping.h>

BSTPinger::BSTPinger(const char* address, unsigned int msTemp, unsigned int msLostAccelerator, int msRecreate, QObject *parent) :
  QThread(parent), m_nT(msTemp), m_nLostT(msLostAccelerator), m_nRecreateT(msRecreate), m_state(ST_VOID), m_bIntervent(false)
{
  strcpy(m_szAddress, address);
  LOG_CLASSINIT(93, "PING", 1);
}

void BSTPinger::stop()
{
  if (m_state != ST_FINISH)
  {
    m_state = ST_DESTROYING;
    m_bIntervent = true;
  }
}

void BSTPinger::run()
{
  if (strlen(m_szAddress) < 3)
  {
    L1G_1(93, "Wrong address: %s", m_szAddress);
    return;
  }
  
  pingobj_t* po(NULL);
  int lostcount=0, receivedcount=0;
  
  bool    bIncludeSignal = false, bExcludeSignal = false;
  
  while (true)
  {
    int state = m_state;
    
    if (state == ST_FINISH)
      break;
    
    unsigned int msstepsleep = 0;        
    switch (state)
    {
    case (ST_VOID):
    {
      po = ping_construct();
      if (po == NULL)
      {
        if (m_nRecreateT < 0)
        {
          L2G_(93, "pingobj constructing failed. pinger end");
          state = ST_DESTROYING;
        }
        else
        {
          L2G_(93, "pingobj constructing failed. retrying..");
          msstepsleep = m_nRecreateT;
          state = ST_RESTROYING;
        }
      }
      else
      {
        if (ping_host_add(po, m_szAddress) == 0)
        {
          L3G_1(93, "ping_host_add: Host %s added", m_szAddress);
          state = ST_CREATED;
        }
        else
        {
          if (m_nRecreateT < 0)
          {
            L2G_1(93, "ping_host_add error: %s. pinger end", ping_get_error(po));
            state = ST_DESTROYING;
          }
          else
          {
            L2G_1(93, "ping_host_add error: %s. retrying..", ping_get_error(po));
            msstepsleep = m_nRecreateT;
            state = ST_RESTROYING;
          }
        }
      }
      receivedcount = lostcount = 0;
      bIncludeSignal = false;
      bExcludeSignal = false;
      break;
    }
    case (ST_CREATED):
    {
      int result = ping_send(po);
      if (result >= 0)
      {
        bExcludeSignal = false;
        if (!bIncludeSignal)
        {
          emit pingIncluded();
          bIncludeSignal = true;
        }
        
        if (result > 0)
        {
          L3G_2(93, "received from %s, count: %d", m_szAddress, result);
          receivedcount += result;
          lostcount = 0;
          emit    pingReceived(receivedcount);
          msstepsleep = m_nT;
        }
        else
        {
          L3G_1(93, "from %s destination host unreachable", m_szAddress);
          lostcount++;
          receivedcount = 0;
          emit    pingLost(lostcount);
          if (m_nLostT != 0)
            msstepsleep = m_nLostT;
          else
            msstepsleep = m_nT;
        }
        
        {
          pingobj_iter_t  *iter;
          size_t bufsize = sizeof(double);
          double latency;
          for (iter = ping_iterator_get(po); iter != NULL; iter = ping_iterator_next(iter))
          {
            ping_iterator_get_info(iter, PING_INFO_LATENCY, &latency, &bufsize);
          }
          emit    ping(latency);
        }
      }
      else
      {
        if (m_nRecreateT < 0)
        {
          L2G_1(93, "ping_send error: %s. pinger end", ping_get_error(po));
          state = ST_DESTROYING;
        }
        else
        {
          L2G_1(93, "ping_send error: %s. retrying..", ping_get_error(po));
          msstepsleep = m_nRecreateT;
          state = ST_RESTROYING;
        }
      }
      break;
    }
    case (ST_RESTROYING):
    {
      if (po != NULL)
        ping_destroy(po);
      if (!bExcludeSignal)
      {
        emit pingExcluded();
        bExcludeSignal = true;
      }
      state = ST_VOID;
      break;
    }
    case (ST_DESTROYING):
    {
      if (po != NULL)
        ping_destroy(po);
      if (!bExcludeSignal)
      {
        emit pingExcluded();
        bExcludeSignal = true;
      }
      state = ST_FINISH;
      break;
    }
    default:
    {
      L2G_(93, "unknown state..");
      state = ST_RESTROYING;
      break;
    }
    }
    
    if (!m_bIntervent || (m_bIntervent && state < m_state))
      m_state = state;
    
    if (msstepsleep != 0)
    {
      msleep(msstepsleep);
    }
  }
}
