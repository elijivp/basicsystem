#ifndef BSSIZERECEIVERWC_H
#define BSSIZERECEIVERWC_H

#include "bsmddreceiver.h"
#include "xchg/bsxchgresult.h"
#include "cmdhdl/bstcp.h"

template <typename SizeType>
class BSSIZESTRICTReceiverTCP: public BSMDDReceiver
{
protected:
  int msTimeoutDataToData;
  int msTimeoutIndata;
  int msTimeoutDropData;
  int msTimeoutListen;
  
  bool            isServer;
  QHostAddress    addr;
  int             port;
  BSTcp           m_ctcp;
  SizeType        sizeLimit;
  long int        socketLimit;
public:
  BSSIZESTRICTReceiverTCP(int localport, SizeType limitsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), 
    isServer(true), port(localport)
  {
    socketLimit = limitsize;
  }
  BSSIZESTRICTReceiverTCP(QHostAddress remote_addr, int remote_port, SizeType limitsize, int msdatatodata, int msdropdata, int msconnect=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(msconnect),
    isServer(false), addr(remote_addr), port(remote_port)
  {
    socketLimit = limitsize;
  }
  
  void  setReadBufferSize(long int size)
  {
    socketLimit = size;
  }
  
  virtual PDR_RESULT initReceiver(INIT_MODE im)
  {
    if (isServer)
      return m_ctcp.initServer(port, msTimeoutListen, 0, socketLimit, im != IM_PARALLEL);
    return m_ctcp.initClient(addr, msTimeoutListen, port, socketLimit, im != IM_PARALLEL);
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
    if (*dsize > sizeLimit)
    {
      qDebug()<<"Size failure on port:"<<port<<"....."<<"Limit = "<<sizeLimit<<";  got = "<<*dsize;
      Q_ASSERT(false);
    }
    else
    {
//        static int ctr = 0;
//      qDebug()<<"Success!"<<ctr++<<*dsize - sizeof(SizeType);
    }
    PDR_RESULT rr = m_ctcp.readData(data + sizeof(SizeType), *dsize - sizeof(SizeType), msTimeoutIndata, msTimeoutIndata);
    return rr;
  }
};

#endif // BSSIZERECEIVER_H
