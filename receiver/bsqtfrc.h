/***********************************************************************/
// Обозначение файла:            BSqTransferer.h
// Назначение:				Класс сбора информации от получателя и перенаправления её конкретному режиму
// Входные данные:					контроллер памяти (см. BS3DDMDMemory.h), передатчик (см. BS3DMDDReceiver.h)
// Выходные данные:					сигналы QT о данных или ошибках
// :			             Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSQTFRC_H
#define BSQTFRC_H

#include <QThread>

#include "xchg/bsxchgresult.h"
#include "xchg/bslog.h"

class XTransfererC : public QThread
{
  Q_OBJECT
public:
  LOG   bslog;
private:
  bool  m_beInitFirst;
  bool  m_bFinish;
  bool  to_INS_reinit;
  int   m_nSelfFinishMode;  // NEVER by default
  
  unsigned int m_msreinit;
  unsigned int m_mswaitreinit;
  
  int   m_codenormal;
  int   m_codereinit;
  int   m_codefinish;
  int   m_STS_attempts;
  int   m_aligndelay;
  
  class BSMDDReceiver*    m_pReceiver;
  class XBufInner*        m_pBox;
  
  class XBallOuter*       m_pConCtrl;   // PCC_ commands
  int                     m_pcc_prev;
  class XBallInner*       m_pConState;  // PDR_ states
  int                     m_pcs_prev;
public:
  explicit XTransfererC(XBufInner* pbox, BSMDDReceiver* pReceiver, 
                        int normalcode=0,
                        int reinitcode=1,   // if eq normalcode then no use
                        int finishcode=2,   // if eq normalcode then no use
                        bool initfirst=true,
                        QObject *parent = 0);
  void  setBoxes(XBallOuter* pboxctrl, XBallInner* pboxstate);
  void  setAlignDelay(int delayms){  m_aligndelay = delayms;  }   // -1 - off, 0 - yield, >0 msleep(ms)
  void  setReinitTimeouts(unsigned int msreinit, unsigned int mswaitreinit=1500){ m_msreinit = msreinit;  m_mswaitreinit = mswaitreinit; }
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

#endif // BSQTFRC_H
