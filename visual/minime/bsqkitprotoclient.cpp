#include <QtNetwork>
#include "BSqKITProtoClient.h"
#include "statemachine/BSStandardMachines.h"
#include "protocols/kit_proto_multiport.h"
#include "xchg/BSMemory.h"

#include <QtNetwork>
#include <QTcpSocket>

BSKITProtoClient::BSKITProtoClient(BSMemory *memin, BSMemory *memout, int mstowait, int mstoconnect, QObject *parent):   QThread(parent), m_pTcpSocket(0),
  ml_mstowait(mstowait), ml_mstoconnect(mstoconnect), m_pInputMem(memin), m_pOutputMem(memout)
{
  moveToThread(this);
  rmstate = RM_EMPTY;
}

void BSKITProtoClient::run()
{
  connect(this, SIGNAL(innerTryConnect()), SLOT(tryConnect()), Qt::QueuedConnection);
  
  exec();
  doLinkDown();
}

void    BSKITProtoClient::doLinkUp(bool resolve, QString addr, int port)
{
  ml_resolve = resolve;
  ml_address = addr;
  ml_port = port;
  emit    innerTryConnect();
}

void BSKITProtoClient::doLinkDown()
{
  if (m_pTcpSocket)
  {
    m_pTcpSocket->close();
    delete m_pTcpSocket;
    m_pTcpSocket = NULL;
    rmstate = RM_EMPTY;
  }
}

void BSKITProtoClient::doSendData()
{
//  if (rmstate == RM_ALLREADED && size > 0)
//  {
//    qint64  writed = 0;
//    while (writed < size)
//    {
//      qint64 wlocal = m_pTcpSocket->write((const char*)&buffer[writed], size - writed);
//      if (wlocal == -1)
//      {
//        m_pTcpSocket->close();
//        emit linkStatusUpdated(LM_ABORTED); 
//        break;
//      }
//      writed += wlocal;
//    }
//    emit    dataSended(writed == size);
//  }
//  else
//    emit    dataSended(false);
}

void	BSKITProtoClient::tryConnect()
{
  if (m_pTcpSocket != NULL)
  {
    m_pTcpSocket->close();
    delete m_pTcpSocket;
    m_pTcpSocket = NULL;
  }
  
  disconnect(this, SLOT(readyRead()));
  disconnect(this, SLOT(disconnected()));
  
  QHostAddress    finaladdress;
  if (ml_resolve)
  {
    QList<QHostAddress> addresses = QHostInfo::fromName(ml_address).addresses();
    if (addresses.empty())
    {
      emit linkStatusUpdated(LM_NOTRESOLVED);
      return;
    }
    finaladdress = addresses[0];
  }
  else
    finaladdress = QHostAddress(ml_address);
  
  m_pTcpSocket = new QTcpSocket;
  m_pTcpSocket->setReadBufferSize(1024);
  m_pTcpSocket->connectToHost(finaladdress, ml_port);
  if (!m_pTcpSocket->waitForConnected(ml_mstoconnect))
  {
    emit linkStatusUpdated(LM_NOTCONNECTED);
    return;
  }
  
  connect(m_pTcpSocket, SIGNAL(readyRead()), SLOT(readyRead()), Qt::QueuedConnection);
  connect(m_pTcpSocket, SIGNAL(disconnected()), SLOT(disconnected()), Qt::QueuedConnection);
  
  rmstate = RM_READPART1;
  rrSize = 0;
  
  emit linkStatusUpdated(LM_CONNECTED);
}

void	BSKITProtoClient::disconnected()
{
  if (m_pTcpSocket != NULL)
  {
    m_pTcpSocket->close();
    //		m_pTcpSocket->waitForDisconnected(1000);
    delete m_pTcpSocket;
    m_pTcpSocket = NULL;
  }
  emit linkStatusUpdated(LM_DISCONNECTED);
  rmstate = RM_EMPTY;    
}


void	BSKITProtoClient::readyRead()
{
  quint64 bytesAvailable = m_pTcpSocket->bytesAvailable();
  
  if (rmstate == RM_READPART1)
  {
    if (bytesAvailable < sizeof(kit_proto_out_header))
      return;
    
    kit_proto_out_header    kph;
    m_pTcpSocket->read((char*)&kph, sizeof(kit_proto_out_header));
    bytesAvailable -= sizeof(kit_proto_out_header);
    
    int result = kit_proto_out_reply::KPR_NORMAL;
    if (kph.marker != KIT_PROTO_OUT_MARKER)
    {
      qDebug()<<"Wrong KITPROTO marker!"<<kph.marker;
      result = kit_proto_out_reply::KPR_FAULT_MARKER;
    }
    else if (kph.version != KIT_PROTO_OUT_VERSION)
    {
      qDebug()<<"Wrong KITPROTO version!"<<kph.version;
      result = kit_proto_out_reply::KPR_FAULT_VERSION;
    }
    
    if (result != kit_proto_out_reply::KPR_NORMAL)
    {
      kit_proto_out_reply    kpr;
      kpr.replycode = result;
      m_pTcpSocket->write((const char*)&kpr, sizeof(kit_proto_out_reply));
      
      emit linkStatusUpdated(LM_ABORTED);
      m_pTcpSocket->close();
      rmstate = RM_EMPTY;
      return;
    }
    rrSize = kph.summarysize;
    rmstate = RM_READPART2;
  }
  if (rmstate == RM_READPART2)
  {
    if (bytesAvailable < rrSize)
      return;
    
    char*   buffer;
    m_pInputMem->innerGetMemory(buffer);
    m_pTcpSocket->read(buffer, rrSize);
    m_pInputMem->innerToOuter(rrSize);
    emit dataReady();
    
    kit_proto_out_reply    kpr;
    kpr.replycode = kit_proto_out_reply::KPR_NORMAL;
    m_pTcpSocket->write((const char*)&kpr, sizeof(kit_proto_out_reply));
    
    rmstate = RM_ALLREADED;
  }
  else
  {
    qDebug()<<"Someshit!";
  }
}
