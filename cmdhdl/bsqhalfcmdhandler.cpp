#include "bsqhalfcmdhandler.h"

#include "bstcp.h"
#include <QMutex>
#include <QWaitCondition>
#include <QUdpSocket>
#include "xchg/bslog.h"

enum {STATE_INIT, STATE_WORK};

struct BSTHalfCmdHandler_impl
{ 
  // main block
  bool            beServer;
  int             state;
  int             mode;
  int             msconpause;
  int             mstoread;
  
  void            init(bool besrv, int sndrcvmode, int msconnectionspause, int mstimeoutread)
  {
    beServer = besrv;
    state = STATE_INIT;
    mode = sndrcvmode;
    msconpause = msconnectionspause;
    mstoread = mstimeoutread;
    
    gsetted = false;
  }

  // universal block of proto settings
  unsigned short    selfport;
  unsigned short    port;
  QHostAddress      address;
  
  BSTHalfCmdHandler_impl(): selfport(0), port(0), address(QHostAddress::Any){}
  
  QMutex          gmtx;
  QWaitCondition	gwc;
  bool            gsetted;
  cmd_t           gcmd;
  
  virtual PDR_RESULT  initServer()=0; 
  virtual PDR_RESULT  initClient()=0;
  virtual PDR_RESULT  read(cmd_t&)=0;
  virtual PDR_RESULT  write(const cmd_t&)=0;
  virtual void        close()=0;
  virtual ~BSTHalfCmdHandler_impl(){}
};

struct BSTHalfCmdHandler_impl_tcp: public BSTHalfCmdHandler_impl
{
  int                 mstolistenorconnect;
  BSTcp        ctcp;
  virtual PDR_RESULT  initServer(){ return ctcp.initServer(selfport, mstolistenorconnect, 0); }
  virtual PDR_RESULT  initClient(){ return ctcp.initClient(address, mstolistenorconnect, port); }
  virtual PDR_RESULT  read(cmd_t& cmd){ return ctcp.readData(cmd.buffer, MAXCMDLEN, mstoread); }
  virtual PDR_RESULT  write(const cmd_t& cmd){ return ctcp.writeData(cmd.buffer, MAXCMDLEN); }
  virtual void        close(){ ctcp.close(); }
};

struct BSTHalfCmdHandler_impl_udp: public BSTHalfCmdHandler_impl
{
  QUdpSocket  *pSocket;
  PDR_RESULT  init()
  {
    if (pSocket)  delete pSocket;
    pSocket = new QUdpSocket();
    if (pSocket->bind((const QHostAddress&)QHostAddress::Any, selfport))
      return PDR_NORMAL;
    return PDR_SOCKERR_NEEDWAITREINIT;
  }
  virtual PDR_RESULT  initServer(){ return init(); }
  virtual PDR_RESULT  initClient(){ return init(); }
  virtual PDR_RESULT  read(cmd_t& cmd)
  {
    if (!pSocket->hasPendingDatagrams())
      if (!pSocket->waitForReadyRead(mstoread))
        return PDR_DATAERR_SNAKETOSNAKETIMEOUT;
    if (pSocket->readDatagram(cmd.buffer, MAXCMDLEN) <= 0)
      return PDR_SOCKERR_NEEDREINIT;
    return PDR_NORMAL;
  }
  virtual PDR_RESULT  write(const cmd_t& cmd){ return (pSocket->writeDatagram(cmd.buffer, MAXCMDLEN, address, port) > 0? PDR_NORMAL : PDR_SOCKERR_NEEDREINIT); }
  virtual void        close(){ if (pSocket){  pSocket->close(); delete pSocket; pSocket = NULL; } }
};

BSTHalfCmdHandler::BSTHalfCmdHandler(int mode, unsigned short port, int mstolisten, QObject *parent): BSTHandlerRUN(parent)
{
  BSTHalfCmdHandler_impl_tcp* pImplTcp = new BSTHalfCmdHandler_impl_tcp;
  pImplTcp->mstolistenorconnect = mstolisten;
  pImpl = pImplTcp;
  pImpl->init(true, mode, 50, 200);
  
  pImpl->selfport = port;
  LOG_CLASSINIT("0.5cmd_T", 1);
}

BSTHalfCmdHandler::BSTHalfCmdHandler(int mode, QHostAddress address, unsigned short port, int mstowait, QObject *parent): BSTHandlerRUN(parent)
{
  BSTHalfCmdHandler_impl_tcp* pImplTcp = new BSTHalfCmdHandler_impl_tcp;
  pImplTcp->mstolistenorconnect = mstowait;
  pImpl = pImplTcp;
  pImpl->init(false, mode, 50, 200);

  pImpl->address = address;
  pImpl->port = port;
  LOG_CLASSINIT("0.5cmd_T", 1);
}

BSTHalfCmdHandler::BSTHalfCmdHandler(int mode, unsigned short selfport, QHostAddress address, unsigned short port, QObject *parent): BSTHandlerRUN(parent)
{
  BSTHalfCmdHandler_impl_udp* pImplUdp = new BSTHalfCmdHandler_impl_udp;
  pImplUdp->pSocket = NULL;
  pImpl = pImplUdp;
  pImpl->init(false, mode, 100, 200);

  pImpl->selfport = selfport;
  pImpl->address = address;
  pImpl->port = port;
  LOG_CLASSINIT("0.5cmd_U", 1);
}


void BSTHalfCmdHandler::run()
{
  while (m_bFinished == false)
  {
    if (pImpl->state == STATE_INIT)
    {
      PDR_RESULT result;
      if (pImpl->beServer == true)
      {
        L2G_("server starting..\n");
        result = pImpl->initServer();
      }
      else
      {
        L2G_("client starting..\n");
        result = pImpl->initClient();
      } 
      
      if (result == PDR_NORMAL)
      {
        pImpl->state = STATE_WORK;
        L1G_("socket created, processing commands..\n");
        m_pWaker0CON1DIS->wake(0, 1);
      }
      else if (result == PDR_SOCKERR_NEEDREINIT)
      {
      }
      else if (result == PDR_SOCKERR_NEEDWAITREINIT)
      {
        msleep(pImpl->msconpause);
      }
    }
    else if (pImpl->state == STATE_WORK)
    {
      if (pImpl->mode == BSTHalfCmdHandler::HCH_RECEIVER)
      {
        cmd_t cmd;
        PDR_RESULT result = pImpl->read(cmd);
        if (result == PDR_SOCKERR_NEEDREINIT || result == PDR_SOCKERR_NEEDWAITREINIT)
        {
          pImpl->state = STATE_INIT;
        }
        else if (result == PDR_NORMAL)
        {
          L3G_("command received, processing..\n");
          handleReceivedCommand(cmd);
        }		
      }
      else if (pImpl->mode == BSTHalfCmdHandler::HCH_SENDER)
      {
        bool  newcommand = true;
        pImpl->gmtx.lock();
        while (pImpl->gsetted == false && newcommand == true)
          newcommand = pImpl->gwc.wait(&pImpl->gmtx, 333);
        
        if (newcommand)
        {
          pImpl->gsetted = false;
          
          if (prehandleSendedCommand(pImpl->gcmd) == true)
          {
            PDR_RESULT result = pImpl->write(pImpl->gcmd);
            if (result == PDR_SOCKERR_NEEDREINIT || result == PDR_SOCKERR_NEEDWAITREINIT)
              pImpl->state = STATE_INIT;
            else
              L3G_("command sended...\n");
          }
          else
          {
            
          }
        }
        pImpl->gmtx.unlock();
      }
      if (pImpl->state != STATE_WORK)
        m_pWaker0CON1DIS->wake(1, 1);
    }
  }
  
  pImpl->close();	
  L1G_("thread finished\n");
}

void	BSTHalfCmdHandler::sendCommand(const cmd_t& cmd)
{
  pImpl->gmtx.lock();
  pImpl->gcmd = cmd;
  pImpl->gsetted = true;
  pImpl->gwc.wakeAll();
  pImpl->gmtx.unlock();
}

void  BSTHalfCmdHandler::selfSendCommand(const cmd_t& cmd)
{
  if (pImpl->mode == HCH_RECEIVER)
  {
    cmd_t lcmd = cmd;
    handleReceivedCommand(lcmd);
  }
}
