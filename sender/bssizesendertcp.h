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

#include "xchg/bslog.h"
#include "cmdhdl/bstcp.h"

class BSMDDSender
{
public:
  virtual PDR_RESULT initSender(INIT_MODE=IM_DEFAULT) = 0;
  virtual void closeSender(bool abort=false){}
public:
  virtual	PDR_RESULT sendData(const char* data) =0;
};

#include "xproject_xchg/xchgdef.h"


template <typename SizeType>
class BSSIZESenderTCP: public BSMDDSender
{
protected:
  SizeType        sizeLimit;
  
  int             msTimeoutListen;
  
  bool            isServer;
  QHostAddress    addr;
  int             port;
  BSTcp           m_ctcp;
public:
  BSSIZESenderTCP(int localport, SizeType limitsize, int mslisten=-1):
    sizeLimit(limitsize), msTimeoutListen(mslisten), 
    isServer(true), port(localport)
  {
  }
  BSSIZESenderTCP(QHostAddress remote_addr, int remote_port, SizeType limitsize, int msconnect=-1):
    sizeLimit(limitsize),
    msTimeoutListen(msconnect),
    isServer(false), addr(remote_addr), port(remote_port)
  {
  }
  
  virtual PDR_RESULT initSender(INIT_MODE im)
  {
    if (isServer)
      return m_ctcp.initServer(port, msTimeoutListen, 0, sizeLimit, im != IM_PARALLEL);
    return m_ctcp.initClient(addr, msTimeoutListen, port, sizeLimit, im != IM_PARALLEL);
  }
  
  virtual void closeSender(bool abort=false)
  {
    if (abort)  m_ctcp.abort();
    else        m_ctcp.close();
  }
  
public:
  virtual	PDR_RESULT sendData(const char* data)
  {
    unsigned int size = *(const SizeType*)data;
    PDR_RESULT innerError = m_ctcp.writeData(data, size);
    return innerError;
  }
};

#endif // BSMDDSENDER_H


#if 0

template <typename SizeType>
class BSMDDSenderUDP: public BSMDDSender
{
protected:
#if defined	SOCK_QT
  QUdpSocket*       m_pUdpSocket;	
  QHostAddress      m_host;
#elif defined SOCK_UNIX
  int		fdUdp;
  sockaddr_in stSockAddr;
  char		szhost[20];
#endif
  unsigned short		m_port;
  int               m_nPreferedSize;
  SizeType          sizeLimit;
public:
  BSMDDSenderUDP(const char* szHost, unsigned short port, SizeType limitsize, int preferedsize=1400): 
  #if defined SOCK_QT
    m_pUdpSocket(NULL), m_host(szHost),
  #elif defined SOCK_UNIX
    fdUdp(-1),
  #endif
    m_port(port), sizeLimit(limitsize), m_nPreferedSize(preferedsize)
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
  virtual	void sendData(const char* data)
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
    int   datasize = int(*(SizeType*)data);
    int		pckgsize = m_nPreferedSize;
    bool	bShortLastPckg = datasize % pckgsize != 0;
    int		pckgcount = (datasize / pckgsize) + (bShortLastPckg? 1 : 0);
    
    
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
#endif
