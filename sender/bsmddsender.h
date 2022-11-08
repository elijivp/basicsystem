/***********************************************************************/
// Обозначение файла:            BS2DMDDSender.h
// Назначение:				Экспериментальный класс и реализация отправки данных по UDP
// Входные данные:					адреса областей памяти с метаданными и данными
// Выходные данные:					нет
// Разработчик:              Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										2D	- диспетчер прибора 16
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/

#ifndef BSMDDSENDER_H
#define BSMDDSENDER_H

#include "xchg/BSlog.h"
//#define TIME_LOOK
#ifdef TIME_LOOK
#include <QTime>
#endif

#if !defined SOCK_QT && !defined SOCK_UNIX
#error("Socket type (SOCK_QT or SOCK_UNIX) was'nt selected with define")
#endif

#ifndef headertype
#error "headertype is not defined"
#endif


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
#include <arpa/inet.h>
#endif

LOG_INIT("udp_s", 2)

class BSMDDSender
{
public:
  virtual bool initSender(bool bForceReinit = false) = 0;
  virtual void closeSender(bool abort=false){}
public:
  virtual	void sendData(const headertype header, char* metadata, int metadatasize, char* data, int datasize) =0;
};

#include "xchg/BSdefDDexchange.h"
class BSMDDSenderUDP: public BSMDDSender
{
protected:
#if defined	SOCK_QT
  QUdpSocket		*m_pUdpSocket;	
  QHostAddress	m_host;
#elif defined SOCK_UNIX
  int		fdUdp;
  sockaddr_in stSockAddr;
  char		szhost[20];
#endif
  unsigned short		m_port;
  int			m_nPreferedSize;
public:
  BSMDDSenderUDP(const char* szHost, unsigned short port, int preferedsize=1400): 
  #if defined SOCK_QT
    m_pUdpSocket(NULL), m_host(szHost),
  #elif defined SOCK_UNIX
    fdUdp(-1),
  #endif
    m_port(port), m_nPreferedSize(preferedsize)
  {
#if defined SOCK_QT
#elif defined SOCK_UNIX
    memcpy(szhost, szHost, strlen(szHost));
#endif
  }
  
  virtual bool initSender(bool bForceReinit = false)
  {
#if defined	SOCK_QT
    if (bForceReinit)
    {
      if (m_pUdpSocket != 0)
      {
        m_pUdpSocket->close();
        //					m_pUdpSocket.waitForDisconnected(1000);
        delete m_pUdpSocket;
        m_pUdpSocket = 0;
      }
    }
    if (m_pUdpSocket == 0)
    {
      m_pUdpSocket = new QUdpSocket();
      return m_pUdpSocket->bind(QHostAddress::Any, m_port);
    }
    return true;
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
      fdUdp = socket( PF_INET, SOCK_DGRAM, IPPROTO_UDP );
      
      if ( fdUdp == -1 )
      {
        L1G_("*ERROR*: Creating socket failed...\n");
        
        return false;
      }
      
      memset( &stSockAddr, 0, sizeof( stSockAddr ) );
      stSockAddr.sin_family = PF_INET;
      stSockAddr.sin_port = htons( m_port );
      stSockAddr.sin_addr.s_addr = inet_addr(szhost);
      
      //				timeval tv;
      //				memset( (void*)&tv, 0, sizeof(timeval));
      //				tv.tv_sec = 3600;
      //				tv.tv_usec = 0;
      //				setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&tv, sizeof(timeval));
      
      L3G_("Udp socket inited\n");
    }
    return true;
#endif
  }
  
  virtual void closeSender(bool /*abort*/=false)
  {
#if defined	SOCK_QT
    if (m_pUdpSocket != 0)
    {
      delete m_pUdpSocket;
      m_pUdpSocket = 0;
    }
    
#elif defined SOCK_UNIX
    if (fdUdp != -1)
    {
      close(fdUdp);
      fdUdp = -1;
    }
#endif
  }
public:
  virtual	void sendData(const headertype header, char* metadata, int metadatasize, char* data, int datasize)
  {
    
#if defined	SOCK_QT
    if (!m_pUdpSocket)
    {
      return;
    }
#elif defined SOCK_UNIX
    if (fdUdp == -1)
    {
      return;
    }
#endif
    
    int		pckgsize = m_nPreferedSize;
    bool	bShortLastPckg = datasize % pckgsize != 0;
    int		pckgcount = (datasize / pckgsize) + (bShortLastPckg? 1 : 0);
    
    BSHeaderMD*   revert = (BSHeaderMD*)(metadata - sizeof(BSHeaderMD));
    BSHeaderMD    tmpmd = *revert;
    
#ifdef TIME_LOOK
    QTime timelook;
    timelook.start();
#endif
    
    
    //		revert->nHeader = *(short*)header;
    revert->nHeader = (short)header;
    revert->nPkgnum = 0;
    revert->nPkgcnt = pckgcount + 1;
    revert->nPkgSizeBytes = pckgsize + sizeof(BSHeaderD);
    
#if defined SOCK_QT
    m_pUdpSocket->writeDatagram((char*)revert, metadatasize + sizeof(BSHeaderMD), m_host, m_port);
#elif defined SOCK_UNIX
    /*int bytes_sent = */sendto(fdUdp, revert, metadatasize + sizeof(BSHeaderMD), 0, 
                                (struct sockaddr*) &stSockAddr, sizeof(sockaddr_in));
#endif
    L3G_3("metadata sended. Pckgcount = %d, pckgsize = %d, shortlast: %d\n", (int)revert->nPkgcnt, (int)revert->nPkgSizeBytes, (int)bShortLastPckg);
    
    *revert = tmpmd;		
    BSHeaderD tmp;
    char*	offset = data;
    for (int i=0; i<pckgcount; i++)
    {
      if ( (i == pckgcount - 1) && bShortLastPckg)
      {
        pckgsize = datasize % pckgsize;
      }
      
      offset -= sizeof(BSHeaderD);
      tmp = *((BSHeaderD*)(offset));
      ((BSHeaderD*)offset)->nHeader = (short)header;
      ((BSHeaderD*)offset)->nPkgnum = i + 1;
      
#if defined SOCK_QT
      m_pUdpSocket->writeDatagram(offset, pckgsize + sizeof(BSHeaderD), m_host, m_port);
#elif defined SOCK_UNIX
      /*int bytes_sent = */sendto(fdUdp, offset, pckgsize + sizeof(BSHeaderD), 0, 
                                  (struct sockaddr*) &stSockAddr, sizeof(sockaddr_in));
#endif
      *((BSHeaderD*)(offset)) = tmp;
      
      offset += sizeof(BSHeaderD) + pckgsize;
      /*			
      if (i % 10 == 0)
      {
        if (i % 100 == 0)
          L1G_1("CENTAL #%d\n", i/100);
        else
          L1G_1("decimal #%d\n", i/10);
      }
*/			
      //			L3G_1("%d iteration finished\n", i);
    }
#ifdef TIME_LOOK
    int elapsed = timelook.elapsed();
    L2G_2("Time on send: %02d'%03d s\n", elapsed/1000, elapsed%1000);
#endif		
  }
};

class BSMDDSenderTCP: public BSMDDSender
{
protected:
#if defined	SOCK_QT
  QTcpSocket      *m_pTcpSocket;
  QHostAddress	m_host;
#elif defined SOCK_UNIX
  int		fdUdp;
  sockaddr_in stSockAddr;
  char		szhost[20];
#endif
  unsigned short		m_port;
  int m_mstoconnect;
public:
  BSMDDSenderTCP(const char* szHost, unsigned short port, int mstoconnect): 
  #if defined SOCK_QT
    m_pTcpSocket(NULL), m_host(szHost),
  #elif defined SOCK_UNIX
    fdTcp(-1),
  #endif
    m_port(port), m_mstoconnect(mstoconnect)
  {
#if defined SOCK_QT
#elif defined SOCK_UNIX
    memcpy(szhost, szHost, strlen(szHost));
#endif
  }
  
  virtual bool initSender(bool bForceReinit = false)
  {
#if defined	SOCK_QT
    if (bForceReinit)
    {
      if (m_pTcpSocket != 0)
      {
        m_pTcpSocket->abort();
        //					m_pUdpSocket.waitForDisconnected(1000);
        delete m_pTcpSocket;
        m_pTcpSocket = 0;
      }
    }
    if (m_pTcpSocket == 0)
    {
      m_pTcpSocket = new QTcpSocket();
      m_pTcpSocket->connectToHost(m_host, m_port, QAbstractSocket::WriteOnly);
      return m_pTcpSocket->waitForConnected(m_mstoconnect);
    }
    return true;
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
      fdUdp = socket( PF_INET, SOCK_DGRAM, IPPROTO_UDP );
      
      if ( fdUdp == -1 )
      {
        L1G_("*ERROR*: Creating socket failed...\n");
        
        return false;
      }
      
      memset( &stSockAddr, 0, sizeof( stSockAddr ) );
      stSockAddr.sin_family = PF_INET;
      stSockAddr.sin_port = htons( m_port );
      stSockAddr.sin_addr.s_addr = inet_addr(szhost);
      
      //				timeval tv;
      //				memset( (void*)&tv, 0, sizeof(timeval));
      //				tv.tv_sec = 3600;
      //				tv.tv_usec = 0;
      //				setsockopt(fdUdp, SOL_SOCKET, SO_RCVTIMEO,(timeval*)&tv, sizeof(timeval));
      
      L3G_("Udp socket inited\n");
    }
    return true;
#endif
  }
  
  virtual void closeSender(bool abort=false)
  {
#if defined	SOCK_QT
    if (m_pTcpSocket != 0)
    {
      m_pTcpSocket->abort();
      delete m_pTcpSocket;
      m_pTcpSocket = 0;
    }
    
#elif defined SOCK_UNIX
    if (fdUdp != -1)
    {
      close(fdUdp);
      fdUdp = -1;
    }
#endif
  }
public:
  virtual	void sendData(const headertype HEADER, char* metadata, int metadatasize, char* data, int datasize)
  {
    
#if defined	SOCK_QT
    if (!m_pTcpSocket)
    {
      return;
    }
#elif defined SOCK_UNIX
    if (fdUdp == -1)
    {
      return;
    }
#endif
    
    L3G_1("Header = %x\n", (int)HEADER);
#ifdef TIME_LOOK
    QTime timelook;
    timelook.start();
#endif
    char*   arrdata[] = { metadata, data, 0 };
    int     arrsize[] = {  metadatasize, datasize, 0 };
    int     arrcount = 2;
    for (int i=0; i<arrcount; i++)
    {
      if (arrsize[i] == 0)
      {
        arrdata[i] = arrdata[i+1];
        arrsize[i] = arrsize[i+1];
        arrcount--;
      }
    }
    for (int i=0; i<arrcount; i++)
    {
#if defined SOCK_QT
      m_pTcpSocket->write((const char*)&HEADER, sizeof(HEADER));
      m_pTcpSocket->write(arrdata[i], arrsize[i]);
#elif defined SOCK_UNIX
      /*int bytes_sent = */sendto(fdUdp, revert, metadatasize + sizeof(BSHeaderMD), 0, 
                                  (struct sockaddr*) &stSockAddr, sizeof(sockaddr_in));
#endif
    }
    
#ifdef TIME_LOOK
    int elapsed = timelook.elapsed();
    L2G_2("Time on send: %02d'%03d s\n", elapsed/1000, elapsed%1000);
#endif		
  }
};

#endif // BSMDDSENDER_H
