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
#ifndef BSQTFR_H
#define BSQTFR_H

#include <QThread>

#include "xchg/bsxchgresult.h"
#include "xchg/bslog.h"

class XTransferer : public QThread
{
  Q_OBJECT
public:
  LOG   bslog;
private:
  bool  m_beInitFirst;
  bool  m_bFinish;
  bool  to_INS_reinit;
  int   m_nSelfFinishMode;  // NEVER by default
  unsigned int m_msReinit;
  unsigned int m_msWaitReinit;
  int   m_nReinitCode;
  bool  m_bFinBox;
  int   m_nFinBoxCode;
  int   m_STS_attempts;
  
  class BSMDDReceiver*    m_pReceiver;
  class XBufInner*        m_pBox;
public:
  explicit XTransferer(XBufInner* pbox, BSMDDReceiver* pReceiver, bool initfirst=true, int reinitcode=1, 
                       bool finishBox=false, int finishBoxCode=2, QObject *parent = 0);
  void  setReinitTimeouts(unsigned int msreinit, unsigned int mswaitreinit=1500){ m_msReinit = msreinit;  m_msWaitReinit = mswaitreinit; }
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

#endif // BSTRANSFERER_H
