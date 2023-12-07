#ifndef BSQUPINGER_H
#define BSQUPINGER_H

#include <QThread>


bool  pinger_enabled();

enum  PINGERSTATE   {   PS_PING_ON_PONG_ON, PS_PING_ON_PONG_OFF, PS_PING_OFF };


class BSPingEmitter: public QObject
{
  Q_OBJECT
public:
  BSPingEmitter();
signals:
  void    ping_each(int);           // PINGERSTATE
  void    ping_change(int);         // PINGERSTATE
};

enum  PINGER_TEMPO {  PIT_PAUSE, PIT_1SEC, PIT_15SEC };  

#ifdef __unix__

class BSPingerSS: public QThread
{
  Q_OBJECT
public:
  enum { SLOTS=20 };
private:
  unsigned int    m_nT;
  int             m_nRecreateT;
  unsigned int    m_nLostT;
  int             m_state;
  bool            m_bIntervent;
  
  struct pingerslots_t
  {
    int                       initstatus;
    QString                   assigner;
    char                      address[64];
    struct ping_addrstruct_t* actx;
    PINGERSTATE               last_pingerstate;
    
    int                       ebingo;
    BSPingEmitter             emitter;
  } pps[SLOTS];

  struct ping_context_t*    ctx;
  class QTimer*             m_timer;
  int                       m_timertempo;
public:
  explicit BSPingerSS(unsigned int msTemp, int msRecreate=1000, unsigned int msLostAccelerator=0, QObject *parent = 0);
  ~BSPingerSS();
protected:
  virtual void  run();
public:
  void    changeTempo(PINGER_TEMPO);
public:
  int     add_ping(QString address);
  bool    change_ping(int idx, QString address);
  bool    rm_ping(int idx);
public:
  BSPingEmitter*  emitter(int idx);
private slots:
  void    thsf_preinit();
  void    thsf_registered();
  void    thsf_changetempo(int);
  void    thsf_iteration();
signals:
  void    self_preinit();
  void    self_registered();
  void    self_changetempo(int);
};

#else

class BSPingerSS: public QThread
{
  Q_OBJECT
public:
  explicit BSPingerSS(unsigned int, int=1000, unsigned int=0, QObject *parent = 0);
  ~BSPingerSS();
protected:
  virtual void  run();
public:
  void    changeTempo(PINGER_TEMPO);
public:
  int     add_ping(QString address);
  bool    change_ping(int idx, QString address);
  bool    rm_ping(int idx);
public:
  BSPingEmitter*  emitter(int idx);
signals:
  void    self_preinit();
  void    self_registered();
  void    self_changetempo(int);
};

#endif


#endif // BSQUPINGER_H
