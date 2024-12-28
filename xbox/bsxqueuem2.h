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

inline suphead_t*    deep_copy(const suphead_t* sh)
{
  size_t total = sh->ptrlast - (const char*)sh;
  suphead_t* result = (suphead_t*)new char[total];
  memcpy(result, sh, total);
  return result;
}

inline void          deep_destroy(suphead_t* sh)
{
  delete [](char*)sh;
}


template <class Guard, int MAXRECORDS=64>
class XQueue1M2: public XBox
{
  Guard         m_guard;
public:
  struct        suphead_t
  {
    unsigned int    count;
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
    m_sh->records[m_sh->count].ptr = m_sh->ptrlast;
    m_sh->records[m_sh->count].size = size;
    m_sh->records[m_sh->count].ret.i2omsg = i2omsg;
    m_sh->records[m_sh->count].ret.icounter = ++m_icounter;
    m_sh->count++;
    Q_ASSERT(m_sh->count <= MAXRECORDS);
    m_sh->ptrlast += size;
  }
public:
  XQueue1M2(char* superbuffer, size_t limit, bool doclearassert=true): 
        m_sh((suphead_t*)superbuffer), m_limit(limit), m_icounter(0), m_clearassert(doclearassert)
  {
    m_sh->count = 0;
    m_sh->ptrbase = superbuffer + sizeof(suphead_t);
    m_sh->ptrlast = m_sh->ptrbase;
  }
  const Guard&  guard() const { return m_guard; }
  Guard&        guard() { return m_guard; }
public:
  virtual void	innerGetMemory(char** pbuffer)
  {
    m_guard.lockIn();
    *pbuffer = m_sh->ptrlast;
  }
  virtual void	innerToOuter(int i2omsg, unsigned int sz=0)
  {
    _postfill(i2omsg, sz);
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_sh;
    if (m_sh->count == 0)
      return XRet(0,0);
    return m_sh->records[m_sh->count-1].ret;
  }
  virtual void	outerReleaseMemory()
  {
    m_sh->count = 0;  //??|/aswDasgfasgljslg
    if (m_clearassert)
      Q_ASSERT(m_sh->count == 0);
    m_guard.unlockOut();
  }
public:
  virtual void	innerAcquire(){  m_guard.lockIn(); }
  virtual void	innerRelease(int i2omsg){  _postfill(i2omsg, 0); m_guard.unlockIn(i2omsg); }
  virtual XRet  outerAcquire()
  {
    m_guard.lockOut();
    if (m_sh->count == 0)
      return XRet(0,0);
    return m_sh->records[m_sh->count-1].ret;
  }
  virtual void	outerRelease()
  {
    m_sh->count = 0;  //??|/aswDasgfasgljslg
    if (m_clearassert)
      Q_ASSERT(m_sh->count == 0);
    m_guard.unlockOut();
  }
};

#endif // BSXQUEUEM2_H
