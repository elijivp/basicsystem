#ifndef BSALERTERWCALL_H
#define BSALERTERWCALL_H

#include "BSAlerter.h"
#include <QMutex>
#include <QWaitCondition>

class	BSAlerterWCAll: public BSAlerter
{
private:
  QMutex*			m_pmtx;
  QWaitCondition*	m_pwc;
  BSAlerter**	m_pAlerter;
private:	
  inline	void	wake()
  {
    m_pmtx->lock();
    
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
public:
  BSAlerterWCAll(QMutex* pmtx, QWaitCondition* pwc, BSAlerter** pAlerter): 
    BSAlerter(),
    m_pmtx(pmtx), m_pwc(pwc), m_pAlerter(pAlerter){}
public:
  void	processNEEDREINIT()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_EXCLUDE;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processNEEDWAITREINIT()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_EXCLUDE;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processBADINIT()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_EXCLUDE;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processNORMAL(int resultcode, BSMemory* pmem)
  {
    m_pmtx->lock();
    *m_pAlerter = this;
    
    this->pMemory = pmem;
    this->nResultCode = resultcode;
    htsOpStatus = HTS_NORMAL;
    nCounter++;
    
    //		printf("Locked by %d", (int)this);
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processSHORT()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_FINISH;
    nCounter++;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processSNAKETOSNAKETIMEOUT()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_SKIP;
    nCounter++;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processINSNAKETIMEOUT()
  {
    m_pmtx->lock();
    *m_pAlerter = this;
    
    htsOpStatus = HTS_BROKEN;
    nCounter++;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processBADHEADER()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_BROKEN;
    nCounter++;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processBADDATA()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_BROKEN;
    nCounter++;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
  
  void	processSWITCH()
  {
    m_pmtx->lock();
    *m_pAlerter = this;		
    
    htsOpStatus = HTS_SKIP;
    nCounter++;
    
    m_pwc->wakeAll();
    m_pmtx->unlock();
  }
};

#endif // BSALERTERWCALL_H
