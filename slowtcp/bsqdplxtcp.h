#ifndef BSQDPLXTCP_H
#define BSQDPLXTCP_H

#include "BSqDplxBase.h"

#include <QtNetwork>
#include <QTcpServer>
#include <QTcpSocket>

#include "xchg/BSlog.h"
#include "xchg/BSxchgResult.h"

class BSDplxTCP: public BSDplxBase
{
private:
  LOG         bslog;
protected:
  QTcpSocket  *m_pSocket;
private:
  QTcpServer	*m_pTcpServer;
public:
  BSDplxTCP(): m_pSocket(NULL), m_pTcpServer(NULL) //{}
  {		LOG_CLASSINIT("DPLX_T", 2);	}
public:
  virtual PDR_RESULT	initServer(unsigned short port, int mstolisten, QObject* parent, unsigned int innersize)
  {
    PDR_RESULT result;
    if (m_pTcpServer != NULL)
    {
      delete m_pTcpServer;
      m_pSocket = NULL;
    }
    
    m_pTcpServer = new QTcpServer(parent);
    m_pTcpServer->setMaxPendingConnections(1);
    if (!m_pTcpServer->listen(QHostAddress::Any, port))
    {
      L2G_1("Cant listen selected port: %d\n", port);
      result = PDR_SOCKERR_NEEDWAITREINIT;
    }
    else
    {
      L3G_1("Server now is on listening %d.\n", port);
      
      bool bTimed = false;
      bool bConnected = m_pTcpServer->waitForNewConnection(mstolisten, &bTimed);
      result = PDR_SOCKERR_NEEDREINIT;
      if (bConnected == false)
      {
        m_pTcpServer->close();
        delete m_pTcpServer;
        m_pTcpServer = NULL;
        result = PDR_SOCKERR_NEEDREINIT;
      }
      else
      {
        L2G_("Connection accepted.\n");
        
        if (m_pSocket != NULL)
        {
          m_pSocket->close();
          delete m_pSocket;
        }
        
        m_pSocket = m_pTcpServer->nextPendingConnection();
        m_pSocket->waitForConnected(1000);
        m_pSocket->setReadBufferSize(innersize);
        m_pTcpServer->close();
        result = PDR_NORMAL;
      }
    }
    return result;
  }
  
  virtual PDR_RESULT	initClient(const char* address, int mstowait, unsigned short port, QObject* parent, unsigned int innersize)
  {
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
    }
    
    m_pSocket = new QTcpSocket(parent);
    m_pSocket->setReadBufferSize(innersize);
    m_pSocket->connectToHost(address, port);
    
    if (m_pSocket->waitForConnected(mstowait))
    {
      return PDR_NORMAL;
    }
    if ((m_pSocket->state() != QAbstractSocket::ConnectingState) ||
        (m_pSocket->state() != QAbstractSocket::ConnectedState) )
    {
      return PDR_SOCKERR_NEEDWAITREINIT;
    }
    return PDR_SOCKERR_NEEDREINIT;
  }
  
  virtual PDR_RESULT	initDirect(qintptr socketDescriptor, QObject* parent=0, int innersize=4096)
  {
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
    }
    m_pSocket = new QTcpSocket(parent);
    if (m_pSocket->setSocketDescriptor(socketDescriptor) == false)
    {
      delete m_pSocket;
      m_pSocket = NULL;
      return PDR_SOCKERR_BADINIT;
    }
    m_pSocket->setReadBufferSize(innersize);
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
//    qDebug()<<m_pSocket->state();
    return m_pSocket->state() == QAbstractSocket::ConnectedState;
  }
  
  virtual PDR_RESULT	readData(char* buffer, unsigned long count, int msecsbeforedata=30000, int msecsindata=100)
  {
    unsigned long received = 0;
    long readed = -1;
    while (received < count)
    {
      readed = m_pSocket->read(buffer + received, count - received);
      if (readed < 0)
        return PDR_SOCKERR_NEEDREINIT;
      if (readed == 0)
      {
        if (!m_pSocket->waitForReadyRead(received == 0? msecsbeforedata : msecsindata))
          return received == 0? PDR_DATAERR_SNAKETOSNAKETIMEOUT : PDR_DATAERR_INSNAKETIMEOUT;
      }
      else
        received += (unsigned int)readed;
    }
    return PDR_NORMAL;
  }
  
  virtual long    availableDataSize() const
  {
    return m_pSocket->bytesAvailable();
  }
  
//  virtual QAbstractSocket*     getSocket(){   return m_pSocket;  }
  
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
    if (m_pSocket != NULL)
    {
      m_pSocket->close();
      delete m_pSocket;
      m_pSocket = NULL;
    }
    if (m_pTcpServer != NULL)
    {
      delete m_pTcpServer;
      m_pTcpServer = NULL;
    }
  }
};

#endif // BSQDPLXTCP_H

