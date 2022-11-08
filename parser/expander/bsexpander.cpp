#include "BSExpander.h"

#include <memory.h>
#include <vector>
#include <time.h>
#include <stdio.h>
#include <ctype.h>

#ifdef QT_VERSION
#include <QDebug>
#endif

#define     EXP_MAXPRINT 10
#define     EXP_MAXKEYLEN 30
#define     EXP_MAXVALUELEN 30

#include "../hashchar/BSHashAscii.h"

typedef char expkey_t[EXP_MAXKEYLEN];
typedef char expvalue_t[EXP_MAXVALUELEN];

#include "BSExpander_func.h"


struct  val_t
{
  expkey_t        key;
  unsigned        keylen;
  exr_getv_t      func;
  void            *func_arg;
  expvalue_t      value;
  val_t(): keylen(0),func_arg(NULL){}
  val_t(const val_t& cpy)
  {
    memcpy(this, &cpy, sizeof(val_t));
    if (cpy.func_arg == cpy.value)        
      this->func_arg = this->value;
  }
};

class BSExpander_impl
{
public:
  typedef std::vector<val_t>      exps_t;
  exps_t                          exsets[26];
  struct tm                       loctime;
  
  exr_full_t                      prefunc;
  void*                           prefunc_arg;
  exr_full_t                      postfunc;
  void*                           postfunc_arg;
  
  eidate_t                        eidate;
  eitime_t                        eitime;
  
  BSHashAsciiS                    has;
public:
  char        save[2048];
  unsigned    savedlen;
public:
  BSExpander_impl(): has(26)
  {
    prefunc = NULL;
    prefunc_arg = NULL;
    postfunc = NULL;
    postfunc_arg = NULL;
    eidate.ploctime = &loctime;
    eitime.ploctime = &loctime;
    
    save[0] = '\0';
    savedlen = 0;
    updatetime();
  }
  
  void        insert(const val_t& newval)
  {
    int idx = has.hash(newval.key[0]);
    if (idx>=0)
    {
      bool    inserted = false;
      for (exps_t::iterator iter = exsets[idx].begin(); iter != exsets[idx].end(); iter++)
      {
        if (iter->keylen < newval.keylen)
        {
          exsets[idx].insert(iter, newval);
          inserted = true;
          break;
        }
      }
      if (!inserted)
        exsets[idx].push_back(newval);
    }
  }
  void        updatetime()
  {
    time_t      t;
    time(&t);
    struct tm*  ptime = localtime(&t);
    memcpy(&loctime, ptime, sizeof(tm));
  }
  
#ifdef QT_VERSION
  void        print()
  {
    for (int i=0; i<sizeof(expsets) / sizeof(exps_t); i++)
    {
      qDebug()<<"["<<i<<"]:";
      for (exps_t::iterator iter = exsets[i].begin(); iter != exsets[i].end(); iter++)
      {
        qDebug()<<"{ "<<iter->key<<"("<<iter->keylen<<"): "<<iter->value<<"}; ";
      }
    }
  }
#endif
};

BSExpander::BSExpander(DATEFMT df, const char *datedelimiter, TIMEFMT tf, const char *timedelimiter)
{
  pimpl = new BSExpander_impl;
  
  pimpl->eidate.format = df;
  strncpy(pimpl->eidate.delim, datedelimiter, sizeof(pimpl->eidate.delim));
  pimpl->eitime.format = tf;
  strncpy(pimpl->eitime.delim, timedelimiter, sizeof(pimpl->eitime.delim));
  if (df != DF_NONE)
    set("date", exr_date_func, &pimpl->eidate);
  if (tf != TF_NONE)
    set("time", exr_time_func, &pimpl->eitime);
}

BSExpander::~BSExpander()
{
  delete pimpl;
}

exr_full_t BSExpander::set_prefunc(exr_full_t fn, void *argument)
{
  exr_full_t tmp = pimpl->prefunc;
  pimpl->prefunc = fn;
  pimpl->prefunc_arg = argument;
  return tmp;
}

exr_full_t BSExpander::set_postfunc(exr_full_t fn, void *argument)
{
  exr_full_t tmp = pimpl->postfunc;
  pimpl->postfunc = fn;
  pimpl->postfunc_arg = argument;
  return tmp;
}

void BSExpander::updatetime()
{
  pimpl->updatetime();
}

void    BSExpander::set(const char* src, const char* dst)
{
  val_t   val;
  strcpy(val.key, src);
  val.keylen = strlen(val.key);
  strcpy(val.value, dst);
  val.func_arg = (void*)val.value;
  val.func = exr_void_func;
  pimpl->insert(val);
}

void    BSExpander::set(const char* src, exr_getv_t pfn, void* argument)
{
  val_t   val;
  strcpy(val.key, src);
  val.keylen = strlen(val.key);
  
  strcpy(val.value, "");
  val.func = pfn;
  val.func_arg = argument;
  
  pimpl->insert(val);
}


int     BSExpander::process(char* srcdst, unsigned int sdsize) const
{
  if (sdsize > sizeof(pimpl->save))
    return 4;
  if (!mystrcpy(pimpl->save, srcdst, sizeof(pimpl->save), &pimpl->savedlen))
    return 4;
  return process(pimpl->save, srcdst, sdsize);
}

int     BSExpander::process(const char* src, char* dst, unsigned int dsize) const
{
  int     retcode=0;
  char*   d = dst;
  bool    inPercent = false;
  
  if (pimpl->save[0] == '\0')
  {
    if (!mystrcpy(pimpl->save, src, sizeof(pimpl->save), &pimpl->savedlen))
      return 4;
  }
  
  for (char* s = &pimpl->save[0]; *s != '\0';)
  {       
    if (*s == '$')
    {
      if (*(s + 1) != '\0')
      {
        *d = '\0';
        
        unsigned lastslen = pimpl->savedlen - (s + 1 - pimpl->save);
        unsigned lastdlen = dsize - (d - dst) - 1;
        const char*    keyword = s+1;
        int      resultlen = 0;
        int      copyed = 0;
        
        // prefunc
        if (copyed <= 0 && pimpl->prefunc != NULL)
        {
          char* ps = s+1;   while (isalnum(*ps))    ps++;
          if (ps - keyword > 0)
          {
            char    tmp = *ps;
            *ps = '\0';
            copyed = (*pimpl->prefunc)(pimpl->prefunc_arg, keyword, d, lastdlen);
            if (copyed > 0)
              resultlen = ps - keyword;
            *ps = tmp;
          }
        }
        
        // standard
        if (copyed <= 0)
        {
          int idx = pimpl->has.hash(*(s+1));
          if (idx >= 0)
          {
            for (BSExpander_impl::exps_t::const_iterator iter = pimpl->exsets[idx].begin(); iter != pimpl->exsets[idx].end(); iter++)
            {
              if (iter->keylen <= lastslen)
              {
                if (strncmp(iter->key, keyword, iter->keylen) == 0)
                {
                  copyed = iter->func(iter->func_arg, d, lastdlen);
                  if (copyed >= 0)
                    resultlen = iter->keylen;
                  break;
                }
              }
            }
          }
        }
        
        // postfunc
        if (copyed <= 0 && pimpl->postfunc != NULL)
        {
          char* ps = s+1;   while (isalnum(*ps))    ps++;
          if (ps - keyword > 0)
          {
            char    tmp = *ps;
            *ps = '\0';
            copyed = (*pimpl->postfunc)(pimpl->postfunc_arg, keyword, d, lastdlen);
            if (copyed > 0)
              resultlen = ps - keyword;
            *ps = tmp;
          }
        }
        
        if (copyed > 0)
        {
          resultlen += 1; //startsymbol
          s += resultlen;
          while (*d != '\0')  d++;
          continue;
        }
        else
        {
          int maxpr = lastdlen > EXP_MAXPRINT? EXP_MAXPRINT : lastdlen;
          strncpy(dst, s+1, maxpr);
          
          retcode = copyed == 0? 3 : copyed;
          break;
        }
      }
    }
    else if (*s == '%')
    {
      inPercent = !inPercent;
      s++;
      continue;
    }
    else 
    {
      if (inPercent)
      {
        char    letters[] = {   'd', 'm', 'y', 'H', 'M', 'S'   };
        int     maxlens[] = {    2 ,  2,   4,   2,   2,   2    };
        int     values[] =  {   pimpl->loctime.tm_mday,
                                pimpl->loctime.tm_mon+1,
                                pimpl->loctime.tm_year + 1900,
                                pimpl->loctime.tm_hour,
                                pimpl->loctime.tm_min,
                                pimpl->loctime.tm_sec,
                            };
        const char* vars[] = {  "%01d", "%02d", "%03d", "%04d" };
        int     passblock[] = {   1, 10, 100, 1000, 10000, 100000, 1000000 };
        
        int passed = 0;
        for (unsigned int i=0; i< sizeof(letters) / sizeof(char); i++)
        {
          if (*s == letters[i])
          {
            passed = 1;
            for (int j=1; j<maxlens[i]; j++)
              if (*(s+j) == letters[i])
                passed++;
              else
                break;
            
            if (passed > 1)
            {
              int value = values[i] % passblock[passed];
              sprintf(d, vars[passed-1], value);
              d += passed;
              s += passed;
            }
            break;
          }
        }
        if (passed > 1)
        {
          continue;
        }
      }
    }
    *d++ = *s++;
    
    if (unsigned(d - dst) > dsize-1)
    {
      retcode = 1;
      break;
    }
  } // for src
  
  *d = '\0';
  
  if (retcode == 0)
  {
    if (inPercent)
      retcode = 2;
  }    
  
  pimpl->save[0] = '\0';
  return retcode;
}
