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
  int           i2oFlags;
public:
  GuardWakeSem(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; sem.release(); }
  int   lockOut(){  sem.acquire(); return this->i2oFlags; }
  void  unlockOut(){}
};


class guardwakecore_t
{
protected:
  QMutex          mtx;
  QWaitCondition  wc;
  int             i2oFlags;
  unsigned int    mastermask;
  int             lastid;
  guardwakecore_t(int startFlags=0): i2oFlags(startFlags), mastermask(0), lastid(1){}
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
#define   GUARD_M_IN_UNLOCK     this->i2oFlags = i2oFlags; \
                                mastermask = 0xFFFFFFFF; \
                                wc.wakeAll(); \
                                mtx.unlock();
#define   GUARD_S_IN_UNLOCK     master->i2oFlags = i2oFlags; \
                                master->mastermask |= maskbit; \
                                master->wc.wakeAll(); \
                                master->mtx.unlock(); \

#define   GUARD_M_OUT_LOCK      mtx.lock(); \
                                while ((mastermask & 1) == 0) \
                                  wc.wait(&mtx); \
                                mastermask &= ~1; \
                                int rslt = i2oFlags;

#define   GUARD_S_OUT_LOCK      master->mtx.lock(); \
                                while ((master->mastermask & maskbit) == 0) \
                                  master->wc.wait(&master->mtx); \
                                master->mastermask &= ~maskbit; \
                                int rslt = master->i2oFlags;
    
#define   GUARD_M_OUT_UNLOCK    mtx.unlock();
#define   GUARD_S_OUT_UNLOCK    master->mtx.unlock();

#define   GUARD_OUT_RETURN      return rslt;
                            

/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

class GuardWake_ULUL_Master: public guardwakecore_t
{
public:
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARD_M_IN_LOCK GUARD_M_IN_UNLOCK }
  int   lockOut(){  GUARD_M_OUT_LOCK  GUARD_M_OUT_UNLOCK  GUARD_OUT_RETURN }
  void  unlockOut(){}  
};

class GuardWake_ULUL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_ULUL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARD_S_IN_LOCK GUARD_S_IN_UNLOCK  }
  int   lockOut(){  GUARD_S_OUT_LOCK  GUARD_S_OUT_UNLOCK GUARD_OUT_RETURN   }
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
  void  unlockIn(int i2oFlags){ GUARD_M_IN_LOCK GUARD_M_IN_UNLOCK }
  int   lockOut(){  GUARD_M_OUT_LOCK  GUARD_OUT_RETURN }
  void  unlockOut(){  GUARD_M_OUT_UNLOCK  }  
};

class GuardWake_ULL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_ULL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARD_S_IN_LOCK GUARD_S_IN_UNLOCK  }
  int   lockOut(){  GUARD_S_OUT_LOCK GUARD_OUT_RETURN   }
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
  void  unlockIn(int i2oFlags){ GUARD_M_IN_UNLOCK }
  int   lockOut(){  GUARD_M_OUT_LOCK GUARD_M_OUT_UNLOCK GUARD_OUT_RETURN }
  void  unlockOut(){}  
};

class GuardWake_LUL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_LUL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){ GUARD_S_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARD_S_IN_UNLOCK  }
  int   lockOut(){  GUARD_S_OUT_LOCK GUARD_S_OUT_UNLOCK GUARD_OUT_RETURN   }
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
  void  unlockIn(int i2oFlags){ GUARD_M_IN_UNLOCK }
  int   lockOut(){  GUARD_M_OUT_LOCK  GUARD_OUT_RETURN }
  void  unlockOut(){  GUARD_M_OUT_UNLOCK  }  
  int   slavesCount() const { return lastid; }
};

class GuardWake_LL_Slave
{
  GUARD_S_MEMBERS
public:
  GuardWake_LL_Slave(guardwakecore_t* pmstr): GUARD_S_CONSTRUCTOR
  void  lockIn(){ GUARD_S_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARD_S_IN_UNLOCK  }
  int   lockOut(){  GUARD_S_OUT_LOCK GUARD_OUT_RETURN   }
  void  unlockOut(){  GUARD_S_OUT_UNLOCK  }
};



/************************************************************************************************************************************/
/************************************************************************************************************************************/






class GuardBackBlock
{
  QSemaphore      sem1, sem2;
  int             i2oFlags;
  bool            block;
public:
  GuardBackBlock(int startFlags=0): i2oFlags(startFlags), block(true){}
  void  lockIn(){ sem1.acquire(1); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; sem2.release(1);	}
  int   lockOut(){ if (block) sem1.release(1); sem2.acquire(1); return i2oFlags; }
//  void  unlockOut(){ if (!block) sem1.release(1); block = false; }
  void  unlockOut(){ block = false; sem1.release(1); }
};

class GuardBackBlockWMASTER
{
  QSemaphore      sem1;
  bool            semLockedByAll;
  
  QMutex          mtx;
  QWaitCondition  wc;
  int             i2oFlags;
  unsigned int    mastermask;
  int             lastid;
public:
  GuardBackBlockWMASTER(bool acquireByAll=false, int startFlags=0): semLockedByAll(acquireByAll), i2oFlags(startFlags), mastermask(0), lastid(0) {}
  void  lockIn(){ sem1.acquire(semLockedByAll? lastid : 1); }
  void  unlockIn(int i2oFlags)
  {
    mtx.lock();
    this->i2oFlags = i2oFlags; 
    mastermask = 0xFFFFFFFF;  // grand bit for waitOut
    wc.wakeAll();
    mtx.unlock();
  }
  int   lockOut(){ return i2oFlags; }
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
  int   lockOut(){
    if (master->semLockedByAll || maskbit == 1)
      master->sem1.release(1);
    master->mtx.lock();
    while ((master->mastermask & maskbit) == 0) master->wc.wait(&master->mtx);
    int rslt = master->i2oFlags; 
    master->mastermask &= ~maskbit;
    master->mtx.unlock();
    return rslt;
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

/*
class GuardWC1   /// Wait only for 1st in-Unlocking
{
  QMutex          mtx;
  QWaitCondition  wc;
  int             i2oFlags;
  bool            filled;
public:
  GuardWC1(): i2oFlags(0), filled(false){}
  void  lockIn(){ }
  void  unlockIn(int i2oFlags){ mtx.lock(); this->i2oFlags = i2oFlags; filled = true; wc.wakeAll(); mtx.unlock();	}
  int   lockOut(){  mtx.lock();	if (!filled) wc.wait(&mtx); int rslt = i2oFlags; mtx.unlock(); return rslt; }
  void  unlockOut(){ }
  
  int   waitOut(){  mtx.lock();	if (!filled) wc.wait(&mtx); int rslt = i2oFlags; mtx.unlock(); return rslt; }
};



class GuardWCCS1   /// Wait only for 1st in-Unlocking
{
  QMutex          mtx;
  QWaitCondition  wc;
  int             i2oFlags;
  bool            filled;
public:
  GuardWCCS1(): i2oFlags(0), filled(false){}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; filled = true; wc.wakeAll(); mtx.unlock();	}
  int   lockOut(){ mtx.lock();	if (!filled) wc.wait(&mtx); return i2oFlags; }
  void  unlockOut(){ mtx.unlock(); }
};

*/




// Guard for max 1 outFeeder, and max 1 notifier
//class GuardWakeN1_UL
//{
//  QMutex          mtx;
//  QWaitCondition  wc;
//  int             i2oFlags;
//  int             hasData;
//public:
//  GuardWakeN1_UL(): i2oFlags(0), hasData(0){}
//  void  lockIn(){}
//  void  unlockIn(int i2oFlags){ mtx.lock(); this->i2oFlags = i2oFlags; hasData = 3; wc.wakeAll(); mtx.unlock();	}
//  int   lockOut(){  mtx.lock();	while ((hasData & 1)==0) wc.wait(&mtx); hasData &= 2; int rslt = i2oFlags; mtx.unlock(); return rslt; }
//  void  unlockOut(){}

//  int   waitOut(){  mtx.lock();	while ((hasData & 2)==0) wc.wait(&mtx); hasData &= 1; int rslt = i2oFlags; mtx.unlock(); return rslt; }
//};

//class GuardWakeN1_L
//{
//  QMutex          mtx;
//  QWaitCondition  wc;
//  int             i2oFlags;
//  bool            hasData;
//public:
//  GuardWakeN1_L(): i2oFlags(0), hasData(false){}
//  void  lockIn(){ mtx.lock(); }
//  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; hasData = true; wc.wakeAll(); mtx.unlock();	}
//  int   lockOut(){ mtx.lock();	while (!hasData) wc.wait(&mtx); return i2oFlags; }
//  void  unlockOut(){ hasData = false; mtx.unlock(); }
//};

/*
  int   waitOut()
  { 
    mtx.lock();	
    while ((mastermask & 0x80000000) == 0) wc.wait(&mtx);
    mastermask &= 0x7FFFFFFF; 
    int rslt = i2oFlags; 
    mtx.unlock();
    return rslt;
  }
  
  int   waitOut(){ 
    mtx.lock();	
    while ((mastermask & 0x80000000) == 0) wc.wait(&mtx);
    int rslt = i2oFlags; 
    mastermask &= 0x7FFFFFFF; 
    mtx.unlock(); 
    return rslt;
  }
*/
