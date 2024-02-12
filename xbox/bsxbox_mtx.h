#ifndef BSXBOX_MTX_H
#define BSXBOX_MTX_H

#ifdef QT_USE

#include <QMutex>
#include <QWaitCondition>
#include <QAtomicInt>
#include <QSemaphore>

class SLock
{
  QAtomicInt  ilk;
public:
  void  lock(){ while (ilk.testAndSetAcquire(0, 1) == false)  ;  }
//  void  unlock(){ ilk.store(0); }
  void  unlock(){ ilk.testAndSetRelease(1, 0); }
};


template <class MTX=QMutex>
class GuardCS   /// Critical section
{
  MTX     mtx;
  int     i2oFlags;
public:
  GuardCS(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; mtx.unlock(); }
  int   lockOut(){ mtx.lock(); return i2oFlags; }
  void  unlockOut(){ mtx.unlock(); }
};

#endif

#endif // BSXBOX_MTX_H
