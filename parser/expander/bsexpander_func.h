#ifndef BSEXPANDER_FUNC_H
#define BSEXPANDER_FUNC_H

#include "BSExpander_base.h"

struct                          eidate_t
{
  DATEFMT                         format;
  char                            delim[24];
  struct tm                       *ploctime;
};
struct                          eitime_t
{
  TIMEFMT                         format;
  char                            delim[24];
  struct tm                       *ploctime;
};

bool   mystrcpy(char* dst, const char* src, unsigned int dstsize, unsigned int* srclen=0);
int    exr_void_func(void* arg, char* dst, unsigned maxlen);
int    exr_date_func(void* arg, char* dst, unsigned maxlen);
int    exr_time_func(void* arg, char* dst, unsigned maxlen);

struct tm;
class   BSEVocTime: public BSVcbStatic<10, 64>
{
public:
  BSEVocTime(const struct tm* ptime, const char* datedelim="", const char* timedelim="") { updateTime(ptime, datedelim, timedelim); }
  BSEVocTime(const char* datedelim="", const char* timedelim="") { updateTime(0, datedelim, timedelim); }
  void    updateTime(const struct tm* =0, const char* datedelim="", const char* timedelim="");
};


#endif // BSEXPANDER_FUNC_H
