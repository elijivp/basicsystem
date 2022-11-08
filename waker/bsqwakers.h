#ifndef BSQWAKER_H
#define BSQWAKER_H

#include "BSWaker.h"

#include <QObject>
class BSWakerSignal: public QObject, public BSWaker
{
  Q_OBJECT
public:
  virtual bool    wait(int ms, int* pcode) {  return false; }
  virtual void    wake(int code, int count=1){     for (int i=0; i<count; i++)    emit sigwake(code);    }    
signals:
  void    sigwake(int code);
public slots:
  void    slotwake()
  {
    wake(0);
  }
};

class BSWakerShort: public QObject, public BSWaker
{
  Q_OBJECT
public:
  virtual bool    wait(int ms, int* pcode){ return false; }
  virtual void    wake(int code, int count=1){     for (int i=0; i<count; i++)    emit sigwake();    }
signals:
  void    sigwake();
public slots:
  void    slotwake()
  {
    wake(0);
  }
};

class BSWakerOnOff: public QObject, public BSWaker
{
  Q_OBJECT
public:
  virtual bool    wait(int ms, int* pcode){ return false; }
  virtual void    wake(int code, int count=1){     for (int i=0; i<count; i++) if (code == 0) emit sigon(); else emit sigoff();    }
signals:
  void    sigon();
  void    sigoff();
public slots:
  void    slotwake()
  {
    wake(0);
  }
};

#include <QWaitCondition>
#include <QMutex>
class BSWakerCond: public BSWaker
{
private:
  QMutex			m_gmtx;
  QWaitCondition	m_gwc;
  int             m_unlocked;
  int             m_code;
public:
  BSWakerCond():BSWaker(), m_unlocked(0), m_code(0){}
  virtual bool    wait(int ms, int* pcode)
  {
    bool result = true;
    m_gmtx.lock();
    if (m_unlocked == 0)
      result = m_gwc.wait(&m_gmtx, ms);
    if (result)
    {
      m_unlocked = 0;
      if (pcode)
        *pcode = m_code;
    }
    m_gmtx.unlock();
    return result;
  }
  virtual void    wake(int code, int count=1)
  {
    m_gmtx.lock();
    m_unlocked = count;
    m_code = code;
    m_gwc.wakeAll();
    m_gmtx.unlock();
  }
};

class BSWakerSigcond: public QObject, public BSWakerCond
{
    Q_OBJECT
public slots:
    void slotwake()
    {
      wake(0);
    }
};

#include <QSemaphore>
class BSWakerSem: public BSWaker
{
private:
  QSemaphore		m_sem;
  int m_code;
public:
  BSWakerSem():BSWaker(){}
  virtual bool    wait(int ms, int* pcode)
  {
    bool result = m_sem.tryAcquire(1, ms);
    if (result && pcode)
      *pcode = m_code;
    return result;
  }
  virtual void    wake(int code, int count=1)
  {     
    m_code = code;
    m_sem.release(count);
  }    
};

class BSWakerSlot: public QObject, public BSWakerCond
{
  Q_OBJECT
public:
public slots:
  void    slotwake()
  {
    wake(0);
  }
};
#endif // BSWAKER_H
