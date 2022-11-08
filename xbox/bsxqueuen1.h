#ifndef BSXQUEUEN1_H
#define BSXQUEUEN1_H

#include "bsxbox.h"

template <int MAXRECORDS=64>
class XQueueN1: public XBox
{
  int         m_i2oFlags;
  QSemaphore  m_sem_pushed;
  QSemaphore  m_sem_poped;
  void*       m_buffer;
  size_t      m_maxmessagesize;
  ptrdiff_t   m_redline;
private:
  QMutex      m_pdlock_inners;
  SLock       m_pdlock_i2o;
  ptrdiff_t   m_pdtable[MAXRECORDS];
  ptrdiff_t   m_pdmover;
  int         m_pdcount;
public:
  XQueueN1(size_t biggestmessage): m_i2oFlags(0), m_maxmessagesize(biggestmessage), m_pdmover(0), m_pdcount(0)
  {
    size_t total = m_maxmessagesize*MAXRECORDS;
    m_buffer = new char[total];
    m_redline = total - m_maxmessagesize;
  }
  ~XQueueN1(){  delete []m_buffer; }
public:
  virtual void	innerGetMemory(char** pbuffer)
  {
    m_pdlock_inners.lock();
    
    while (m_pdcount == MAXRECORDS)
    {
//      qDebug()<<"XQueueN1 FULL!!!";
      m_sem_poped.acquire(1);
    }
    
    if (m_pdcount > 0)
    {
      while (true)
      {
        ptrdiff_t dist = m_pdtable[0] - m_pdmover;
        if (dist < 0)
          break;/// good. we have reserv everytime
        if ((size_t)dist >= m_maxmessagesize)
          break;
//        qDebug()<<"XQueueN1 NO SPACE!!!";
        m_sem_poped.acquire(1);
      }
    }
    *pbuffer = (char*)m_buffer + m_pdmover;
  }
  virtual void	innerToOuter(int i2oFlags, unsigned int preparedSize=0)
  {  
    m_pdlock_i2o.lock();
      m_i2oFlags = i2oFlags;
      m_pdtable[m_pdcount++] = m_pdmover;
    m_pdlock_i2o.unlock();
    
    m_pdmover += preparedSize == 0? m_maxmessagesize : preparedSize;
    if (m_pdmover > m_redline)
      m_pdmover = 0;
    m_pdlock_inners.unlock();
    
    m_sem_pushed.release();
  }
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)
      m_sem_pushed.acquire();
    
    m_pdlock_i2o.lock();
      *pbuffer = (char*)m_buffer + m_pdtable[0];
      int rslt = m_i2oFlags;
    m_pdlock_i2o.unlock();
    
    return rslt;
  }
  virtual void	outerReleaseMemory()
  {
    m_pdlock_i2o.lock();
      for (int i=1; i<m_pdcount; i++)
        m_pdtable[i-1] = m_pdtable[i];
      if (m_pdcount)
        m_pdcount--;
    m_pdlock_i2o.unlock();
    
    m_sem_poped.release();
  }
public:
  virtual void	innerAcquire(){}  // no need to m_sem_poped.acquire();
  virtual void	innerRelease(int i2oFlags){ m_i2oFlags = i2oFlags; m_sem_pushed.release(); }
  virtual int   outerAcquire(){ m_sem_pushed.acquire(); return m_i2oFlags; }
  virtual void	outerRelease(){} // no need t om_sem_poped.release();
};





//template <int MAXBUFLEN>
//struct XChgstruct_t
//{
//  int   count;
//  int   offset;
//  char  data[MAXBUFLEN];
//  XChgstruct_t(): count(0), offset(0) {}
//  char*   mem(){ return (char*)data + offset; }
//  void    store(size_t size){ offset += size; count++; }
//};

//template <class Guard, class XCHGSTRUCT>
//class XQueueN2: public XBBI, public XBallOuter
//{
//  Guard         m_guard;
//  XCHGSTRUCT&   m_xcs;
//  size_t        m_undefsize;
//public:
//  XQueueN2(XCHGSTRUCT& xcs, size_t undefsize): m_xcs(xcs), m_undefsize(undefsize){}
//  const Guard&  guard() const { return m_guard; }
//  Guard&        guard() { return m_guard; }
//public:
//  virtual void	innerGetMemory(char** pbuffer){ m_guard.lockIn(); *pbuffer = m_xcs.mem(); }
//  virtual void	innerToOuter(int i2oFlags, unsigned int sz=0){ if (sz == 0) sz = m_undefsize; m_xcs.store(sz); m_guard.unlockIn(i2oFlags); }
//public:
//  virtual void	innerAcquire(){ m_guard.lockIn(); }
//  virtual void	innerRelease(int i2oFlags){ m_guard.unlockIn(i2oFlags); }
//  virtual int   outerAcquire(){ return m_guard.lockOut(); }
//  virtual void	outerRelease(){ m_guard.unlockOut(); }
//};


template <class Guard, int MAXRECORDS=64>
class _XQueue1M1_: public XBox
{
  Guard         m_guard;
  int           m_count;
protected:
  char*         m_inext;
  char*         m_oactive;
  char*         m_iset[MAXRECORDS];
public:
  _XQueue1M1_(): m_count(0) { }
  const Guard&  guard() const { return m_guard; }
  Guard&        guard() { return m_guard; }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = m_inext; }
  virtual void	innerToOuter(int i2oFlags, unsigned int sz=0)
  {
    m_guard.lockIn();
    char* tmp = m_iset[m_count];
    m_iset[m_count++] = m_inext;
    m_inext = tmp;
    Q_ASSERT(m_count < MAXRECORDS);
    m_guard.unlockIn(i2oFlags);
  }
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    int rslt=0;
    if (!wasPreaquired)
      rslt = m_guard.lockOut();
    char* tmp = m_iset[0];
    for (int i=1; i<m_count; i++)
      m_iset[i-1] = m_iset[i];
    m_iset[--m_count] = m_oactive;
    m_oactive = tmp;
    m_guard.unlockOut();
    Q_ASSERT(m_count >= 0);
    *pbuffer = m_oactive;
    return rslt;
  }
  virtual void	outerReleaseMemory()
  {
  }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ m_guard.lockIn(); m_guard.unlockIn(i2oFlags); }
  virtual int   outerAcquire(){ int result = m_guard.lockOut(); m_guard.unlockOut(); return result; }
  virtual void	outerRelease(){}
};


template <class Guard, int MAXRECORDS=64>
class XQueue1M1_Dynamic: public _XQueue1M1_<Guard, MAXRECORDS>
{
public:
  XQueue1M1_Dynamic(size_t maxsize)
  { 
    _XQueue1M1_<Guard, MAXRECORDS>::m_oactive = new char[maxsize];
    for (int i=0; i<MAXRECORDS; i++)  _XQueue1M1_<Guard, MAXRECORDS>::m_iset[i] = new char[maxsize]; 
    _XQueue1M1_<Guard, MAXRECORDS>::m_inext = new char[maxsize]; 
  }
  ~XQueue1M1_Dynamic()
  {
    delete []_XQueue1M1_<Guard, MAXRECORDS>::m_oactive;
    for (int i=0; i<MAXRECORDS; i++)  delete []_XQueue1M1_<Guard, MAXRECORDS>::m_iset[i];
    delete []_XQueue1M1_<Guard, MAXRECORDS>::m_inext;
  }
};

template <class Guard, int MAXRECSIZE, int MAXRECORDS=64>
class XQueue1M1_Static: public _XQueue1M1_<Guard, MAXRECORDS>
{
  char          m_memory[MAXRECORDS+2][MAXRECSIZE];
public:
  XQueue1M1_Static()
  { 
    _XQueue1M1_<Guard, MAXRECORDS>::m_oactive = m_memory[MAXRECORDS];
    for (int i=0; i<MAXRECORDS; i++)  _XQueue1M1_<Guard, MAXRECORDS>::m_iset[i] = m_memory[i]; 
    _XQueue1M1_<Guard, MAXRECORDS>::m_inext = m_memory[MAXRECORDS+1]; 
  }
};

#endif // BSXQUEUEN1_H
