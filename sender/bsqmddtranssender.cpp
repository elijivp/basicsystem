/***********************************************************************/
// Обозначение файла:		BS3DDMDTranssender.cpp
// Назначение:				Класс передачи информации с помощью базового Sendera (см. BS2DMDDSender.h)
// Входные данные:					указатель на класс отправки Sender
// Выходные данные:					нет
// Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										2D	- диспетчер прибора 16
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#include "BSqMDDTranssender.h"

#include <QSemaphore>

BSTMDDTranssender::BSTMDDTranssender(BSMDDSender* psender, QObject *parent) : QThread(parent), 
  m_bReady(false),m_pSender(psender), m_bFinish(false), ml_pMemory(NULL), ml_pSnake(NULL), m_pSemaphore(NULL)
{
  LOG_CLASSINIT("SENDER", 2);
#ifdef	DEBUG_TS
  nAfterWait = 0;
#endif
}

#ifdef DEBUG_TS
void	BSTMDDTranssender::setAfterWait(int aw)
{
  nAfterWait = aw;
}

#endif

void	BSTMDDTranssender::sendData(const BPSnake* snake, BSMemory* pmem)
{
  L3G_("Data commited\n");
  m_mtx.lock();
  
  if (m_bReady == false)
  {
    m_mtx.unlock();
    
    m_startreadymtx.lock();
    m_startreadywc.wait(&m_startreadymtx);
    m_startreadymtx.unlock();
    
    m_mtx.lock();
  }
  
  ml_pMemory = pmem;
  ml_pSnake = snake;	
  
  L3G_("Waking..\n");
  m_wc.wakeAll();
  
  m_bReady = false;
  
  m_mtx.unlock();
  L3G_("Waked\n");
}

void BSTMDDTranssender::run()
{
  while (!m_pSender->initSender())
  {
    msleep(100);
  }
  
  L2G_("Inited and ready to send.\n");
  while (m_bFinish == false)
  {		
    m_mtx.lock();
    if (m_bReady == false)
    {
      m_bReady = true;
      m_startreadymtx.lock();
      m_startreadywc.wakeAll();
      m_startreadymtx.unlock();
    }
    while ((ml_pMemory == NULL) && (m_bFinish == false))
      m_wc.wait(&m_mtx);
    
    if (m_bFinish == true)
    {
      m_pSender->closeSender();
      m_mtx.unlock();
      break;
    }
    
    char* buffer;
    ml_pMemory->outerGetMemory(buffer);
    
    
    L3G_("Sending...\n");
    if (m_pSemaphore)
    {
      m_pSemaphore->acquire();
    }
    long offset = 0;
    long sended = 0, blocks = 0;
    while (ml_pSnake != NULL)
    {
      m_pSender->sendData(ml_pSnake->HEADER,
                          buffer + offset, ml_pSnake->nMDRealSize, 
                          buffer + offset + ml_pSnake->nMDLimitSize, ml_pSnake->nDRealSize);
      offset += ml_pSnake->nMDLimitSize + ml_pSnake->nDLimitSize;
      sended += ml_pSnake->nMDRealSize + ml_pSnake->nDRealSize;
      
      ml_pSnake = ml_pSnake->pSnakeNext;
      blocks++;
    }
    L2G_2("Sended (with %d snakes) %d bytes\n", (int)blocks, (int)sended);
    if (m_pSemaphore)
    {
      m_pSemaphore->release();
    }
    ml_pMemory->outerReleaseMemory();
    ml_pMemory = NULL;
#ifdef	DEBUG_TS
    if (nAfterWait > 0)
      msleep(nAfterWait);
#endif
    m_mtx.unlock();
    
  }
  L2G_("Terminated..\n");
}


void BSTMDDTranssender::terminate()
{
  m_mtx.lock();
  m_bFinish = true;
  m_wc.wakeAll();
  m_mtx.unlock();
}


void BSTMDDTranssender::synchronize(QSemaphore*	pSemaphore)
{
  m_mtx.lock();
  m_pSemaphore = pSemaphore;
  m_mtx.unlock();
}
