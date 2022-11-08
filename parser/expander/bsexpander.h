#ifndef BSExpander_H
#define BSExpander_H

#include "BSExpander_base.h"

// stdheaders: <memory.h> <vector> <time.h> <stdio.h> <ctype.h>
// dependencies: hashchar

// ALL STRING LENGTHS IN METHODS AND FUNCTIONS
// COMPUTED WITH ENDING ZERO, i.e. maxlen param in func means maxlen-1 for data and 1 for '\0'


// errcodes:    0 - normal
//              1 - not enought dst length
//              2 - % mismatch (warning)
//              3 - unknown key
//              4 - too long input
//              ..-1 - func errcodes

// prototype of stored keys' function
// arguments:   fn_arg,  dst,  maxlen (see warning before)
// return: count of words copyed (>=0) or errcode(<0)
typedef int     (*exr_getv_t)(void*, char*, unsigned);

// prototype of external function
// arguments:   fn_arg,  src, dst,  maxlen (see warning before)
// return: count of words copyed (>=0) or errcode(<0)
typedef int     (*exr_full_t)(void*, const char*, char*, unsigned);

class BSExpander_impl;
class BSExpander
{
public:
  void    set(const char* src, const char* dst);
  void    set(const char* src, exr_getv_t pfn, void *argument);
  
  int     process(char* srcdst, unsigned int sdsize) const ;
  int     process(const char* src, char* dst, unsigned int dsize) const ;
public:
  int     operator()(const char* src, char* dst, unsigned int dlen) const 
  {
    return process(src, dst, dlen);
  }
  int     operator()(char* srcdst, unsigned int sdlen) const 
  {
    return process(srcdst, sdlen);
  }
private:
  BSExpander_impl*  pimpl;
public:
  BSExpander(DATEFMT=DF_NONE, const char* datedelimiter="", TIMEFMT=TF_NONE, const char* timedelimiter="");
  ~BSExpander();
public:
  exr_full_t  set_prefunc(exr_full_t, void* argument);
  exr_full_t  set_postfunc(exr_full_t, void* argument);
public:
  void        updatetime();
};

#endif // BSExpander_H
