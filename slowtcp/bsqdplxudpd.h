#ifndef BSQDPLXUDPD_H
#define BSQDPLXUDPD_H

#include "BSqDplxUDP.h"

#include <QtNetwork>
#include <QUdpSocket>

#include "xchg/BSlog.h"
#include "xchg/BSxchgResult.h"

class BSDplxUDPd: public BSDplxUDP
{
protected:
  unsigned int          m_dgrammsize;
public:
  BSDplxUDPd(unsigned int dgramsize, unsigned short myport=0, bool broadcast=false): BSDplxUDP(myport, broadcast), m_dgrammsize(dgramsize) //{}
  {		LOG_CLASSINIT("DPLX_D", 2);	}
public:
  virtual PDR_RESULT	initClient(const char* address, int mstowait, unsigned short port, QObject* parent, int innersize)
  {
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
    }
    m_pSocket = new QUdpSocket(parent);
    if (!m_pSocket->bind())
      return PDR_SOCKERR_NEEDWAITREINIT;
    L2G_("socket binded.\n");
    m_remoteAddress = address;
    m_remotePort = port;
//    m_pSocket->connectToHost(address, port);
    m_pSocket->setReadBufferSize(innersize);
    return PDR_NORMAL;
  }
  
  PDR_RESULT	writeData(const char* buffer, unsigned long count)
  {
    unsigned long offset = 0/*, overctr=7*/;
    long wrc = -1;
    while (offset < count/* && overctr--*/)
    {
      wrc = count - offset > m_dgrammsize? m_dgrammsize : count - offset;
      wrc = (long)m_pSocket->writeDatagram(buffer + offset, wrc, m_remoteAddress, m_remotePort);
      if (wrc < 0)
        return PDR_SOCKERR_NEEDREINIT;
      while (m_pSocket->bytesToWrite()/* && overctr--*/)
        m_pSocket->waitForBytesWritten(-1);
      offset += wrc;
    }
    return PDR_NORMAL;
  }
};
  

#endif // BSQDPLXUDPD_H

