#ifndef BSDYNRECEIVERTCP_H
#define BSDYNRECEIVERTCP_H

#include "bsmddreceiver.h"
#include "xchg/bsxchgresult.h"
#include "cmdhdl/bstcp.h"
#include "xchg/bslog.h"

class BSDYNReceiverTCP: public BSMDDReceiver
{
protected:
  BSTcp    &m_ctcp;
  
  unsigned int nPkgSize;
  int msTimeoutDataToData;
  int msTimeoutIndata;
public:
  BSDYNReceiverTCP(BSTcp& pConnect, unsigned int pkgsize, int msdatatodata, int msindata=10, QObject* parent=0):  
    m_ctcp(pConnect), nPkgSize(pkgsize), msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata)
  {
  }
  
  virtual PDR_RESULT initReceiver(bool bForceReinit = false)
  {
    return PDR_NORMAL;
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
    PDR_RESULT result = m_ctcp.readData(data, nPkgSize, msTimeoutDataToData, msTimeoutIndata);
    if (result == PDR_SOCKERR_NEEDREINIT || result == PDR_SOCKERR_NEEDWAITREINIT)
      return PDR_SOCKERR_BADINIT;
    return result;
  }
};

#endif // BSDYNRECEIVERTCP_H
