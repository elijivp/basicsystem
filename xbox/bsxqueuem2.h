#ifndef BSXQUEUEM2_H
#define BSXQUEUEM2_H

#include "bsxbox.h"

struct suphead_t
{
  unsigned int    count;
  char*           ptrbase;
  char*           ptrlast;
  struct supfield_t
  {
    char*         ptr;
    unsigned int  size;
    XRet          ret;
  }               records[];
};

//#include <QDebug>

//inline suphead_t*    deep_copy(const suphead_t* sh)
//{
//  size_t total = sh->ptrlast - (const char*)sh;
//  qDebug()<<"Deep copying for size"<<total; 
//  suphead_t* result = (suphead_t*)new char[total];
//  memcpy(result, sh, total);
//  return result;
//}

//inline void          deep_destroy(suphead_t* sh)
//{
//  delete [](char*)sh;
//}



template <class Guard, int MAXRECORDS=64>
class XQueue1M2: public XBox
{
  Guard         m_guard;
public:
  struct        suphead_t
  {
    unsigned int    count_push;
    unsigned int    count_pop;
    char*           ptrbase;
    char*           ptrlast;
    struct supfield_t
    {
      char*         ptr;
      unsigned int  size;
      XRet          ret;
    }               records[MAXRECORDS];
  };
private:
  suphead_t*        m_sh;
  size_t            m_limit;
  XRet::ctrtype_t   m_icounter;
  bool              m_clearassert;
  void    _postfill(int i2omsg, size_t size)
  {
    m_sh->records[m_sh->count_push].ptr = m_sh->ptrlast;
    m_sh->records[m_sh->count_push].size = size;
    m_sh->records[m_sh->count_push].ret.i2omsg = i2omsg;
    m_sh->records[m_sh->count_push].ret.icounter = ++m_icounter;
    m_sh->count_push++;
    Q_ASSERT(m_sh->count_push <= MAXRECORDS);
    m_sh->ptrlast += size;
  }
public:
  XQueue1M2(char* superbuffer, size_t limit, bool doclearassert=true): 
        m_sh((suphead_t*)superbuffer), m_limit(limit), m_icounter(0), m_clearassert(doclearassert)
  {
    m_sh->count_push = 0;
    m_sh->count_pop = 0;
    m_sh->ptrbase = superbuffer + sizeof(suphead_t);
    m_sh->ptrlast = m_sh->ptrbase;
  }
  const Guard&  guard() const { return m_guard; }
  Guard&        guard() { return m_guard; }
public:
  virtual void	innerGetMemory(char** pbuffer)
  {
//    qDebug()<<"F21";
    m_guard.lockIn();
    *pbuffer = m_sh->ptrlast;
//    qDebug()<<"F22";
  }
  virtual void	innerToOuter(int i2omsg, unsigned int sz=0)
  {
//    qDebug()<<"F31";
    _postfill(i2omsg, sz);
    m_guard.unlockIn(i2omsg);
//    qDebug()<<"F32";
  }
  virtual XRet	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    if (m_sh->count_pop >= m_sh->count_push)
    {
      *pbuffer = nullptr;
      return XRet(0,0);
    }
    *pbuffer = m_sh->records[m_sh->count_pop].ptr;
    return m_sh->records[m_sh->count_pop].ret;
  }
  virtual void	outerReleaseMemory()
  {
    m_sh->count_pop += 1;
    if (m_sh->count_pop >= m_sh->count_push)
    {
      m_sh->count_pop = 0;
      m_sh->count_push = 0;
      m_sh->ptrlast = m_sh->ptrbase;
    }
    m_guard.unlockOut();
  }
public:
  virtual void	innerAcquire()
  { 
//    qDebug()<<"51";  
    m_guard.lockIn(); 
//    qDebug()<<"52"; 
  }
  virtual void	innerRelease(int i2omsg)
  {  
//    qDebug()<<"61";  
    _postfill(i2omsg, 0); 
    m_guard.unlockIn(i2omsg); 
//    qDebug()<<"62"; 
  }
  virtual XRet  outerAcquire()
  {
    m_guard.lockOut();
    if (m_sh->count_pop >= m_sh->count_push)
      return XRet(0,0);
    return m_sh->records[m_sh->count_pop].ret;
  }
  virtual void	outerRelease(){ outerReleaseMemory(); }
};

#endif // BSXQUEUEM2_H
