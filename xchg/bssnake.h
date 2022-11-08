#ifndef BSSNAKE_H
#define BSSNAKE_H

#include <memory.h>

#ifndef headertype
#warning "headertype is not definded. using default <int>"
#define headertype  unsigned int
#endif

struct	BPSnake
{
  headertype              HEADER;
  mutable unsigned long	nMDRealSize;
  unsigned long           nMDLimitSize;
  mutable unsigned long	nDRealSize;
  unsigned long           nDLimitSize;
  bool                    bMDStrict;
  int                     nResultCode;
  BPSnake                 *pSnakeNext;
  
  BPSnake(): HEADER(0), nMDRealSize(0), nMDLimitSize(0), nDRealSize(0), nDLimitSize(0), bMDStrict(true), nResultCode(0), pSnakeNext(NULL){}
  BPSnake(int resultcode, headertype header, unsigned long mdlimitsize, unsigned long dlimitsize, bool mdstrict):
    HEADER(header), nMDRealSize(mdlimitsize), nMDLimitSize(mdlimitsize), 
    nDRealSize(dlimitsize), nDLimitSize(dlimitsize), 
    bMDStrict(mdstrict), nResultCode(resultcode), pSnakeNext(NULL)
  {  }
  BPSnake(const BPSnake& sn): HEADER(sn.HEADER), 
    nMDRealSize(sn.nMDRealSize), nMDLimitSize(sn.nMDLimitSize), 
    nDRealSize(sn.nDRealSize), nDLimitSize(sn.nDLimitSize), 
    bMDStrict(sn.bMDStrict), nResultCode(sn.nResultCode), pSnakeNext(NULL)
  {	}
};

class BSSnake
{
public:
  virtual	const BPSnake*      analyseHeader(const headertype header) const =0;
  virtual	const BPSnake*      analyseCode(int code) const =0;
  virtual unsigned int        getLimitSize() const =0;
  virtual ~BSSnake(){}
};

class BSSnakeOnce: public BSSnake
{
private:
  BPSnake			*m_hpSnake;
public:
  BSSnakeOnce(const BPSnake& snake)
  {
    m_hpSnake = new BPSnake(snake);
    const BPSnake	*pSeqOrig = &snake;
    BPSnake	*pSeqCopy = m_hpSnake;
    while ( (pSeqOrig = pSeqOrig->pSnakeNext) != NULL)
    {
      pSeqCopy->pSnakeNext = new BPSnake(*pSeqOrig);
      pSeqCopy = pSeqCopy->pSnakeNext;
    }
    pSeqCopy->pSnakeNext = NULL;
  }
  
  BSSnakeOnce(unsigned int count, const BPSnake snakes[])
  {
    if (count == 0)
    {
      m_hpSnake = NULL;
      return;
    }
    m_hpSnake = new BPSnake(snakes[0]);
    BPSnake		*pSeqCopy = m_hpSnake;
    for (unsigned int i=1; i<count; i++)
    {
      pSeqCopy->pSnakeNext = new BPSnake(snakes[i]);
      pSeqCopy = pSeqCopy->pSnakeNext;
    }
    pSeqCopy->pSnakeNext = NULL;
  }
  
  virtual ~BSSnakeOnce()
  {
    BPSnake		*pSeq = m_hpSnake;
    while (pSeq != NULL)
    {
      BPSnake* tmp = pSeq->pSnakeNext;
      delete pSeq;
      pSeq = tmp;
    }
  }
  
  virtual	BPSnake*	analyseHeader(const headertype header) const
  {
    for (BPSnake* result = m_hpSnake; result != NULL; result = result->pSnakeNext)
      if (result->HEADER == header)
        return result;
    return NULL;
  }	
  virtual	BPSnake*	analyseCode(int code) const
  {
    if (m_hpSnake->nResultCode == code)
    {
      return m_hpSnake;
    }
    return NULL;
  }
  
  const BPSnake*	getSnake() const
  {
    return m_hpSnake;
  }
  
  unsigned int        getLimitSize() const
  {
    unsigned int result = 0;
    for (BPSnake *psnake = m_hpSnake; psnake != NULL; psnake = psnake->pSnakeNext)
    {
      if (result < psnake->nMDLimitSize + psnake->nDLimitSize)
        result = psnake->nMDLimitSize + psnake->nDLimitSize;
    }
    return result;
  }
};

class BSSnakeMulti: public BSSnake
{
protected:
  BPSnake			**m_pSnakes;
  unsigned int	m_nSnakesCount;
public:
  BSSnakeMulti(const BPSnake*	snakes, unsigned short	snakescount)
  {
    m_nSnakesCount = snakescount;
    m_pSnakes = new BPSnake*[snakescount];
    for (unsigned int i=0; i<m_nSnakesCount; i++)
    {
      m_pSnakes[i] = new BPSnake(snakes[i]);
      const BPSnake	*pSeqOrig = &snakes[i];
      BPSnake *pSeqCopy = m_pSnakes[i];
      while ( (pSeqOrig = pSeqOrig->pSnakeNext) != NULL)
      {
        pSeqCopy->pSnakeNext = new BPSnake(*pSeqOrig);
        pSeqCopy = pSeqCopy->pSnakeNext;
      }
      pSeqCopy->pSnakeNext = NULL;
    }
  }
  ~BSSnakeMulti()
  {	
    for (unsigned int i=0; i<m_nSnakesCount; i++)
    {
      BPSnake		*pSeq = m_pSnakes[i];
      while (pSeq != NULL)
      {
        BPSnake* tmp = pSeq->pSnakeNext;
        delete pSeq;
        pSeq = tmp;
      }
    }
    delete []m_pSnakes;
  }
  
  virtual BPSnake*	analyseHeader(const headertype header) const
  {
    for (unsigned int i=0; i<m_nSnakesCount; i++)
    {
      if (m_pSnakes[i]->HEADER == header)
        return m_pSnakes[i];
    }
    return NULL;
  }
  
  virtual	BPSnake*	analyseCode(int code) const
  {
    for (unsigned int i=0; i<m_nSnakesCount; i++)
    {
      if (m_pSnakes[i]->nResultCode == code)
        return m_pSnakes[i];
    }
    return NULL;
  }
};

#endif // BSSNAKE_H
