#ifndef BSBUFLER_H
#define BSBUFLER_H

#include <stdint.h>
#include <string.h>

// const: non-moving ptr' functions

class BSBufler
{
protected:
  char* ptr, *ptrbeg;
  unsigned int lastsize;
  unsigned int flags;
public:
  BSBufler(char* buffer): ptr(buffer), ptrbeg(buffer), lastsize(0), flags(0){}
  BSBufler(void* buffer): ptr((char*)buffer), ptrbeg((char*)buffer), lastsize(0), flags(0){}
#ifdef XBOXMEMORY
protected:
  void*       decastedXBuf;
  int         saved_i2oflags;
public:
  BSBufler(XBufInner* xbi, int ret_i2oflags): lastsize(0), flags(1), decastedXBuf(xbi), saved_i2oflags(ret_i2oflags)
  { xbi->innerGetMemory(&ptr); ptrbeg = ptr; }
  BSBufler(XBufOuter* xbo): lastsize(0), flags(2), decastedXBuf(xbo)
  { XRet ret = xbo->outerGetMemory(&ptr); saved_i2oflags = ret.i2omsg; ptrbeg = ptr; }
  int i2omsg() const { return saved_i2oflags; }
#endif
public:
  ~BSBufler()
  {
#ifdef XBOXMEMORY
    if (flags == 1)       ((XBufInner*)decastedXBuf)->innerToOuter(saved_i2oflags);
    else if (flags == 2)  ((XBufOuter*)decastedXBuf)->outerReleaseMemory();
#endif
  }
public:
  BSBufler& operator+=(const char* str){  strcpy(ptr, str); ptr += (lastsize = strlen(str) + 1); return *this;  }
  template <class T>
  BSBufler& operator+=(const T& x){  memcpy(ptr, (const void*)&x, sizeof(T)); ptr += (lastsize = sizeof(T)); return *this;  }
  BSBufler& operator*=(unsigned int count){  
    if (count == 0)  ptr -= lastsize; 
    else{  for (unsigned int i=0; i<count-1; i++) memcpy(ptr+i*lastsize, ptr-lastsize, lastsize); ptr += (count-1)*lastsize; } return *this;  }
public:
  bool          test(unsigned int marker) const { return *(unsigned int*)ptr == marker;  }
  bool          test(char marker) const { return *ptr == marker;  }
  bool          test(const char *marker) const { return strcmp(ptr, marker);  }
public:
  BSBufler&     skip8(unsigned int count){  ptr += count; return *this; }
  BSBufler&     skip16(unsigned int count){  ptr += count<<1; return *this; }
  BSBufler&     skip32(unsigned int count){  ptr += count<<2; return *this; }
  BSBufler&     skip64(unsigned int count){  ptr += count<<3; return *this; }
public:
  BSBufler&     zero8(unsigned int count){   memset(ptr, 0, count);    ptr += count; return *this; }
  BSBufler&     zero16(unsigned int count){  memset(ptr, 0, count<<1); ptr += count<<1; return *this; }
  BSBufler&     zero32(unsigned int count){  memset(ptr, 0, count<<2); ptr += count<<2; return *this; }
  BSBufler&     zero64(unsigned int count){  memset(ptr, 0, count<<3); ptr += count<<3; return *this; }
public:
  BSBufler&     put_pad8(unsigned int count, char padx=0){  for (unsigned int i=0; i<count; i++)  *ptr++ = padx; return *this; }
  BSBufler&     put_pad16(unsigned int count, uint16_t padx=0){  uint16_t* ptrtmp = (uint16_t*)ptr; for (unsigned int i=0; i<count; i++)  *ptrtmp++ = padx; ptr = (char*)ptrtmp; return *this; }
  BSBufler&     put_pad32(unsigned int count, uint32_t padx=0){  uint32_t* ptrtmp = (uint32_t*)ptr; for (unsigned int i=0; i<count; i++)  *ptrtmp++ = padx; ptr = (char*)ptrtmp; return *this; }
  BSBufler&     put_pad64(unsigned int count, uint64_t padx=0){  uint64_t* ptrtmp = (uint64_t*)ptr; for (unsigned int i=0; i<count; i++)  *ptrtmp++ = padx; ptr = (char*)ptrtmp; return *this; }
  unsigned int  skipeq8(int8_t pad=0)     { int8_t* pptr = (int8_t*)ptr; while (*pptr == pad) pptr++;       unsigned int result = pptr - (int8_t*)ptr;   ptr = (char*)pptr; return result; }
  unsigned int  skipeq16(uint16_t pad=0)  { uint16_t* pptr = (uint16_t*)ptr; while (*pptr == pad) pptr++;   unsigned int result = pptr - (uint16_t*)ptr;   ptr = (char*)pptr; return result; }
  unsigned int  skipeq32(uint32_t pad=0)  { uint32_t* pptr = (uint32_t*)ptr; while (*pptr == pad) pptr++;   unsigned int result = pptr - (uint32_t*)ptr;   ptr = (char*)pptr; return result; }  
  unsigned int  skipeq64(uint64_t pad=0)  { uint64_t* pptr = (uint64_t*)ptr; while (*pptr == pad) pptr++;   unsigned int result = pptr - (uint64_t*)ptr;   ptr = (char*)pptr; return result; }
  
public:
  unsigned int  total() const { return ptr - ptrbeg; }
  char*   operator[](int idx) const {  return &ptr[idx];  }     // from current
  char*   operator()(int idx) const {  return &ptrbeg[idx];  }  // from begin
  
  char*   current() const { return ptr; }
  char*   begin() const { return ptrbeg; }
  void    current2begin() { ptrbeg = ptr; }
  // ban! have geti_pod
//  char*   current_postfix(unsigned int count) { char* result = ptr;  ptr += count; return result; }
//  char*   current_prefix(unsigned int count) { ptr += count; return ptr; }
//  template <class T>  T* current_postfix() { T* result = ptr;  ptr += sizeof(T); return result; }
//  template <class T>  T* current_prefix() { ptr += sizeof(T); return ptr; }
public:
#define PUSHER_PUTGET(int8, int8wi) \
  BSBufler&     put_##int8(int8wi v)    { *(int8wi*)ptr = v; ptr += sizeof(int8wi); return *this;  } \
  int8wi        get_##int8()            { int8wi result = *(int8wi*)ptr; ptr += sizeof(int8wi); return result;  } \
  int8wi&       geti_##int8()           { int8wi* result = (int8wi*)ptr; ptr += sizeof(int8wi); return *result;  } \
  BSBufler&     nput_##int8(const int8wi* vs, unsigned int count){ for (unsigned int i=0; i<count; i++, ptr += sizeof(int8wi)) *(int8wi*)ptr = vs[i]; return *this; } \
  int8wi*       nget_##int8(      int8wi* vs, unsigned int count){ for (unsigned int i=0; i<count; i++, ptr += sizeof(int8wi)) vs[i] = *(int8wi*)ptr; return vs; }
  
  PUSHER_PUTGET(uint8, uint8_t)   PUSHER_PUTGET(uint16, uint16_t)   PUSHER_PUTGET(uint32, uint32_t)   PUSHER_PUTGET(uint64, uint64_t)
  PUSHER_PUTGET(int8, int8_t)     PUSHER_PUTGET(int16, int16_t)     PUSHER_PUTGET(int32, int32_t)     PUSHER_PUTGET(int64, int64_t)
  PUSHER_PUTGET(float32, float)   PUSHER_PUTGET(float64, double)
//  BSBufler&     put_float32(float v)    { *(float*)ptr = v; ptr += sizeof(float); return *this;  }
//  float         get_float32()           { float result = *(float*)ptr; ptr += sizeof(float); return result;  }
//  float&        get_float32i()          { float* result = (float*)ptr; ptr += sizeof(float); return *result;  }
public:
#define AT_GET(int8, int8wi) \
  int8wi&       at_##int8(int idx)    { return ((int8wi*)ptr)[idx];  }
  AT_GET(uint8, uint8_t)   AT_GET(uint16, uint16_t)   AT_GET(uint32, uint32_t)   AT_GET(uint64, uint64_t)
  AT_GET(int8, int8_t)     AT_GET(int16, int16_t)     AT_GET(int32, int32_t)     AT_GET(int64, int64_t)
  AT_GET(float32, float)   AT_GET(float64, double)
  
public:
  BSBufler&     put_szstr(const char* str, bool writeendingzero=true){  while (*str != '\0') *ptr++ = *str++;  if (writeendingzero) *ptr++ = '\0'; return *this;  }
  BSBufler&     nput_szstr(const char* str, int limitcount, bool writeendingzero=true){  int lc = limitcount;   while (*str != '\0' && lc-- > 0) *ptr++ = *str++;
                                                                                         if (writeendingzero){ if (lc > 0) *ptr++ = '\0'; else if (limitcount > 0) *(ptr-1) = '\0'; } return *this;  }
  char*         geti_szstr(){ char* result = ptr; while (*ptr != '\0') ptr++; ptr++; return result;  }
  char*         get_szstr(char* buf){ char* result = buf; while (*ptr != '\0') *buf++ = *ptr++; *buf = *ptr++; return result;  }
  BSBufler&     put_mem(const void* mem, size_t size){  memcpy(ptr, mem, size); ptr += size; return *this;  }
  void*         get_mem(void* mem, size_t size){  memcpy(mem, ptr, size); ptr += size; return mem;  }

public:
  BSBufler&       recput_uint8float32(uint8_t count, float* arr){  return put_uint8(count).nput_float32(arr, count); }
  uint8_t         recget_uint8float32(float* arr){  uint8_t result = get_uint8(); nget_float32(arr, result); return result; }
  uint8_t&        recgeti_uint8float32(float** arr){ uint8_t& result = geti_uint8(); *arr = (float*)ptr; skip32(result); return result; }
#define PUSHER_RECPUT(typecount) \
  BSBufler&       recput_##typecount##float32(typecount##_t count, float* arr){  return put_##typecount(count).nput_float32(arr, count); } \
  BSBufler&       recput_##typecount##float64(typecount##_t count, double* arr){  return put_##typecount(count).nput_float64(arr, count); } \
  typecount##_t   recget_##typecount##float32(float* arr){  typecount##_t result = get_##typecount(); nget_float32(arr, result); return result; } \
  typecount##_t&  recgeti_##typecount##float32(float** arr){ typecount##_t& result = geti_##typecount(); *arr = (float*)ptr; skip32(result); return result; } \
  typecount##_t   recget_##typecount##float64(double* arr){  typecount##_t result = get_##typecount(); nget_float64(arr, result); return result; } \
  typecount##_t&  recgeti_##typecount##float64(double** arr){ typecount##_t& result = geti_##typecount(); *arr = (double*)ptr; skip64(result); return result; } \
  
  PUSHER_RECPUT(uint16)   PUSHER_RECPUT(uint32)   PUSHER_RECPUT(uint64)
  
public:
  template<class T>  BSBufler&        skip_pod(){ ptr += sizeof(T); return *this; }
  template<class T>  T                get_pod(){ T result(*(T*)ptr); ptr += sizeof(T); return result; }
  template<class T>  T&               geti_pod(){ T* result((T*)ptr); ptr += sizeof(T); return *result; }
  template<class T>  BSBufler&        put_pod(const T& t){ memcpy(ptr, &t, sizeof(T)); ptr += sizeof(T); return *this; }
  
  template<class T>  T                peek_pod(){ return *(T*)ptr; }
  template<class T>  T&               peeki_pod(){ return *(T*)ptr; }
public:
  template<class T>  BSBufler&        recput_uint32struct(uint32_t count, T* arr){  return put_uint32(count).put_mem((const void*)arr, count*sizeof(T)); }
  template<class T>  uint32_t         recget_uint32struct(T* arr){  uint32_t result = get_uint32(); get_mem(arr, result*sizeof(T)); return result; }
  template<class T>  uint32_t&        recgeti_uint32struct(T** arr){ uint32_t& result = geti_uint32(); *arr = (T*)ptr; skip8(result*sizeof(T)); return result; }
#define PUSHER_RECSTRUCT(typecount) \
  template<class T>  BSBufler&      recput_##typecount##struct(typecount##_t count, T* arr){  return put_##typecount(count).put_mem((const void*)arr, count*sizeof(T)); } \
  template<class T>  typecount##_t  recget_##typecount##struct(T* arr){  typecount##_t result = get_##typecount(); get_mem(arr, result*sizeof(T)); return result; } \
  template<class T>  typecount##_t& recgeti_##typecount##struct(T** arr){ typecount##_t& result = geti_##typecount(); *arr = (T*)ptr; skip8(result*sizeof(T)); return result; }
  
  PUSHER_RECSTRUCT(uint8)   PUSHER_RECSTRUCT(uint16)  PUSHER_RECSTRUCT(uint64)
};

#endif // BSBUFLER_H
