#ifndef BSALERTER_H
#define BSALERTER_H

#include "../xchg/bsmemory.h"
#include "../xchg/bsxchgresult.h"

class	BSAlerter
{
public:
  int						nCounter;
  int						nResultCode;
  BSMemory*				pMemory;
  
  enum	HTS_OPSTATUS {	HTS_NORMAL, HTS_SKIP, HTS_BROKEN, HTS_EXCLUDE, HTS_INCLUDE, HTS_FINISH };
  HTS_OPSTATUS			htsOpStatus;
public:
  BSAlerter(): nCounter(0), nResultCode(0), pMemory(NULL){} 
  
  virtual	void	processINITED(){}
  virtual	void	processNEEDREINIT(){}
  virtual	void	processNEEDWAITREINIT(){}
  virtual	void	processBADINIT(){}
  virtual	void	processNORMAL(int, BSMemory*){}
  virtual	void	processSHORT(int, BSMemory*){}
  virtual	void	processSNAKETOSNAKETIMEOUT(){}
  virtual	void	processINSNAKETIMEOUT(){}
  virtual	void	processBADHEADER(){}
  virtual	void	processBADDATA(){}
  virtual	void	processSWITCH(){}
  virtual	void	processCLOSED(bool /*finally*/){}
  
  virtual	~BSAlerter(){}
};

#endif // BSALERTER_H
