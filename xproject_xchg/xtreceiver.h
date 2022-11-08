#ifndef BSXTRECEIVER_H
#define BSXTRECEIVER_H

#include <QThread>
#include "xchgdef.h"

class XTReceiver : public QThread
{
  Q_OBJECT
private:
  char  m_logprefix[34];
  bool  m_beInitFirst;
  bool  m_bFinish;
  bool  to_INS_reinit;
  int   m_nSelfFinishMode;  // NEVER by default
  unsigned long m_nWaitReinit;
  
  int   m_codenormal;
  int   m_codereinit;
  int   m_codefinish;
  int   m_STS_attempts;
  int   m_aligndelay;
  
  class XElementaryReceiver*    m_pReceiver;
  class XBufInner*        m_pBox;
  
  class XBallOuter*       m_pConCtrl;   // PCC_ commands
  int                     m_pcc_prev;
  class XBallInner*       m_pConState;  // PDR_ states
  int                     m_pcs_prev;
public:
  explicit XTReceiver(const char* logname,    // 32 max
                      XBufInner* pbox, XElementaryReceiver* pReceiver, 
                      int normalcode=0,
                      int reinitcode=1,   // if eq normalcode then no use
                      int finishcode=2,   // if eq normalcode then no use
                      bool initfirst=true,
                      QObject *parent = 0);
  
  void  setBoxes(XBallOuter* pboxctrl, XBallInner* pboxstate);
  void  setAlignDelay(int delayms){  m_aligndelay = delayms;  }   // -1 - off, 0 - yield, >0 msleep(ms)
  void  setSTSreinit(int attemts){  m_STS_attempts = attemts;  }
  void  setINSreinit(bool tf){  to_INS_reinit = tf;  }
  bool  finishedByTerm() const {    return m_bFinish;    }
  void  terminate();
  
  void  run();
public:
  enum  SELF_FINISH_MODE {   SFM_NEVER, SFM_DIS_AFTERCONNECT, SFM_DIS_AFTERDATA   };
  void  setSelfFinishMode(SELF_FINISH_MODE sfm){   m_nSelfFinishMode = sfm;   }
signals:
  
};

#endif // BSXTRECEIVER_H
