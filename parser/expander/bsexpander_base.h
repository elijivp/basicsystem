#ifndef BSEXPANDER_BASE_H
#define BSEXPANDER_BASE_H


enum    DATEFMT {   DF_NONE, DF_DDMMYY, DF_YYYYMMDD, DF_YYMMDD   };
enum    TIMEFMT {   TF_NONE, TF_HHMMSS, TF_HHMM };


class   BSVcb
{
protected:
  unsigned int    vocount;
  const char*     (*vocab)[2];
protected:
  BSVcb(): vocount(0), vocab(0) {}
public:
  virtual ~BSVcb(){}
public:
  const char*		key(unsigned int idx)	const {	return vocab[idx][0];	}
  const char*		value(unsigned int idx)	const {	return vocab[idx][1];	}
  unsigned int	size() const {	return vocount;		}
};

class	BSVcbConst: public BSVcb
{
protected:
  BSVcbConst(const BSVcbConst&);
public:
  BSVcbConst(const char* (*dynvocab)[2], unsigned int count): BSVcb(){	vocab = (const char*(*)[2])dynvocab; vocount = count; 	}
  BSVcbConst(char* (*dynvocab)[2], unsigned int count): BSVcb(){	vocab = (const char*(*)[2])dynvocab; vocount = count; 	}
};

#include <string.h>
#include "ez/BSPairs.h"

//template <class SKELETON, unsigned int VALLEN>
//class	BSVcbBalanced: public BSVcb
//{
//protected:
//  SKELETON        _skeleton;
//public:
//  BSVcbBalanced(): BSVcb(){	vocab = _skeleton.vocab(); 	}
//  void	append(const char*	k, const char*	v){		if (vocount < SIZE){	_skeleton.set(vocount, k, v);	vocount++;		}	 }
//  void	append_u(const char*	k, const char*	v){		for (unsigned int i=0; i<vocount; i++)	if (strcmp(_skeleton[i].key, k) == 0){	_skeleton.set(i, k, v);	return;	}	append(k,v);	}
//  void	clear(){	vocount = 0;	}
////  char*		key(int idx)		 {	return __vocab[idx].key;	}
////  char*		value(int idx)		 {	return __vocab[idx].value;	}
//};

template <unsigned int SIZE, unsigned int VALLEN>
class	BSVcbStatic: public BSVcb
{
public:
  enum	{	MAXSIZE = SIZE};
protected:
  const char*     _vocab[SIZE][2];
  typedef   char keyfield_t[32];
  typedef   char valuefield_t[VALLEN];
  bspair_key_t<keyfield_t, valuefield_t>    __vocab[SIZE];
protected:
  BSVcbStatic(const BSVcbStatic&);
  void	set(unsigned int idx, const char*	k, const char*	v){	strcpy(__vocab[idx].key, k);	strcpy(__vocab[idx].value, v);	 }
public:
  BSVcbStatic(): BSVcb(){	for (unsigned int i=0; i<SIZE; i++){ _vocab[i][0] = __vocab[i].key; _vocab[i][1] = __vocab[i].value; }	vocab = _vocab; 	}
  void	append(const char*	k, const char*	v){		if (vocount < SIZE){	set(vocount, k, v);	vocount++;		}	 }
  void	append_u(const char*	k, const char*	v){		for (unsigned int i=0; i<vocount; i++)	if (strcmp(__vocab[i].key, k) == 0){	set(i, k, v);	return;	}	append(k,v);	}
  void	clear(){	vocount = 0;	}
  char*		key(int idx)		 {	return __vocab[idx].key;	}
  char*		value(int idx)		 {	return __vocab[idx].value;	}
};

class	BSVcbWeirdDynSkeleton: public BSVcb
{
protected:
  const char*     (*_vocab)[2];
  unsigned int    _maxcount;
protected:
  BSVcbWeirdDynSkeleton(const BSVcbWeirdDynSkeleton&);
  void	set(unsigned int idx, const char*	k, const char*	v){	_vocab[idx][0] = k;	_vocab[idx][1] = v;	}
public:
  BSVcbWeirdDynSkeleton(unsigned int maxcount=0): BSVcb(), _vocab(NULL), _maxcount(maxcount)
  {
    resize(maxcount);
  }
  ~BSVcbWeirdDynSkeleton(){ if (_maxcount) delete []_vocab; }
  void  resize(unsigned int maxcount)
  {
    if (_maxcount) delete []_vocab;
    _maxcount = maxcount;
    if (_maxcount)
    {
      _vocab = new const char*[maxcount][2];
      for (unsigned int i=0; i<maxcount; i++)
        _vocab[i][0] = _vocab[i][1] = NULL;
      vocab = _vocab;
    }
  }
  void	append(const char*	k, const char*	v){		if (vocount < _maxcount){	set(vocount, k, v);	vocount++;		}	 }
  void	append_u(const char*	k, const char*	v){		for (unsigned int i=0; i<vocount; i++)	if (strcmp(_vocab[i][0], k) == 0){	set(i, k, v);	return;	}	append(k,v);	}
  void	clear(){	vocount = 0;	}
};



#endif // BSEXPANDER_BASE_H
