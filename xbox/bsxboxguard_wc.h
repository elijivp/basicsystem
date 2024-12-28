#ifndef BSXBOXGUARD_WC_H_
#define BSXBOXGUARD_WC_H_

#include <QMutex>
#include <QWaitCondition>
#include <QAtomicInt>
#include <QSemaphore>
#include <QObject>



class GuardWakeSem
{
protected:
  QSemaphore    sem;
public:
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){ sem.release(); }
  void  lockOut(){  sem.acquire(); }
  void  unlockOut(){}
};


class guardwakecore_t
{
protected:
  QMutex          mtx;
  QWaitCondition  wc;
  unsigned int    mastermask;
  int             lastid;
  guardwakecore_t(): mastermask(0), lastid(1){}
  friend class GuardWake_ULUL_Slave;
  friend class GuardWake_ULL_Slave;
  friend class GuardWake_LUL_Slave;
  friend class GuardWake_LL_Slave;
public:
  int   slavesCount() const { return lastid-1; }
};


#define   GUARD_S_MEMBERS       guardwakecore_t*        master; \
                                unsigned int  maskbit;
                                      
#define   GUARD_S_CONSTRUCTOR   master(pmstr) \
                                {  master->mtx.lock(); maskbit = 1 << (pmstr->lastid++); master->mtx.unlock(); }


#define   GUARD_M_IN_LOCK       mtx.lock();
#define   GUARD_S_IN_LOCK       master->mtx.lock();
#define   GUARD_M_IN_UNLOCK     mastermask = 0xFFFFFFFF; \
                                wc.wakeAll(); \
                                mtx.unlock();
#define   GUARD_S_IN_UNLOCK     master->mastermask |= maskbit; \
                                master->wc.wakeAll(); \
                                master->mtx.unlock(); \

#define   GUARD_M_OUT_LOCK      mtx.lock(); \
                                while ((mastermask & 1) == 0) \
                                  wc.wait(&mtx); \
                                mastermask &= ~1;

#define   GUARD_S_OUT_LOCK      master->mtx.lock(); \
                                while ((master->mastermask & maskbit) == 0) \
                                  master->wc.wait(&master->mtx); \
                                master->mastermask &= ~maskbit;
    
#define   GUARD_M_OUT_UNLOCK    mtx.unlock();
#define   GUARD_S_OUT_UNLOCK    master->mtx.unlock();


/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

class GuardWake_ULUL_Master: public guardwakecore_t
{
public:
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){ GUARD_M_IN_LOCK GUARD_M_IN_UNLOCK }
  void  lockOut(){  GUARD_M_OUT_LOCK  GUARD_M_OUT_UNLOCK  }
  void  unlockOut(){}  
};

class GuardWake_ULUL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_ULUL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){ GUARD_S_IN_LOCK GUARD_S_IN_UNLOCK  }
  void  lockOut(){  GUARD_S_OUT_LOCK  GUARD_S_OUT_UNLOCK   }
  void  unlockOut(){}
};


/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock guarded                                 ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/


class GuardWake_ULL_Master: public guardwakecore_t
{
public:
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){ GUARD_M_IN_LOCK GUARD_M_IN_UNLOCK }
  void  lockOut(){  GUARD_M_OUT_LOCK  }
  void  unlockOut(){  GUARD_M_OUT_UNLOCK  }  
};

class GuardWake_ULL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_ULL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){ GUARD_S_IN_LOCK GUARD_S_IN_UNLOCK  }
  void  lockOut(){  GUARD_S_OUT_LOCK   }
  void  unlockOut(){  GUARD_S_OUT_UNLOCK  }
};


/**************************************************************************************************************/
/*******************  IN: lock-unlock guarded                                  ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/


class GuardWake_LUL_Master: public guardwakecore_t
{
public:
  void  lockIn(){ GUARD_M_IN_LOCK }
  void  unlockIn(int /*i2omsg*/){ GUARD_M_IN_UNLOCK }
  void  lockOut(){  GUARD_M_OUT_LOCK GUARD_M_OUT_UNLOCK }
  void  unlockOut(){}  
};

class GuardWake_LUL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_LUL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){ GUARD_S_IN_LOCK }
  void  unlockIn(int /*i2omsg*/){ GUARD_S_IN_UNLOCK  }
  void  lockOut(){  GUARD_S_OUT_LOCK GUARD_S_OUT_UNLOCK   }
  void  unlockOut(){}
};



/**************************************************************************************************************/
/*******************  IN: lock-unlock guarded                                  ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/


class GuardWake_LL_Master: public guardwakecore_t
{
public:
  void  lockIn(){ GUARD_M_IN_LOCK }
  void  unlockIn(int /*i2omsg*/){ GUARD_M_IN_UNLOCK }
  void  lockOut(){  GUARD_M_OUT_LOCK  }
  void  unlockOut(){  GUARD_M_OUT_UNLOCK  }  
  int   slavesCount() const { return lastid; }
};

class GuardWake_LL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_LL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){ GUARD_S_IN_LOCK }
  void  unlockIn(int /*i2omsg*/){ GUARD_S_IN_UNLOCK  }
  void  lockOut(){  GUARD_S_OUT_LOCK   }
  void  unlockOut(){  GUARD_S_OUT_UNLOCK  }
};



/************************************************************************************************************************************/
/************************************************************************************************************************************/


class GuardBackBlock
{
  QSemaphore      sem1, sem2;
  bool            block;
public:
  GuardBackBlock(): block(true){}
  void  lockIn(){ sem1.acquire(1); }
  void  unlockIn(int /*i2omsg*/){ sem2.release(1);	}
  void  lockOut(){ if (block) sem1.release(1); sem2.acquire(1); }
//  void  unlockOut(){ if (!block) sem1.release(1); block = false; }
  void  unlockOut(){ block = false; sem1.release(1); }
};

class GuardBackBlockWMASTER
{
  QSemaphore      sem1;
  bool            semLockedByAll;
  
  QMutex          mtx;
  QWaitCondition  wc;
  unsigned int    mastermask;
  int             lastid;
public:
  GuardBackBlockWMASTER(bool acquireByAll=false): semLockedByAll(acquireByAll), mastermask(0), lastid(0) {}
  void  lockIn(){ sem1.acquire(semLockedByAll? lastid : 1); }
  void  unlockIn(int /*i2omsg*/)
  {
    mtx.lock();
    mastermask = 0xFFFFFFFF;  // grand bit for waitOut
    wc.wakeAll();
    mtx.unlock();
  }
  void  lockOut(){}
  void  unlockOut(){}
  friend class GuardBackBlockWSLAVE;
  int   slavesCount() const { return lastid; }
};

class GuardBackBlockWSLAVE
{
  GuardBackBlockWMASTER* master;
  unsigned int  maskbit;
public:
  GuardBackBlockWSLAVE(GuardBackBlockWMASTER* pmstr): master(pmstr)
  {
    master->mtx.lock();
    maskbit = 1 << (pmstr->lastid++);
    master->mtx.unlock();
  }
  void  lockIn(){}
  void  unlockIn(int){}
  void  lockOut(){
    if (master->semLockedByAll || maskbit == 1)
      master->sem1.release(1);
    master->mtx.lock();
    while ((master->mastermask & maskbit) == 0) master->wc.wait(&master->mtx);
    master->mastermask &= ~maskbit;
    master->mtx.unlock();
  }
  void  unlockOut(){}
};

//class GuardBackBlockWC
//{
//  QSemaphore      sem;
//  QMutex          mtx;
//  QWaitCondition  wc;
//  bool            block, filled;
//public:
//  GuardBackBlockWC(bool _filled=false): block(true), filled(_filled) {}
//  void  lockIn(){ sem.acquire(1); }
//  void  failureIn(){ mtx.lock(); wc.wakeAll(); mtx.unlock(); }
//  void  unlockIn(){ mtx.lock(); wc.wakeAll(); mtx.unlock();	}
//  void  lockOut(){ if (block) sem.release(1); mtx.lock();	if (!filled) wc.wait(&mtx); }
//  void  unlockOut(){ if (!block) sem.release(1); block = false; }
//};


#endif //BSXBOXGUARD_WC_H_

