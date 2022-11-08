#include "bsqfullcmdhandler.h"
#include <QMutex>
#include <QTimer>
#include <QDebug>

BSTFullCmdHandlerT::BSTFullCmdHandlerT(int port, int mstolisten, int mstoconnect, QObject *parent ) :
  BSTHandlerEXEC(parent), ml_mstolisten(mstolisten), ml_mstoconnect(mstoconnect)
{
  ml_port = port;
  m_beServer = true;
  LOG_CLASSINIT("1cmd_T", 1);
}

BSTFullCmdHandlerT::BSTFullCmdHandlerT(QHostAddress address, int port, int mstowait, int mstoconnect, QObject *parent):
  BSTHandlerEXEC(parent), ml_mstolisten(mstowait), ml_mstoconnect(mstoconnect)
{
  ml_address = address;
  ml_port = port;
  m_beServer = false;
  LOG_CLASSINIT("1cmd_T", 1);
}

void	BSTFullCmdHandlerT::tryConnect()
{
  m_bstcp.close();
  disconnect(this, SLOT(readyRead()));
  disconnect(this, SLOT(disconnected()));
  
  PDR_RESULT result;
  if (m_beServer == true)
  {
    L2G_("server starting..\n");
    result = m_bstcp.initServer(ml_port, ml_mstolisten, 0);
  }
  else
  {
    L2G_("client starting..\n");
    result = m_bstcp.initClient(ml_address, ml_mstolisten, ml_port);
  }
  if (result == PDR_NORMAL)
  {
    L1G_("socket created, processing commands..\n");
    connect(m_bstcp.getSocket(), SIGNAL(readyRead()), SLOT(readyRead()), Qt::QueuedConnection);
    connect(m_bstcp.getSocket(), SIGNAL(disconnected()), SLOT(disconnected()), Qt::QueuedConnection);
    m_pWaker0CON1DIS->wake(0, 1);
    return;	
  }
  
  if (result == PDR_SOCKERR_NEEDWAITREINIT)
    QTimer::singleShot(ml_mstoconnect, this, SLOT(tryConnect()));
  else
    emit innerTryConnect();
}

void	BSTFullCmdHandlerT::disconnected()
{
  L2G_("disconnected...\n");
  m_pWaker0CON1DIS->wake(1, 1);
  emit innerTryConnect();
}

void BSTFullCmdHandlerT::run()
{
  connect(this, SIGNAL(innerReadySend(cmd_t)), SLOT(readySend(cmd_t)), Qt::QueuedConnection);
  connect(this, SIGNAL(innerSelfSend(cmd_t)), SLOT(selfSend(cmd_t)), Qt::QueuedConnection);
  connect(this, SIGNAL(innerTryConnect()), SLOT(tryConnect()), Qt::QueuedConnection);
  
  emit	innerTryConnect();
  exec();
  m_bstcp.close();
  L1G_("thread finished\n");
}

void	BSTFullCmdHandlerT::sendCommand(const cmd_t& cmd)
{
  emit innerReadySend(cmd);
}

void	BSTFullCmdHandlerT::selfSendCommand(const cmd_t &cmd)
{
  emit innerSelfSend(cmd);
}

void	BSTFullCmdHandlerT::readyRead()
{
  cmd_t cmd;
  PDR_RESULT result = m_bstcp.readData(cmd.buffer, MAXCMDLEN);
  if (result == PDR_NORMAL)
  {
    handleReceivedCommand(cmd);
    if (m_bstcp.availableDataSize() >= MAXCMDLEN)
    {
      readyRead();
    }
  }
}

void	BSTFullCmdHandlerT::selfSend(cmd_t cmd)
{
  handleReceivedCommand(cmd);
}

bool	BSTFullCmdHandlerT::readySend(cmd_t cmd)
{
  bool sendresult = false;
  if (prehandleSendedCommand(cmd) == true)
  {
    PDR_RESULT result = m_bstcp.writeData(cmd.buffer, MAXCMDLEN);
    if (result == PDR_NORMAL)
    {
      L3G_("command sended... \n");
      sendresult = true;
    }
//    else if (result == PDR_SOCKERR_NEEDREINIT || result == PDR_SOCKERR_NEEDWAITREINIT)
//      L2G_("Failed on write... \n");
  }
  return sendresult;
}


/*******************************************************************************************************************/

#include <QUdpSocket>

BSTFullCmdHandlerU::BSTFullCmdHandlerU(unsigned short selfport, QHostAddress remoteaddress, unsigned short remoteport, int mstoreconnect, QObject *parent): BSTHandlerEXEC(parent)
{
  m_pSocket = NULL;
  ml_remoteaddress = remoteaddress;
  ml_remoteport = remoteport;
  ml_selfport = selfport;
  ml_mstoreconnect = mstoreconnect;
  
  LOG_CLASSINIT("1cmd_U", 1);
}

void	BSTFullCmdHandlerU::tryConnect()
{
  close();
  disconnect(this, SLOT(readyRead()));
  m_pSocket = new QUdpSocket();
  if (m_pSocket->bind((const QHostAddress&)QHostAddress::Any, ml_selfport))
  {
//    m_pSocket->connectToHost(ml_address, ml_port);
    m_pSocket->setReadBufferSize(MAXCMDLEN*10);
    L2G_("socket binded, processing commands..\n");
    connect(m_pSocket, SIGNAL(readyRead()), SLOT(readyRead()), Qt::QueuedConnection);
    
    m_pWaker0CON1DIS->wake(0, 1);
  }
  else
    QTimer::singleShot(ml_mstoreconnect, this, SLOT(tryConnect()));
}

void BSTFullCmdHandlerU::close()
{
  if (m_pSocket)
  {
    m_pSocket->close();
    delete m_pSocket;
  }
  m_pSocket = NULL;
}

void BSTFullCmdHandlerU::run()
{
  connect(this, SIGNAL(innerReadySend(cmd_t)), SLOT(readySend(cmd_t)), Qt::QueuedConnection);
  connect(this, SIGNAL(innerSelfSend(cmd_t)), SLOT(selfSend(cmd_t)), Qt::QueuedConnection);
  connect(this, SIGNAL(innerTryConnect()), SLOT(tryConnect()), Qt::QueuedConnection);
  emit	innerTryConnect();
  exec();
  close();
  L1G_("thread finished\n");
}

void	BSTFullCmdHandlerU::sendCommand(const cmd_t& cmd)
{
  emit innerReadySend(cmd);
}

void	BSTFullCmdHandlerU::selfSendCommand(const cmd_t &cmd)
{
  emit innerSelfSend(cmd);
}

void	BSTFullCmdHandlerU::readyRead()
{
  cmd_t cmd;
  while (m_pSocket->hasPendingDatagrams())
  {
//    m_pSocket->pendingDatagramSize();
    if (m_pSocket->readDatagram(cmd.buffer, MAXCMDLEN) > 0)
      handleReceivedCommand(cmd);
  }
}

void	BSTFullCmdHandlerU::selfSend(cmd_t cmd)
{
  handleReceivedCommand(cmd);
}

bool	BSTFullCmdHandlerU::readySend(cmd_t cmd)
{
  bool sendresult = false;
  if (prehandleSendedCommand(cmd) == true)
  {
    if (m_pSocket->writeDatagram(cmd.buffer, MAXCMDLEN, ml_remoteaddress, ml_remoteport) > 0)
    {
      L3G_("command sended..\n");
      sendresult = true;
    }
  }
  return sendresult;
}
