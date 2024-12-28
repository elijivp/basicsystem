#ifndef BSXBOXSIGNAL_H
#define BSXBOXSIGNAL_H

#include <QObject>
#include "bsxbox_mtx.h"

class SIGuardSYNCOFF: public QObject
{
  Q_OBJECT
public:
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){ emit unlocked(); }
  void  lockOut(){}
  void  unlockOut(){}
signals:
  void  unlocked();
};

class SIGuardCS: public QObject   /// Critical section
{
  Q_OBJECT
  QMutex  mtx;
  int     flagToNotEmit;
public:
  SIGuardCS(int i2oFlagToNotEmit=-1): flagToNotEmit(i2oFlagToNotEmit){}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2omsg){ mtx.unlock(); if (i2omsg != flagToNotEmit) emit unlocked(); }
  void  lockOut(){ mtx.lock(); }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked();
};

class SIGuardSLock: public QObject   /// Critical section
{
  Q_OBJECT
  SLock  mtx;
  int    flagToNotEmit;
public:
  SIGuardSLock(int i2oFlagToNotEmit=-1): flagToNotEmit(i2oFlagToNotEmit){}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2omsg){ mtx.unlock(); if (i2omsg != flagToNotEmit) emit unlocked(); }
  void  lockOut(){ mtx.lock(); }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked();
};

class SI2GuardSYNCOFF: public QObject
{
  Q_OBJECT
public:
  void  lockIn(){ emit locked();  }
  void  unlockIn(int /*i2omsg*/){ emit unlocked(); }
  void  lockOut(){}
  void  unlockOut(){}
signals:
  void  locked();
  void  unlocked();
};

class SI2GuardCS: public QObject   /// Critical section
{
  Q_OBJECT
  QMutex  mtx;
public:
  void  lockIn(){ mtx.lock(); emit locked(); }
  void  unlockIn(int /*i2omsg*/){ mtx.unlock();  emit unlocked(); }
  void  lockOut(){ mtx.lock(); }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  locked();
  void  unlocked();
};


class SIGuardBall: public QObject
{
  Q_OBJECT
  SLock mtx;
public:
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2omsg){ mtx.unlock(); emit unlocked(i2omsg); }
  void  lockOut(){  mtx.lock(); }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked(int);
};

// 2 slots
class EVLOOPGuard: public QObject
{
  Q_OBJECT
  int     flagToNotEmit;
public:
  EVLOOPGuard(int i2oFlagToNotEmit=-1): flagToNotEmit(i2oFlagToNotEmit) {}
  void  lockIn(){}
  void  unlockIn(int i2omsg){ if (i2omsg != flagToNotEmit) emit unlocked(); }
  void  lockOut(){ }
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
//  int    i2omsg, flagToNotEmit, flagToNotEmitReplace;
//public:
//  SIGuardSLockTemp(int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0): 
//    i2omsg(0), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
//  void  lockIn(){ mtx.lock(); qDebug()<<"inMTX lock+++;"; }
//  void  unlockIn(int i2omsg){ this->i2omsg = i2omsg == flagToNotEmit ? flagToNotEmitReplace : i2omsg; 
//                                qDebug()<<"inMTX unlock---;";
//                                mtx.unlock(); if (i2omsg != flagToNotEmit) emit unlocked(); }
//  void  lockOut(){ mtx.lock(); qDebug()<<"outMTX lock>>>>;"; return i2omsg; }
//  void  unlockOut(){ qDebug()<<"outMTX lock<<<<"; mtx.unlock(); }
//signals:
//  void  unlocked();
//};




#endif // BSXBOXSIGNAL_H
