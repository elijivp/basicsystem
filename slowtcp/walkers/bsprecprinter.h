#ifndef BSPRECWALKER_H
#define BSPRECWALKER_H

#include "BSPrecRecursive.h"

class BSPrecPrinter
{
  int   idxs[4];
public:
  bool  operator()(char* ptr, unsigned int size, const PRec* prec, PRPPRECWHERE pw)
  {
    switch (pw)
    {
    case PRP_SBASE:   printSBase(idxs[PRP_SBASE]++, ptr, size); break;
    case PRP_KEY:     printKey(idxs[PRP_KEY]++, ptr, size); break;
    case PRP_UNITYPE: printUnisize(idxs[PRP_UNITYPE]++, ptr, size); break;
    case PRP_CONTENT: printData(idxs[PRP_CONTENT]++, ptr, size); break;
    }
    return false;
  }
public:
  void operator()(const PRec* prec)
  {
    for (unsigned int i=0; i<sizeof(idxs)/sizeof(int); i++)
      idxs[i] = 0;
    PRecRecursive(*this, prec);
  }
public:
  virtual void        printSBase(int idx, const void* data, unsigned int sizebytes){}
  virtual void        printKey(int idx, const void* data, unsigned int sizebytes){}
  virtual void        printUnisize(int idx, const void* data, unsigned int sizebytes){}
  virtual void        printData(int idx, const void* data, unsigned int sizebytes){}
};

#endif
