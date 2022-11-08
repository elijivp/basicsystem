#ifndef BSMULTISERVER_H
#define BSMULTISERVER_H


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

#include <QThread>
#include "xchg/bslog.h"
#include "xchg/bsxchgresult.h"

class BSMultiServer : public QThread
{
  Q_OBJECT
private:	
  LOG             bslog;
private:
  unsigned short  *m_ports;
  unsigned int    m_nPortsCount;
  
  int             m_msListen;
#ifdef SOCK_QT
private:
  QTcpServer	*m_pTcpServer;
#elif defined SOCK_UNIX
protected:
  int     fdTcp;
#endif
public:
  BSMultiServer(unsigned short port, int mstolisten=100):   m_msListen(mstolisten),
  #ifdef SOCK_QT 
    m_pTcpServer(NULL)
#elif defined SOCK_UNIX
    fdTcp(-1)
#endif
  {   moveToThread(this); m_ports = new unsigned short;   m_ports[0] = port;  m_nPortsCount = 1;  LOG_CLASSINIT("MULTISRV", 2);   }
  
  BSMultiServer(unsigned short *ports, unsigned int portscount, int mstolisten=100): m_msListen(mstolisten),
  #ifdef SOCK_QT 
    m_pTcpServer(NULL)
#elif defined SOCK_UNIX
    fdTcp(-1)
#endif
  {   moveToThread(this); m_ports = new unsigned short[portscount];   for (unsigned int i=0; i<portscount; i++)   m_ports[i] = ports[i];  m_nPortsCount = portscount; LOG_CLASSINIT("MULTISRV", 2);}
  ~BSMultiServer(){	delete []m_ports;    }
public:
  virtual void    run()
  {
#ifdef SOCK_QT
    m_pTcpServer = new QTcpServer(this);    // ?0
    m_pTcpServer->setMaxPendingConnections(10);
    unsigned int portiterator=0;  
    while (!m_pTcpServer->listen(QHostAddress::Any, m_ports[portiterator]))
    {
      L2G_1("Port: %d is binded\n", m_ports[portiterator]);
      portiterator++;
      if (portiterator == m_nPortsCount)
      {
        L2G_("No ports available\n");
        return;
      }
    }
    L2G_1("Server now is on listening %d.\n", m_ports[portiterator]);
    
    while (true)
    {	
      QTcpSocket  *pSocket = m_pTcpServer->nextPendingConnection();
      if (pSocket)
      {
        L3G_("Connection accepted.\n");
        emit    newSocketReady(pSocket->socketDescriptor());
      }
      else
        m_pTcpServer->waitForNewConnection(m_msListen);
    }
#elif defined SOCK_UNIX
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
}
signals:
void    newSocketReady(qintptr socketDescriptor);
};

#endif // BSMULTISERVER_H
