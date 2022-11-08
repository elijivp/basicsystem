///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// 
/// Triplet:            Process Controller + Memory Controller + Lock&Wake Controller
/// BasicSys:           XFinisher  +  XBox (Memory&Guards)
/// 
/// XFinisher part:
/// XBox'typed Settings, Out policies, can finish, transfer codes by Traits classes
/// 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef BSXFINISHER_H
#define BSXFINISHER_H

#include "bsxbox.h"
#include "bsxtraits.h"


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
/// 
///  Finisher with settings


template <class SETS>
class XFinSets
{
protected:
  XBox*    m_pMemIn=nullptr;
  XBox*    m_pMemSets=nullptr;
public:
  void    setMemory(XBox* pmemSets, XBox* pmemIn)
  {   m_pMemSets = pmemSets;  m_pMemIn = pmemIn;  }
public:
  void setsFill(const SETS& settings)
  {
    char* pbuffer;
    m_pMemSets->innerGetMemory(&pbuffer);
    *(SETS*)pbuffer = settings;
    m_pMemSets->innerToOuter(0, sizeof(SETS));
  }
  SETS& setsLock(){    char* pbuffer;    m_pMemSets->innerGetMemory(&pbuffer);    return *(SETS*)pbuffer;  }
  void setsUnlock(){    m_pMemSets->innerToOuter(0, sizeof(SETS));    }
};

///////////
///////////
/// 
///  .1. Finisher with separated settings memory (can't write into)

template <class ThreadFuncHolder, 
          class SETS, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraitsSets=I2OTraitsXCC<1,2>
          >
class XFinisherSeparated: public ThreadFuncHolder, public XFinSets<SETS>, public StartStopFuncHolder
{
protected:
  virtual void run()
  {
    SETS settings;
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XFinSets<SETS>::m_pMemSets->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsSets::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XFinSets<SETS>::m_pMemSets->outerRelease();
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XFinSets<SETS>::m_pMemSets->outerRelease();
          break;
        }
        char* pbuffer_sets;
        XFinSets<SETS>::m_pMemSets->outerGetMemory(&pbuffer_sets, true);
        settings = *(SETS*)pbuffer_sets;
        XFinSets<SETS>::m_pMemSets->outerReleaseMemory();
      }
      
      char* pbuffer_in;
      XFinSets<SETS>::m_pMemIn->outerGetMemory(&pbuffer_in);
      bool process_result = process(pbuffer_in, settings);
      XFinSets<SETS>::m_pMemIn->outerReleaseMemory();
      if (process_result == false)
        break;
    }
    StartStopFuncHolder::callStop(nullptr);
  }
  virtual bool process(void* inputMemory, SETS& settings)=0;
};


///////////
///////////
/// 
///  2.1. Starter with settings setup function (can write)

template <class ThreadFuncHolder, 
          class SETS, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraitsSets=I2OTraitsXCC<1,2>
          >
class XFinisherVolatile: public ThreadFuncHolder, public XFinSets<SETS>
{
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XFinSets<SETS>::m_pMemSets->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsSets::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XFinSets<SETS>::m_pMemSets->outerRelease();
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XFinSets<SETS>::m_pMemSets->outerRelease();
          break;
        }
        
        char* pbuffer_sets;
        XFinSets<SETS>::m_pMemSets->outerGetMemory(&pbuffer_sets, true);
        BSSTPROCESS setup_result = setup((SETS*)pbuffer_sets);
        XFinSets<SETS>::m_pMemSets->outerReleaseMemory();
        if (setup_result == BSST_REDO)
          continue;
        if (setup_result == BSST_FINISH)
          break;
      }
      
      char* pbuffer_in;
      XFinSets<SETS>::m_pMemIn->outerGetMemory(&pbuffer_in);
      bool process_result = process(pbuffer_in);
      XFinSets<SETS>::m_pMemIn->outerReleaseMemory();
      if (process_result == false)
        break;
    } // while
    StartStopFuncHolder::callStop(nullptr);
  }
  virtual BSSTPROCESS setup(SETS* psets)=0;
  virtual bool process(void* pmemin)=0;
};


///////////
///////////
/// 
///  .1. Finisher without settings

template <class ThreadFuncHolder, 
          class StartStopFuncHolder
          >
class XFinisherSeparated<ThreadFuncHolder, void, StartStopFuncHolder, void>: 
    public ThreadFuncHolder, public StartStopFuncHolder
{
protected:
  XBox*    m_pMemIn=nullptr;
public:
  void    setMemory(XBox* pmemIn)
  {   m_pMemIn = pmemIn;  }
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      char* pbuffer_in;
      m_pMemIn->outerGetMemory(&pbuffer_in);
      bool process_result = process(pbuffer_in);
      m_pMemIn->outerReleaseMemory();
      if (process_result == false)
        break;
    }
    StartStopFuncHolder::callStop(nullptr);
  }
  virtual bool process(void* inputMemory)=0;
};



#endif // BSXFINISHER_H
