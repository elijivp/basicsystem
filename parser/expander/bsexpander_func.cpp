#include "BSExpander_func.h"

#include <time.h>
#include <stdio.h>
#include <string.h>

#pragma warning (disable: 4996)

bool mystrcpy(char* dst, const char* src, unsigned int dstsize, unsigned int* srclen)
{
  unsigned int i=0;
  while (*src != '\0')
  {
    *dst++ = *src++;
    if (++i > dstsize - 1)
      return false;
  }
  *dst = '\0';
  if (srclen)
    *srclen = i;
  return true;
}

int    exr_void_func(void* arg, char* dst, unsigned maxlen)
{
  return mystrcpy(dst, (const char*)arg, maxlen)? 1 : -1;
}

int    exr_date_func(void* arg, char* dst, unsigned maxlen)
{
  eidate_t*  argdate = (eidate_t*)arg;
  
  switch (argdate->format)
  {
  case DF_NONE:     break;
  case DF_DDMMYY:   if (maxlen < 6) return -1;  sprintf(dst, "%02d%s%02d%s%02d", argdate->ploctime->tm_mday, argdate->delim, argdate->ploctime->tm_mon+1, argdate->delim, (argdate->ploctime->tm_year + 1900)%100); break;
  case DF_YYMMDD:   if (maxlen < 6) return -1;  sprintf(dst, "%02d%s%02d%s%02d", (argdate->ploctime->tm_year + 1900)%100, argdate->delim, argdate->ploctime->tm_mon+1, argdate->delim, argdate->ploctime->tm_mday); break;
  case DF_YYYYMMDD:   if (maxlen < 8) return -1;  sprintf(dst, "%04d%s%02d%s%02d", (argdate->ploctime->tm_year + 1900), argdate->delim, argdate->ploctime->tm_mon+1, argdate->delim, argdate->ploctime->tm_mday); break;
  default:        return -2; break;
  }
  return 1;
}


int    exr_time_func(void* arg, char* dst, unsigned maxlen)
{
  eitime_t*  argtime = (eitime_t*)arg;
  
  switch (argtime->format)
  {
  case TF_NONE:     break;
  case TF_HHMM:   if (maxlen < 4) return -1;  sprintf(dst, "%02d%s%02d", argtime->ploctime->tm_hour, argtime->delim, argtime->ploctime->tm_min); break;
  case TF_HHMMSS:   if (maxlen < 6) return -1;  sprintf(dst, "%02d%s%02d%s%02d", argtime->ploctime->tm_hour, argtime->delim, argtime->ploctime->tm_min, argtime->delim, argtime->ploctime->tm_sec); break;
  default:        return -2; break;
  }
  return 1;
}

void BSEVocTime::updateTime(const struct tm* ptime, const char* datedelim, const char *timedelim)
{
  if (ptime == NULL)
  {
    time_t      t;
    time(&t);
    ptime = localtime(&t);
  }
  //    memcpy(&loctime, ptime, sizeof(tm));
  
  char	buffer[64];
  
  // ddmmyy
  
  sprintf(buffer, "%02d%s%02d%s%02d", ptime->tm_mday, datedelim, ptime->tm_mon+1, datedelim, (ptime->tm_year + 1900)%100);
  append("ddmmyy", buffer);
  // ddmmyyyy
  sprintf(buffer, "%02d%s%02d%s%04d", ptime->tm_mday, datedelim, ptime->tm_mon+1, datedelim, ptime->tm_year + 1900);
  append("ddmmyyyy", buffer);
  // yymmdd
  sprintf(buffer, "%02d%s%02d%s%02d", (ptime->tm_year + 1900)%100, datedelim, ptime->tm_mon+1, datedelim, ptime->tm_mday);
  append("yymmdd", buffer);
  // yyyymmdd
  sprintf(buffer, "%04d%s%02d%s%02d", ptime->tm_year + 1900, datedelim, ptime->tm_mon+1, datedelim, ptime->tm_mday);
  append("yyyymmdd", buffer);
  // HHMMSS
  sprintf(buffer, "%02d%s%02d%s%02d", ptime->tm_hour, timedelim, ptime->tm_min, timedelim, ptime->tm_sec);
  append("HHMMSS", buffer);
  // HHMM
  sprintf(buffer, "%02d%s%02d", ptime->tm_hour, timedelim, ptime->tm_min);
  append("HHMM", buffer);
  
}


