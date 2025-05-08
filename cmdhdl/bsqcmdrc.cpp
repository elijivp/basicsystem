#include "bsqcmdrc.h"

#include <QMutex>
#include <QTimer>
#include <QDebug>

#include "../xbox/bsxqueuem2.h"

XCommanderC::XCommanderC(XBufOuter* pbQueueM2, bool connectonstart, XBufInner* pbReply, int port, 
          int mstolisten, int mstoconnect, int normalcode, int reinitcode, int finishcode, QObject *parent ): QThread(parent),
  queueM2(pbQueueM2), m_connectonstart(connectonstart), 
  ml_mstolisten(mstolisten), ml_mstoconnect(mstoconnect), m_pReply(pbReply), 
  m_pConState(nullptr), m_pcs_prev(PDR_DATAERR_INSNAKETIMEOUT), m_dontreconnect(false), 
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode),
  m_dataleft(-1)
{
  moveToThread(this);
  ml_port = port;
  m_beServer = true;
  LOG_CLASSINIT("XCMDC", 1);
}

XCommanderC::XCommanderC(XBufOuter* pbQueueM2, bool connectonstart, XBufInner* pbReply, QHostAddress address, int port,  
          int mstowait, int mstoconnect, int normalcode, int reinitcode, int finishcode, QObject *parent): QThread(parent),
  queueM2(pbQueueM2), m_connectonstart(connectonstart), 
  ml_mstolisten(mstowait), ml_mstoconnect(mstoconnect), m_pReply(pbReply), 
  m_pConState(nullptr), m_pcs_prev(PDR_DATAERR_INSNAKETIMEOUT), m_dontreconnect(false), 
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode),
  m_dataleft(-1)
{
  moveToThread(this);
  ml_address = address;
  ml_port = port;
  m_beServer = false;
  LOG_CLASSINIT("XCMDC", 1);
}

void XCommanderC::setBall(XBallInner* pboxstate)
{
  m_pConState = pboxstate;
}

void XCommanderC::cmdCheckTimeout()
{
  
  while (true)
  {
    char* buffer;
    XRet ret = queueM2->outerGetMemory(&buffer);
    if (buffer == nullptr || ret.icounter == 0)
    {
      queueM2->outerReleaseMemory();
      break;
    }
    
    int pcc = ret.i2omsg;
    if (pcc != PCC_BOX && pcc != PCC_FILE && pcc != PCC_NOTHING)
    {
      QObject* obj = m_bstcp.getSocket();
      if (obj)
        disconnect(obj, 0, this, 0);
    }
    if (pcc == PCC_CLOSE)
    {
      m_dontreconnect = true;
      m_bstcp.close();
      stateChanged(PDR_SOCKEX_CLOSED);
    }
    else if (pcc == PCC_ABORT)
    {
      m_dontreconnect = true;
      m_bstcp.abort();
      stateChanged(PDR_SOCKEX_ABORTED);
    }
    else if (pcc == PCC_RECONNECT)
    {
      m_dontreconnect = false;
      stateChanged(PDR_SOCKERR_NEEDWAITREINIT);
      emit innerTryConnect(true);
    }
    else if (pcc == PCC_RECONNECT_PARALLEL)
    {
      m_dontreconnect = false;
      stateChanged(PDR_SOCKERR_NEEDREINIT);
      emit innerTryConnect(false);
    }
    else if (pcc == PCC_FINISH)
    {
      m_dontreconnect = true;
      stateChanged(PDR_SOCKEX_FINISHED);
      quit();
    }
    else if (pcc == PCC_BOX)
    {
//      char* pbuffer = sh->records[r].ptr;
      char* pbuffer = buffer;
      unsigned int cmdsize = *(int*)pbuffer;
      PDR_RESULT errcode = m_bstcp.writeData(pbuffer, cmdsize);
      if (errcode == PDR_SOCKERR_BADINIT)
      {
        stateChanged(PDR_SOCKERR_BADINIT);
        quit();
      }
      else if (errcode == PDR_NORMAL)
      {
        qDebug()<<"command sended. size "<<cmdsize;
      }
      else
      {
        if (m_dontreconnect == false)
        {
          stateChanged(errcode);
          emit innerTryConnect(true);
        }
      }
    }
    else if (pcc == PCC_FILE)
    {
      PDR_RESULT errcode = PDR_NORMAL;
//      char* pbuffer = sh->records[r].ptr;
      char* pbuffer = buffer;
      unsigned int cmdsize = *(unsigned int*)pbuffer;
      unsigned int filesize = *(unsigned int*)(pbuffer + cmdsize);
      const char* szFname = pbuffer + cmdsize + sizeof(unsigned int);
      QFile ff(szFname);
      if (ff.open(QFile::ReadOnly))
      {
        *(int*)pbuffer += filesize;
        errcode = m_bstcp.writeData(pbuffer, cmdsize);
      }
      else
        qDebug()<<"Unable to open file for send: "<<szFname;
    
      if (errcode == PDR_SOCKERR_BADINIT)
      {
        stateChanged(PDR_SOCKERR_BADINIT);
        quit();
      }
      else if (errcode == PDR_NORMAL)
      {
        if (ff.isOpen())
        {
          char chunk[4*4096];
          size_t  total=0;
          while (errcode == PDR_NORMAL)
          {
            qint64 readed = ff.read(chunk, sizeof(chunk));
            if (readed <= 0)
              break;
            total += readed;
            errcode = m_bstcp.writeData(chunk, readed);
          }
          qDebug()<<"file sended. Total = "<<cmdsize<<" + "<<total<<" (in.filesize="<<filesize<<")";
          ff.close();
        }
      }
      else
      {
        if (m_dontreconnect == false)
        {
          stateChanged(errcode);
          emit innerTryConnect(true);
        }
      }
    }
    
    queueM2->outerReleaseMemory();
  } // while
    
//  char* pbuffer;
//  queueM2->outerGetMemory(&pbuffer);
//  const suphead_t* sh_origin = (const suphead_t*)pbuffer;
//  suphead_t* sh = deep_copy(sh_origin);
//  queueM2->outerReleaseMemory();
  
//  for (int r=0; r<sh->count; r++)
//  {
//    int pcc = sh->records[r].ret.i2omsg;
//    if (pcc != PCC_BOX && pcc != PCC_FILE && pcc != PCC_NOTHING)
//    {
//      QObject* obj = m_bstcp.getSocket();
//      if (obj)
//        disconnect(obj, 0, this, 0);
//    }
//    if (pcc == PCC_CLOSE)
//    {
//      m_dontreconnect = true;
//      m_bstcp.close();
//      stateChanged(PDR_SOCKEX_CLOSED);
//    }
//    else if (pcc == PCC_ABORT)
//    {
//      m_dontreconnect = true;
//      m_bstcp.abort();
//      stateChanged(PDR_SOCKEX_ABORTED);
//    }
//    else if (pcc == PCC_RECONNECT)
//    {
//      m_dontreconnect = false;
//      stateChanged(PDR_SOCKERR_NEEDWAITREINIT);
//      emit innerTryConnect(true);
//    }
//    else if (pcc == PCC_RECONNECT_PARALLEL)
//    {
//      m_dontreconnect = false;
//      stateChanged(PDR_SOCKERR_NEEDREINIT);
//      emit innerTryConnect(false);
//    }
//    else if (pcc == PCC_FINISH)
//    {
//      m_dontreconnect = true;
//      stateChanged(PDR_SOCKEX_FINISHED);
//      quit();
//    }
//    else if (pcc == PCC_BOX)
//    {
//      char* pbuffer = sh->records[r].ptr;
//      unsigned int cmdsize = *(int*)pbuffer;
//      PDR_RESULT errcode = m_bstcp.writeData(pbuffer, cmdsize);
//      if (errcode == PDR_SOCKERR_BADINIT)
//      {
//        stateChanged(PDR_SOCKERR_BADINIT);
//        quit();
//      }
//      else if (errcode == PDR_NORMAL)
//      {
//        qDebug()<<"command sended. size "<<cmdsize;
//      }
//      else
//      {
//        if (m_dontreconnect == false)
//        {
//          stateChanged(errcode);
//          emit innerTryConnect(true);
//        }
//      }
//    }
//    else if (pcc == PCC_FILE)
//    {
//      PDR_RESULT errcode = PDR_NORMAL;
//      char* pbuffer = sh->records[r].ptr;
//      unsigned int cmdsize = *(unsigned int*)pbuffer;
//      unsigned int filesize = *(unsigned int*)(pbuffer + cmdsize);
//      const char* szFname = pbuffer + cmdsize + sizeof(unsigned int);
//      QFile ff(szFname);
//      if (ff.open(QFile::ReadOnly))
//      {
//        *(int*)pbuffer += filesize;
//        errcode = m_bstcp.writeData(pbuffer, cmdsize);
//      }
//      else
//        qDebug()<<"Unable to open file for send: "<<szFname;
    
//      if (errcode == PDR_SOCKERR_BADINIT)
//      {
//        stateChanged(PDR_SOCKERR_BADINIT);
//        quit();
//      }
//      else if (errcode == PDR_NORMAL)
//      {
//        if (ff.isOpen())
//        {
//          char chunk[4*4096];
//          size_t  total=0;
//          while (errcode == PDR_NORMAL)
//          {
//            qint64 readed = ff.read(chunk, sizeof(chunk));
//            if (readed <= 0)
//              break;
//            total += readed;
//            errcode = m_bstcp.writeData(chunk, readed);
//          }
//          qDebug()<<"file sended. Total = "<<cmdsize<<" + "<<total<<" (in.filesize="<<filesize<<")";
//          ff.close();
//        }
//      }
//      else
//      {
//        if (m_dontreconnect == false)
//        {
//          stateChanged(errcode);
//          emit innerTryConnect(true);
//        }
//      }
//    }
//  } // for
  
//  deep_destroy(sh);
}

void XCommanderC::stateChanged(PDR_RESULT messagecode)
{
  if (m_pConState)
  {
    if (m_pcs_prev != messagecode)
    {      
      m_pConState->innerAcquire();
      m_pConState->innerRelease(messagecode);
      m_pcs_prev = messagecode;
    }
  }
}

void	XCommanderC::tryConnect(bool closePrevious)
{
  if (m_dontreconnect)
    return;
  
  QObject* obj = m_bstcp.getSocket();
  if (obj)
    disconnect(obj, 0, this, 0);
  
  PDR_RESULT result;
  if (m_beServer == true)
  {
    L2G_("server starting..\n");
    result = m_bstcp.initServer(ml_port, ml_mstolisten, 0, 4096, closePrevious);
  }
  else
  {
    L2G_("client starting..\n");
    result = m_bstcp.initClient(ml_address, ml_mstolisten, ml_port, 4096, closePrevious);
  }
  if (result == PDR_NORMAL)
  {
    L1G_("Socket created, processing commands..\n");
    connect(m_bstcp.getSocket(), SIGNAL(readyRead()), SLOT(readyRead()), Qt::QueuedConnection);
    connect(m_bstcp.getSocket(), SIGNAL(disconnected()), SLOT(disconnected()), Qt::QueuedConnection);
    stateChanged(PDR_NORMAL);
    return;	
  }
  stateChanged(result);
  if (result == PDR_SOCKERR_NEEDWAITREINIT)
    QTimer::singleShot(ml_mstoconnect, this, SLOT(tryConnect()));
  else
    emit innerTryConnect(false);
}

void	XCommanderC::disconnected()
{
  L1G_("disconnected...\n");
  if (m_dontreconnect)
    return;
  stateChanged(PDR_SOCKERR_NEEDREINIT);
  QTimer::singleShot(ml_mstoconnect, this, SIGNAL(innerTryConnect()));
//  emit innerTryConnect(true);
}

void XCommanderC::run()
{
  connect(this, SIGNAL(innerTryConnect(bool)), SLOT(tryConnect(bool)), Qt::QueuedConnection);
  QTimer timer;
  timer.setSingleShot(false);
  timer.setInterval(200);
  connect(&timer, SIGNAL(timeout()), this, SLOT(cmdCheckTimeout()));
  
  if (m_connectonstart)
    emit	innerTryConnect(true);
  timer.start();
  exec();
  m_bstcp.close();
  if (m_codefinish != m_codenormal)
  {
    char* databuffer;
    m_pReply->innerGetMemory(&databuffer);
    m_pReply->innerToOuter(m_codefinish);
  }
  L1G_("thread finished\n");
}

void	XCommanderC::readyRead()
{
  PDR_RESULT errcode = PDR_NORMAL;
  qint64 avs = m_bstcp.availableDataSize();
  
  if (m_dataleft == -1)
  {
    if (avs < sizeof(int))
      return;
    int datasize;
    errcode = m_bstcp.readData((char*)&datasize, sizeof(int), 0,0);
    if (errcode == PDR_NORMAL)
    { 
      Q_ASSERT(datasize > 0 && datasize < 100000);
      m_dataleft = datasize - sizeof(int);
    }
  }
  bool dataunlocked = false;
  if (errcode == PDR_NORMAL)
  {
    if (avs < m_dataleft)
      return;
    
    char* databuffer;
    m_pReply->innerGetMemory(&databuffer);
    *(int*)databuffer = sizeof(int) + m_dataleft;
    errcode = m_bstcp.readData(databuffer + sizeof(int), m_dataleft, 200, 100);
    if (errcode == PDR_NORMAL)
    {
      m_pReply->innerToOuter(m_codenormal, sizeof(int) + m_dataleft);
      stateChanged(errcode);
      m_dataleft = -1;
    }
    else
      dataunlocked = true;
  }
  
  if (errcode == PDR_SOCKERR_BADINIT)
  {
    if (dataunlocked)
    {
      m_pReply->innerToOuter(m_codereinit); 
      dataunlocked = false;
    }
    stateChanged(PDR_SOCKERR_BADINIT);
    quit();
  }
  else if (errcode == PDR_NORMAL)   /// already processed
  {
    if (m_dataleft == -1 && m_bstcp.availableDataSize() >= sizeof(int))
    {
      readyRead();
    }
  }
  else
  {
    if (dataunlocked)
    {
      m_pReply->innerToOuter(m_codereinit); 
      dataunlocked = false;
    }
    stateChanged(errcode);
    emit innerTryConnect(true);
  }
}


/*
  
XCommanderC::XCommanderC(XBBO* pbCommand, XBufInner* pbReply, int port, int mstolisten, int mstoconnect, int normalcode, int reinitcode, int finishcode, QObject *parent ): QThread(parent),
  ml_mstolisten(mstolisten), ml_mstoconnect(mstoconnect), m_pCommand(pbCommand), m_pReply(pbReply), 
  m_pConState(nullptr), m_pcs_prev(PDR_DATAERR_INSNAKETIMEOUT), m_dontreconnect(false), 
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode),
  m_dataleft(-1)
{
  moveToThread(this);
  ml_port = port;
  m_beServer = true;
  LOG_CLASSINIT("XCMDC", 3);
}

XCommanderC::XCommanderC(XBBO* pbCommand, XBufInner* pbReply, QHostAddress address, int port, int mstowait, int mstoconnect, int normalcode, int reinitcode, int finishcode, QObject *parent): QThread(parent),
  ml_mstolisten(mstowait), ml_mstoconnect(mstoconnect), m_pCommand(pbCommand), m_pReply(pbReply), 
  m_pConState(nullptr), m_pcs_prev(PDR_DATAERR_INSNAKETIMEOUT), m_dontreconnect(false), 
  m_codenormal(normalcode), m_codereinit(reinitcode), m_codefinish(finishcode),
  m_dataleft(-1)
{
  moveToThread(this);
  ml_address = address;
  ml_port = port;
  m_beServer = false;
  LOG_CLASSINIT("XCMDC", 3);
}

void XCommanderC::setBall(XBallInner* pboxstate)
{
  m_pConState = pboxstate;
}

void XCommanderC::command(int pcc)
{
  qDebug()<<"GOT COMMAND: "<<pcc;
  if (pcc != PCC_BOX && pcc != PCC_FILE && pcc != PCC_NOTHING)
  {
    QObject* obj = m_bstcp.getSocket();
    if (obj)
      disconnect(obj, 0, this, 0);
  }
  
  if (pcc == PCC_CLOSE)
  {
    m_dontreconnect = true;
    m_bstcp.close();
    stateChanged(PDR_SOCKEX_CLOSED);
  }
  else if (pcc == PCC_ABORT)
  {
    m_dontreconnect = true;
    m_bstcp.abort();
    stateChanged(PDR_SOCKEX_ABORTED);
  }
  else if (pcc == PCC_RECONNECT)
  {
    m_dontreconnect = false;
    stateChanged(PDR_SOCKERR_NEEDWAITREINIT);
    emit innerTryConnect(true);
  }
  else if (pcc == PCC_RECONNECT_PARALLEL)
  {
    m_dontreconnect = false;
    stateChanged(PDR_SOCKERR_NEEDREINIT);
    emit innerTryConnect(false);
  }
  else if (pcc == PCC_FINISH)
  {
    m_dontreconnect = true;
    stateChanged(PDR_SOCKEX_FINISHED);
    quit();
  }
  else if (pcc == PCC_BOX)
  {
    if (m_pCommand)
    {
      char* pbuffer;
      m_pCommand->outerGetMemory(&pbuffer);
      unsigned int cmdsize = *(int*)pbuffer;
      PDR_RESULT errcode = m_bstcp.writeData(pbuffer, cmdsize);
      m_pCommand->outerReleaseMemory();
      if (errcode == PDR_SOCKERR_BADINIT)
      {
        stateChanged(PDR_SOCKERR_BADINIT);
        quit();
      }
      else if (errcode == PDR_NORMAL)
      {
        qDebug()<<"command sended. size "<<cmdsize;
      }
      else
      {
        if (m_dontreconnect == false)
        {
          stateChanged(errcode);
          emit innerTryConnect(true);
        }
      }
    }
  }
  else if (pcc == PCC_FILE)
  {
    if (m_pCommand)
    {
      PDR_RESULT errcode = PDR_NORMAL;
      char* pbuffer;
      m_pCommand->outerGetMemory(&pbuffer);
      unsigned int cmdsize = *(unsigned int*)pbuffer;
      unsigned int filesize = *(unsigned int*)(pbuffer + cmdsize);
      const char* szFname = pbuffer + cmdsize + sizeof(unsigned int);
      QFile ff(szFname);
      if (ff.open(QFile::ReadOnly))
      {
        *(int*)pbuffer += filesize;
        errcode = m_bstcp.writeData(pbuffer, cmdsize);
      }
      else
        qDebug()<<"Unable to open file for send: "<<szFname;
      m_pCommand->outerReleaseMemory();
    
      if (errcode == PDR_SOCKERR_BADINIT)
      {
        stateChanged(PDR_SOCKERR_BADINIT);
        quit();
      }
      else if (errcode == PDR_NORMAL)
      {
        if (ff.isOpen())
        {
          char chunk[4*4096];
          size_t  total=0;
          while (errcode == PDR_NORMAL)
          {
            qint64 readed = ff.read(chunk, sizeof(chunk));
            if (readed <= 0)
              break;
            total += readed;
            errcode = m_bstcp.writeData(chunk, readed);
          }
          qDebug()<<"file sended. Total = "<<cmdsize<<" + "<<total<<" (in.filesize="<<filesize<<")";
          ff.close();
        }
      }
      else
      {
        if (m_dontreconnect == false)
        {
          stateChanged(errcode);
          emit innerTryConnect(true);
        }
      }
    }
  }
}

void XCommanderC::stateChanged(PDR_RESULT messagecode)
{
  if (m_pConState)
  {
    if (m_pcs_prev != messagecode)
    {      
      m_pConState->innerAcquire();
      m_pConState->innerRelease(messagecode);
      m_pcs_prev = messagecode;
    }
  }
}

void	XCommanderC::tryConnect(bool closePrevious)
{
  if (m_dontreconnect)
    return;
  
  QObject* obj = m_bstcp.getSocket();
  if (obj)
    disconnect(obj, 0, this, 0);
  
  PDR_RESULT result;
  if (m_beServer == true)
  {
    L2G_("server starting..\n");
    result = m_bstcp.initServer(ml_port, ml_mstolisten, 0, 4096, closePrevious);
  }
  else
  {
    L2G_("client starting..\n");
    result = m_bstcp.initClient(ml_address, ml_mstolisten, ml_port, 4096, closePrevious);
  }
  if (result == PDR_NORMAL)
  {
    L1G_("Socket created, processing commands..\n");
    connect(m_bstcp.getSocket(), SIGNAL(readyRead()), SLOT(readyRead()), Qt::QueuedConnection);
    connect(m_bstcp.getSocket(), SIGNAL(disconnected()), SLOT(disconnected()), Qt::QueuedConnection);
    stateChanged(PDR_NORMAL);
    return;	
  }
  stateChanged(result);
  if (result == PDR_SOCKERR_NEEDWAITREINIT)
    QTimer::singleShot(ml_mstoconnect, this, SLOT(tryConnect()));
  else
    emit innerTryConnect(false);
}

void	XCommanderC::disconnected()
{
  L1G_("disconnected...\n");
  if (m_dontreconnect)
    return;
  stateChanged(PDR_SOCKERR_NEEDREINIT);
  QTimer::singleShot(ml_mstoconnect, this, SIGNAL(innerTryConnect()));
//  emit innerTryConnect(true);
}

void XCommanderC::run()
{
  connect(this, SIGNAL(innerTryConnect(bool)), SLOT(tryConnect(bool)), Qt::QueuedConnection);
  
  if (m_pCommand == nullptr)
  {
    emit	innerTryConnect(true);
  }
  
  exec();
  m_bstcp.close();
  if (m_codefinish != m_codenormal)
  {
    char* databuffer;
    m_pReply->innerGetMemory(&databuffer);
    m_pReply->innerToOuter(m_codefinish);
  }
  L1G_("thread finished\n");
}

void	XCommanderC::readyRead()
{
  PDR_RESULT errcode = PDR_NORMAL;
  qint64 avs = m_bstcp.availableDataSize();
  
  if (m_dataleft == -1)
  {
    if (avs < sizeof(int))
      return;
    int datasize;
    errcode = m_bstcp.readData((char*)&datasize, sizeof(int), 0,0);
    if (errcode == PDR_NORMAL)
    { 
      Q_ASSERT(datasize > 0 && datasize < 100000);
      m_dataleft = datasize - sizeof(int);
    }
  }
  bool dataunlocked = false;
  if (errcode == PDR_NORMAL)
  {
    if (avs < m_dataleft)
      return;
    
    char* databuffer;
    m_pReply->innerGetMemory(&databuffer);
    *(int*)databuffer = sizeof(int) + m_dataleft;
    errcode = m_bstcp.readData(databuffer + sizeof(int), m_dataleft, 200, 100);
    if (errcode == PDR_NORMAL)
    {
      m_pReply->innerToOuter(m_codenormal, sizeof(int) + m_dataleft);
      stateChanged(errcode);
      m_dataleft = -1;
    }
    else
      dataunlocked = true;
  }
  
  if (errcode == PDR_SOCKERR_BADINIT)
  {
    if (dataunlocked)
    {
      m_pReply->innerToOuter(m_codereinit); 
      dataunlocked = false;
    }
    stateChanged(PDR_SOCKERR_BADINIT);
    quit();
  }
  else if (errcode == PDR_NORMAL)   /// already processed
  {
    if (m_dataleft == -1 && m_bstcp.availableDataSize() >= sizeof(int))
    {
      readyRead();
    }
  }
  else
  {
    if (dataunlocked)
    {
      m_pReply->innerToOuter(m_codereinit); 
      dataunlocked = false;
    }
    stateChanged(errcode);
    emit innerTryConnect(true);
  }
}
*/
