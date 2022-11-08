#ifndef BSPKGRECEIVER_H
#define BSPKGRECEIVER_H

#include "bsmddreceiver.h"
#include "xchg/bsxchgresult.h"
#include "cmdhdl/bstcp.h"
#include "xchg/bslog.h"

class BSPKGReceiverTCP: public BSMDDReceiver
{
private:
  LOG           log;
protected:
  unsigned int nPkgSize;
  int msTimeoutDataToData;
  int msTimeoutIndata;
  int msTimeoutDropData;
  int msTimeoutListen;
  
  int			port;
  BSTcp    m_ctcp;
public:
  BSPKGReceiverTCP(int localport, unsigned int pkgsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10): nPkgSize(pkgsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), port(localport)
  {
    LOG_CLASSINIT("TCP", 2);
  }
  
  void    setPkgSize(unsigned int psize){ nPkgSize = psize;}
  
  virtual PDR_RESULT initReceiver(bool bForceReinit = false)
  {
    return m_ctcp.initServer(port, msTimeoutListen, 0, nPkgSize*4);
  }
  
  virtual void dropDataPackage()
  {
  }
  virtual void closeReceiver()
  {
    m_ctcp.close();
  }
public:	
  virtual	int	msecdelay(){	return 0;	}
protected:
  virtual	PDR_RESULT receiveData(int* resultcode, char* data, int* dsize)
  {
    *resultcode = 0;
    *dsize = nPkgSize;
    return m_ctcp.readData(data, nPkgSize, msTimeoutDataToData, msTimeoutIndata);
  }
};

#endif // BSPKGRECEIVER_H
