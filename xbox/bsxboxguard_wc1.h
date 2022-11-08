#ifndef BSXBOXGUARD_WC1_H
#define BSXBOXGUARD_WC1_H

#include <QMutex>
#include <QWaitCondition>
#include <QAtomicInt>
#include <QSemaphore>
#include <QObject>


template <int N>
class guardincwakecore_t
{
public:
  QMutex          mtx;
  QWaitCondition  wc;
  int             i2oFlags;
  unsigned int    increasers[1 + N];
  int             lastid;
  guardincwakecore_t(): i2oFlags(0), lastid(1)
  { for (int i=0; i<1 + N; i++) increasers[i] = 0;  }
public:
  enum 
  { 
    SLAVES = N,
    TOTAL = 1 + N
  };
  int   waitOut()
  { 
    mtx.lock();	
    while (increasers[0] == 0)  wc.wait(&mtx);
    increasers[0] -= 1; 
    int rslt = i2oFlags; 
    mtx.unlock();
    return rslt;
  }
  int   slavesCount() const { return lastid-1; }
};

#define   GUARDINC_S_MEMBERS      guardincwakecore_t<N>* master; \
                                  unsigned int      midx;
                                      
#define   GUARDINC_S_CONSTRUCTOR  master(pmstr) \
                                  {  master->mtx.lock(); midx = pmstr->lastid++; master->mtx.unlock(); }


#define   GUARDINC_M_IN_LOCK      guardincwakecore_t<N>::mtx.lock();     // grand bit for waitOut, lead bit for self
#define   GUARDINC_S_IN_LOCK      master->mtx.lock();
#define   GUARDINC_M_IN_UNLOCK    this->i2oFlags = i2oFlags; \
                                  for (int i=0; i<guardincwakecore_t<N>::TOTAL; i++) \
                                    guardincwakecore_t<N>::increasers[i]++; \
                                  guardincwakecore_t<N>::wc.wakeAll(); \
                                  guardincwakecore_t<N>::mtx.unlock();
#define   GUARDINC_S_IN_UNLOCK    master->i2oFlags = i2oFlags; \
                                  master->increasers[midx]++; \
                                  master->wc.wakeAll(); \
                                  master->mtx.unlock(); \

#define   GUARDINC_M_OUT_LOCK     guardincwakecore_t<N>::mtx.lock(); \
                                  while (guardincwakecore_t<N>::increasers[0] == 0) \
                                    guardincwakecore_t<N>::wc.wait(&(guardincwakecore_t<N>::mtx)); \
                                  guardincwakecore_t<N>::increasers[0] -= 1; \
                                  int rslt = guardincwakecore_t<N>::i2oFlags;

#define   GUARDINC_S_OUT_LOCK     master->mtx.lock(); \
                                  while (master->increasers[midx] == 0) \
                                    master->wc.wait(&master->mtx); \
                                  master->increasers[midx] -= 1; \
                                  int rslt = master->i2oFlags;
    
#define   GUARDINC_M_OUT_UNLOCK   guardincwakecore_t<N>::mtx.unlock();
#define   GUARDINC_S_OUT_UNLOCK   master->mtx.unlock();

#define   GUARDINC_OUT_RETURN     return rslt;
                            

/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int N>
class GuardIncWake_ULUL_Master: public guardincwakecore_t<N>
{
public:
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDINC_M_IN_LOCK GUARDINC_M_IN_UNLOCK }
  int   lockOut(){  GUARDINC_M_OUT_LOCK  GUARDINC_M_OUT_UNLOCK  GUARDINC_OUT_RETURN }
  void  unlockOut(){}  
};

template <int N>
class GuardIncWake_ULUL_Slave
{
  GUARDINC_S_MEMBERS
public:
  GuardIncWake_ULUL_Slave(guardincwakecore_t<N>* pmstr): GUARDINC_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDINC_S_IN_LOCK GUARDINC_S_IN_UNLOCK  }
  int   lockOut(){  GUARDINC_S_OUT_LOCK  GUARDINC_S_OUT_UNLOCK GUARDINC_OUT_RETURN   }
  void  unlockOut(){}
};


/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock guarded                                 ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int N>
class GuardIncWake_ULL_Master: public guardincwakecore_t<N>
{
public:
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDINC_M_IN_LOCK GUARDINC_M_IN_UNLOCK }
  int   lockOut(){  GUARDINC_M_OUT_LOCK  GUARDINC_OUT_RETURN }
  void  unlockOut(){  GUARDINC_M_OUT_UNLOCK  }  
};

template <int N>
class GuardIncWake_ULL_Slave
{
  GUARDINC_S_MEMBERS
public:
  GuardIncWake_ULL_Slave(guardincwakecore_t<N>* pmstr): GUARDINC_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDINC_S_IN_LOCK GUARDINC_S_IN_UNLOCK  }
  int   lockOut(){  GUARDINC_S_OUT_LOCK GUARDINC_OUT_RETURN   }
  void  unlockOut(){  GUARDINC_S_OUT_UNLOCK  }
};


/**************************************************************************************************************/
/*******************  IN: lock-unlock guarded                                  ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int N>
class GuardIncWake_LUL_Master: public guardincwakecore_t<N>
{
public:
  void  lockIn(){ GUARDINC_M_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDINC_M_IN_UNLOCK }
  int   lockOut(){  GUARDINC_M_OUT_LOCK GUARDINC_M_OUT_UNLOCK GUARDINC_OUT_RETURN }
  void  unlockOut(){}  
};

template <int N>
class GuardIncWake_LUL_Slave
{
  GUARDINC_S_MEMBERS
public:
  GuardIncWake_LUL_Slave(guardincwakecore_t<N>* pmstr): GUARDINC_S_CONSTRUCTOR
  void  lockIn(){ GUARDINC_S_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDINC_S_IN_UNLOCK  }
  int   lockOut(){  GUARDINC_S_OUT_LOCK GUARDINC_S_OUT_UNLOCK GUARDINC_OUT_RETURN   }
  void  unlockOut(){}
};



/**************************************************************************************************************/
/*******************  IN: lock-unlock guarded                                  ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int N>
class GuardIncWake_LL_Master: public guardincwakecore_t<N>
{
public:
  void  lockIn(){ GUARDINC_M_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDINC_M_IN_UNLOCK }
  int   lockOut(){  GUARDINC_M_OUT_LOCK  GUARDINC_OUT_RETURN }
  void  unlockOut(){  GUARDINC_M_OUT_UNLOCK  }  
};

template <int N>
class GuardIncWake_LL_Slave
{
  GUARDINC_S_MEMBERS
public:
  GuardIncWake_LL_Slave(guardincwakecore_t<N>* pmstr): GUARDINC_S_CONSTRUCTOR
  void  lockIn(){ GUARDINC_S_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDINC_S_IN_UNLOCK  }
  int   lockOut(){  GUARDINC_S_OUT_LOCK GUARDINC_OUT_RETURN   }
  void  unlockOut(){  GUARDINC_S_OUT_UNLOCK  }
};

#endif
