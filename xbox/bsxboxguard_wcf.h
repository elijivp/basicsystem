#ifndef BSXBOXGUARD_WCF_H
#define BSXBOXGUARD_WCF_H

#include <QMutex>
#include <QWaitCondition>
#include <QAtomicInt>
#include <QSemaphore>
#include <QObject>

template <int POW>
class guardfullwakecore_t
{
public:
  enum    {   SDVM = 1 << POW    };
  QMutex          mtx;
  QWaitCondition  wc;
  int             semlent_i2oFlags[SDVM];
  unsigned long   semmaster;
  unsigned long   semslave;
  int             lastid;
  guardfullwakecore_t(): semmaster(0), semslave(0), lastid(1){ for (int i=0; i<SDVM; i++) semlent_i2oFlags[i] = 0xFFFFFFFF; }
public:
//  int   waitOut()
//  { 
//    mtx.lock();	
//    while (increasers[0] == 0)  wc.wait(&mtx);
//    increasers[0] -= 1; 
//    int rslt = i2oFlags; 
//    mtx.unlock();
//    return rslt;
//  }
  int   slavesCount() const { return lastid-1; }
};


#define   GUARDF_S_MEMBERS        guardfullwakecore_t<POW>* master; \
                                  unsigned long   semslave;
                                      
#define   GUARDF_S_CONSTRUCTOR    master(pmstr), semslave(0) { master->mtx.lock(); pmstr->lastid++; master->mtx.unlock(); }


#define   GUARDF_M_IN_LOCK        guardfullwakecore_t<POW>::mtx.lock();     // grand bit for waitOut, lead bit for self
#define   GUARDF_S_IN_LOCK        master->mtx.lock();
#define   GUARDF_M_IN_UNLOCK      guardfullwakecore_t<POW>::semlent_i2oFlags[guardfullwakecore_t<POW>::semmaster % guardfullwakecore_t<POW>::SDVM] = i2oFlags; \
                                  guardfullwakecore_t<POW>::semmaster++; \
                                  guardfullwakecore_t<POW>::wc.wakeAll(); \
                                  guardfullwakecore_t<POW>::mtx.unlock();
#define   GUARDF_S_IN_UNLOCK      master->semlent_i2oFlags[master->semmaster % master->SDVM] = i2oFlags; \
                                  master->semmaster++; \
                                  master->wc.wakeAll(); \
                                  master->mtx.unlock();

#define   GUARDF_M_OUT_LOCK       guardfullwakecore_t<POW>::mtx.lock(); \
                                  while (guardfullwakecore_t<POW>::semslave == guardfullwakecore_t<POW>::semmaster) \
                                    guardfullwakecore_t<POW>::wc.wait(&(guardfullwakecore_t<POW>::mtx)); \
                                  int rslt = guardfullwakecore_t<POW>::semlent_i2oFlags[guardfullwakecore_t<POW>::semslave  % guardfullwakecore_t<POW>::SDVM]; \
                                  guardfullwakecore_t<POW>::semslave++;

#define   GUARDF_S_OUT_LOCK       master->mtx.lock(); \
                                  while (semslave == master->semmaster) \
                                    master->wc.wait(&master->mtx); \
                                  int rslt = master->semlent_i2oFlags[semslave % master->SDVM]; \
                                  semslave++;
    
#define   GUARDF_M_OUT_UNLOCK     guardfullwakecore_t<POW>::mtx.unlock();
#define   GUARDF_S_OUT_UNLOCK     master->mtx.unlock();

#define   GUARDF_OUT_RETURN       return rslt;
                            

/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int POW>
class GuardFullWake_ULUL_Master: public guardfullwakecore_t<POW>
{
public:
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDF_M_IN_LOCK GUARDF_M_IN_UNLOCK }
  int   lockOut(){  GUARDF_M_OUT_LOCK  GUARDF_M_OUT_UNLOCK  GUARDF_OUT_RETURN }
  void  unlockOut(){}  
};

template <int POW>
class GuardFullWake_ULUL_Slave
{
  GUARDF_S_MEMBERS
public:
  GuardFullWake_ULUL_Slave(guardfullwakecore_t<POW>* pmstr): GUARDF_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDF_S_IN_LOCK GUARDF_S_IN_UNLOCK  }
  int   lockOut(){  GUARDF_S_OUT_LOCK  GUARDF_S_OUT_UNLOCK GUARDF_OUT_RETURN   }
  void  unlockOut(){}
};


/**************************************************************************************************************/
/*******************  IN: lock-unlock not guarded.  Wake-only-usage            ********************************/
/*******************  OUT: lock-unlock guarded                                 ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int POW>
class GuardFullWake_ULL_Master: public guardfullwakecore_t<POW>
{
public:
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDF_M_IN_LOCK GUARDF_M_IN_UNLOCK }
  int   lockOut(){  GUARDF_M_OUT_LOCK  GUARDF_OUT_RETURN }
  void  unlockOut(){  GUARDF_M_OUT_UNLOCK  }  
};

template <int POW>
class GuardFullWake_ULL_Slave
{
  GUARDF_S_MEMBERS
public:
  GuardFullWake_ULL_Slave(guardfullwakecore_t<POW>* pmstr): GUARDF_S_CONSTRUCTOR
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ GUARDF_S_IN_LOCK GUARDF_S_IN_UNLOCK  }
  int   lockOut(){  GUARDF_S_OUT_LOCK GUARDF_OUT_RETURN   }
  void  unlockOut(){  GUARDF_S_OUT_UNLOCK  }
};


/**************************************************************************************************************/
/*******************  IN: lock-unlock guarded                                  ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int POW>
class GuardFullWake_LUL_Master: public guardfullwakecore_t<POW>
{
public:
  void  lockIn(){ GUARDF_M_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDF_M_IN_UNLOCK }
  int   lockOut(){  GUARDF_M_OUT_LOCK GUARDF_M_OUT_UNLOCK GUARDF_OUT_RETURN }
  void  unlockOut(){}  
};

template <int POW>
class GuardFullWake_LUL_Slave
{
  GUARDF_S_MEMBERS
public:
  GuardFullWake_LUL_Slave(guardfullwakecore_t<POW>* pmstr): GUARDF_S_CONSTRUCTOR
  void  lockIn(){ GUARDF_S_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDF_S_IN_UNLOCK  }
  int   lockOut(){  GUARDF_S_OUT_LOCK GUARDF_S_OUT_UNLOCK GUARDF_OUT_RETURN   }
  void  unlockOut(){}
};



/**************************************************************************************************************/
/*******************  IN: lock-unlock guarded                                  ********************************/
/*******************  OUT: lock-unlock not guarded. Wait-only-usage            ********************************/
/**************************************************************************************************************/
/**************************************************************************************************************/

template <int POW>
class GuardFullWake_LL_Master: public guardfullwakecore_t<POW>
{
public:
  void  lockIn(){ GUARDF_M_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDF_M_IN_UNLOCK }
  int   lockOut(){  GUARDF_M_OUT_LOCK  GUARDF_OUT_RETURN }
  void  unlockOut(){  GUARDF_M_OUT_UNLOCK  }  
};

template <int POW>
class GuardFullWake_LL_Slave
{
  GUARDF_S_MEMBERS
public:
  GuardFullWake_LL_Slave(guardfullwakecore_t<POW>* pmstr): GUARDF_S_CONSTRUCTOR
  void  lockIn(){ GUARDF_S_IN_LOCK }
  void  unlockIn(int i2oFlags){ GUARDF_S_IN_UNLOCK  }
  int   lockOut(){  GUARDF_S_OUT_LOCK GUARDF_OUT_RETURN   }
  void  unlockOut(){  GUARDF_S_OUT_UNLOCK  }
};



/************************************************************************************************************************************/
/************************************************************************************************************************************/


#endif //BSXBOXGUARD_WC_H_
