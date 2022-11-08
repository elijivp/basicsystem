/***********************************************************************/
// Обозначение файла:            BS3DMDDReceiverUDP.h
// Назначение:             Базовый класс получения данных через UDP сокет
// Входные данные:					порт, буффер под внутреннюю транспортировку
// Выходные данные:					нет
// Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSMDDRECEIVERUDP_H
#define BSMDDRECEIVERUDP_H

#include "bsmddreceiver.h"
#include "xchg/bsdefddexchange.h"

#if !defined SOCK_QT && !defined SOCK_UNIX
#error("Socket type (SOCK_QT or SOCK_UNIX) was'nt selected with define")
#endif

#define USE_SETSOCKOPT

#if defined	SOCK_QT
#include <QtNetwork>
#elif defined SOCK_UNIX
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#endif

#include "xchg/bslog.h"

class BSMDDReceiverUDP: public BSMDDReceiver
{
protected:
  
#if defined	SOCK_QT
  QUdpSocket* m_pUdpSocket;
  int			m_nTimeout;
#elif defined SOCK_UNIX
  int			fdUdp;
#endif
  
  int			port;
  qint64		nDgrSize;
  char*			pDgrammBuffer;
  unsigned long	nDgrammBufferLen;
  
  PDR_RESULT	innerError;
  
#if defined	SOCK_QT
  QHostAddress sender;
  unsigned short senderPort;
#endif
public:
  
  
  BSMDDReceiverUDP(int localport, char* datagrammbuffer, unsigned long datagrammbufferlen): 
  #if defined SOCK_QT
    m_pUdpSocket(0), m_nTimeout(-1),
  #elif defined SOCK_UNIX
    fdUdp(-1),
  #endif
    port(localport), pDgrammBuffer(datagrammbuffer), nDgrammBufferLen(datagrammbufferlen),
    innerError(PDR_SOCKERR_NEEDREINIT) {}
  
  
  
  PDR_RESULT  initReceiver(bool bForceReinit = false)
  {
    LOG_INIT("UDPINIT", 2);
#if defined SOCK_QT
    if (bForceReinit)
    {
      if (m_pUdpSocket != 0)
      {
        delete m_pUdpSocket;
        m_pUdpSocket = 0;
      }
    }
    if (m_pUdpSocket == 0)
    {
      m_pUdpSocket = new QUdpSocket();
      if (!m_pUdpSocket->bind(QHostAddress::Any, port))
      {
        L1G_1("*ERROR*: Binding socket on port %d failed...\n", (int)port);
        delete m_pUdpSocket;
        m_pUdpSocket = NULL;
        innerError = PDR_SOCKERR_NEEDWAITREINIT;
      }
      else
      {
        //				m_pUdpSocket->waitForConnected(1000);
        L3G_("m_pUdpSocket inited\n");
        m_pUdpSocket->setReadBufferSize(1024*1024);     // ntf!
        m_pUdpSocket->blockSignals(true);
        innerError = PDR_NORMAL;
      }
    }			
#elif defined SOCK_UNIX
    if (bForceReinit)
    {
      if (fdUdp != -1)
      {
        close(fdUdp);
        fdUdp = -1;
      }
    }
    if (fdUdp == -1)
    {
      sockaddr_in stSockAddr;
      fdUdp = socket( PF_INET, SOCK_DGRAM, IPPROTO_UDP );
      
      if ( fdUdp == -1 )
      {
        L1G_("*ERROR*: Creating socket failed...\n");
        innerError = PDR_SOCKERR_NEEDWAITREINIT;
        return innerError;
      }
      
      memset( &stSockAddr, 0, sizeof( stSockAddr ) );
      
      stSockAddr.sin_family = PF_INET;
      stSockAddr.sin_port = htons( port );
      stSockAddr.sin_addr.s_addr = INADDR_ANY;
      
      if ( bind(fdUdp, (const sockaddr*)&stSockAddr, sizeof(stSockAddr)) == -1)
      {
        L1G_1("failed to resolve local socket address on port(%d)\n", port);
        innerError = PDR_SOCKERR_NEEDWAITREINIT;
        return innerError;
      }
      
#ifdef USE_SETSOCKOPT
      timeval tv;
      memset( (void*)&tv, 0, sizeof(timeval));
      tv.tv_sec = 3600;
      tv.tv_usec = 0;
      setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&tv, sizeof(timeval));
#endif
      
      L3G_("m_pUdpSocket inited\n");
      innerError = PDR_NORMAL;
    }
#endif
    return innerError;
  }
  
  inline	void	readDgrToDgrammBuffer()
  {
#if defined	SOCK_QT
    if (!m_pUdpSocket->hasPendingDatagrams())
    {
      if (!m_pUdpSocket->waitForReadyRead(m_nTimeout))
        //			if (!m_pUdpSocket->hasPendingDatagrams())
      {
        nDgrSize = -1;
        innerError = PDR_DATAERR_INSNAKETIMEOUT;
        return;
      }
    }
    nDgrSize = m_pUdpSocket->pendingDatagramSize();			// What that was??????????????!!!! -saturday
    if ((nDgrSize = m_pUdpSocket->readDatagram(pDgrammBuffer, nDgrSize, &sender, &senderPort)) == -1)
    {
      QAbstractSocket::SocketError sockerrno = m_pUdpSocket->error();
      switch (sockerrno)
      {
      case QAbstractSocket::DatagramTooLargeError:
        innerError = PDR_DATAERR_BADDATA;
        break;
      case QAbstractSocket::NetworkError:
        innerError = PDR_SOCKERR_NEEDWAITREINIT;
        break;
      case QAbstractSocket::AddressInUseError:
        innerError = PDR_SOCKERR_BADINIT;
        break;
      case QAbstractSocket::SocketAccessError:
        innerError = PDR_SOCKERR_BADINIT;
        break;
      case QAbstractSocket::UnknownSocketError:
        innerError = PDR_SOCKERR_NEEDWAITREINIT;
        break;
      default:
        innerError = PDR_SOCKERR_NEEDREINIT;
        break;
      }
    }
#elif defined SOCK_UNIX
    nDgrSize = recvfrom(fdUdp, pDgrammBuffer, nDgrammBufferLen, 0, NULL, NULL);
    if (nDgrSize == -1)
    {
      switch (errno)
      {
      case ETIMEDOUT: case EAGAIN:
        innerError = PDR_DATAERR_INSNAKETIMEOUT;
        break;
      case EBADF: case ENOTSOCK:
        innerError = PDR_SOCKERR_NEEDREINIT;
        break;
      case ENOTCONN:
        innerError = PDR_SOCKERR_BADINIT;
        break;
      case ENOBUFS:
        innerError = PDR_SOCKERR_NEEDREINIT;
        break;
      default:
        //					printf("Unknown code\n");
        break;
      }
    }
#endif
  }
  
  void terminate()
  {
#if defined SOCK_QT
    if (m_pUdpSocket != 0)
    {
      //			m_pUdpSocket->abort();
    }
#elif defined SOCK_UNIX
    if (fdUdp != -1)
    {
      //			int flags = 0;
      //			if ((flags = fcntl(fdUdp, F_GETFL, 0)) == -1)
      //			   flags = 0;
      //			fcntl(fdUdp, F_SETFL, flags | O_NONBLOCK);
      //			close(fdUdp);
      //			fdUdp = -1;
      shutdown(fdUdp, SHUT_RD);
      //			printf("shutdowned\n");
    }
#endif
  }
  
  void closeReceiver()
  {
#if defined SOCK_QT
    if (m_pUdpSocket != 0)
    {
      delete m_pUdpSocket;
      m_pUdpSocket = 0;
    }
#elif defined SOCK_UNIX
    if (fdUdp != -1)
      close(fdUdp);
    fdUdp = -1;
#endif
  }
  
  
#if defined SOCK_QT
  void	socketState(QAbstractSocket::SocketState ss, char strresult[])
  {
#define CASE_TO_BUF_UDP(caseval) case caseval: sprintf(strresult, "Socket state = %s\n", #caseval); break;
    switch (ss)
    {
    CASE_TO_BUF_UDP(QAbstractSocket::UnconnectedState)
        CASE_TO_BUF_UDP(QAbstractSocket::HostLookupState)
        CASE_TO_BUF_UDP(QAbstractSocket::ConnectingState)
        CASE_TO_BUF_UDP(QAbstractSocket::ConnectedState)
        CASE_TO_BUF_UDP(QAbstractSocket::BoundState)
        CASE_TO_BUF_UDP(QAbstractSocket::ClosingState)
        CASE_TO_BUF_UDP(QAbstractSocket::ListeningState)
        default:
      sprintf(strresult, "The following state occurred: %d.\n", ss);
    }
  }
#endif
};

class BSMDDReceiverUDPSnake: public BSMDDReceiverUDP
{
protected:
#if defined SOCK_QT
  int	ml_nTimeoutStoS;
  int	ml_nTimeoutDrop;
  int	ml_nTimeoutInS;
  
  //	int ml_nTimeout;
#elif defined SOCK_UNIX
  timeval ml_tvTimeoutStoS;	// seconds, microseconds
  timeval ml_tvTimeoutDrop;
  timeval ml_tvTimeoutInS;
#endif
public:
  BSMDDReceiverUDPSnake(int localport, char* datagrammbuffer, unsigned long datagrammbufferlen, int mstimeoutStoS, int mstimeoutdrop, int mstimeoutInS):
    BSMDDReceiverUDP(localport, datagrammbuffer, datagrammbufferlen)
#if defined SOCK_QT
  ,ml_nTimeoutStoS(mstimeoutStoS), ml_nTimeoutDrop(mstimeoutdrop), ml_nTimeoutInS(mstimeoutInS)
  {}
#elif defined SOCK_UNIX
  {
    setSnakeToSnakeTimeout(mstimeoutStoS);
    setDropTimeout(mstimeoutdrop);
    setInSnakeTimeout(mstimeoutInS);
  }
#else 
  {}
#endif
  
  inline void applySnakeToSnakeTimeout()
  {
#if defined SOCK_QT
    m_nTimeout = ml_nTimeoutStoS;
#elif defined SOCK_UNIX
#ifdef USE_SETSOCKOPT
    setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&ml_tvTimeoutStoS, sizeof(timeval));
#endif
#endif	
  }
  
  inline void applyInSnakeTimeout()
  {
#if defined SOCK_QT
    m_nTimeout = ml_nTimeoutInS;
#elif defined SOCK_UNIX
#ifdef USE_SETSOCKOPT
    setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&ml_tvTimeoutInS, sizeof(timeval));
#endif
#endif
  }
  
  inline void applyDropTimeout()
  {
#if defined SOCK_QT
    m_nTimeout = ml_nTimeoutDrop;
#elif defined SOCK_UNIX
#ifdef USE_SETSOCKOPT
    setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&ml_tvTimeoutDrop, sizeof(timeval));
#endif
#endif
  }
  
  inline void setSnakeToSnakeTimeout(int mstimeout)
  {
#if defined SOCK_QT
    ml_nTimeoutStoS = mstimeout;
#elif defined SOCK_UNIX
    ml_tvTimeoutStoS.tv_sec = mstimeout/1000;
    ml_tvTimeoutStoS.tv_usec = (mstimeout%1000)*1000;
#endif	
  }
  
  inline void setDropTimeout(int mstimeout)
  {
#if defined SOCK_QT
    ml_nTimeoutStoS = mstimeout;
#elif defined SOCK_UNIX
    ml_tvTimeoutDrop.tv_sec = mstimeout/1000;
    ml_tvTimeoutDrop.tv_usec = (mstimeout%1000)*1000;
#endif	
  }
  
  inline void setInSnakeTimeout(int mstimeout)
  {
#if defined SOCK_QT
    ml_nTimeoutInS = mstimeout;
#elif defined SOCK_UNIX
    ml_tvTimeoutInS.tv_sec = mstimeout/1000;
    ml_tvTimeoutInS.tv_usec = (mstimeout%1000)*1000;
#endif	
  }
  
  
  virtual void	dropDataPackage()
  {
#if defined SOCK_QT
    // 1. Приканчиваем уже ждущие датаграммы
    while (m_pUdpSocket->hasPendingDatagrams())
    {
      m_pUdpSocket->readDatagram(NULL, 0);
    }
    // 2. Приканчиваем поступающие датаграммы
    while (m_pUdpSocket->waitForReadyRead(ml_nTimeoutDrop))
    {
      while (m_pUdpSocket->hasPendingDatagrams())
      {
        m_pUdpSocket->readDatagram(NULL, 0);
      }
    }
#elif defined SOCK_UNIX
    //		timeval tv = ml_tvTimeoutStoS;
    //		int msecorigin = (ml_tvTimeoutStoS.tv_sec*1000 + ml_tvTimeoutStoS.tv_usec%1000000);
    //		tv.tv_sec = (msecorigin/2)/1000;
    //		tv.tv_usec = ((msecorigin/2)%1000);
#ifdef USE_SETSOCKOPT
    setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&ml_tvTimeoutDrop, sizeof(timeval));
#endif
    char buffer[0];
    while ( recvfrom(fdUdp, buffer, 0, 0, NULL, NULL) != -1 );
#endif
  }
};

#endif // BSMDDRECEIVERUDP_H

