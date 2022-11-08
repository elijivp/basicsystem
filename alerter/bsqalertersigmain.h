#ifndef BSALERTERSIGMAIN_H
#define BSALERTERSIGMAIN_H

#include <QObject>
#include "BSAlerter.h"

class BSAlerterSigMain : public QObject, public BSAlerter
{
  Q_OBJECT
public:
  explicit BSAlerterSigMain(QObject *parent = 0);
  
  virtual	void	processINITED();
  //	virtual	void	processNEEDREINIT();
  //	virtual	void	processNEEDWAITREINIT();
  //	virtual	void	processBADINIT();
  virtual	void	processNORMAL(int resultcode, BSMemory* pmem);
  virtual	void	processSHORT(int resultcode, BSMemory* pme);
  //	virtual	void	processSNAKETOSNAKETIMEOUT();
  //	virtual	void	processINSNAKETIMEOUT();
  //	virtual	void	processBADHEADER();
  //	virtual	void	processBADDATA();
  //	virtual	void	processSWITCH();
  virtual	void	processCLOSED(bool finally);
signals:
  void        sigInited();
  void		dataReady(int resultcode, BSMemory* pmem);
  void        sigFinished(bool);
  //    void		dataError(const char error[255]);
  //    void        dataError(int errcode);
};

#endif // BSALERTERSIGMAIN_H
