#ifndef BSQDPLXBASE_H
#define BSQDPLXBASE_H

#include "xchg/BSxchgResult.h"

class BSDplxBase
{
public:
  virtual ~BSDplxBase(){  close(); }
public:
  virtual PDR_RESULT      initServer(unsigned short port, int mstolisten, QObject* parent, unsigned int innersize=4096) =0;
  virtual PDR_RESULT      initClient(const char* address, int mstowait, unsigned short port, QObject* parent, unsigned int innersize=4096)=0;
//  virtual PDR_RESULT      initDirect(qintptr socketDescriptor, QObject* parent=0, int innersize=4096) =0;
  virtual void            setReadBufferSize(long innersize)=0;
  virtual bool            socketConnected() const =0;

  virtual PDR_RESULT      readData(char* buffer, unsigned long count, int msecsbeforedata=30000, int msecsindata=100)=0;
  virtual long            availableDataSize() const =0;
  virtual PDR_RESULT      writeData(const char* buffer, unsigned long count)=0;
  virtual void            close(){}
};

#endif // BSQDPLXBASE_H

