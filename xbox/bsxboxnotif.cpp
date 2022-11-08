#include "bsxboxnotif.h"

#include <QThreadPool>
#include <QVector>

void NeventSignalRC::operator()(int i2oFlags)
{
  emit notif(i2oFlags);
}

void NeventSignal::operator()(int i2oFlags)
{
  emit notif();
}


class NeventPool_impl
{
public:
  QThreadPool       tp;
//  QVector<XBox*>    events;
};

class NeventRunnable: public QRunnable
{
  XBallOuter*   pBO;
  int           finish;
public:
  NeventRunnable(XBallOuter* pbox, int finishCode): pBO(pbox), finish(finishCode){}
protected:
  virtual void run()
  {
    while (true)
    {
      int retcode = pBO->outerAcquire();
      pBO->outerRelease();
      if (retcode == finish)
        break;
    }
  }
};

NeventPool::NeventPool(int maxThreadsCount)
{
  pImpl = new NeventPool_impl;
  pImpl->tp.setExpiryTimeout(-1);
  pImpl->tp.setMaxThreadCount(maxThreadsCount);
//  qDebug()<<pImpl->tp.activeThreadCount()<<pImpl->tp.maxThreadCount();
}

NeventPool::~NeventPool()
{
  delete pImpl;
}

void NeventPool::addNevent(XBallOuter* pBall, int finishCode)
{
  pImpl->tp.start(new NeventRunnable(pBall, finishCode));
}




void XBallNotif::innerAcquire()
{
}

void XBallNotif::innerRelease(int i2oFlags)
{
  stateChanged(i2oFlags);
}
