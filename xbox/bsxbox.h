///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// 
/// Triplet:            Process Controller + Memory Controller + Lock&Wake Controller
/// BasicSys:           XStarter/XMiddler  +  XBox (Memory&Guards)
/// 
/// XBox: Guards + memory control
/// 
/// 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef BSXBOX_H
#define BSXBOX_H

#include <memory.h>
#include "bsxbox_mtx.h"

#define XBOXMEMORY
#define XBOX_VERSION  2

class GuardSYNCOFF
{
public:
  void  lockIn(){}
  void  unlockIn(int /*i2omsg*/){}
  void  lockOut(){}
  void  unlockOut(){}
};

struct XRet
{
  typedef unsigned long ctrtype_t;
  int             i2omsg;
  ctrtype_t       icounter;
  XRet(int i2omsg=0, ctrtype_t icounter=0): i2omsg(i2omsg), icounter(icounter) {}
};


//////////////////////////////////////////////////////////////////////////////////////
///                             XBALL
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////


class XBallInner
{
public:
  virtual void	innerAcquire()=0;
  virtual void	innerRelease(int i2omsg)=0;
  virtual ~XBallInner(){}
};

class XBallOuter
{
public:
  virtual XRet	outerAcquire()=0;
  virtual void	outerRelease()=0;
  virtual ~XBallOuter(){}
};

class XBall: public XBallInner, public XBallOuter {};

template <class Guard>
class XBall1: public XBall
{
  Guard   m_guard;
  XRet    m_ret;
public:
  const Guard&  guard() const { return m_guard; }
public:
  virtual void	innerAcquire(){ m_guard.lockIn(); }
  virtual void	innerRelease(int i2omsg){ m_ret.i2omsg = i2omsg; ++m_ret.icounter; m_guard.unlockIn(i2omsg); }
  virtual XRet	outerAcquire(){ m_guard.lockOut(); return m_ret; }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};


//////////////////////////////////////////////////////////////////////////////////////
///                             XBOX
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

class XBufInner
{
public:
  virtual void	innerGetMemory(char** pbuffer)=0;
  virtual void	innerToOuter(int i2omsg, unsigned int preparedSize=0)=0;
  virtual ~XBufInner(){}
};

class XBufOuter
{
public:
  virtual XRet	outerGetMemory(char** pbuffer, bool wasPreaquired=false)=0;
  virtual void	outerReleaseMemory()=0;
  virtual ~XBufOuter(){}
};

//class XBuf: public XBufInner, public XBufOuter  {};   Nope.
//class XBBI: public XBuf, public XBallInner {};        Nope.
//class XBBO: public XBuf, public XBallOuter {};        Nope.
//class XBox: public XBuf, public XBall {};             Nope.

class XBBI: public XBufInner, public XBallInner  {};

class XBBO: public XBufOuter, public XBallOuter {};

class XBox: public XBBI, public XBBO {};



template <class TargetStruct>
class XOpenInner
{
protected:
  XBufInner*    in;
  TargetStruct* ts;
  int           fc;
  long          fs;
public:
  XOpenInner(XBufInner* inner, int futurecode=0, long futuresize=-1): in(inner), fc(futurecode), fs(futuresize)
  { char* buffer; in->innerGetMemory(&buffer); ts = (TargetStruct*)buffer; }
  ~XOpenInner(){ in->innerToOuter(fc, fs == -1? sizeof(TargetStruct) : fs); }
  TargetStruct* operator->(){ return ts; }
  const TargetStruct* operator->() const { return ts; }
  TargetStruct& operator*(){ return *ts; }
  const TargetStruct& operator*() const { return *ts; }
};

template <class TargetStruct>
class XOpenOuter
{
protected:
  XBufOuter*    out;
  TargetStruct* ts;
  XRet          fr;
public:
  XOpenOuter(XBufOuter* outer): out(outer) 
  { char* buffer; fr = out->outerGetMemory(&buffer); ts = (TargetStruct*)buffer; }
  ~XOpenOuter(){ out->outerReleaseMemory(); }
  TargetStruct* operator->(){ return ts; }
  const TargetStruct* operator->() const { return ts; }
  TargetStruct& operator*(){ return *ts; }
  const TargetStruct& operator*() const { return *ts; }
  XRet  ret() const { return fr; }
  int   i2omsg() const { return fr.i2omsg; }
  XRet::ctrtype_t icounter () const { return fr.icounter; }
  bool  operator>(int value)  const { return fr.icounter > value; }
  bool  operator>=(int value) const { return fr.icounter >= value; }
};

template <class TargetStruct>
class XWorkOuter_CheckCounter
{
protected:
  XBufOuter*    out;
  TargetStruct* ts;
  XRet          fr;
  XRet          pr;
public:
  XWorkOuter_CheckCounter(XBufOuter* outer, XRet::ctrtype_t skipto=0): out(outer), ts(nullptr), pr(0, skipto){}
  bool    open()
  { 
    char* buffer;
    fr = out->outerGetMemory(&buffer);
    bool is_actual = fr.icounter > pr.icounter;
    if (is_actual == false)
    {
      ts = nullptr;
      out->outerReleaseMemory();
    }
    else
    {
      ts = (TargetStruct*)buffer;
      pr = fr;
    }
    
    return is_actual;
  }
  void    closeOpened()
  { 
    out->outerReleaseMemory();
  }
public:
  TargetStruct* operator->(){ return ts; }
  const TargetStruct* operator->() const { return ts; }
  TargetStruct& operator*(){ return *ts; }
  const TargetStruct& operator*() const { return *ts; }
  XRet  ret() const { return fr; }
  int   i2omsg() const { return fr.i2omsg; }
  XRet::ctrtype_t icounter () const { return fr.icounter; }
  bool  operator>(int value)  const { return fr.icounter > value; }
  bool  operator>=(int value) const { return fr.icounter >= value; }
};




/// i1 - only one inner, iN - multiple inners
/// o1 - only one outer, oN - multiple outers
/// 
/// Guard-copyable
/// iN, oN
template <class Guard>
class XBox1: public XBox
{
  Guard   m_guard;
  void*   m_buffer;
  size_t  m_size;
  XRet    m_ret_main;
  XRet*   m_prets;
public:
  XBox1(void* buffer, size_t size, int startResult=0): m_buffer(buffer), m_size(size), m_ret_main(startResult, 0), m_prets(&m_ret_main){}
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(void** pbuf, size_t* size, XRet** prets){  *pbuf = m_buffer; *size = m_size; *prets = m_prets; }
  template <class OGuard>
  XBox1(XBox1<OGuard>& cpy): m_guard(cpy._cpy_share_1()){ cpy._cpy_share_2(&m_buffer, &m_size, &m_prets); }
public:
  virtual void	innerGetMemory(char** pbuffer){ m_guard.lockIn(); *pbuffer = (char*)m_buffer; }
  virtual void	innerToOuter(int i2omsg, unsigned int=0)
  {
    m_prets->i2omsg = i2omsg;
    ++m_prets->icounter;
    m_guard.unlockIn(i2omsg); 
  }
public:
  virtual XRet 	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_buffer;
    return *m_prets; 
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut(); }
public:
  virtual void	innerAcquire(){ m_guard.lockIn(); }
  virtual void	innerRelease(int i2omsg)
  {
    m_prets->i2omsg = i2omsg;
    ++m_prets->icounter;
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet  outerAcquire(){ m_guard.lockOut(); return *m_prets; }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};


//////


struct  xbox2swapper_t
{
  struct { 
    void* buf; int i2omsg;
  }         inner, outer;
  int       icounter;
  void  inswap(int i2omsg)
  {
    inner.i2omsg = i2omsg;
    std::swap(inner, outer);
    icounter += 1;
  }  
};


/// i1 - only one inner, iN - multiple inners
/// o1 - only one outer, oN - multiple outers
/// 
/// i1 with std guards, oN with std readonly's, OP - outer-priority
template <class Guard>
class XBox2Swap_OP: public XBox
{
  Guard   m_guard;
  xbox2swapper_t __swap, *m_swap;
  size_t  m_size;
public:
  XBox2Swap_OP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startResult=0): 
              m_swap(&__swap), m_size(size)
  {
    m_swap->inner.buf = ptrInnerBuf;
    m_swap->outer.buf = ptrOuterBuf;
    m_swap->outer.i2omsg = startResult;
    m_swap->icounter = 0;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2swapper_t** swap, size_t* size){  *swap = m_swap; *size = m_size; }
  template <class OGuard>
  XBox2Swap_OP(XBox2Swap_OP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_swap->inner.buf;	}
  virtual void	innerToOuter(int i2omsg, unsigned int=0)
  { 
    m_guard.lockIn(); 
    m_swap->inswap(i2omsg); 
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet  outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_swap->outer.buf;
    return XRet(m_swap->outer.i2omsg, m_swap->icounter);
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut();  }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2omsg)
  { 
    m_guard.lockIn();
    m_swap->inswap(i2omsg); 
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet  outerAcquire(){ m_guard.lockOut(); return XRet(m_swap->outer.i2omsg, m_swap->icounter); }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};


/// i1 - only one inner, iN - multiple inners
/// o1 - only one outer, oN - multiple outers
/// 
/// iN, oN with std readonly's, IP - inner-priority
template <class Guard>
class XBox2Swap_IP: public XBox
{
  Guard   m_guard;
  xbox2swapper_t __swap, *m_swap;
  size_t  m_size;
public:
  XBox2Swap_IP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startResult=0): 
              m_swap(&__swap), m_size(size)
  {
    m_swap->inner.buf = ptrInnerBuf;
    m_swap->outer.buf = ptrOuterBuf;
    m_swap->outer.i2omsg = startResult;
    m_swap->icounter = 0;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2swapper_t** swap, size_t* size){  *swap = m_swap; *size = m_size; }
  template <class OGuard>
  XBox2Swap_IP(XBox2Swap_IP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ m_guard.lockIn(); *pbuffer = (char*)m_swap->inner.buf;	}
  virtual void	innerToOuter(int i2omsg, unsigned int=0)
  {
    m_swap->inswap(i2omsg);
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet  outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)   m_guard.lockOut();
    *pbuffer = (char*)m_swap->outer.buf;
    XRet result(m_swap->outer.i2omsg, m_swap->icounter);
    m_guard.unlockOut();
    return result;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){ m_guard.lockIn(); }
  virtual void	innerRelease(int i2omsg)
  {
    m_swap->inswap(i2omsg);
    m_guard.unlockIn(i2omsg); 
  }
  virtual XRet  outerAcquire()
  {
    m_guard.lockOut();
    XRet result(m_swap->outer.i2omsg, m_swap->icounter);
    m_guard.unlockOut();
    return result;
  }
  virtual void	outerRelease(){}
};


/// i1 - only one inner, iN - multiple inners
/// o1 - only one outer, oN - multiple outers
/// 
/// i1 with std guards, oN with std readonly's, ASYNC Guard-Responcibility, Usage with GuardBack's only!
template <class Guard>
class XBox2Swap_GR: public XBox     // 
{
  Guard   m_guard;
  xbox2swapper_t __swap, *m_swap;
  size_t  m_size;
public:
  XBox2Swap_GR(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startResult=0): 
              m_swap(&__swap), m_size(size)
  {
    m_swap->inner.buf = ptrInnerBuf;
    m_swap->outer.buf = ptrOuterBuf;
    m_swap->outer.i2omsg = startResult;
    m_swap->icounter = 0;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2swapper_t** swap, size_t* size){  *swap = m_swap; *size = m_size; }
  template <class OGuard>
  XBox2Swap_GR(XBox2Swap_IP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_swap->inner.buf;	}
  virtual void	innerToOuter(int i2omsg, unsigned int=0)
  { 
    m_guard.lockIn();
    m_swap->inswap(i2omsg);
    m_guard.unlockIn(i2omsg); 
  }
  virtual XRet  outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)   m_guard.lockOut();
    *pbuffer = (char*)m_swap->outer.buf;
    XRet result(m_swap->outer.i2omsg, m_swap->icounter);
    m_guard.unlockOut();
    return result;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2omsg)
  { 
    m_guard.lockIn();
    m_swap->inswap(i2omsg);
    m_guard.unlockIn(i2omsg); 
  }
  virtual XRet  outerAcquire()
  { 
    m_guard.lockOut();
    XRet result(m_swap->outer.i2omsg, m_swap->icounter);
    m_guard.unlockOut();
    return result; 
  }
  virtual void	outerRelease(){}
};

//////


struct  xbox2copyer_t
{
  struct { 
    void* buf; int i2omsg;
  }         inner, outer;
  int       icounter;
  size_t    copyedSize;
  void  incopy(int i2omsg, size_t size)
  {
    inner.i2omsg = i2omsg;
    outer.i2omsg = inner.i2omsg;
    memcpy(outer.buf, inner.buf, size);
    icounter += 1;
    copyedSize = size;
  }
  void  inskip(int i2omsg)
  {
    inner.i2omsg = i2omsg;
    outer.i2omsg = inner.i2omsg;
    icounter += 1;
    copyedSize = 0;
  }
};

/// i1 - only one inner, iN - multiple inners
/// o1 - only one outer, oN - multiple outers
/// 
/// i1, oN with std readonly's, IP - inner-protected
template <class Guard>
class XBox2Copy_IP: public XBox
{
  Guard   m_guard;
  xbox2copyer_t __copy, *m_copy;
  size_t  m_size;
public:
  XBox2Copy_IP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startResult=0): 
              m_copy(&__copy), m_size(size)
  {
    m_copy->inner.buf = ptrInnerBuf;
    m_copy->outer.buf = ptrOuterBuf;
    m_copy->outer.i2omsg = startResult;
    m_copy->icounter = 0;
    m_copy->copyedSize = 0;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2copyer_t** copy, size_t* size){  *copy = m_copy; *size = m_size; }
  template <class OGuard>
  XBox2Copy_IP(XBox2Copy_IP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_copy, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_copy->inner.buf;	}
  virtual void	innerToOuter(int i2omsg, unsigned int size=0)
  { 
    m_guard.lockIn(); 
    m_copy->incopy(i2omsg, size == 0? m_size : size); 
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet  outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)   m_guard.lockOut();
    *pbuffer = (char*)m_copy->outer.buf;
    XRet result(m_copy->outer.i2omsg, m_copy->icounter);
    return result;
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut(); }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2omsg){  m_guard.lockIn(); m_copy->inskip(i2omsg); m_guard.unlockIn(i2omsg); }
  virtual XRet  outerAcquire(){ m_guard.lockOut(); XRet result(m_copy->outer.i2omsg, m_copy->icounter); return result; }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};



/// i1 - only one inner, iN - multiple inners
/// o1 - only one outer, oN - multiple outers
/// 
/// i1 with std guards, o1
template <class Guard>
class XBoxTape: public XBox
{
  Guard   m_guard;
  void*   m_buffer;
  size_t  m_sizeundefined;
  
  const int     stepsCount;
  int           stepIn, stepOut;
  struct  offpair_t
  {
    ptrdiff_t   offset;
    XRet        ret;
  }*  ofpair;
  XRet::ctrtype_t m_icounter;
public:
  XBoxTape(void* buffer, size_t sizeUndefined, int steps = 11):   // 1 for extra code
    m_buffer(buffer), m_sizeundefined(sizeUndefined), stepsCount(steps), stepIn(0), stepOut(0), m_icounter(0)
  { 
    ofpair = new offpair_t[stepsCount];
    for (int i=0; i<stepsCount; i++)
      ofpair[i].offset = 0;
  }
  ~XBoxTape(){ delete []ofpair; }
  const Guard&  guard() const { return m_guard; }
public:
  int     late() const { int result = stepIn - stepOut; if (result >= 0) return result;  return result + stepsCount;  }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_buffer + ofpair[stepIn].offset; }
  virtual void	innerToOuter(int i2omsg, unsigned int preparedSize=0){
    int left = stepIn < stepOut ? stepOut - stepIn - 1 : stepsCount + stepOut - stepIn - 1;
    if (left == 0)  return;
    if (left == 1)
    {
//      qDebug()<<"l! "<<stepIn<<stepOut<<stepsCount<<"          flags: "<<i2omsg;
      if (i2omsg == 0)
        return;
    }
    m_guard.lockIn();
    ofpair[stepIn].ret.i2omsg = i2omsg;
    ofpair[stepIn].ret.icounter = ++m_icounter;
    if (stepIn + 1 >= stepsCount)
    {
      ofpair[0].offset = 0;
      stepIn = 0;
    }
    else
    {
      ofpair[stepIn + 1].offset = ofpair[stepIn].offset + (preparedSize? preparedSize : m_sizeundefined);
      stepIn++;
    }
    m_guard.unlockIn(ofpair[stepOut].ret.i2omsg);
  }
  virtual XRet 	outerGetMemory(char** pbuffer, bool wasPreaquired=false){
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_buffer + ofpair[stepOut].offset;
    XRet rslt = ofpair[stepOut].ret;
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    m_guard.unlockOut();
    return rslt;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2omsg)
  { 
    m_guard.lockIn();
    ofpair[stepIn].ret.i2omsg = i2omsg;
    ofpair[stepIn].ret.icounter = ++m_icounter;
    if (stepIn + 1 >= stepsCount){ ofpair[0].offset = ofpair[stepIn].offset; stepIn = 0; }
    else { ofpair[stepIn + 1].offset = ofpair[stepIn].offset; stepIn++; }
    m_guard.unlockIn(ofpair[stepOut].ret.i2omsg);
  }
  virtual XRet  outerAcquire()
  {
    m_guard.lockOut();
    XRet rslt = ofpair[stepOut].ret;
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    m_guard.unlockOut();
    return rslt;
  }
  virtual void	outerRelease(){}
};



//////////////////////////////////////



template <class Guard>
class XBoxTapeImmediate: public XBox
{
  Guard         m_guard;
  void*         m_buffer;
  size_t        m_sizeundefined;
  XRet          m_ret;
  
  int           stepsCount;
  int           stepIn, stepOut;
  ptrdiff_t*    offsets;
public:
  XBoxTapeImmediate(void* buffer, size_t sizeUndefined, int steps = 10):
    m_buffer(buffer), m_sizeundefined(sizeUndefined), stepsCount(steps), stepIn(0), stepOut(0)
    {  offsets = new ptrdiff_t[stepsCount]; for (int i=0; i<stepsCount; i++) offsets[i] = 0;  }
  ~XBoxTapeImmediate(){ delete []offsets; }
  const Guard&  guard() const { return m_guard; }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_buffer + offsets[stepIn]; }
  virtual void	innerToOuter(int i2omsg, unsigned int preparedSize=0){  
    m_guard.lockIn();
    if (stepIn + 1 >= stepsCount) offsets[stepIn = 0] = 0;
    else
    {
      offsets[stepIn + 1] = offsets[stepIn] + (preparedSize? preparedSize : m_sizeundefined);
      stepIn++;
    }
    m_ret.i2omsg = i2omsg;
    m_ret.icounter += 1;
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet 	outerGetMemory(char** pbuffer, bool wasPreaquired=false){
    if (!wasPreaquired)
      m_guard.lockOut();
    *pbuffer = (char*)m_buffer + offsets[stepOut];
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    XRet ret = m_ret;
    m_guard.unlockOut();
    return ret;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2omsg){ 
    m_guard.lockIn();
    if (stepIn + 1 >= stepsCount){ offsets[0] = offsets[stepIn]; stepIn = 0; }
    else { offsets[stepIn + 1] = offsets[stepIn]; stepIn++; }
    m_ret.i2omsg = i2omsg;
    m_ret.icounter += 1;
    m_guard.unlockIn(i2omsg);
  }
  virtual XRet  outerAcquire()
  {
    m_guard.lockOut(); 
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    XRet ret = m_ret;
    m_guard.unlockOut();
    return ret;
  }
  virtual void	outerRelease(){}
};

//////

#endif // BSXBOX_H


//////////////////////////////////////////////////////////////////////////////////////
///                             Notificator
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////


//template <class Guard, class Nevent>
//class Notif: public Nevent, public XBallOuter
//{
//protected:
//  Guard* pGuard;
//public:
//  Notif(Guard* pguard): pGuard(pguard) {}
//public:                       /// Guard Interface
//  void  lockIn(){}
//  void  unlockIn(int){}
//  int   lockOut(){ int i2omsg = pGuard->waitOut();   Nevent::operator()(i2omsg); return i2omsg;   }
//  void  unlockOut(){}
//public:                       /// XBallOuter Interface
//  virtual int 	outerAcquire(){ return lockOut(); }
//  virtual void	outerRelease(){ unlockOut(); }
//};
