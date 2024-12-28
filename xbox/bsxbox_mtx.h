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


template <class MTX=SLock>
class GuardCS   /// Critical section
{
  MTX     mtx;
public:
  void  lockIn(){ mtx.lock(); }
  void  unlockIn(int /*i2omsg*/){ mtx.unlock(); }
  void  lockOut(){ mtx.lock(); }
  void  unlockOut(){ mtx.unlock(); }
};

#endif

#endif // BSXBOX_MTX_H
