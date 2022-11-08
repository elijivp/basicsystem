#ifndef BSALERTERSIGALL_H
#define BSALERTERSIGALL_H

#include <QObject>
#include "BSAlerter.h"

class BSAlerterSigAll : public QObject, public BSAlerter
{
  Q_OBJECT
public:
  explicit BSAlerterSigAll(QObject *parent = 0);
  
  virtual	void	processNEEDREINIT();
  virtual	void	processNEEDWAITREINIT();
  virtual	void	processBADINIT();
  virtual	void	processNORMAL(int resultcode, BSMemory* pmem);
  virtual	void	processSHORT();
  virtual	void	processSNAKETOSNAKETIMEOUT();
  virtual	void	processINSNAKETIMEOUT();
  virtual	void	processBADHEADER();
  virtual	void	processBADDATA();
  virtual	void	processSWITCH();
signals:
  void		errReceiverNotInited();
  void		errReceiverTimeout();
  void		dataReady(int resultcode, BSMemory* mem);
  void		errReceiverBadMDD(bool badmd);
  void		dataFinished();
};

#endif // BSALERTERSIGALL_H
