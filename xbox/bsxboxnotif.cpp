#include "bsxboxnotif.h"

#include <QThreadPool>
#include <QVector>

void NeventSignalRC::operator()(int i2omsg)
{
  emit notif(i2omsg);
}

void NeventSignal::operator()(int i2omsg)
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
      XRet ret = pBO->outerAcquire();
      pBO->outerRelease();
      if (ret.i2omsg == finish)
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

void XBallNotif::innerRelease(int i2omsg)
{
  emit stateChanged(i2omsg);
}
