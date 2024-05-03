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
  int   i2oFlags;
public:
  GuardSYNCOFF(int startFlags=0): i2oFlags(startFlags){}
  void  lockIn(){}
  void  unlockIn(int i2oFlags){ this->i2oFlags = i2oFlags; }
  int   lockOut(){  return i2oFlags;  }
  void  unlockOut(){}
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
  virtual void	innerRelease(int i2oFlags)=0;
  virtual ~XBallInner(){}
};

class XBallOuter
{
public:
  virtual int 	outerAcquire()=0;
  virtual void	outerRelease()=0;
  virtual ~XBallOuter(){}
};

class XBall: public XBallInner, public XBallOuter {};

template <class Guard>
class XBall1: public XBall
{
  Guard   m_guard;
public:
  const Guard&  guard() const { return m_guard; }
public:
  virtual void	innerAcquire(){ m_guard.lockIn(); }
  virtual void	innerRelease(int i2oFlags){ m_guard.unlockIn(i2oFlags); }
  virtual int 	outerAcquire(){ return m_guard.lockOut(); }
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
  virtual void	innerToOuter(int i2oFlags, unsigned int preparedSize=0)=0;
  virtual ~XBufInner(){}
};

class XBufOuter
{
public:
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false)=0;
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
  XBufOuter*    out;
  TargetStruct* ts;
  int           _i2oresult;
public:
  XOpenOuter(XBufOuter* outer): out(outer) 
  { char* buffer; _i2oresult = out->outerGetMemory(&buffer); ts = (TargetStruct*)buffer; }
  ~XOpenOuter(){ out->outerReleaseMemory(); }
  TargetStruct* operator->(){ return ts; }
  const TargetStruct* operator->() const { return ts; }
  TargetStruct& operator*(){ return *ts; }
  const TargetStruct& operator*() const { return *ts; }
  int i2oresult() const { return _i2oresult; }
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
  int*    m_flags;
  size_t  m_size;
  int     m_i2oFlags;
public:
  XBox1(void* buffer, size_t size, int startFlags=0): m_buffer(buffer), m_size(size), m_i2oFlags(startFlags), m_flags(&m_i2oFlags){}
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(void** pbuf, size_t* size, int** pFlags){  *pbuf = m_buffer; *size = m_size; *pFlags = m_flags; }
  template <class OGuard>
  XBox1(XBox1<OGuard>& cpy): m_guard(cpy._cpy_share_1()){ cpy._cpy_share_2(&m_buffer, &m_size, &m_flags); }
public:
  virtual void	innerGetMemory(char** pbuffer){ m_guard.lockIn(); *pbuffer = (char*)m_buffer; }
  virtual void	innerToOuter(int i2oFlags, unsigned int=0){ m_guard.unlockIn(*m_flags = i2oFlags); }
public:
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_buffer;
    return *m_flags; 
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut(); }
public:
  virtual void	innerAcquire(){ m_guard.lockIn(); }
  virtual void	innerRelease(int i2oFlags){ m_guard.unlockIn(*m_flags = i2oFlags); }
  virtual int   outerAcquire(){ m_guard.lockOut(); return *m_flags; }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};


//////


struct  xbox2swapper_t
{
  void*   innerBuf;
  void*   outerBuf;
  int     outerFlags;
  void  swap(int i2oFlags)
  {
    void* t1  = outerBuf; outerBuf = innerBuf;  innerBuf = t1;   
    outerFlags = i2oFlags;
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
  XBox2Swap_OP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startFlags=0): 
              m_swap(&__swap), m_size(size)
  {
    m_swap->innerBuf = ptrInnerBuf;
    m_swap->outerBuf = ptrOuterBuf;
    m_swap->outerFlags = startFlags;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2swapper_t** swap, size_t* size){  *swap = m_swap; *size = m_size; }
  template <class OGuard>
  XBox2Swap_OP(XBox2Swap_OP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_swap->innerBuf;	}
  virtual void	innerToOuter(int i2oFlags, unsigned int=0){ m_guard.lockIn(); m_swap->swap(i2oFlags); m_guard.unlockIn(i2oFlags); }
  virtual int   outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_swap->outerBuf;
    return m_swap->outerFlags;
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut();  }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ m_guard.lockIn(); m_swap->outerFlags = i2oFlags; m_guard.unlockIn(i2oFlags); }
  virtual int   outerAcquire(){ m_guard.lockOut(); return m_swap->outerFlags; }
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
  XBox2Swap_IP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startFlags=0): 
              m_swap(&__swap), m_size(size)
  {
    m_swap->innerBuf = ptrInnerBuf;
    m_swap->outerBuf = ptrOuterBuf;
    m_swap->outerFlags = startFlags;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2swapper_t** swap, size_t* size){  *swap = m_swap; *size = m_size; }
  template <class OGuard>
  XBox2Swap_IP(XBox2Swap_IP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ m_guard.lockIn(); *pbuffer = (char*)m_swap->innerBuf;	}
  virtual void	innerToOuter(int i2oFlags, unsigned int=0){ m_swap->swap(i2oFlags); m_guard.unlockIn(i2oFlags); }
  virtual int   outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)   m_guard.lockOut();
    *pbuffer = (char*)m_swap->outerBuf;
    int result = m_swap->outerFlags;
    m_guard.unlockOut();
    return result;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){ m_guard.lockIn(); }
  virtual void	innerRelease(int i2oFlags){  m_swap->outerFlags = i2oFlags; m_guard.unlockIn(i2oFlags); }
  virtual int   outerAcquire(){ m_guard.lockOut(); int result = m_swap->outerFlags; m_guard.unlockOut(); return result; }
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
  XBox2Swap_GR(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startFlags=0): 
              m_swap(&__swap), m_size(size)
  {
    m_swap->innerBuf = ptrInnerBuf;
    m_swap->outerBuf = ptrOuterBuf;
    m_swap->outerFlags = startFlags;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2swapper_t** swap, size_t* size){  *swap = m_swap; *size = m_size; }
  template <class OGuard>
  XBox2Swap_GR(XBox2Swap_IP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_swap->innerBuf;	}
  virtual void	innerToOuter(int i2oFlags, unsigned int=0){ m_guard.lockIn(); m_swap->swap(i2oFlags); m_guard.unlockIn(i2oFlags); }
  virtual int   outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)   m_guard.lockOut();
    *pbuffer = (char*)m_swap->outerBuf;
    int result = m_swap->outerFlags;
    m_guard.unlockOut();
    return result;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ m_guard.lockIn(); m_swap->outerFlags = i2oFlags; m_guard.unlockIn(i2oFlags); }
  virtual int   outerAcquire(){ m_guard.lockOut(); int result = m_swap->outerFlags; m_guard.unlockOut(); return result; }
  virtual void	outerRelease(){}
};

//////


struct  xbox2copyer_t
{
  void*   innerBuf;
  void*   outerBuf;
  int     outerFlags;
  size_t  copyedSize;
  void  copy(int i2oFlags, size_t size)
  {
    memcpy(outerBuf, innerBuf, size);
    outerFlags = i2oFlags;
    copyedSize = size;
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
  XBox2Copy_IP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startFlags=0): 
              m_copy(&__copy), m_size(size)
  {
    m_copy->innerBuf = ptrInnerBuf;
    m_copy->outerBuf = ptrOuterBuf;
    m_copy->outerFlags = startFlags;
    m_copy->copyedSize = 0;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*        _cpy_share_1(){ return &m_guard; }
  void          _cpy_share_2(xbox2copyer_t** copy, size_t* size){  *copy = m_copy; *size = m_size; }
  template <class OGuard>
  XBox2Copy_IP(XBox2Copy_IP<OGuard>& cpy): m_guard(cpy._cpy_share_1()) { cpy._cpy_share_2(&m_copy, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_copy->innerBuf;	}
  virtual void	innerToOuter(int i2oFlags, unsigned int size=0)
  { 
    m_guard.lockIn(); 
    m_copy->copy(i2oFlags, size == 0? m_size : size); 
    m_guard.unlockIn(i2oFlags);
  }
  virtual int   outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired)   m_guard.lockOut();
    *pbuffer = (char*)m_copy->outerBuf;
    int result = m_copy->outerFlags;
    return result;
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut(); }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){  m_guard.lockIn(); m_copy->outerFlags = i2oFlags; m_guard.unlockIn(i2oFlags); }
  virtual int   outerAcquire(){ m_guard.lockOut(); int result = m_copy->outerFlags; return result; }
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
    int         i2oFlags;
    ptrdiff_t   offset;
  }*  ofpair;
public:
  XBoxTape(void* buffer, size_t sizeUndefined, int steps = 11):   // 1 for extra code
    m_buffer(buffer), m_sizeundefined(sizeUndefined), stepsCount(steps), stepIn(0), stepOut(0)
    { ofpair = new offpair_t[stepsCount];  for (int i=0; i<stepsCount; i++) ofpair[i].offset = 0;  }
  ~XBoxTape(){ delete []ofpair; }
  const Guard&  guard() const { return m_guard; }
public:
  int     late() const { int result = stepIn - stepOut; if (result >= 0) return result;  return result + stepsCount;  }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_buffer + ofpair[stepIn].offset; }
  virtual void	innerToOuter(int i2oFlags, unsigned int preparedSize=0){
    int left = stepIn < stepOut ? stepOut - stepIn - 1 : stepsCount + stepOut - stepIn - 1;
    if (left == 0)  return;
    if (left == 1)
    {
//      qDebug()<<"l! "<<stepIn<<stepOut<<stepsCount<<"          flags: "<<i2oFlags;
      if (i2oFlags == 0)
        return;
    }
    m_guard.lockIn();
    ofpair[stepIn].i2oFlags = i2oFlags;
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
    m_guard.unlockIn(ofpair[stepOut].i2oFlags);
  }
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false){
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_buffer + ofpair[stepOut].offset;
    int rslt = ofpair[stepOut].i2oFlags;
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    m_guard.unlockOut();
    return rslt;
  }
  virtual void	outerReleaseMemory(){  }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ 
    m_guard.lockIn();
    ofpair[stepIn].i2oFlags = i2oFlags;
    if (stepIn + 1 >= stepsCount){ ofpair[0].offset = ofpair[stepIn].offset; stepIn = 0; }
    else { ofpair[stepIn + 1].offset = ofpair[stepIn].offset; stepIn++; }
    m_guard.unlockIn(ofpair[stepOut].i2oFlags);
  }
  virtual int   outerAcquire(){ 
    m_guard.lockOut();
    int rslt = ofpair[stepOut].i2oFlags;
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    return rslt;
  }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};



//////////////////////////////////////



template <class Guard>
class XBoxTapeImmediate: public XBox
{
  Guard   m_guard;
  void*   m_buffer;
  size_t  m_sizeundefined;
  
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
  virtual void	innerToOuter(int i2oFlags, unsigned int preparedSize=0){  
    m_guard.lockIn();
    if (stepIn + 1 >= stepsCount) offsets[stepIn = 0] = 0;
    else
    {
      offsets[stepIn + 1] = offsets[stepIn] + (preparedSize? preparedSize : m_sizeundefined);
      stepIn++;
    }
    m_guard.unlockIn(i2oFlags);
  }
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false){
    int rslt=0;
    if (!wasPreaquired)
      rslt = m_guard.lockOut();
    *pbuffer = (char*)m_buffer + offsets[stepOut];
    stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;
    m_guard.unlockOut();
    return rslt;
  }
  virtual void	outerReleaseMemory(){  }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ 
    m_guard.lockIn();
    if (stepIn + 1 >= stepsCount){ offsets[0] = offsets[stepIn]; stepIn = 0; }
    else { offsets[stepIn + 1] = offsets[stepIn]; stepIn++; }
    m_guard.unlockIn(i2oFlags);
  }
  virtual int   outerAcquire(){ int result = m_guard.lockOut(); stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1;  return result; }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};


//////


//template <class Guard>
//class XBoxInRondo: public XBox
//{
//  Guard          m_guard;
//  int             m_count;
//  void**          m_bufs;
  
//  int             active_write;
//  int             active_read;
//  bool            readlocked;
//public:
//  XBoxInRondo(char* ptrBuf[], int count): m_count(count), active_write(0), active_read(0), readlocked(false)
//  { m_bufs = new void*[m_count];  for (int i=0; i<m_count; i++){ m_bufs[i] = ptrBuf[i]; } }
//  virtual void	innerGetMemory(char** pbuffer)
//  {	
//    m_guard.lockConcurrentIn();
//    if (active_write == m_count-1)
//    {
//      for (int i=1; i<m_count; i++)
//        m_bufs[i-1] = m_bufs[i];
//      *pbuffer = m_bufs[active_write];
//    }
//    else
//      *pbuffer = m_bufs[active_write++];
//    m_guard.unlockConcurrentIn();
//  }
//  virtual void	innerFailure(){ m_guard.failureIn(); }
//  virtual void	innerToOuter(unsigned int){}
//  virtual void	outerGetMemory(char** pbuffer)
//  {
//    m_guard.lockOut();
//    *pbuffer = m_bufs[0];
//  }
//  virtual void	outerReleaseMemory()
//  {	
//    m_guard.unlockOut();
//  }
//};


#endif // BSXBOX_H

/*
 * 
 * 
template <class Guard>
class XBox2SwapOP: public XBox
{
  Guard   m_guard;
  xbox2swapper_t __swap, *m_swap;
  size_t  m_size;
private:
public:
  XBox2SwapOP(void* ptrInnerBuf, void* ptrOuterBuf, size_t size): m_swap(&__swap), m_size(size)
  {
    m_swap->innerBuf = ptrInnerBuf;
    m_swap->outerBuf = ptrOuterBuf;
  }
  const Guard&  guard() const { return m_guard; }
public:
  Guard*  _cpy_guard(){ return &m_guard; }
  void    _cpy_datas(xbox2swapper_t** swap, size_t* size, int* i2oFlags){  *swap = m_swap; *size = m_size; *i2oFlags = ??? }
  template <class OGuard>
  XBox2SwapOP(XBox2SwapOP<OGuard>& cpy): m_guard(cpy._cpy_guard()) { cpy._cpy_datas(&m_swap, &m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_swap->innerBuf;	}
  virtual void	innerToOuter(int i2oFlags, unsigned int=0){ m_guard.lockIn(); m_swap->swap(); m_guard.unlockIn(i2oFlags); }
  virtual int   outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    int rslt=0;
    if (!wasPreaquired)
      rslt = m_guard.lockOut();
    *pbuffer = (char*)m_swap->outerBuf;
    m_guard.unlockOut();
    return rslt;
  }
  virtual void	outerReleaseMemory(){}
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ m_guard.lockIn(); m_guard.unlockIn(i2oFlags); }
  virtual int   outerAcquire(){ int result = m_guard.lockOut(); m_guard.unlockOut(); return result; }
  virtual void	outerRelease(){}
};

  
//////

template <class Guard>
class XBox2Copy: public XBox
{
  Guard   m_guard;
  void*   m_innerBuf;
  void*   m_outerBuf;
  size_t  m_size;
  int     m_outerGets;
  int     m_outerFlags;   /// factically attached to m_outerBuf
public:
  XBox2Copy(void* ptrInnerBuf, void* ptrOuterBuf, size_t size, int startFlags=0):
    m_innerBuf(ptrInnerBuf), m_outerBuf(ptrOuterBuf), m_size(size), m_outerGets(0), m_outerFlags(startFlags){}
  const Guard&  guard() const { return m_guard; }
public:
  Guard*  _cpy_guard(){ return &m_guard; }
  void    _cpy_datas(void** innerbuf, void** outerbuf, size_t* size, int* i2oFlags){  *innerbuf = m_innerBuf; *outerbuf = m_outerBuf; *size = m_size; *i2oFlags = m_outerFlags;  }
  template <class OGuard>
  XBox2Copy(XBox2Copy<OGuard>& cpy): m_guard(cpy._cpy_guard()) { cpy._cpy_datas(&m_innerBuf, &m_outerBuf,&m_size); }
public:
  virtual void	innerGetMemory(char** pbuffer){ *pbuffer = (char*)m_innerBuf;	}
  virtual void	innerToOuter(int i2oFlags, unsigned int preparedSize=0)
  { 
    m_guard.lockIn();
    
    memcpy(m_outerBuf, m_innerBuf, preparedSize? preparedSize : m_size); 
    m_outerFlags = i2oFlags;
    m_guard.unlockIn(m_outerFlags);
  }
  virtual int 	outerGetMemory(char** pbuffer, bool wasPreaquired=false)
  {
    if (!wasPreaquired) m_guard.lockOut();
    *pbuffer = (char*)m_outerBuf;
    return m_outerFlags;
  }
  virtual void	outerReleaseMemory(){ m_guard.unlockOut();  }
public:
  virtual void	innerAcquire(){}
  virtual void	innerRelease(int i2oFlags){ m_guard.lockIn(); m_outerFlags = i2oFlags; m_guard.unlockIn(); }
  virtual int   outerAcquire(){ m_guard.lockOut(); return m_outerFlags; }
  virtual void	outerRelease(){ m_guard.unlockOut(); }
};
*/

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
//  int   lockOut(){ int i2oFlags = pGuard->waitOut();   Nevent::operator()(i2oFlags); return i2oFlags;   }
//  void  unlockOut(){}
//public:                       /// XBallOuter Interface
//  virtual int 	outerAcquire(){ return lockOut(); }
//  virtual void	outerRelease(){ unlockOut(); }
//};
