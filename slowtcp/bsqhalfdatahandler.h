#ifndef BSHALFDATAHANDLER_H
#define BSHALFDATAHANDLER_H

#include <QThread>
#include "BSqDplxBase.h"

#include "xchg/BSlog.h"

#include "xchg/BSxchgResult.h"
#include "BSPrec.h"
#include "xchg/BSqTHandler.h"

// after removing safter
class BSTHalfDataHandler : public BSTHandlerRUN
{
  Q_OBJECT
public:
  LOG           bslog;
private:
  BSDplxBase    *m_pDplx;
  char        	ml_address[256];
  unsigned short  ml_port;
  int           ml_mstoconnect;
  int           ml_mstolisten;
  bool          m_beServer;
private:
  unsigned int  m_sockmem;
  unsigned int  m_mstimeout_s2s;
  unsigned int  m_mstimeout_ins;
private:
  bool          m_bInterrupted;	
  int           ml_state;
  enum      { STATE_INIT, STATE_WAITINIT, STATE_WORK, STATE_TIMEDOUT, STATE_FINISH };

  int           m_mode;
  int           m_modeswitch[2];
public:
  enum			{	HCH_RECEIVER, HCH_SENDER, HCH_SNDRCV, HCH_RCVSND, HCH_1SNDRCV, HCH_1RCVSND  };
private:
  PRec        *m_precSender,    *m_precReceiver;
  BSWaker			*m_pWakerSender,  *m_pWakerReceiver;
public:
  explicit    BSTHalfDataHandler(BSDplxBase* dplxsock, int mode, unsigned short port, int mstolisten, PRec* prec1, BSWaker* waker1, PRec* prec2=0, BSWaker* waker2=0, QObject *parent = 0);
  explicit    BSTHalfDataHandler(BSDplxBase* dplxsock, int mode, const char* address, int port, int mstowait, int mstoconnect, PRec* prec1, BSWaker* waker1, PRec* prec2=0, BSWaker *waker2=0, QObject *parent = 0);
  void        setSocketOptions(unsigned int sockmem, unsigned int msreadtimeout_s2s, unsigned int msreadtimeout_ins);
  void        setSocketOptions(unsigned int sockmem);
protected:
  void        run();
private:
  int         pdr2state(PDR_RESULT pdr);
  PDR_RESULT  recRead(PRec* prec);
  PDR_RESULT  recWrite(PRec* prec);
public:
};


#endif // BSHALFCMDHANDLER_H
