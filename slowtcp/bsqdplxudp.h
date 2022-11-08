#ifndef BSQDPLXUDP_H
#define BSQDPLXUDP_H

#include "BSqDplxBase.h"

#include <QtNetwork>
#include <QUdpSocket>

#include "xchg/BSlog.h"
#include "xchg/BSxchgResult.h"

class BSDplxUDP: public BSDplxBase
{
protected:
  LOG       bslog;
protected:
  QUdpSocket    *m_pSocket;
  char          *m_overBuffer;
  unsigned int  m_overBufferSize;
  long          m_overread, m_overoffs;
  bool          m_broadcast;
  unsigned short        m_myPort;           // 0 for defbind
  QHostAddress          m_remoteAddress;
  unsigned short        m_remotePort;
  PDR_RESULT          bind(unsigned short selfport, QObject* parent=0)
  {
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
    }
    m_pSocket = new QUdpSocket(parent);
    if (m_broadcast)
    {
      if (!m_pSocket->bind(selfport, QUdpSocket::ShareAddress))
        return PDR_SOCKERR_NEEDWAITREINIT;
    }
    else
      if (!m_pSocket->bind((const QHostAddress&)QHostAddress::Any, selfport))
        return PDR_SOCKERR_NEEDWAITREINIT;
//    L2G_1("socket binded to port %d\n", selfport);
    return PDR_NORMAL;
  }

public:
  BSDplxUDP(unsigned short myport=0, bool broadcast=false, unsigned int overbufsize=8192): m_pSocket(NULL), m_overBufferSize(overbufsize), m_broadcast(broadcast), m_myPort(myport), m_remotePort(0)
  {		LOG_CLASSINIT("DPLX_U", 2); m_overBuffer = new char[m_overBufferSize];	}
  ~BSDplxUDP(){ delete []m_overBuffer; }
public:
  virtual PDR_RESULT	initServer(unsigned short port, int mstolisten, QObject* parent, unsigned int innersize)
  {
    PDR_RESULT result = bind(port, parent);
    if (result != PDR_NORMAL) return result;
    m_pSocket->setReadBufferSize(innersize);
    m_overread = m_overoffs = 0;
    return PDR_NORMAL;
  }
  
  virtual PDR_RESULT	initClient(const char* address, int mstowait, unsigned short port, QObject* parent, unsigned int innersize)
  {
    PDR_RESULT result = bind(m_myPort == 65536? port : m_myPort, parent);
    if (result != PDR_NORMAL) return result;
    m_remoteAddress = address;
    m_remotePort = port;
    m_pSocket->connectToHost(address, port);
    m_pSocket->setReadBufferSize(innersize);
    m_overread = m_overoffs = 0;
    return PDR_NORMAL;
  }
  
  virtual PDR_RESULT	initDirect(ptrdiff_t socketDescriptor, QObject* parent=0, int innersize=4096)
  {
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
    }
    m_pSocket = new QUdpSocket(parent);
    if (m_pSocket->setSocketDescriptor(socketDescriptor) == false)
    {
      delete m_pSocket;
      m_pSocket = NULL;
      return PDR_SOCKERR_BADINIT;
    }
    m_pSocket->setReadBufferSize(innersize);
    m_overread = m_overoffs = 0;
    return PDR_NORMAL;
  }
  
  virtual void	setReadBufferSize(long innersize)
  {
    if (m_pSocket != NULL)
      m_pSocket->setReadBufferSize(innersize);
  }
  
  virtual bool	socketConnected() const
  {
    if (m_pSocket == NULL)  return false;
    return true;
  }
  
  virtual PDR_RESULT	readData(char* buffer, unsigned long count, int msecsbeforedata=30000, int msecsindata=100)
  {
    unsigned long received = 0;
    long readed = 0, pds;
    while (received < count)
    {
//      L1G_3("+%d. need %d. overread %d", (int)received, count-received, m_overread);
      
//      readed = m_pSocket->read(buffer + received, count - received);  // didnt work. -1 without connect
      if (m_overread)
      {
        unsigned int oldoffset = m_overoffs;
        if (m_overread <= (count - received))
        {
          readed = m_overread;
          m_overread = m_overoffs = 0;
        }
        else
        {
          readed = (count - received);
          m_overread -= readed;
          m_overoffs += readed;
        }
        memcpy(buffer, m_overBuffer + oldoffset, readed);
      }
      else
      {
        if (!m_pSocket->hasPendingDatagrams())
        {
          if (!m_pSocket->waitForReadyRead(received == 0? msecsbeforedata : msecsindata))
          {
            return received == 0? PDR_DATAERR_SNAKETOSNAKETIMEOUT : PDR_DATAERR_INSNAKETIMEOUT;
          }
        }
        pds = m_pSocket->pendingDatagramSize();
        if (pds > (count - received) && m_overBufferSize != 0)
        {
          if (pds > m_overBufferSize)
          {
            L1G_1("OverBuffer is too small!! pendingDatagramm size = %d", pds);
            return PDR_SOCKERR_NEEDWAITREINIT;
          }
          if ((m_overread = m_pSocket->readDatagram(m_overBuffer, pds)) == -1)
          {
            L2G_("readDatagram = -1");
            return PDR_SOCKERR_NEEDWAITREINIT;
          }
          L3G_2("UDP reading to overread %d %d", pds, m_overread);
        }
        else
        {
          L3G_2("UDP reading to buffer %d %d", pds, count);
          if ((readed = m_pSocket->readDatagram(buffer + received, pds)) == -1)
          {
            L2G_("readDatagram = -1");
            return PDR_SOCKERR_NEEDWAITREINIT;
          }
        }
      }
      received += (unsigned int)readed;
    }
    return PDR_NORMAL;
  }
  
  virtual long availableDataSize() const
  {
    return m_pSocket->bytesAvailable();
  }
  
  virtual QAbstractSocket*     getSocket(){   return m_pSocket;  }
  
  PDR_RESULT	writeData(const char* buffer, unsigned long count)
  {
    unsigned long offset = 0/*, overctr=7*/;
    long wrc = -1;
    while (offset < count/* && overctr--*/)
    {
      wrc = m_pSocket->write(buffer + offset, count - offset);
      if (wrc < 0)
        return PDR_SOCKERR_NEEDREINIT;
      while (m_pSocket->bytesToWrite()/* && overctr--*/)
        m_pSocket->waitForBytesWritten(-1);
      offset += wrc;
    }
    return PDR_NORMAL;
  }
  
  virtual void	close()
  {
    L3G_("Close\n");
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
      m_pSocket = NULL;
    }
  }
};
  

#endif // BSQDPLXUDP_H

