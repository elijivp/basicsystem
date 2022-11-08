#ifndef BSMDDRECEIVERTCP_H
#define BSMDDRECEIVERTCP_H

#include "bsmddreceiver.h"
#include "xchg/bsxchgresult.h"
#include "xchg/bsdefddexchange.h"
#include "xchg/bssnake.h"

#include "cmdhdl/bstcp.h"

#include "xchg/bslog.h"

class BSMDDReceiverTCP: public BSMDDReceiver
{
private:
  const BSSnake     *m_pSnakes;
  headertype  m_header;
  LOG             bslog;
protected:
  int msTimeoutDataToData;
  int msTimeoutIndata;
  int msTimeoutDropData;
  int msTimeoutListen;
  
  int			port;
  PDR_RESULT	innerError;	
  
  BSTcp    m_ctcp;
public:
  BSMDDReceiverTCP(int localport, const BSSnake* snakes, int msdatatodata, int msdropdata, int mslisten=-1, int msindata=10): m_pSnakes(snakes), 
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata),
    msTimeoutDropData(msdropdata), msTimeoutListen(mslisten),
    port(localport), innerError(PDR_SOCKERR_NEEDREINIT) 
  {
    LOG_CLASSINIT("TCP", 2);
  }
  
  virtual PDR_RESULT initReceiver(bool bForceReinit = false)
  {
    L3G_("init: starting of initializing tcp-server\n");
    innerError = m_ctcp.initServer(port, msTimeoutListen, 0);
    return innerError;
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
public:
  virtual	PDR_RESULT receiveData(int* resultcode, char* data, int* dsize)
  {
    *dsize = 0;
    if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
    {
      return innerError;
    }
    innerError = PDR_NORMAL;
    
    L3G_("Starting receiveData\n");
    
    char* dataptr = data;  
    *dsize = 0;
    int mdd = 2;
    while (mdd)
    {
      headertype  header;
      innerError = m_ctcp.readData((char*)&header, sizeof(headertype), msTimeoutDataToData);
      
      if (innerError != PDR_NORMAL)
      {
        if (innerError == PDR_SOCKERR_NEEDWAITREINIT)
          L1G_("Receiving from closed socket\n");
        return innerError;
      }
      
      const BPSnake* snake = m_pSnakes->analyseHeader(m_header);
      {
        if (snake == nullptr)
        {
          L1G_1("Unknown metaheader! Readed header: %X\n", *(int*)m_header);
          return PDR_DATAERR_BADHEADER;
        }
      }
      *resultcode = snake->nResultCode;
      
      unsigned int datasize;
      if (mdd == 2)
      {
        if (snake->nMDLimitSize > 0)
        {
          datasize = snake->nMDLimitSize;
          if (snake->nDLimitSize == 0)
            mdd--;
        }
        else
        {
          if (snake->nDLimitSize > 0)
          {
            datasize = snake->nDLimitSize;
          }
          mdd--;
        }
      }
      else 
      {
        datasize = snake->nDLimitSize;
      }
      
      unsigned int waiteddatasize = datasize;
      L3G_1("Header accepted. Waited datasize: %d\n", datasize);
      
      innerError = m_ctcp.readData(dataptr, datasize, msTimeoutIndata, msTimeoutIndata);
      if (innerError != PDR_NORMAL)
      {
        if (innerError == PDR_SOCKERR_NEEDWAITREINIT)
          L1G_("Receiving data from closed socket\n");
        return innerError;
      }
      *dsize += waiteddatasize;
      L3G_("Data accepted.\n");
      mdd--;
    }
    return PDR_NORMAL;
  }
};

#endif // BSMDDRECEIVERTCP_H
