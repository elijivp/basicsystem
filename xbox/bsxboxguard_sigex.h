#ifndef BSXBOXGUARD_SIGEX_H
#define BSXBOXGUARD_SIGEX_H

#include "bsxboxguard_sig.h"
#include <QThread>

class SIGuardCS_Slowed: public QObject   /// Critical section
{
  Q_OBJECT
  QMutex  mtx;
  int     msdelay;
  int     i2omsg, flagToNotEmit, flagToNotEmitReplace;
public:
  SIGuardCS_Slowed(int inDelay=30, int i2oFlagToNotEmit=-1, int i2oFlagToNotEmitReplacement=0, int startResult=0): 
    msdelay(inDelay), i2omsg(startResult), flagToNotEmit(i2oFlagToNotEmit), flagToNotEmitReplace(i2oFlagToNotEmitReplacement) {}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2omsg){ this->i2omsg = i2omsg == flagToNotEmit ? flagToNotEmitReplace : i2omsg; 
                                QThread::currentThread()->msleep(msdelay);
                                mtx.unlock(); if (i2omsg != flagToNotEmit) emit unlocked(); }
  int   lockOut(){ mtx.lock(); return i2omsg; }
  void  unlockOut(){ mtx.unlock(); }
signals:
  void  unlocked();
};



#endif // BSXBOXGUARD_SIGEX_H
