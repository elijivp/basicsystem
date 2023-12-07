#ifndef BSSIZERECEIVER_H
#define BSSIZERECEIVER_H

#include "bsmddreceiver.h"
#include "xchg/bsxchgresult.h"
#include "cmdhdl/bstcp.h"

template <typename SizeType>
class BSSIZEReceiverTCP: public BSMDDReceiver
{
protected:
  SizeType        sizeLimit;
  
  int             msTimeoutDataToData;
  int             msTimeoutIndata;
  int             msTimeoutDropData;
  int             msTimeoutListen;
  
  bool            isServer;
  QHostAddress    addr;
  int             port;
  BSTcp           m_ctcp;
  
//  int             lastPackageSize;
//  timegg64        t1;
public:
  BSSIZEReceiverTCP(int localport, SizeType limitsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), 
    isServer(true), port(localport)
  {
  }
  BSSIZEReceiverTCP(QHostAddress remote_addr, int remote_port, SizeType limitsize, int msdatatodata, int msdropdata, int msconnect=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(msconnect),
    isServer(false), addr(remote_addr), port(remote_port)
  {
  }
  
  virtual PDR_RESULT initReceiver(INIT_MODE im)
  {
    if (isServer)
      return m_ctcp.initServer(port, msTimeoutListen, 0, sizeLimit, im != IM_PARALLEL);
    return m_ctcp.initClient(addr, msTimeoutListen, port, sizeLimit, im != IM_PARALLEL);
  }
  
  virtual void dropDataPackage()
  {
//    qDebug()<<"dropping "<<lastPackageSize;
//    m_ctcp.readData(nullptr, lastPackageSize, msTimeoutIndata, msTimeoutIndata, nullptr);
  }
  virtual void terminate()
  {
  }
  virtual void closeReceiver(bool abort=false)
  {
    if (abort)  m_ctcp.abort();
    else        m_ctcp.close();
  }
public:	
  virtual	int	msecdelay(){	return 0;	}
protected:
  virtual	PDR_RESULT receiveData(int* resultcode, char* data, int* dsize)
  {
    *resultcode = 0;
    PDR_RESULT innerError = m_ctcp.readData(data, sizeof(SizeType), msTimeoutDataToData, msTimeoutIndata);
    if (innerError != PDR_NORMAL)
      return innerError;
    *dsize = int(*(SizeType*)data);
//    qDebug()<<port<<"CHECKER: "<<*dsize;
    PDR_RESULT rr = m_ctcp.readData(data + sizeof(SizeType), *dsize - sizeof(SizeType), msTimeoutIndata, msTimeoutIndata);
//    qDebug()<<*dsize<<rr;
    return rr;
//    timegg64 t = timeCurrent();
    
//    *resultcode = 0;
//    int ds, dr;
//    PDR_RESULT innerError = m_ctcp.readData((char*)&ds, 4, msTimeoutDataToData, msTimeoutIndata);
//    if (innerError != PDR_NORMAL)
//      return innerError;
//    *(int*)data = ds;
//    m_ctcp.readData((char*)data + 4, 4, msTimeoutIndata, msTimeoutIndata);
//    int dp = *((int*)data + 1);
//    *dsize = ds;
//    qDebug()<<port<<"   "<<timeDiff(t, t1)<<"   "<<ds<<dp;
//    t1 = t;
////    lastPackageSize = ds - 4;
//    Q_ASSERT(dp < 100000);
//    PDR_RESULT rr = m_ctcp.readData(data + 8, *dsize - 8, msTimeoutIndata, msTimeoutIndata);
////    lastPackageSize -= dr;
////    qDebug()<<*dsize<<rr;
//    return rr;
  }
};

#endif // BSSIZERECEIVER_H
