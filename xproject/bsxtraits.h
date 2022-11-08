#ifndef BSXTRAITS_H
#define BSXTRAITS_H


enum  BSSTPROCESS { BSST_PROCESS, BSST_REDO, BSST_FINISH };

////////    I2OFlag traits
/// 
/// ending means:
///        <standard continue code> <code for finish> <code for redo>
/// 
/// example: 0xC - 0 - code for process continue;
///                x - any code for finish
///                C - constant manual code for redo
/// 
template <int CODEREDO=2>
class I2OTraits0XC
{
public:
  static BSSTPROCESS test(int i2oFlags)
  {
    if (i2oFlags == 0)  return BSST_PROCESS;
    if (i2oFlags == 1)  return BSST_FINISH;
    if (i2oFlags == CODEREDO)  return BSST_REDO;
    return BSST_FINISH;
  }
  static int codewake(BSSTPROCESS proc){  return proc==BSST_PROCESS? 0 : proc == BSST_REDO? CODEREDO : 1;  }
  static const int PROCESSDEFAULTFINISH=1;
};

class I2OTraits0X
{
public:
  static BSSTPROCESS test(int i2oFlags)
  {
    if (i2oFlags == 0)  return BSST_PROCESS;
    return BSST_FINISH;
  }
  static int codewake(BSSTPROCESS proc){  return proc==BSST_PROCESS || proc==BSST_REDO? 0 : 1;  }
  static const int PROCESSDEFAULTFINISH=1;
};

template <int CODEFINISH=1, int CODEREDO=2>
class I2OTraitsXCC
{
public:
  static BSSTPROCESS test(int i2oFlags)
  {
    if (i2oFlags == CODEFINISH)  return BSST_FINISH;
    if (i2oFlags == CODEREDO)  return BSST_REDO;
    return BSST_PROCESS;
  }
  static int codewake(BSSTPROCESS proc){  return proc==BSST_FINISH? CODEFINISH : proc == BSST_REDO? CODEREDO : 0;  }
  static const int PROCESSDEFAULTFINISH=CODEFINISH;
};

////////    I2OFlag transfer traits
/// 

//#define TFR_PROCFINISH_OFF 0
//#define TFR_PROCFINISH_FROM_SETS 1
//#define TFR_PROCFINISH_FROM_INPUT 2
//#define TFR_PROCFINISH_FROM_CONST 3

class I2OTfrTraitsCut
{
public:
  static const bool   TRANSFER_IN2OUT = false;
  static const bool   TRANSFER_IN2OUT_REDO = false;
  static const bool   TRANSFER_SETS2OUT = false;
  static const bool   TRANSFER_SETS2OUT_REDO = false;
//  static const int    TRANSFER_PROCESSFINISH = TFR_PROCFINISH_OFF;
//  static const int    TRANSFER_PROCESSFINISH_CODE = 0;
};

class I2OTfrTraitsNoRedo
{
public:
  static const bool   TRANSFER_IN2OUT = true;
  static const bool   TRANSFER_IN2OUT_REDO = false;
  static const bool   TRANSFER_SETS2OUT = true;
  static const bool   TRANSFER_SETS2OUT_REDO = false;
};

template <bool TFR_IN2OUT, bool TFR_IN2OUT_REDO, bool TFR_SETS2OUT, bool TFR_SETS2OUT_REDO>
class I2OTfrTraits
{
public:
  static const bool   TRANSFER_IN2OUT = TFR_IN2OUT;
  static const bool   TRANSFER_IN2OUT_REDO = TFR_IN2OUT_REDO;
  static const bool   TRANSFER_SETS2OUT = TFR_SETS2OUT;
  static const bool   TRANSFER_SETS2OUT_REDO = TFR_SETS2OUT_REDO;
};

/////////// StartStopFuncHolder
/// 


class XStartStopNone
{
protected:
  void  callStart(){}
  void  callStop(class XBBI*){}
};

class XStartStop
{
public:
  virtual ~XStartStop(){}
protected:
  virtual void  start()=0;
  void  callStart(){ start(); }
  virtual void  stop()=0;
  void  callStop(class XBBI*){ stop(); }
};

class XStartStopMem
{
public:
  virtual ~XStartStopMem(){}
protected:
  virtual void  start()=0;
  void  callStart(){ start(); }
  virtual void  stop(class XBBI* pmemout)=0;
  void  callStop(class XBBI* pmemout){ stop(pmemout); }
};

class X_____Stop
{
public:
  virtual ~X_____Stop(){}
protected:
  void  callStart(){}
  virtual void  stop()=0;
  void  callStop(class XBBI*){ stop(); }
};

class X_____StopMem
{
public:
  virtual ~X_____StopMem(){}
protected:
  void  callStart(){}
  virtual void  stop(class XBBI* pmemout)=0;
  void  callStop(class XBBI* pmemout){ stop(pmemout); }
};

class XStart____
{
public:
  virtual ~XStart____(){}
protected:
  virtual void  start()=0;
  void  callStart(){ start(); }
  void  callStop(class XBBI*){}
};

//class XFinFinalizeNone
//{
//};

#endif // BSXTRAITS_H
