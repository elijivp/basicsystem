#ifndef BSMDDRECEIVERRS_H
#define BSMDDRECEIVERRS_H

#include "bsmddreceiver.h"
//#include "cmdhdl/bstcp.h"RS.h"
#include "bsrs.h"
#include "xchg/bslog.h"

struct etalon_mdd_t
{
  typedef char            dstaddr_t;
  typedef char            commandcode_t;
  typedef unsigned short  datalen_t;
  dstaddr_t         destination_address;
  commandcode_t     command_code;
  datalen_t         data_length;
  typedef unsigned short  crctype_t;
};

template <class MDD_T>
class BSMDDReceiverRS: public BSMDDReceiver
{
protected:
  int msTimeoutDataToData;
  int msTimeoutIndata;
  
  int                       port;
  typename MDD_T::dstaddr_t address;
  BSConnectRS::SPEEDBAUD    baud;
  PDR_RESULT                innerError;	
  
  BSConnectRS               m_crs;
public:
  BSMDDReceiverRS(int rsport, typename MDD_T::dstaddr_t myaddr, BSConnectRS::SPEEDBAUD spb, int msdatatodata=10000, int msindata=100):
    msTimeoutDataToData(msdatatodata), msTimeoutIndata(msindata), port(rsport), address(myaddr), baud(spb), innerError(PDR_SOCKERR_NEEDREINIT)
  {
    LOG_CLASSINIT("RS", 2);
  }
  
  virtual PDR_RESULT initReceiver(bool bForceReinit = false)
  {
    L3G_("init: starting of initializing rs port\n");
    innerError = m_crs.initPortMOXA(port, baud);
    return innerError;
  }
  
  virtual void dropDataPackage()
  {
  }
  virtual void closeReceiver()
  {
    m_crs.close();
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
    MDD_T  md;
    
    {
      innerError = m_crs.readData((char*)&md, sizeof(MDD_T), msTimeoutDataToData, msTimeoutIndata);
      
      if (innerError != PDR_NORMAL)
      {
        if (innerError == PDR_SOCKERR_NEEDWAITREINIT)
          L1G_("Receiving from closed socket\n");
        return innerError;
      }
      memcpy(data, &md, sizeof(MDD_T));
      
      if (md.destination_address == address)
        *resultcode = md.command_code;
      else
        ;
      
      L3G_1("Header accepted. Waited datasize: %d\n", md.data_length);
      
      innerError = m_crs.readData(data + sizeof(MDD_T), md.data_length, msTimeoutIndata, msTimeoutIndata);
      
      if (innerError != PDR_NORMAL)
      {
        if (innerError == PDR_SOCKERR_NEEDWAITREINIT)
          L1G_("Receiving from closed socket\n");
        return innerError;
      }
      
      *dsize = sizeof(MDD_T) + md.data_length;
      L3G_("Data accepted.\n");
    }
    return PDR_NORMAL;
  }
};

#endif // BSMDDRECEIVERRS_H
