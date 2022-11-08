///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// 
/// Triplet:            Process Controller + Memory Controller + Lock&Wake Controller
/// BasicSys:           XStarter/XMiddler  +  XBox (Memory&Guards)
/// 
/// XStarter part:
/// XBox'typed Settings, threadsafe (by guard), can unlock process, can reloop, finish, transfer codes by Traits classes
/// 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef STARTER_H
#define STARTER_H

#include "../xbox/bsxbox.h"
#include "bsxtraits.h"

class XStarSetsFace
{
public:
  virtual ~XStarSetsFace(){}
  virtual void  wakeStart()=0;
  virtual void  wakeStop()=0;
  virtual void  wakeFinish()=0;
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
/// 
///  1. Starter without settings


///////////
///////////
/// 
///  1.1. Starter with XBall for start


template <class I2OTraits=I2OTraitsXCC<1,2>>
class XStarBall: public XStarSetsFace
{
protected:
  XBall*  m_pBallStarter=nullptr;
  XBBI*   m_pMemOut=nullptr;
public:
  void    setMemory(XBall* pballStarter, XBBI* pmemOut)
  {   m_pBallStarter = pballStarter;  m_pMemOut = pmemOut;  }
public:
  void  wakeStart()   { m_pBallStarter->innerAcquire(); m_pBallStarter->innerRelease(I2OTraits::codewake(BSST_PROCESS));  }
  void  wakeStop()    { m_pBallStarter->innerAcquire(); m_pBallStarter->innerRelease(I2OTraits::codewake(BSST_REDO));  }
  void  wakeFinish()  { m_pBallStarter->innerAcquire(); m_pBallStarter->innerRelease(I2OTraits::codewake(BSST_FINISH)); }
};


template <class ThreadFuncHolder, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraits=I2OTraitsXCC<1,2>, 
          class I2OTransferTraits=I2OTfrTraitsNoRedo
          >
class XStarter: public ThreadFuncHolder, public XStarBall<I2OTraits>, public StartStopFuncHolder
{
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XStarBall<I2OTraits>::m_pBallStarter->outerAcquire();
        BSSTPROCESS bsp = I2OTraits::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XStarBall<I2OTraits>::m_pBallStarter->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XStarBall<I2OTraits>::m_pMemOut->innerAcquire();
            XStarBall<I2OTraits>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XStarBall<I2OTraits>::m_pBallStarter->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XStarBall<I2OTraits>::m_pMemOut->innerAcquire();
            XStarBall<I2OTraits>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      {
        if (process(XStarBall<I2OTraits>::m_pMemOut) == false)
        {
          break;
        }
      }
    }
    StartStopFuncHolder::callStop(XStarBall<I2OTraits>::m_pMemOut);
  }
  virtual bool process(XBox* pmemout)=0;
};


///////////
///////////
/// 
///  1.2. Starter autostarter

template <class ThreadFuncHolder, 
          class StartStopFuncHolder>
class XStarter<ThreadFuncHolder, StartStopFuncHolder, void, void>: public ThreadFuncHolder, public StartStopFuncHolder
{
protected:
  XBBI*   m_pMemOut=nullptr;
public:
  void    setMemory(XBBI* pmemOut)
  {   m_pMemOut = pmemOut;  }
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      if (process(m_pMemOut) == false)
        break;
    }
    StartStopFuncHolder::callStop(m_pMemOut);
  }
  virtual bool process(XBBI* pmemout)=0;
};



//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
/// 
///  2. Starter with settings


template <class SETS, class I2OTraits=I2OTraitsXCC<1,2>>
class XStarSets: public XStarSetsFace
{
protected:
  XBox*       m_pMemSets=nullptr;
  XBBI*       m_pMemOut=nullptr;
public:
  void    setMemory(XBox* pmemSets, XBBI* pmemOut)
  {   m_pMemSets = pmemSets;  m_pMemOut = pmemOut;  }
public:
  void  wakeStart()   { m_pMemSets->innerAcquire(); m_pMemSets->innerRelease(I2OTraits::codewake(BSST_PROCESS));  }
  void  wakeStop()    { m_pMemSets->innerAcquire(); m_pMemSets->innerRelease(I2OTraits::codewake(BSST_REDO));  }
  void  wakeFinish()  { m_pMemSets->innerAcquire(); m_pMemSets->innerRelease(I2OTraits::codewake(BSST_FINISH)); }
public:
  void setsFill(const SETS& settings, bool wake)
  {
    char* pbuffer;
    m_pMemSets->innerGetMemory(&pbuffer);
    *(SETS*)pbuffer = settings;
    m_pMemSets->innerToOuter(I2OTraits::codewake(wake? BSST_PROCESS : BSST_REDO), sizeof(SETS));
  }
  SETS& setsLock()
  {
    char* pbuffer;
    m_pMemSets->innerGetMemory(&pbuffer);
    return *(SETS*)pbuffer;
  }
  void setsUnlock(bool wake)
  {
    m_pMemSets->innerToOuter(I2OTraits::codewake(wake? BSST_PROCESS : BSST_REDO), sizeof(SETS));
  }
};

///////////
///////////
/// 
///  2.1. Starter with separated settings memory (can't write into)

template <class ThreadFuncHolder, 
          class SETS, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraits=I2OTraitsXCC<1,2>, 
          class I2OTransferTraits=I2OTfrTraitsNoRedo
          >
class XStarterSeparated: public ThreadFuncHolder, public XStarSets<SETS, I2OTraits>, public StartStopFuncHolder
{
protected:
  virtual void run()
  {
    SETS settings;
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XStarSets<SETS, I2OTraits>::m_pMemSets->outerAcquire();
        BSSTPROCESS bsp = I2OTraits::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XStarSets<SETS, I2OTraits>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerAcquire();
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XStarSets<SETS, I2OTraits>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerAcquire();
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      
      {
        char* pbuffer;
        XStarSets<SETS, I2OTraits>::m_pMemSets->outerGetMemory(&pbuffer, true);
        settings = *(SETS*)pbuffer;
        XStarSets<SETS, I2OTraits>::m_pMemSets->outerReleaseMemory();
      }
      
      {
        if (process(settings, XStarSets<SETS, I2OTraits>::m_pMemOut) == false)
          break;
      }
    }
    StartStopFuncHolder::callStop(XStarSets<SETS, I2OTraits>::m_pMemOut);
  }
  virtual bool process(SETS& settings, XBBI* pmemout)=0;
};


///////////
///////////
/// 
///  2.1. Starter with settings setup function (can write)

template <class ThreadFuncHolder, 
          class SETS, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraits=I2OTraitsXCC<1,2>, 
          class I2OTransferTraits=I2OTfrTraitsNoRedo
          >
class XStarterVolatile: public ThreadFuncHolder, public XStarSets<SETS, I2OTraits>, public StartStopFuncHolder
{
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XStarSets<SETS, I2OTraits>::m_pMemSets->outerAcquire();
        BSSTPROCESS bsp = I2OTraits::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XStarSets<SETS, I2OTraits>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerAcquire();
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XStarSets<SETS, I2OTraits>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerAcquire();
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      
      {
        char* pbuffer;
        XStarSets<SETS, I2OTraits>::m_pMemSets->outerGetMemory(&pbuffer, true);
        BSSTPROCESS setup_result = setup((SETS*)pbuffer);
        XStarSets<SETS, I2OTraits>::m_pMemSets->outerReleaseMemory();
        
        if (setup_result == BSST_REDO)
        {
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerAcquire();
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerRelease(I2OTraits::codewake(BSST_REDO));
          }
          continue;
        }
        if (setup_result == BSST_FINISH)
        {
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerAcquire();
            XStarSets<SETS, I2OTraits>::m_pMemOut->innerRelease(I2OTraits::codewake(BSST_REDO));
          }
          break;
        }
      }
      
      {
        if (process(XStarSets<SETS, I2OTraits>::m_pMemOut) == false)
          break;
      }
    } //while
    StartStopFuncHolder::callStop(XStarSets<SETS, I2OTraits>::m_pMemOut);
  }
  virtual BSSTPROCESS setup(SETS* psets)=0;
  virtual bool process(XBBI* pmemout)=0;
};




#endif // STARTER_H
