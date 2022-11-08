#ifndef BSEXPANDERV_H
#define BSEXPANDERV_H

#include "ez/BSCArray.h"
#include "../BSParserBase.h"

#define BSEXP_MAXVAR    100
#define BSEXP_MAXVARLEN 300
#define BSEXP_MAXBUFFER 2048

class BSExpanderV_impl;
class BSExpVB: public BSParserB
{
private:
  BSExpanderV_impl*  pImpl;
  friend class BSExpVP;
public:
  BSExpVB();
  ~BSExpVB();
  int     process(char*   result, unsigned int dsize);
  int     set(parserkey_t key, const char* value);
public:
public:
  virtual int     uniprocess(void* result, unsigned int dsize){  return process((char*)result, dsize);        }
  virtual int     uniset(parserkey_t key, const void* value){ return set(key, (const char*)value);    }
};

class	BSVcb;
class BSExpVP: public BSParserP
{
private:
  BSExpanderV_impl*  pImpl;
private:
  unsigned        svarsCount;
  BSCArray<const char*, BSEXP_MAXVAR>  varLst;
  BSCArray<char [BSEXP_MAXVARLEN], BSEXP_MAXVAR>    nameDVarLst;
public:
  unsigned        getDVarsCnt() const { return (unsigned int)(varLst.size() - svarsCount); }
  dvar_t          getDVarAt(unsigned idx) const { return dvar_t(varLst[svarsCount + idx], svarsCount + idx); }
public:
  int     addSVars(const char*    vocab[][2], unsigned int count, parserkey_t* keys=NULL);     // { {"key1", "value1"} , {"key2", "value2" } };
  void    setSVoc(const BSVcb* pVcb);
  int     parse(const char* src);
public:
  BSExpVP(BSExpVB& pVB): svarsCount(0)
  {
    pImpl = pVB.pImpl;
  }
};

#endif // BSEXPANDERV_H
