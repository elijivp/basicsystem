/***********************************************************************/
// Обозначение файла:            BS3DMDDMemory.h
// Назначение:             Базовый класс и несколько реализаций управления памятью
//							Есть реализации с синхронизацией и без
// Входные данные:					адреса областей памяти размера, достаточного принять всю поступающую от 
//										режима информацию
// Выходные данные:					
// :              Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSMEMORY_H
#define BSMEMORY_H

#include <memory.h>

#ifdef QT_USE
#include <QMutex>
#include <QWaitCondition>
#include <QSemaphore>
#include <QDebug>


#ifndef QT_NO_USERDATA
struct  BSUOD_MEM: public QObjectUserData
{
  class BSMemory* pmem;
  BSUOD_MEM(BSMemory* mem): pmem(mem) {}
};
#endif //QT_NO_USERDATA

#endif

class BSMemory
{
public:
  virtual void	innerGetMemory(char*& pbuffer)=0;
  virtual void	innerToOuter(unsigned int iSize, unsigned int offset = 0)=0;
  virtual void	outerPreGetMemory(char*& pbuffer)=0;
  virtual void	outerGetMemory(char*& pbuffer)=0;
  virtual void	outerReleaseMemory()=0;
  virtual ~BSMemory(){}
};

class BSMemory1BufNoSync: public BSMemory
{
protected:
  char*	pBuf;
public:
  BSMemory1BufNoSync(char* ptrBuf): pBuf(ptrBuf){}
  virtual void	innerGetMemory(char*& pbuffer){	pbuffer = pBuf;	}
  virtual void	innerToOuter(unsigned int, unsigned int=0){}
  virtual void	outerPreGetMemory(char*& pbuffer){	pbuffer = pBuf;	}
  virtual void	outerGetMemory(char*& pbuffer){	pbuffer = pBuf;	}
  virtual void	outerReleaseMemory(){}
};

template <int stepsCount>
class BSMemoryFixedStepsNoSync: public BSMemory
{
protected:
  char*	pBuf;
  unsigned int  stepIn, stepOut;
  unsigned int  offsets[stepsCount];
public:
  BSMemoryFixedStepsNoSync(char* ptrBuf): pBuf(ptrBuf), stepIn(0), stepOut(0){  for (int i=0; i<stepsCount; i++) offsets[i] = 0;  }
  virtual void	innerGetMemory(char*& pbuffer){ pbuffer = pBuf + offsets[stepIn]; }
  virtual void	innerToOuter(unsigned int iSize, unsigned int= 0){  if (stepIn + 1 >= stepsCount) offsets[stepIn = 0] = 0; else{ offsets[stepIn + 1] = offsets[stepIn] + iSize;  stepIn++; } } 
  virtual void	outerPreGetMemory(char*& pbuffer){  pbuffer = pBuf + offsets[stepOut >= stepsCount? 0 : stepOut];  }
  virtual void	outerGetMemory(char*& pbuffer){  pbuffer = pBuf + offsets[stepOut]; }
  virtual void	outerReleaseMemory(){ stepOut = stepOut + 1 >= stepsCount? 0 : stepOut + 1; }
};

#ifdef QT_USE
class BSMemory1BufNoSyncDbg: public BSMemory
{
protected:
  char*	pBuf;
  int     nInnerCounter;
  int     nOuterCounter;
public:
  BSMemory1BufNoSyncDbg(char* ptrBuf): pBuf(ptrBuf), nInnerCounter(0), nOuterCounter(0){}
  
  virtual void	innerGetMemory(char*& pbuffer){	if (nOuterCounter) qDebug()<<"Debug innerGetMemory(): outer wasnt released"; nInnerCounter++;  pbuffer = pBuf;	}
  virtual void	innerToOuter(unsigned int, unsigned int=0){ nInnerCounter--; if (nInnerCounter<0){ qDebug()<<"Debug innerToOuter(): negative counter"; nInnerCounter=0;}}
  virtual void	outerPreGetMemory(char*& pbuffer){	if (nInnerCounter) qDebug()<<"Debug outerPreGetMemory(): inner wasnt released";    pbuffer = pBuf;	}
  virtual void	outerGetMemory(char*& pbuffer){	if (nInnerCounter) qDebug()<<"Debug outerGetMemory(): inner wasnt released"; nOuterCounter++;  pbuffer = pBuf;	}
  virtual void	outerReleaseMemory(){  nOuterCounter--; if (nOuterCounter<0){ qDebug()<<"Debug outerReleaseMemory(): negative counter"; nOuterCounter=0;} }
};
#endif

class BSMemory2BufNoSync: public BSMemory
{
protected:
  char*	pInnerBuf;
  char*	pOuterBuf;
public:
  BSMemory2BufNoSync(	char* ptrInnerBuf, char* ptrOuterBuf): 
    pInnerBuf(ptrInnerBuf), pOuterBuf(ptrOuterBuf){}
  
  virtual void	innerGetMemory(char*& pbuffer)
  {	
    pbuffer = pInnerBuf;	
  }
  
  virtual void	innerToOuter(unsigned int iMDsize, unsigned int offset = 0)
  {
    memcpy(pOuterBuf + offset, (const char*)pInnerBuf + offset, iMDsize);
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {
    pbuffer = pOuterBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {	
    pbuffer = pOuterBuf;	
  }
  virtual void	outerReleaseMemory(){}
};

class BSMemory2BufSwapNoSync: public BSMemory
{
protected:
  char*	pInnerBuf;
  char*	pOuterBuf;
public:
  BSMemory2BufSwapNoSync(	char* ptrInnerBuf, char* ptrOuterBuf): 
    pInnerBuf(ptrInnerBuf), pOuterBuf(ptrOuterBuf){}
  
  virtual void	innerGetMemory(char*& pbuffer)
  {	
    pbuffer = pInnerBuf;
  }
  
  virtual void	innerToOuter(unsigned int /*iMDsize*/, unsigned int /*offset*/ = 0)
  {
    char* tmp = pOuterBuf;
    pOuterBuf = pInnerBuf;
    pInnerBuf = tmp;
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {
    pbuffer = pOuterBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {	
    pbuffer = pOuterBuf;	
  }
  virtual void	outerReleaseMemory(){}
};


class BSMemoryNBufNoSync: public BSMemory
{
protected:
  unsigned	int	m_nReaders;
  char*		pInnerBuf, **pOuterBuf;
  unsigned	int m_nCounter;
public:
  BSMemoryNBufNoSync(unsigned int readerscount, char* ptrInnerBuf, char* ptrOuterBuf[]): 
    m_nReaders(readerscount), pInnerBuf(ptrInnerBuf)
  {
    pOuterBuf = new char*[m_nReaders];
    for (unsigned int i=0; i<m_nReaders; i++)
    {
      pOuterBuf[i] = ptrOuterBuf[i];
    }
  }
  ~BSMemoryNBufNoSync()
  {
    delete []pOuterBuf;
  }
  
  virtual void	innerGetMemory(char*& pbuffer){	pbuffer = pInnerBuf;	}
  virtual	void	innerToOuter(unsigned int iMDsize, unsigned int offset = 0)
  {
    for (unsigned int i=0; i<m_nReaders; i++)
    {
      memcpy(pOuterBuf[i] + offset, (const char*)pInnerBuf + offset, iMDsize);
    }
    m_nCounter = 0;
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    pbuffer = pOuterBuf[0];
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    if (m_nCounter < m_nReaders)
    {
      pbuffer = pOuterBuf[m_nCounter++];
    }
    else
      pbuffer = NULL;
  }
  virtual void	outerReleaseMemory(){	}
};

#ifdef QT_USE

class BSMemory1Buf: public BSMemory1BufNoSync
{
protected:
  QMutex	mtx;
public:
  BSMemory1Buf(char* ptrBuf): BSMemory1BufNoSync(ptrBuf){}
  
  virtual void	innerGetMemory(char*& pbuffer)
  {		
    mtx.lock();	
    BSMemory1BufNoSync::innerGetMemory(pbuffer);	
  }
  
  virtual void	innerToOuter(unsigned int, unsigned int)
  {
    mtx.unlock();
  }
  
  virtual void	outerGetMemory(char*& pbuffer)
  {	
    mtx.lock();
    BSMemory1BufNoSync::outerGetMemory(pbuffer);
  }
  virtual void	outerReleaseMemory()
  {
    BSMemory1BufNoSync::outerReleaseMemory();
    mtx.unlock();
  }
};

/// HardLimit not specified
template <int maxSteps>
class BSMemoryFarSteps: public BSMemory
{
protected:
  char*	pBuf;
  unsigned int  nSoftLimit;
  unsigned int  stepIn, stepOut;
  unsigned int  offsets[maxSteps];
  QMutex        mtx;
public:
  BSMemoryFarSteps(char* ptrBuf, unsigned int softlimit): pBuf(ptrBuf), nSoftLimit(softlimit), stepIn(0), stepOut(0){  offsets[0] = 0;  }
  virtual void	innerGetMemory(char*& pbuffer){ mtx.lock(); pbuffer = pBuf + offsets[stepIn]; mtx.unlock();  }
  virtual void	innerToOuter(unsigned int iSize, unsigned int offset = 0){ if (iSize > 0){  mtx.lock();  offsets[stepIn + 1] = offsets[stepIn] + iSize;  if (offsets[stepIn + 1] >= nSoftLimit){ offsets[stepIn + 1] = 0; stepIn = 0; } else stepIn++;  mtx.unlock(); } } 
  virtual void	outerPreGetMemory(char*& pbuffer){  pbuffer = pBuf + offsets[stepOut >= maxSteps? 0 : stepOut];  }
  virtual void	outerGetMemory(char*& pbuffer){ mtx.lock(); pbuffer = pBuf + offsets[stepOut]; mtx.unlock(); }
  virtual void	outerReleaseMemory(){ mtx.lock(); stepOut++; if (offsets[stepOut] == 0) stepOut = 0;  mtx.unlock(); }
};


//class BSMemory2Buf: public BSMemory2BufNoSync
//{
//protected:
//  QMutex	mtxOuter;
//public:
//  BSMemory2Buf(	char* ptrInnerBuf, char* ptrOuterBuf): 
//    BSMemory2BufNoSync(ptrInnerBuf, ptrOuterBuf){}
  
//  virtual void	innerToOuter(unsigned int iMDsize, unsigned int offset = 0)
//  {
//    mtxOuter.lock();
//    memcpy(pOuterBuf + offset, (const char*)pInnerBuf + offset, iMDsize);
//    mtxOuter.unlock();
//  }
  
//  virtual void	outerPreGetMemory(char*& pbuffer)
//  {	
//    pbuffer = pOuterBuf;	
//  }
//  virtual void	outerGetMemory(char*& pbuffer)
//  {
//    mtxOuter.lock();
//    pbuffer = pOuterBuf;
//  }
//  virtual void	outerReleaseMemory()
//  {		
//    mtxOuter.unlock();	
//  }
//};

class BSMemory2BufSwap: public BSMemory2BufSwapNoSync
{
protected:
  QMutex	mtxOuter;
public:
  BSMemory2BufSwap(	char* ptrInnerBuf, char* ptrOuterBuf): 
    BSMemory2BufSwapNoSync(ptrInnerBuf, ptrOuterBuf){}
  
  virtual void	innerToOuter(unsigned int iMDsize, unsigned int offset = 0)
  {
    mtxOuter.lock();
    char* tmp = pOuterBuf;
    pOuterBuf = pInnerBuf;
    pInnerBuf = tmp;
    mtxOuter.unlock();
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    pbuffer = pOuterBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    mtxOuter.lock();
    pbuffer = pOuterBuf;
  }
  virtual void	outerReleaseMemory()
  {		
    mtxOuter.unlock();	
  }
};

class BSMemory2BufMultiReaders: public BSMemory2BufNoSync
{
protected:
  QSemaphore	m_semin;
  QMutex		m_newlocks;
  int			m_locks;
  //	bool		m_bPreget;
public:
  BSMemory2BufMultiReaders(int readerscount, char* ptrInnerBuf, char* ptrOuterBuf): 
    BSMemory2BufNoSync(ptrInnerBuf, ptrOuterBuf), m_semin(readerscount), m_locks(0){}
  
  //	virtual void	innerGetMemory(char*& pbuffer){	m_newlocks.lock(); m_semin.acquire(m_locks); BSMemory2BufNoSync::innerGetMemory(pbuffer);	}
  
  virtual	void	innerToOuter(unsigned int iMDsize, unsigned int offset = 0)
  {
    m_newlocks.lock(); 
    m_semin.acquire(m_locks);
    memcpy(pOuterBuf + offset, (const char*)pInnerBuf + offset, iMDsize);
    m_locks = 0;
    m_newlocks.unlock();
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    pbuffer = pOuterBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    m_newlocks.lock();
    m_locks++;
    m_newlocks.unlock();
    pbuffer = pOuterBuf;
  }
  virtual void	outerReleaseMemory()
  {	
    //							m_locks--;	
    m_semin.release(1);	
  }
};

class BSMemory1BufXchgSync: public BSMemory1BufNoSync
{
protected:
  QMutex	mtx;
  QWaitCondition wc;
  bool	block;
  bool	bPreget;
public:
  BSMemory1BufXchgSync(char* ptrBuf): BSMemory1BufNoSync(ptrBuf), block(false), bPreget(false){}
  
  virtual void	innerGetMemory(char*& pbuffer)
  {	
    mtx.lock();  
    if (block) 
      wc.wait(&mtx); 
    pbuffer = pBuf;	
  }
  virtual void	innerToOuter(unsigned int, unsigned int=0)
  {		
    mtx.unlock();	
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    pbuffer = pBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    mtx.lock();	
    block = true;
    pbuffer = pBuf;	
  }
  virtual void	outerReleaseMemory()
  {	
    wc.wakeAll();	
    mtx.unlock();	
  }
};


class BSMemoryRecursiveMtx: public BSMemory
{
protected:
  QMutex	mtx;
public:
  BSMemoryRecursiveMtx(): mtx(QMutex::Recursive){}
};

class BSMemory1BufRecursiveMtx: public BSMemoryRecursiveMtx
{
protected:
  char*	pBuf;
public:
  BSMemory1BufRecursiveMtx(char* ptrBuf): BSMemoryRecursiveMtx(), pBuf(ptrBuf){}
  
  virtual void	innerGetMemory(char*& pbuffer)
  {	
    mtx.lock();
    pbuffer = pBuf;	
  }
  virtual void	innerToOuter(unsigned int, unsigned int=0)
  {		
    mtx.unlock();
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    pbuffer = pBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    mtx.lock();	
    pbuffer = pBuf;	
  }
  virtual void	outerReleaseMemory()
  {	
    mtx.unlock();	
  }
};


class BSMemory1BufMultiInnerGet: public BSMemory
{
protected:
  char*	pBuf;
  QMutex			mtx;
  QWaitCondition	wc;
  int				unlocked;
public:
  BSMemory1BufMultiInnerGet(char* ptrBuf): pBuf(ptrBuf), unlocked(0){}
  
  virtual void	innerGetMemory(char*& pbuffer)
  {	
    mtx.lock();
    pbuffer = pBuf;
    unlocked++;
    mtx.unlock();
  }
  virtual void	innerToOuter(unsigned int, unsigned int=0)
  {
    mtx.lock();
    unlocked = 0;
    wc.wakeAll();
    mtx.unlock();
  }
  
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    pbuffer = pBuf;	
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    mtx.lock();
    while (unlocked != 0)
      wc.wait(&mtx);
    pbuffer = pBuf;	
  }
  virtual void	outerReleaseMemory()
  {	
    mtx.unlock();
  }
};


template<int N>
class BSMemoryNBufConsequenced: public BSMemory
{
protected:
  char*           pBuf[N];
  QMutex          mtx;
  int             active_write;
  int             active_read;
  bool            readlocked;
//  enum            { PAGE_FREE=0, PAGE_ONWRITE, PAGE_READY, PAGE_ONREAD };
public:
  BSMemoryNBufConsequenced(char* ptrBuf[]): active_write(0), active_read(0), readlocked(false){ for (int i=0; i<N; i++){ pBuf[i] = ptrBuf[i]; } }
  virtual void	innerGetMemory(char*& pbuffer)
  {	
    mtx.lock();
    pbuffer = pBuf[active_write];
    mtx.unlock();
  }
  virtual void	innerToOuter(unsigned int, unsigned int=0)
  {
    mtx.lock();
    active_write++;
    if (active_write >= N)
      active_write = 0;
    
    if (active_write == active_read && readlocked)
    {
      active_write++;
      if (active_write >= N)
        active_write = 0;
    }
    mtx.unlock();
  }
  virtual void	outerPreGetMemory(char*& pbuffer)
  {	
    mtx.lock();
    pbuffer = pBuf[active_read];    /// NO other logic. CONSEQUENCED buffers
    mtx.unlock();
  }
  virtual void	outerGetMemory(char*& pbuffer)
  {
    mtx.lock();
    pbuffer = pBuf[active_read];    /// NO other logic. CONSEQUENCED buffers
    readlocked = true;
    mtx.unlock();
  }
  virtual void	outerReleaseMemory()
  {	
    mtx.lock();
    active_read++;
    if (active_read >= N)
      active_read = 0;
    readlocked = false;
    mtx.unlock();
  }
};

#endif

#endif // BSMEMORY_H
