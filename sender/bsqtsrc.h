#ifndef BSQTFSC_H
#define BSQTFSC_H

#include <QThread>

#include "xchg/bsxchgresult.h"
#include "xchg/bslog.h"

class XTSender : public QThread
{
  Q_OBJECT
public:
  LOG   bslog;
private:
  bool  m_beInitFirst;
  bool  m_bFinish;
  int   m_nSelfFinishMode;  // NEVER by default
  unsigned long m_nWaitReinit;
  
  int   m_codenormal;
  int   m_codereinit;
  int   m_codefinish;
  int   m_aligndelay;
  
  class BSMDDSender*      m_pSender;
  class XBufOuter*        m_pBox;
  
//  class XBallOuter*       m_pConCtrl;   // PCC_ commands
//  int                     m_pcc_prev;
  class XBallInner*       m_pConState;  // PDR_ states
  int                     m_pcs_prev;
public:
  explicit XTSender(XBufOuter* pbox, BSMDDSender* psender, 
                        int normalcode=0,
                        int reinitcode=1,   // if eq normalcode then no use
                        int finishcode=2,   // if eq normalcode then no use
                        bool initfirst=true,
                        QObject *parent = 0);
  void  setBoxes(/*XBallOuter* pboxctrl, */XBallInner* pboxstate);
  void  setAlignDelay(int delayms){  m_aligndelay = delayms;  }   // -1 - off, 0 - yield, >0 msleep(ms) AFTER send
  bool  finishedByTerm() const {    return m_bFinish;    }
  void  terminate();
  
  void  run();
public:
  enum  SELF_FINISH_MODE {   SFM_NEVER, SFM_DIS_AFTERCONNECT, SFM_DIS_AFTERDATA   };
  void  setSelfFinishMode(SELF_FINISH_MODE sfm){   m_nSelfFinishMode = sfm;   }
signals:
  
};

#endif // BSQTFSC_H
