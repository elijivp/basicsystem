///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// 
/// Triplet:            Process Controller + Memory Controller + Lock&Wake Controller
/// BasicSys:           XStarter/XMiddler  +  XBox (Memory&Guards)
/// 
/// XMiddler part:
/// XBox'typed Settings, In2Out policies, can finish, transfer codes by Traits classes
/// 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef BSXMIDDLER_H
#define BSXMIDDLER_H

#include "bsxbox.h"
#include "bsxtraits.h"


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
/// 
///  Middler with settings


template <class SETS>
class XMidlSets
{
protected:
  XBox*    m_pMemIn=nullptr;
  XBox*    m_pMemSets=nullptr;
  XBBI*    m_pMemOut=nullptr;
public:
  void    setMemory(XBox* pmemIn, XBox* pmemSets, XBBI* pmemOut)
  {   m_pMemIn = pmemIn;  m_pMemSets = pmemSets;  m_pMemOut = pmemOut;  }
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
///  .1. Middler with separated settings memory (can't write into)

template <class ThreadFuncHolder, 
          class SETS, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraitsIn=I2OTraitsXCC<1,2>, 
          class I2OTraitsSets=I2OTraitsXCC<1,2>, 
          class I2OTransferTraits=I2OTfrTraitsNoRedo
          >
class XMiddlerSeparated: public ThreadFuncHolder, public XMidlSets<SETS>, public StartStopFuncHolder
{
protected:
  virtual void run()
  {
    SETS settings;
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XMidlSets<SETS>::m_pMemIn->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsIn::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT_REDO)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      
      {
        int i2ocode = XMidlSets<SETS>::m_pMemSets->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsSets::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          XMidlSets<SETS>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          XMidlSets<SETS>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
        char* pbuffer_sets;
        XMidlSets<SETS>::m_pMemSets->outerGetMemory(&pbuffer_sets, true);
        settings = *(SETS*)pbuffer_sets;
        XMidlSets<SETS>::m_pMemSets->outerReleaseMemory();
      }
      
      char* pbuffer_in;
      XMidlSets<SETS>::m_pMemIn->outerGetMemory(&pbuffer_in, true);
      bool process_result = process(pbuffer_in, settings, XMidlSets<SETS>::m_pMemOut);
      XMidlSets<SETS>::m_pMemIn->outerReleaseMemory();
      if (process_result == false)
        break;
    }
    StartStopFuncHolder::callStop(XMidlSets<SETS>::m_pMemOut);
  }
  virtual bool process(void* inputMemory, SETS& settings, XBBI* pmemout)=0;
};


///////////
///////////
/// 
///  2.1. Middler with settings setup function (can write)

template <class ThreadFuncHolder, 
          class SETS, 
          class StartStopFuncHolder=XStartStopNone,
          class I2OTraitsIn=I2OTraitsXCC<1,2>, 
          class I2OTraitsSets=I2OTraitsXCC<1,2>, 
          class I2OTransferTraits=I2OTfrTraitsNoRedo
          >
class XMiddlerVolatile: public ThreadFuncHolder, public XMidlSets<SETS>
{
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = XMidlSets<SETS>::m_pMemIn->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsIn::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT_REDO)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      
      {
        int i2ocode = XMidlSets<SETS>::m_pMemSets->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsSets::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          XMidlSets<SETS>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          XMidlSets<SETS>::m_pMemIn->outerRelease();
          XMidlSets<SETS>::m_pMemSets->outerRelease();
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
        
        char* pbuffer_in;
        XMidlSets<SETS>::m_pMemIn->outerGetMemory(&pbuffer_in, true);
        char* pbuffer_sets;
        XMidlSets<SETS>::m_pMemSets->outerGetMemory(&pbuffer_sets, true);
        BSSTPROCESS setup_result = setup(pbuffer_in, (SETS*)pbuffer_sets);
        XMidlSets<SETS>::m_pMemIn->outerReleaseMemory();
        XMidlSets<SETS>::m_pMemSets->outerReleaseMemory();
        if (setup_result == BSST_REDO)
        {
          if (I2OTransferTraits::TRANSFER_SETS2OUT_REDO)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(I2OTraitsSets::codewake(BSST_REDO));
          }
          continue;
        }
        if (setup_result == BSST_FINISH)
        {
          if (I2OTransferTraits::TRANSFER_SETS2OUT)
          {
            XMidlSets<SETS>::m_pMemOut->innerAcquire();
            XMidlSets<SETS>::m_pMemOut->innerRelease(I2OTraitsSets::codewake(BSST_REDO));
          }
          break;
        }
      }
      
      bool process_result = process(XMidlSets<SETS>::m_pMemOut);
      if (process_result == false)
        break;
    }
    StartStopFuncHolder::callStop(XMidlSets<SETS>::m_pMemOut);
  }
  virtual BSSTPROCESS setup(void* pmemin, SETS* psets)=0;
  virtual bool process(XBBI* pmemout)=0;
};


///////////
///////////
/// 
///  .1. Middler without settings

template <class ThreadFuncHolder, 
          class StartStopFuncHolder,
          class I2OTraitsIn, 
          class I2OTransferTraits
          >
class XMiddlerSeparated<ThreadFuncHolder, void, StartStopFuncHolder, I2OTraitsIn, void, I2OTransferTraits>: 
    public ThreadFuncHolder, public StartStopFuncHolder
{
protected:
  XBox*    m_pMemIn=nullptr;
  XBBI*    m_pMemOut=nullptr;
public:
  void    setMemory(XBox* pmemIn, XBBI* pmemOut)
  {   m_pMemIn = pmemIn;  m_pMemOut = pmemOut;  }
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = m_pMemIn->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsIn::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT_REDO)
          {
            m_pMemOut->innerAcquire();
            m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT)
          {
            m_pMemOut->innerAcquire();
            m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      char* pbuffer_in;
      m_pMemIn->outerGetMemory(&pbuffer_in, true);
      bool process_result = process(pbuffer_in, m_pMemOut);
      m_pMemIn->outerReleaseMemory();
      if (process_result == false)
        break;
    } // while
    StartStopFuncHolder::callStop(m_pMemOut);
  }
  virtual bool process(void* inputMemory, XBBI* pmemout)=0;
};


///////////
///////////
/// 
///  2.1. Starter with settings setup function (can write)

template <class ThreadFuncHolder, 
          class StartStopFuncHolder,
          class I2OTraitsIn, 
          class I2OTransferTraits
          >
class XMiddlerVolatile<ThreadFuncHolder, void, StartStopFuncHolder, I2OTraitsIn, void, I2OTransferTraits>: 
    public ThreadFuncHolder, public StartStopFuncHolder
{
protected:
  XBox*    m_pMemIn=nullptr;
  XBBI*    m_pMemOut=nullptr;
public:
  void    setMemory(XBox* pmemIn, XBBI* pmemOut)
  {   m_pMemIn = pmemIn;  m_pMemOut = pmemOut;  }
protected:
  virtual void run()
  {
    StartStopFuncHolder::callStart();
    while (true)
    {
      {
        int i2ocode = m_pMemIn->outerAcquire();
        BSSTPROCESS bsp = I2OTraitsIn::test(i2ocode);
        if (bsp == BSST_REDO)
        {
          m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT_REDO)
          {
            m_pMemOut->innerAcquire();
            m_pMemOut->innerRelease(i2ocode);
          }
          continue;
        }
        if (bsp == BSST_FINISH)
        {
          m_pMemIn->outerRelease();
          if (I2OTransferTraits::TRANSFER_IN2OUT)
          {
            m_pMemOut->innerAcquire();
            m_pMemOut->innerRelease(i2ocode);
          }
          break;
        }
      }
      
      {
        char* pbuffer_in;
        m_pMemIn->outerGetMemory(&pbuffer_in, true);
        BSSTPROCESS setup_result = setup(pbuffer_in);
        m_pMemIn->outerReleaseMemory();
        if (setup_result == BSST_REDO)
        {
          if (I2OTransferTraits::TRANSFER_IN2OUT_REDO)
          {
            m_pMemOut->innerAcquire();
            m_pMemOut->innerRelease(I2OTraitsIn::codewake(BSST_REDO));
          }
          continue;
        }
        if (setup_result == BSST_FINISH)
        {
          if (I2OTransferTraits::TRANSFER_IN2OUT)
          {
            m_pMemOut->innerAcquire();
            m_pMemOut->innerRelease(I2OTraitsIn::codewake(BSST_REDO));
          }
          break;
        }
      }
      
      bool process_result = process(m_pMemOut);
      if (process_result == false)
        break;
    }
    StartStopFuncHolder::callStop(m_pMemOut);
  }
  virtual BSSTPROCESS setup(void* pmemin)=0;
  virtual bool process(XBBI* pmemout)=0;
};


#endif // BSXMIDDLER_H
