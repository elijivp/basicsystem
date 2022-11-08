#ifndef BSXBOXNOTIF_H
#define BSXBOXNOTIF_H

#include "bsxbox.h"
#include <QObject>

class NeventSignalRC: public QObject
{
  Q_OBJECT
public:
  void  operator()(int);
signals:
  void notif(int i2oFlags);
};

class NeventSignal: public QObject
{
  Q_OBJECT
public:
  void  operator()(int);
signals:
  void notif();
};

class NeventPool
{
  class NeventPool_impl*  pImpl;
public:
  NeventPool(int maxThreadsCount=30);
  ~NeventPool();
  void  addNevent(XBallOuter* pBall, int finishCode);
};




class XBallNotif: public QObject, public XBallInner
{
  Q_OBJECT
public:
  virtual void	innerAcquire();
  virtual void	innerRelease(int i2oFlags);
signals:
  void stateChanged(int i2oFlags);
};

#endif // BSXBOXNOTIF_H
