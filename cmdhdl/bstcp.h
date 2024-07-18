#ifndef BSTCP_H
#define BSTCP_H

#if !defined SOCK_QT && !defined SOCK_UNIX
#error("Socket type (SOCK_QT or SOCK_UNIX) was'nt selected with define")
#endif

#if defined	SOCK_QT
#include <QtNetwork>
#include <QTcpServer>
#include <QTcpSocket>
#elif defined SOCK_UNIX
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#endif

#include "xchg/bslog.h"
#include "xchg/bsxchgresult.h"

class BSTcp
{
public:	
  LOG           bslog;
public:
#ifdef SOCK_QT
protected:
  QTcpSocket  *m_pTcpSocket;
private:
  QTcpServer	*m_pTcpServer;
#elif defined SOCK_UNIX
  protected:
    int     fdTcp;
#endif
public:
  BSTcp(): 
#ifdef SOCK_QT 
    m_pTcpSocket(NULL), m_pTcpServer(NULL)
#elif defined SOCK_UNIX
    fdTcp(-1)
#endif
  {		LOG_CLASSINIT("TCMD", 2);	}
  ~BSTcp(){	close();	}
public:
  PDR_RESULT	initServer(int port, int mstolisten, QObject* parent, long int innersize=4096, bool closePrevious=true)
  {
    PDR_RESULT result;
#ifdef SOCK_QT
    if (m_pTcpServer != NULL && closePrevious)
    {
      delete m_pTcpServer;
      m_pTcpSocket = NULL;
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
      if (bConnected)
      {
        L3G_("Connection accepted.\n");
        
        if (m_pTcpSocket != NULL && closePrevious)
        {
          m_pTcpSocket->close();
          delete m_pTcpSocket;
        }
        
        m_pTcpSocket = m_pTcpServer->nextPendingConnection();
        if (m_pTcpSocket == nullptr)
          bConnected = false;
        else
        {
          m_pTcpSocket->waitForConnected(2000);
          m_pTcpSocket->setReadBufferSize(innersize);
#ifdef SOCK_QT_LOWDELAY
          m_pTcpSocket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
#endif
#ifdef SOCK_QT_KEEPALIVE
          m_pTcpSocket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
#endif
          m_pTcpServer->close();
        }
      }
      if (bConnected == false)
      {
        m_pTcpServer->close();
        delete m_pTcpServer;
        m_pTcpServer = NULL;
        result = PDR_SOCKERR_NEEDREINIT;
      }
      else
        result = PDR_NORMAL;
    }
#elif defined SOCK_UNIX
    if (fdTcp != -1)
    {
      close(fdTcp);
      fdTcp = -1;
    }
    if (fdTcp == -1)
    {
      int fdTcpServer, option = 1;
      struct sockaddr_in echoserver, echoclient;
      
      /* Create the TCP socket */
      if ((fdTcpServer = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0) 
      {
        fprintf(stdout, "Creating socket failed...\n");
        innerError = KERR_NEEDWAITREINIT;
        return innerError;
      }
      /* Construct the server sockaddr_in structure */
      memset(&echoserver, 0, sizeof(echoserver));       /* Clear struct */
      echoserver.sin_family = AF_INET;                  /* Internet/IP */
      echoserver.sin_addr.s_addr = htonl(INADDR_ANY);   /* Incoming addr */		// ? htonl
      echoserver.sin_port = htons(port);					/* server port */
      
      setsockopt(fdTcpServer, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));
      /* Bind the server socket */
      if (bind(fdTcpServer, (struct sockaddr *) &echoserver, sizeof(echoserver)) < 0) 
      {
        fprintf(stdout, "Binding socket failed...\n");
        close(fdTcpServer);
        innerError = KERR_NEEDWAITREINIT;
        return innerError;
      }
      /* Listen on the server socket */
      if (listen(fdTcpServer, 1) < 0) // ntf!!!!!!
      {
        fprintf(stdout, "Failed to listen...\n");
        close(fdTcpServer);
        innerError = KERR_NEEDWAITREINIT;
        return innerError;
      }
      pollfd pdfs;
      pdfs.fd = fdTcpServer;
      pdfs.events = POLLIN;
      int pe = poll(&pdfs, 1, mstolisten);
      if (pe == 0 || pe == -1)
      {
        fprintf(stdout, "Failed to poll connection\n");
        close(fdTcpServer);
        innerError = KERR_NEEDWAITREINIT;
        return innerError;
      }
      unsigned int clientlen = sizeof(echoclient);
      /* Wait for client connection */
      if ((fdTcp = accept(fdTcpServer, (struct sockaddr *) &echoclient, &clientlen)) < 0) 
      {
        fprintf(stdout, "Failed to accept client connection\n");
        close(fdTcpServer);
        innerError = KERR_NEEDWAITREINIT;
        return innerError;
      }
      fprintf(stdout, "Client accepted on port %d. Connection created\n", port);
      close(fdTcpServer);					// ??
    }
#endif
    return result;
  }
  
  PDR_RESULT	initClient(QHostAddress address, int mstowait, int port, long int innersize=4096, bool closePrevious=true)
  {
#ifdef SOCK_QT
    if (m_pTcpSocket != NULL && closePrevious)
    {
      m_pTcpSocket->close();
      delete m_pTcpSocket;
    }
    m_pTcpSocket = new QTcpSocket;
    m_pTcpSocket->setReadBufferSize(innersize);
#ifdef SOCK_QT_LOWDELAY
        m_pTcpSocket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
#endif
#ifdef SOCK_QT_KEEPALIVE
        m_pTcpSocket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
#endif
    m_pTcpSocket->connectToHost(address, port);
    if (m_pTcpSocket->waitForConnected(mstowait))
    {
      return PDR_NORMAL;
    }
    if ((m_pTcpSocket->state() != QAbstractSocket::ConnectingState) ||
        (m_pTcpSocket->state() != QAbstractSocket::ConnectedState) )
    {
      return PDR_SOCKERR_NEEDWAITREINIT;
    }
    return PDR_SOCKERR_NEEDREINIT;
#elif defined SOCK_UNIX
    if (fdTcp != -1)
    {
      close(fdTcp);
      fdTcp = -1;
    }
    int option = 1;
    struct sockaddr_in echoclient;
    
    /* Create the TCP socket */
    if ((fdTcp = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0) 
    {
      fprintf(stdout, "Creating socket failed...\n");
      return PDR_SOCKERR_NEEDREINIT;
    }
    /* Construct the server sockaddr_in structure */
    memset(&echoserver, 0, sizeof(echoclient));       /* Clear struct */
    echoclient.sin_family = AF_INET;                  /* Internet/IP */
    echoclient.sin_addr.s_addr = htonl(address);   /* Incoming addr */		// ? htonl
    echoclient.sin_port = htons(port);					/* server port */
    
    setsockopt(fdTcp, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));
    /* Bind the server socket */
    if (bind(fdTcp, (struct sockaddr *) &echoclient, sizeof(echoclient)) < 0) 
    {
      fprintf(stdout, "Binding socket failed...\n");
      close(fdTcp);
      return PDR_SOCKERR_NEEDWAITREINIT;
    }
    /* Listen on the server socket */
    if (connect(fdTcp) < 0) // ntf!!!!!!
    {
      fprintf(stdout, "Failed to listen...\n");
      close(fdTcpServer);
      return innerError;
    }
    pollfd pdfs;
    pdfs.fd = fdTcpServer;
    pdfs.events = POLLIN;
    int pe = poll(&pdfs, 1, mstowait);
    if (pe == 0 || pe == -1)
    {
      fprintf(stdout, "Failed to poll connection\n");
      close(fdTcp);
      return PDR_SOCKERR_NEEDREINIT;
    }
    unsigned int clientlen = sizeof(echoclient);
    /* Wait for client connection */
    if ((fdTcp = accept(fdTcpServer, (struct sockaddr *) &echoclient, &clientlen)) < 0) 
    {
      fprintf(stdout, "Failed to accept client connection\n");
      close(fdTcpServer);
      innerError = KERR_NEEDWAITREINIT;
      return innerError;
    }
    fprintf(stdout, "Client accepted on port %d. Connection created\n", port);
    close(fdTcpServer);					// ??
  }
#endif
  }
  
  PDR_RESULT	initDirect(
#ifdef SOCK_QT
      qintptr socketDescriptor, QObject* parent=0,
#elif defined SOCK_UNIX
      int     socketDescriptor,
#endif
      int innersize=4096)
  {
#ifdef SOCK_QT
    if (m_pTcpSocket != NULL)
    {
      m_pTcpSocket->close();
      delete m_pTcpSocket;
    }
    
    m_pTcpSocket = new QTcpSocket(parent);
    if (m_pTcpSocket->setSocketDescriptor(socketDescriptor) == false)
    {
      delete m_pTcpSocket;
      m_pTcpSocket = NULL;
      return PDR_SOCKERR_BADINIT;
    }
    m_pTcpSocket->setReadBufferSize(innersize);
#ifdef SOCK_QT_LOWDELAY
    m_pTcpSocket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
#endif
#ifdef SOCK_QT_KEEPALIVE
    m_pTcpSocket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
#endif
#elif defined SOCK_UNIX
    if (fdTcp != -1)
    {
      close(fdTcp);
      fdTcp = -1;
    }
    fdTcp = socketDescriptor;
#endif
    return PDR_NORMAL;
  }
  
  void	setReadBufferSize(long innersize)
  {
#ifdef SOCK_QT
    if (m_pTcpSocket == NULL)
    {
      return;
    }
    m_pTcpSocket->setReadBufferSize(innersize);
#elif defined SOCK_UNIX
#endif
  }
  
  inline bool	socketConnected()
  {
    bool state = false;
#ifdef SOCK_QT
    if (m_pTcpSocket != NULL)
    {
      state = (m_pTcpSocket->state() == QAbstractSocket::ConnectedState);
      //            L2G_1("FD %d\n", m_pTcpSocket->state());
      //			if (state)
      //				state = m_pTcpSocket->isOpen() && m_pTcpSocket->isValid();
    }
#elif defined SOCK_UNIX
#error "finish that shit"
#endif
    return state;
  }
  
  //    int getDescriptor()
  //    {
  //#ifdef SOCK_QT
  //		if (m_pTcpSocket == NULL)
  //            return -1;
  //        return m_pTcpSocket->socketDescriptor();
  //#elif defined SOCK_UNIX
  //		return fdTcp;
  //#endif
  //    }
  //    void releaseDescriptor()
  //    {
  //#ifdef SOCK_QT
  //		if (m_pTcpSocket != NULL)
  //            delete m_pTcpSocket;
  //        m_pTcpSocket = NULL;
  //#elif defined SOCK_UNIX
  //		fdTcp = -1;
  //#endif
  //    }
  
  PDR_RESULT	readData(char* buffer, unsigned int count, int msecsbeforedata=30000, int msecsindata=100)
  {
#ifndef NDEBUG
    if (socketConnected() == false)
    {
      L3G_("readData fault: Socket is not connected\n");
      return PDR_SOCKERR_NEEDREINIT;
    }
#endif
    unsigned int received = 0;
    int readed = -1;
    while (received < count)
    {
#ifdef SOCK_QT
      readed = m_pTcpSocket->read(buffer + received, count - received);
#elif defined SOCK_UNIX
      readed = recv(fdTcp, buffer + received, count - received, 0);
#endif
      if (readed < 0)
      {
        return PDR_SOCKERR_NEEDREINIT;
      }
      if (readed == 0)
      {
  //      if (received == 0 && msecsbeforedata == 0)
  //        return PDR_DATAERR_SNAKETOSNAKETIMEOUT;
  //      if (msecsindata == 0)
  //        return PDR_DATAERR_INSNAKETIMEOUT;
        if (!m_pTcpSocket->waitForReadyRead(received == 0? msecsbeforedata : msecsindata))
          return received == 0? PDR_DATAERR_SNAKETOSNAKETIMEOUT : PDR_DATAERR_INSNAKETIMEOUT;
      }
      else
        received += (unsigned int)readed;
    }
    return PDR_NORMAL;
  }
  
  qint64 availableDataSize() // if you check availableDS without this flag and not in readyRead'slot, you can get 0 every time
  {
#ifndef NDEBUG
    if (socketConnected() == false)
    {
      L2G_("Reading failed. TCPSocket is not connected\n");
      return (qint64)-1;
    }
#endif
#ifdef SOCK_QT
    return m_pTcpSocket->bytesAvailable();
#elif defined SOCK_UNIX
#endif
  }
  qint64 availableDataSizeOutsideSLOTS()
  {
#ifndef NDEBUG
    if (socketConnected() == false)
    {
      L2G_("Reading failed. TCPSocket is not connected\n");
      return (qint64)-1;
    }
#endif
#ifdef SOCK_QT
    m_pTcpSocket->waitForReadyRead(0);
    return m_pTcpSocket->bytesAvailable();
#elif defined SOCK_UNIX
#endif
  }
  
#ifdef SOCK_QT
  QAbstractSocket*     getSocket(){   return m_pTcpSocket;  }
#endif
  
  PDR_RESULT	writeData(const char* buffer, unsigned int count)
  {
#ifndef NDEBUG
    if (socketConnected() == false)
    {
      L2G_("Writing failed. TCPSocket is not connected\n");
      return PDR_SOCKERR_NEEDREINIT;
    }
#endif
    unsigned int offset = 0/*, overctr=7*/;
    int wrc = -1;
    while (offset < count/* && overctr--*/)
    {
#ifdef SOCK_QT
      wrc = (int)m_pTcpSocket->write(buffer + offset, count - offset);
#elif defined SOCK_UNIX
      wrc = send(fdTcp, buffer + offset, count - offset, 0);
#endif
      if (wrc < 0)
        return PDR_SOCKERR_NEEDREINIT;
      //            if (wrc == 0)
      //                overctr += 10;
#ifdef SOCK_QT
      while (m_pTcpSocket->bytesToWrite()/* && overctr--*/)
        m_pTcpSocket->waitForBytesWritten(-1);
#elif defined SOCK_UNIX
#endif
      offset += wrc;
    }
    //        if (overctr == 0)
    //            return PDR_SOCKERR_NEEDREINIT;
    return PDR_NORMAL;
  }
  
  void	close()
  {
#ifdef SOCK_QT
    L3G_("Close\n");
    if (m_pTcpServer != NULL)
    {
      if (m_pTcpSocket != NULL)
      {
        m_pTcpSocket->close();
      }
      delete m_pTcpServer;
      m_pTcpServer = NULL;
      m_pTcpSocket = NULL;
    }
    else
    {
      if (m_pTcpSocket != NULL)
      {
        m_pTcpSocket->close();
        //				m_pTcpSocket->waitForDisconnected(1000);
        delete m_pTcpSocket;
        m_pTcpSocket = NULL;
      }
    }
#elif defined SOCK_UNIX
    if (fdTcp != -1)
    {
      close(fdTcp);
      fdTcp = -1;
    }
#endif
  }
  
  void	abort()
  {
#ifdef SOCK_QT
    L3G_("Close\n");
    if (m_pTcpServer != NULL)
    {
      if (m_pTcpSocket != NULL)
      {
        m_pTcpSocket->abort();
      }
      delete m_pTcpServer;
      m_pTcpServer = NULL;
      m_pTcpSocket = NULL;
    }
    else
    {
      if (m_pTcpSocket != NULL)
      {
        m_pTcpSocket->abort();
        //				m_pTcpSocket->waitForDisconnected(1000);
        delete m_pTcpSocket;
        m_pTcpSocket = NULL;
      }
    }
#elif defined SOCK_UNIX
    if (fdTcp != -1)
    {
      close(fdTcp);
      fdTcp = -1;
    }
#endif
  }
};

#endif // BSTCP_H
