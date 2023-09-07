/***********************************************************************/
// Обозначение файла:            BSqTransferer.cpp
// Назначение:				Класс сбора информации от получателя и перенаправления её конкретному режиму
// Входные данные:					контроллер памяти (см. BS3DDMDMemory.h)
// Выходные данные:					сигналы QT о данных или ошибках
// Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#include "bsqtransferer.h"

#include "bsmddreceiver.h"
#include "alerter/bsalerter.h"
#include "xchg/bsmemory.h"

////#define TIME_LOOK
//#ifdef	TIME_LOOK
//#include <QTime>
//#endif

BSTTransferer::BSTTransferer(BSMDDReceiver* pReceiver, bool initfirst, BSMemory* pMemoryController, 
                             BSAlerter* pAlerter, QObject *parent) : 
  QThread(parent), m_bFinish(false), m_nSelfFinishMode(SFM_NEVER), to_STS_reinit(false), to_INS_reinit(false), m_pReceiver(pReceiver), m_beInitFirst(initfirst),
  m_pMemoryController(pMemoryController), m_pAlerter(pAlerter), m_nWaitReinit(3000)
{
#ifdef  DEBUG_TF
  afterWait = 0;
#endif
  LOG_CLASSINIT("TFR", 2);
  moveToThread(this);
}

#ifdef  DEBUG_TF
void            BSTDMDTransferer::waitData()
{
  m_tfMtx.lock();
  m_tfWC.wait(&m_tfMtx);
  m_tfMtx.unlock();
}


void	BSTDMDTransferer::setAfterWait(int aw)
{
  afterWait = aw;
}
#endif

void		BSTTransferer::run()
{
  PDR_RESULT  errcode = m_beInitFirst? PDR_SOCKERR_NEEDREINIT : PDR_NORMAL;
  bool    forcedInit = !m_beInitFirst;
  bool    bSelfFinish = false;
  bool    anyDataReceived = false;
  
  while (!bSelfFinish && !m_bFinish)
  {
    if (errcode == PDR_NORMAL)
    {
      m_pAlerter->processINITED();
      int snaketosnaketimeout=0;
      int	dsize, resultcode;            
      while (!m_bFinish)
      {
        char*	databuffer;
        m_pMemoryController->innerGetMemory(databuffer);
        errcode = m_pReceiver->receiveData(&resultcode, databuffer, &dsize);
        if (errcode != PDR_NORMAL && errcode != PDR_SHORT)
          dsize = 0;
        m_pMemoryController->innerToOuter(dsize);
        
        if (errcode == PDR_NORMAL || errcode == PDR_SHORT)  // Получение данных произошло успешно
        {
          m_pAlerter->processNORMAL(resultcode, m_pMemoryController);
          anyDataReceived = true;
          //L1G_2("Code normal = %d. Data received. Prepared size: %d\n", resultcode, dsize);
        }
        else if (errcode == PDR_DATAERR_SNAKETOSNAKETIMEOUT)	
        {
          if (to_STS_reinit)
          {
            errcode = PDR_SOCKERR_NEEDREINIT;
            break;
          }
          if (snaketosnaketimeout++ > 20)
          {
            L3G_("Snake-To-Snake timeout x20\n");
            snaketosnaketimeout = 0;
          }
          m_pAlerter->processSNAKETOSNAKETIMEOUT();
        }
        else if (errcode == PDR_DATAERR_INSNAKETIMEOUT)
        {
          if (to_INS_reinit)
          {
            errcode = PDR_SOCKERR_NEEDREINIT;
            break;
          }
          L2G_("In-Snake timeout. Calling drop data package..\n");
          m_pAlerter->processINSNAKETIMEOUT();
          m_pReceiver->dropDataPackage();
        }
        else if (errcode == PDR_DATAERR_BADHEADER)          // Получение данных не произошло из-за неправильного заголовка
        {
          L1G_("Bad header received. Calling drop data package...\n");
          m_pAlerter->processBADHEADER();
          m_pReceiver->dropDataPackage();
        }
        else if (errcode == PDR_DATAERR_BADDATA)            // Получение данных не произошло из-за сбоя в порядке данных
        {
          L1G_("Bad data received. Calling drop data package...\n");
          m_pAlerter->processBADDATA();
          m_pReceiver->dropDataPackage();
        }
        else if (errcode == PDR_SWITCH)                     // Получение данных не произошло из-за получения признака конца данных
        {
          m_pAlerter->processSWITCH();
        }
        else
          break;
      }   // while
      
      bSelfFinish = errcode == PDR_SOCKERR_BADINIT;
      if (m_nSelfFinishMode == SFM_DIS_AFTERCONNECT || (m_nSelfFinishMode == SFM_DIS_AFTERDATA && anyDataReceived))
        bSelfFinish = true;
      m_pAlerter->processCLOSED(bSelfFinish || m_bFinish);
    }   // if errcode == PDR_NORMAL
    else
    {
      if (errcode == PDR_SOCKERR_NEEDREINIT)
      {
        m_pAlerter->processNEEDREINIT();
        L2G_("Thread need to be reinitialized.. Starting reinitialization..\n");
      }
      else if (errcode == PDR_SOCKERR_NEEDWAITREINIT)
      {
        m_pAlerter->processNEEDWAITREINIT();
        L2G_("Thread need to be waitreinitialized.. Starting wait and reinitialization..\n");
        msleep(m_nWaitReinit);
      }
      errcode = m_pReceiver->initReceiver(forcedInit ? IM_FORCED : IM_DEFAULT);
      forcedInit = true;
      bSelfFinish = errcode == PDR_SOCKERR_BADINIT;
    }
  }
  if (errcode == PDR_SOCKERR_BADINIT)
  {
    m_pAlerter->processBADINIT();
    L2G_("Receiver is bad-inited.. aborting..\n");
  }
#ifdef DEBUG_TF
  if (afterWait > 0)
    msleep(afterWait);
#endif
  m_pReceiver->closeReceiver();
  if (errcode != PDR_SOCKERR_BADINIT)
    L1G_("Terminated..\n");
}

BSAlerter*	BSTTransferer::getAlerter()
{
  return this->m_pAlerter;
}

void		BSTTransferer::terminate()
{
  m_bFinish = true;
  m_pReceiver->terminate();
}
