/***********************************************************************/
// Обозначение файла:		BS3DDMDTranssender.h
// Назначение:				Класс передачи информации с помощью базового Sendera (см. BS2DMDDSender.h)
// Входные данные:					указатель на класс отправки Sender
// Выходные данные:					нет
// Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										2D	- диспетчер прибора 16
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSMDDTRANSSENDER_H
#define BSMDDTRANSSENDER_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>

#include "xchg/BSMemory.h"
#include "xchg/BSSnake.h"

#include "xchg/BSlog.h"
#include "BSMDDSender.h"

class QSemaphore;
class BSTMDDTranssender : public QThread
{
  Q_OBJECT
private:
  LOG         bslog;
public:
  bool         m_bReady;
  BSMDDSender	*m_pSender;
  
  QMutex					m_mtx;
  QWaitCondition          m_wc;
  
  QMutex					m_startreadymtx;
  QWaitCondition          m_startreadywc;
#ifdef	DEBUG_TS
private:
  int		nAfterWait;
public:
  void	setAfterWait(int=-1);
#endif
private:
  bool			m_bFinish;
  BSMemory*		ml_pMemory;
  const BPSnake*	ml_pSnake;
private:
  QSemaphore*		m_pSemaphore;
public:
  explicit BSTMDDTranssender(BSMDDSender* psender, QObject *parent = 0);
  
  void	sendData(const BPSnake* psnake, BSMemory* pmem);
  
  void	run();
  void	terminate();
  
  void	synchronize(QSemaphore*	pSemaphore);
signals:
public slots:
};

#endif // BSMDDTRANSSENDER_H
