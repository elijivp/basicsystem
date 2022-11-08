#ifndef BSSNDSIZED_H
#define BSSNDSIZED_H

#include "../xchgdef.h"
#include "xchgtcp.h"

template <typename SizeType>
class XESSized: public XElementarySender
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
  XESSized(int localport, SizeType limitsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), 
    isServer(true), port(localport)
  {
    socketLimit = limitsize;
  }
  XESSized(QHostAddress remote_addr, int remote_port, SizeType limitsize, int msdatatodata, int msdropdata, int msconnect=-1, int msindata=10):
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
  virtual void closeReceiver(bool abort=false)
  {
    if (abort)  xetcp.abort();
    else        xetcp.close();
  }
public:	
  virtual	int	msecdelay(){	return 0;	}
protected:
  virtual	XCHG_RESULT sendData(const char* data)
  {
    const SizeType* dsize = (const SizeType*)data;
    XCHG_RESULT innerError = xetcp.writeData(data, *dsize);
    return innerError;
  }
};

#endif // BSSNDSIZED_H
