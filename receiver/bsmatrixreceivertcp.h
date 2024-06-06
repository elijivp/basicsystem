#ifndef BSMATRIXRECEIVERWC_H
#define BSMATRIXRECEIVERWC_H

#include "bsmddreceiver.h"
#include "xchg/bsxchgresult.h"
#include "cmdhdl/bstcp.h"
#include "stimtypes.h"

template <typename SizeType>
class BSMATRIXReceiverTCP: public BSMDDReceiver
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
  BSMATRIXReceiverTCP(int localport, SizeType limitsize, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten), 
    isServer(true), port(localport)
  {
    socketLimit = limitsize*4;
  }
  BSMATRIXReceiverTCP(QHostAddress remote_addr, int remote_port, SizeType limitsize, int msdatatodata, int msdropdata, int msconnect=-1, int msindata=10):
    sizeLimit(limitsize),
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(msconnect),
    isServer(false), addr(remote_addr), port(remote_port)
  {
    socketLimit = limitsize*4;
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
  enum  { DF_CODE, DF_ROWS, DF_COLS, DF_TYPE, _DF_COUNT };
  virtual	PDR_RESULT receiveData(int* resultcode, char* data, int* dsize)
  {
    *resultcode = 0;
    PDR_RESULT innerError = m_ctcp.readData(data, sizeof(SizeType)*_DF_COUNT, msTimeoutDataToData, msTimeoutIndata);
    if (innerError != PDR_NORMAL)
      return innerError;
    SizeType*   starr = (SizeType*)data;
    *dsize = _DF_COUNT*sizeof(SizeType);
    if (starr[DF_TYPE] >= 0 && starr[DF_TYPE] < sizeof(g_sttsize)/sizeof(g_sttsize[0]))
      *dsize += starr[DF_ROWS]*starr[DF_COLS]*g_sttsize[starr[DF_TYPE]];
    if (*dsize > sizeLimit)
    {
      qDebug()<<"Size failure on port:"<<port<<"....."<<"Limit = "<<sizeLimit<<";  got = "<<*dsize;
      return PDR_DATAERR_BADHEADER;
    }
    else
    {
    }
    PDR_RESULT rr = m_ctcp.readData(data + sizeof(SizeType)*_DF_COUNT, *dsize - sizeof(SizeType)*_DF_COUNT, msTimeoutIndata, msTimeoutIndata);
    return rr;
  }
};

#endif // BSMATRIXRECEIVERWC_H
