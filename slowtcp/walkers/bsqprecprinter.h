#ifndef BSQPRECWALKER_H
#define BSQPRECWALKER_H

#include "BSPrecPrinter.h"
#include <QDebug>

class BSPrecPrinterForm: public BSPrecPrinter
{
public:
  virtual void        printSBase(int idx, const void* data, unsigned int sizebytes){  qDebug()<<"SBase #"<<idx<<": "<<sizebytes<<"bytes";  }
  virtual void        printKey(int idx, const void* data, unsigned int sizebytes){    qDebug()<<"Key #"<<idx<<": "<<sizebytes<<"bytes"; }
  virtual void        printUnisize(int idx, const void* data, unsigned int sizebytes){    qDebug()<<"Unisize #"<<idx; }
  virtual void        printData(int idx, const void* data, unsigned int sizebytes){    qDebug()<<"Data #"<<idx<<": "<<sizebytes<<"bytes"; }
};

class BSPrecPrinterSBaseDbgString: public BSPrecPrinterForm
{
public:
  virtual void        printSBase(int idx, const void* data, unsigned int sizebytes){  qDebug()<<"SBase #"<<idx<<": "<<sizebytes<<"bytes. <"<<(const char*)data<<">";  }
};

class BSPrecPrinterSBaseDbgStrFloat: public BSPrecPrinterForm
{
public:
  virtual void        printSBase(int idx, const void* data, unsigned int sizebytes){  qDebug()<<"SBase #"<<idx<<": "<<sizebytes<<"bytes. <"<<(const char*)data<<">";  }
  virtual void        printData(int idx, const void* data, unsigned int sizebytes)
  {  
    qDebug()<<"Data #"<<idx<<": "<<sizebytes<<"bytes";
    const float* fptr = (const float*)data;
    const unsigned int fcount = sizebytes/sizeof(float);
    for (unsigned int i = 0; i<fcount; i++)
      qDebug()<<i<<": "<<fptr[i];
  }
};

#endif
