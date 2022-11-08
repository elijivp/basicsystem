#ifndef BSQTHANDLER_
#define BSQTHANDLER_

#include <QThread>
#include "waker/bswaker.h"

class BSTHandler : public QThread
{
  BSWakerEmpty  m_pDefaultWaker;
protected:
  BSWaker*  m_pWaker0CON1DIS;
public:
  BSTHandler(QObject* parent=0): QThread(parent), m_pWaker0CON1DIS(&m_pDefaultWaker){ moveToThread(this); }
  void      setWakerOnConnect(BSWaker* pwk){  m_pWaker0CON1DIS = pwk; } 
public slots:
  virtual void      terminate() = 0;
};

class BSTHandlerRUN : public BSTHandler
{
protected:
  bool      m_bFinished;
  //  bool      finished() const { return m_bFinished; }
public:
  BSTHandlerRUN(QObject* parent=0): BSTHandler(parent), m_bFinished(false){}
//  virtual void run(){     }
public slots:
  void      terminate(){  m_bFinished = true;  }
};

class BSTHandlerEXEC : public BSTHandler
{
public:
  BSTHandlerEXEC(QObject* parent=0): BSTHandler(parent){}
public slots:
//  void      terminate(){  QMetaObject::invokeMethod(this, "quit");  }
  void      terminate(){  emit this->quit(); }
};

#endif
