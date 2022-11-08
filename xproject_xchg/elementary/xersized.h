#ifndef BSRCVSIZED_H
#define BSRCVSIZED_H

#include "../xchgdef.h"
#include "xchgtcp.h"

template <typename SizeType>
class XERSized: public XElementaryReceiver
{
protected:
  int msTimeoutDataToData;
  int msTimeoutIndata;
  int msTimeoutDropData;
  int msTimeoutListen;
  
  bool            isServer;
  QHostAddress    addr;
  int             port;
  XETcp           xetcp;
  SizeType        sizeLimit;
  long int        socketLimit;
public:
  XERSized(int localport, SizeType limitsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), 
    isServer(true), port(localport)
  {
    socketLimit = limitsize;
  }
  XERSized(QHostAddress remote_addr, int remote_port, SizeType limitsize, int msdatatodata, int msdropdata, int msconnect=-1, int msindata=10):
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
  
  virtual XCHG_RESULT init(XCHG_INIT_MODE im)
  {
    if (isServer)
      return xetcp.initServer(port, msTimeoutListen, 0, socketLimit, im != XIM_PARALLEL);
    return xetcp.initClient(addr, msTimeoutListen, port, socketLimit, im != XIM_PARALLEL);
  }
  
  virtual void dropDataPackage()
  {
//    qDebug()<<"dropping "<<lastPackageSize;
//    xetcp.readData(nullptr, lastPackageSize, msTimeoutIndata, msTimeoutIndata, nullptr);
  }
  virtual void terminate()
  {
  }
  virtual void close(bool abort=false)
  {
    if (abort)  xetcp.abort();
    else        xetcp.close();
  }
public:	
  virtual	int	msecdelay(){	return 0;	}
protected:
  virtual	XCHG_RESULT receiveData(char* data, int* dsize)
  {
    XCHG_RESULT innerError = xetcp.readData(data, sizeof(SizeType), msTimeoutDataToData, msTimeoutIndata);
    if (innerError != XCR_NORMAL)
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
    XCHG_RESULT rr = xetcp.readData(data + sizeof(SizeType), *dsize - sizeof(SizeType), msTimeoutIndata, msTimeoutIndata);
    return rr;
  }
};

#endif // BSSIZERECEIVER_H
