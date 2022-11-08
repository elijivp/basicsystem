#include "BSExpanderV.h"

#include <ctype.h>
#include <string.h>

//#include <stdio.h>
//#include <QDebug>
#include "BSExpander_base.h"

class BSExpanderV_impl
{
public:
  struct  var_t
  {
    char    value[BSEXP_MAXVARLEN];
  };
  BSCArray<var_t, BSEXP_MAXVAR>    varlist;
  
  struct  pvo_t
  {
    int     offset;
    int     varidx;         // >=0: varlist, <0: vocab
  };
  BSCArray<pvo_t, BSEXP_MAXVAR>    pvolist;
public:
  char        save[BSEXP_MAXBUFFER];
  unsigned    savedlen;
  
  const	BSVcb*	pVcb;
public:
  BSExpanderV_impl(): savedlen(0), pVcb(0), flagParsed(false)
  {
    save[0] = '\0';
  }
  
  void        clear()
  {
    varlist.clear();
    pvolist.clear();
    save[savedlen = 0] = '\0';
    flagParsed = false;
  }
public:
  bool  flagParsed;
};
        

BSExpVB::BSExpVB()
{
  pImpl = new BSExpanderV_impl;
}

BSExpVB::~BSExpVB()
{
  delete pImpl;
}

int     BSExpVB::process(char *result, unsigned int dsize)
{
  if (pImpl->flagParsed == false)
    return EBP_NOTPARSED;
  char*   d=result, *dend = result + dsize - 1;
  const char*   s = &pImpl->save[0];
  const char*   cv;
  
  for (unsigned i=0; i<pImpl->pvolist.size(); i++)
  {
    //        qDebug()<<"PVO["<<i<<"]: IDX = "<<pImpl->pvolist[i].varidx<<"; Value = "<<pImpl->varlist[pImpl->pvolist[i].varidx].value<<"; offset = "<<pImpl->pvolist[i].offset;
    const char*   send = &pImpl->save[pImpl->pvolist[i].offset];
    while (d != dend && s != send)
      *d++ = *s++;
    int varindex = pImpl->pvolist[i].varidx;
    if (varindex < 0)
      cv = pImpl->pVcb->value(-varindex-1);
    else
      cv= pImpl->varlist[varindex].value;
    while (d != dend && *cv != '\0')
      *d++ = *cv++;
  }
  
  while (d != dend && *s != '\0')
    *d++ = *s++;
  if (*s != '\0')
    return EBP_OOMDST;
  *d = '\0';
  return EBP_NORMAL;
}

int     BSExpVB::set(parserkey_t key, const char* value)
{
  if (key >= pImpl->varlist.size())
    return EBS_KEYFAILURE;
  if (value == 0)
    return EBS_NULLVALUE;
  for (size_t i=0; i<sizeof(pImpl->varlist[key].value); i++)
  {
    pImpl->varlist[key].value[i] = *value;
    if (*value == '\0')
      return EBS_NORMAL;
    value++;
  }
  return EBS_OOMVALUE;
}

int    BSExpVP::addSVars(const char*    vocab[][2], unsigned int count, parserkey_t* keys)
{
  varLst.resize(svarsCount);
  pImpl->varlist.resize(svarsCount);
  nameDVarLst.clear();
  pImpl->pvolist.clear();
  pImpl->flagParsed = false;
  
  for (size_t i=0; i < count; i++)
  {
    if (vocab[i][0] == NULL || vocab[i][1] == NULL)
      continue;
    if (!varLst.add(vocab[i][0]))
      return EPS_OOMVALS;
    BSExpanderV_impl::var_t  var;
    strcpy(var.value, vocab[i][1]);
    if (!pImpl->varlist.add(var))
      return EPS_OOMVALS;
    if (keys)
      keys[i] = svarsCount;
    svarsCount++;
  }
  return EPS_NORMAL;
}

void     BSExpVP::setSVoc(const BSVcb*	pVcb)
{
  pImpl->pVcb = pVcb;   
}

int     BSExpVP::parse(const char* src)
{
  if (svarsCount == 0)
    pImpl->clear();
  else
  {
    pImpl->pvolist.clear();
    pImpl->varlist.resize(svarsCount);
  }
  
  char    varbuf[BSEXP_MAXVARLEN + 1];
  pImpl->savedlen = 0;    
  for (const char* s = src; *s != '\0'; s++)
  {       
    if (*s == '$')
    {
      if (*(s + 1) != '\0')
      {
        const char* ps = s+1;
        int skip = 0;
        while (isalnum(*ps) && skip < BSEXP_MAXVARLEN)
          varbuf[skip++] = *ps++;
        varbuf[skip] = '\0';            
        
        BSExpanderV_impl::pvo_t   pvo;
        pvo.offset = pImpl->savedlen;
        pvo.varidx = -1;
        
        int  varLstIdx = 0, varlstsize = (int)varLst.size();
        for (; varLstIdx < varlstsize; varLstIdx++)
          if (strcmp(varLst[varLstIdx], varbuf) == 0)
            break;
        if (varLstIdx == varlstsize)
        {
          if (pImpl->pVcb)
          {
            for (int i=0; i<(int)pImpl->pVcb->size(); i++)
              if (strcmp(pImpl->pVcb->key(i), varbuf) == 0)
              {
                varLstIdx = - i - 1;
                break;
              }
          }
          
          if (varLstIdx == varlstsize)
          {
            if (!nameDVarLst.resize(nameDVarLst.size() + 1))
              return EPP_OOMVARS;
            strcpy(nameDVarLst.back(), varbuf);
            
            varLst.add(nameDVarLst.back());
            
            BSExpanderV_impl::var_t  var;
            var.value[0] = '\0';
            if (!pImpl->varlist.add(var))
              return EPP_OOMVARS;
          }
        }
        
        pvo.varidx = varLstIdx;
        
        s = ps;
        if (*s == '$')
          s++;
        
        if (!pImpl->pvolist.add(pvo))
          return 3;
      }
      s--;
    }
    else
    {
      pImpl->save[pImpl->savedlen++] = *s;
      if (pImpl->savedlen + 1 >= sizeof(pImpl->save))
        return EPP_OOMINPUT;
    }
  } // for src
  
  pImpl->save[pImpl->savedlen] = '\0';
  pImpl->flagParsed = true;
  
  return EPP_NORMAL;
}

