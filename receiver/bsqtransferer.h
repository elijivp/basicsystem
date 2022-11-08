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
#ifndef BSTRANSFERER_H
#define BSTRANSFERER_H

#include <QThread>

#include "xchg/bsxchgresult.h"
#include "xchg/bslog.h"

//#define DEBUG_TF
#ifdef  DEBUG_TF
#include <QMutex>
#include <QWaitCondition>
#endif

class   BSMemory;
class   BSMDDReceiver;
class   BSAlerter;
class BSTTransferer : public QThread
{
  Q_OBJECT
#ifdef DEBUG_TF
private:
  QMutex  m_tfMtx;
  QWaitCondition m_tfWC;
public:
  void	waitData();
  
private:
  int		afterWait;
public:
  void	setAfterWait(int=-1);
#endif
private:
  LOG                     bslog;
  
  bool                    m_bFinish;
  
  int                     m_nSelfFinishMode;  // NEVER by default
  bool                    to_STS_reinit, to_INS_reinit;
  
  BSMDDReceiver*          m_pReceiver;
  bool                    m_beInitFirst;
  BSMemory*               m_pMemoryController;
  BSAlerter*              m_pAlerter;
  int                     m_nWaitReinit;
public:
  explicit BSTTransferer(BSMDDReceiver* pReceiver, bool initfirst, BSMemory* pMemoryController, BSAlerter* pAlerter, QObject *parent = 0);
  void        run();
  void        setSTSreinit(bool tf){  to_STS_reinit = tf;  }
  void        setINSreinit(bool tf){  to_INS_reinit = tf;  }
  BSAlerter*	getAlerter();
  void        terminate();
  bool        finishedByTerm() const {    return m_bFinish;    }
public:
  enum        SELF_FINISH_MODE {   SFM_NEVER, SFM_DIS_AFTERCONNECT, SFM_DIS_AFTERDATA   };
  void        setSelfFinishMode(SELF_FINISH_MODE sfm){   m_nSelfFinishMode = sfm;   }
public slots:
};

#endif // BSTRANSFERER_H
