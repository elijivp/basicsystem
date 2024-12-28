#ifndef BSQCMDR_H
#define BSQCMDR_H

#include <QThread>

#include "xchg/bsxchgresult.h"
#include "xchg/bslog.h"
#include "bstcp.h"

class XBufOuter;
class XBufInner;

class XCommanderC: public QThread
{
  Q_OBJECT
public:
  LOG             bslog;
  XBufOuter*      queueM2;
private:
  bool            m_connectonstart;
  BSTcp           m_bstcp;
  QHostAddress    ml_address;
  int             ml_port;
  int             ml_mstolisten;
  int             ml_mstoconnect;
  bool            m_beServer;
  
  XBufInner*      m_pReply;
  class XBallInner*   m_pConState;  // PDR_ states
  int                 m_pcs_prev;
  
  bool      m_dontreconnect;
  
  int       m_codenormal;
  int       m_codereinit;
  int       m_codefinish;
  
  long      m_dataleft;
public:
  explicit  XCommanderC(XBufOuter* pbQueueM2, bool connectonstart, XBufInner* pbReply, int port, int mstolisten, int mstoconnect=200, int normalcode=0, int reinitcode=1, int finishcode=2, QObject *parent = 0);
  explicit  XCommanderC(XBufOuter* pbQueueM2, bool connectonstart, XBufInner* pbReply, QHostAddress address, int port, int mstowait, int mstoconnect=200, int normalcode=0, int reinitcode=1, int finishcode=2, QObject *parent = 0);
  void      setBall(XBallInner* pboxstate);
signals:
  void    innerTryConnect(bool closePrevious=true);
private slots:
  void    cmdCheckTimeout();
  void    stateChanged(PDR_RESULT);
  void    readyRead();
  void    tryConnect(bool closePrevious=true);
  void    disconnected();
protected:
  void	run();
};

//class XCommanderC: public QThread
//{
//  Q_OBJECT
//public:
//  LOG       bslog;
//private:
//  BSTcp    m_bstcp;
//  QHostAddress    ml_address;
//  int             ml_port;
//  int             ml_mstolisten;
//  int             ml_mstoconnect;
//  bool            m_beServer;
  
//  class XBBO*         m_pCommand;
//  class XBufInner*    m_pReply;
  
//  class XBallInner*   m_pConState;  // PDR_ states
//  int                 m_pcs_prev;
  
//  bool      m_dontreconnect;
  
//  int       m_codenormal;
//  int       m_codereinit;
//  int       m_codefinish;
  
//  long      m_dataleft;
//public:
//  explicit  XCommanderC(XBBO* pbCommand, XBufInner* pbReply, int port, int mstolisten, int mstoconnect=200, int normalcode=0, int reinitcode=1, int finishcode=2, QObject *parent = 0);
//  explicit  XCommanderC(XBBO* pbCommand, XBufInner* pbReply, QHostAddress address, int port, int mstowait, int mstoconnect=200, int normalcode=0, int reinitcode=1, int finishcode=2, QObject *parent = 0);
//  void      setBall(XBallInner* pboxstate);
//public slots:
//  void    command(int result);
//signals:
//  void    innerTryConnect(bool closePrevious=true);
//private slots:
//  void    stateChanged(PDR_RESULT);
//  void    readyRead();
//  void    tryConnect(bool closePrevious=true);
//  void    disconnected();
//protected:
//  void	run();
//};



#endif // BSQCMDR_H
