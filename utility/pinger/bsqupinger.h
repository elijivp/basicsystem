#ifndef BSQUPINGER_H
#define BSQUPINGER_H

#include <QThread>

#define LOG_USEPRINTF
#include "xchg/BSlog.h"

class BSTPinger : public QThread
{
  Q_OBJECT
private:
  unsigned int    m_nT;
  unsigned int    m_nLostT;
  int             m_nRecreateT;
  int             m_state;
  bool            m_bIntervent;
  char            m_szAddress[256];
  
  enum    { ST_VOID, ST_CREATED, ST_RESTROYING, ST_DESTROYING, ST_FINISH };
private:
  LOG_CLASSDECLARE(93)
  public:
    LOG_MCLASSINIT(93)
  public:
  explicit BSTPinger(const char* address, unsigned int msTemp, unsigned int msLostAccelerator=0, int msRecreate=-1, QObject *parent = 0);
  void    stop();
protected:
  void    run();
signals:
  void    pingIncluded();
  void    pingReceived(int receivedcount);
  void    ping(double latency);       // less than zero - timeout catched
  void    pingLost(int lostcount);
  void    pingExcluded();
};

#endif // BSQUPINGER_H
