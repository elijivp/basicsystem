#ifndef BSXERCONST_H
#define BSXERCONST_H

#include "../xchgdef.h"
#include "xchgtcp.h"

class XERConst: public XElementaryReceiver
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
  unsigned int    sizeConst;
  long int        socketLimit;
  
//  int             lastPackageSize;
//  timegg64        t1;
public:
  XERConst(int localport, unsigned int constsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10):
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), 
    isServer(true), port(localport), sizeConst(constsize)
  {
    socketLimit = sizeConst*10;
  }
  XERConst(QHostAddress remote_addr, int remote_port, unsigned int constsize, int msdatatodata, int msdropdata, int msconnect=-1, int msindata=10):
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(msconnect),
    isServer(false), addr(remote_addr), port(remote_port), sizeConst(constsize)
  {
    socketLimit = sizeConst*10;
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
    *dsize = (int)sizeConst;
    XCHG_RESULT innerError = xetcp.readData(data, sizeConst, msTimeoutDataToData, msTimeoutIndata);
//    if (innerError != PDR_NORMAL)
//      return innerError;
    return innerError;
  }
};

#endif // BSSIZERECEIVER_H
