#ifndef BSXBOXSIGNAL_H
#define BSXBOXSIGNAL_H

#include <QObject>
#include "bsxbox_mtx.h"

class SIGuardSYNCOFF: public QObject
{
  Q_OBJECT
  int   i2oFlags;
public:
  SIGuardSYNCOFF(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags;  emit unlocked(); }
  int   lockOut(){  return i2oFlags;  }
  void  unlockOut(){}
signals:
  void  unlocked();
};

class SIGuardCS: public QObject   /// Critical section
{
  Q_OBJECT
  QMutex  mtx;
  int     i2oFlags, flagToNotEmit, flagToNotEmitReplace;
public:
  SIGuardCS(int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0, int startFlags=0): 
    i2oFlags(startFlags), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags == flagToNotEmit ? flagToNotEmitReplace : i2oFlags; 
                                mtx.unlock(); if (i2oFlags != flagToNotEmit) emit unlocked(); }
  int   lockOut(){ mtx.lock(); return i2oFlags; }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked();
};

class SIGuardSLock: public QObject   /// Critical section
{
  Q_OBJECT
  SLock  mtx;
  int    i2oFlags, flagToNotEmit, flagToNotEmitReplace;
public:
  SIGuardSLock(int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0, int startFlags=0): 
    i2oFlags(startFlags), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags == flagToNotEmit ? flagToNotEmitReplace : i2oFlags; 
                                mtx.unlock(); if (i2oFlags != flagToNotEmit) emit unlocked(); }
  int   lockOut(){ mtx.lock(); return i2oFlags; }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked();
};

class SIGuardSLockN1: public QObject
{
  Q_OBJECT
  SLock  mtx;
  int    i2oFlags, flagToNotEmit, flagToNotEmitReplace;
public:
  SIGuardSLockN1(int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0, int startFlags=0): 
    i2oFlags(startFlags), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags == flagToNotEmit ? flagToNotEmitReplace : i2oFlags; 
                                mtx.unlock(); if (i2oFlags != flagToNotEmit) emit unlocked(); }
  int   lockOut(){ mtx.lock(); return i2oFlags; mtx.unlock(); }
  void  unlockOut(){ }
signals:
  void  unlocked();
};


class SI2GuardSYNCOFF: public QObject
{
  Q_OBJECT
  int   i2oFlags;
public:
  SI2GuardSYNCOFF(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){ emit locked();  }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags;  emit unlocked(); }
  int   lockOut(){  return i2oFlags;  }
  void  unlockOut(){}
signals:
  void  locked();
  void  unlocked();
};

class SI2GuardCS: public QObject   /// Critical section
{
  Q_OBJECT
  QMutex  mtx;
  int     i2oFlags;
public:
  SI2GuardCS(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){ mtx.lock(); emit locked(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; mtx.unlock();  emit unlocked(); }
  int   lockOut(){ mtx.lock(); return i2oFlags; }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  locked();
  void  unlocked();
};


class SIGuardBall: public QObject
{
  Q_OBJECT
  SLock mtx;
  int   i2oFlags;
public:
  SIGuardBall(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags;  mtx.unlock(); emit unlocked(i2oFlags); }
  int   lockOut(){  mtx.lock(); return i2oFlags;  }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked(int);
};

// 2 slots
class EVLOOPGuard: public QObject
{
  Q_OBJECT
  int     i2oFlags, flagToNotEmit, flagToNotEmitReplace;
public:
  EVLOOPGuard(int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0):
    i2oFlags(0), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ if (i2oFlags == flagToNotEmit) this->i2oFlags = flagToNotEmitReplace;
                                else { this->i2oFlags = i2oFlags; emit unlocked(); } }
  int   lockOut(){  return i2oFlags;  }
  void  unlockOut(){  emit unlockedOut(); }
signals:
  void  unlocked();
  void  unlockedOut();
};


//#include <QDebug>

//class SIGuardSLockTemp: public QObject   /// Critical section
//{
//  Q_OBJECT
//  SLock  mtx;
//  int    i2oFlags, flagToNotEmit, flagToNotEmitReplace;
//public:
//  SIGuardSLockTemp(int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0): 
//    i2oFlags(0), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
//  void  lockIn(){ mtx.lock(); qDebug()<<"inMTX lock+++;"; }
//  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags == flagToNotEmit ? flagToNotEmitReplace : i2oFlags; 
//                                qDebug()<<"inMTX unlock---;";
//                                mtx.unlock(); if (i2oFlags != flagToNotEmit) emit unlocked(); }
//  int   lockOut(){ mtx.lock(); qDebug()<<"outMTX lock>>>>;"; return i2oFlags; }
//  void  unlockOut(){ qDebug()<<"outMTX lock<<<<"; mtx.unlock(); }
//signals:
//  void  unlocked();
//};




#endif // BSXBOXSIGNAL_H
