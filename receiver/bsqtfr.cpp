#include "bsqtfr.h"

#include "bsmddreceiver.h"
#include "xbox/bsxbox.h"

XTransferer::XTransferer(XBufInner* pbox, BSMDDReceiver* pReceiver, bool initfirst, int reinitcode, 
                         bool finishBox, int finishBoxCode, 
                         QObject *parent): 
  QThread(parent), m_beInitFirst(initfirst), m_bFinish(false), to_INS_reinit(false),
  m_nSelfFinishMode(SFM_NEVER), m_msReinit(150), m_msWaitReinit(1500), m_nReinitCode(reinitcode),
  m_bFinBox(finishBox), m_nFinBoxCode(finishBoxCode), m_STS_attempts(-1),
  m_pReceiver(pReceiver), m_pBox(pbox)
{
  LOG_CLASSINIT("XTFR", 2);
  moveToThread(this);
}

void  XTransferer::run()
{
  PDR_RESULT  errcode = m_beInitFirst? PDR_SOCKERR_NEEDREINIT : PDR_NORMAL;
  INIT_MODE   initmode = m_beInitFirst == true? IM_FORCED : IM_DEFAULT;
  bool bSelfFinish = false;
  bool anyDataReceived = false;
  
  while (!bSelfFinish && !m_bFinish)
  {
    if (errcode == PDR_NORMAL)
    {
      int snaketosnaketimeout=0;
      while (!m_bFinish)
      {
        int	dsize, resultcode;
        char*	databuffer;
        m_pBox->innerGetMemory(&databuffer);
        int sts_attemts = 0;
        while (true)
        {
          errcode = m_pReceiver->receiveData(&resultcode, databuffer, &dsize);
          if (errcode == PDR_DATAERR_SNAKETOSNAKETIMEOUT)	
          {
            if (m_STS_attempts >= 0 && ++sts_attemts >= m_STS_attempts)
            {
              errcode = PDR_SOCKERR_NEEDREINIT;
              break;
            }
            if (snaketosnaketimeout++ > 20)
            {
              L3G_("Snake-To-Snake timeout x20\n");
              snaketosnaketimeout = 0;
            }
          }
          else if (errcode == PDR_DATAERR_INSNAKETIMEOUT)
          {
            if (to_INS_reinit)
            {
              errcode = PDR_SOCKERR_NEEDREINIT;
              break;
            }
            L2G_("In-Snake timeout. Calling drop data package..\n");
            m_pReceiver->dropDataPackage();
          }
          else
            break;
        } // while true
        
        if (errcode == PDR_NORMAL || errcode == PDR_SHORT)  // Получение данных произошло успешно
        {
          m_pBox->innerToOuter(0, dsize);
          
          anyDataReceived = true;
          //L1G_2("Code normal = %d. Data received. Prepared size: %d\n", resultcode, dsize);
        }
        else
        {
          m_pBox->innerToOuter(m_nReinitCode, dsize);
          
          if (errcode == PDR_DATAERR_BADHEADER)     // Получение данных не произошло из-за неправильного заголовка
          {
            L1G_("Bad header received. Calling drop data package...\n");
            m_pReceiver->dropDataPackage();
            errcode = PDR_SOCKERR_NEEDMANUALREINIT;
          }
          else if (errcode == PDR_DATAERR_BADDATA)  // Получение данных не произошло из-за сбоя в порядке данных
          {
            L1G_("Bad data received. Calling drop data package...\n");
            m_pReceiver->dropDataPackage();
            errcode = PDR_SOCKERR_NEEDMANUALREINIT;
          }
          break;
        }
      } // while finish
      
      bSelfFinish = errcode == PDR_SOCKERR_BADINIT;
      if (m_nSelfFinishMode == SFM_DIS_AFTERCONNECT || (m_nSelfFinishMode == SFM_DIS_AFTERDATA && anyDataReceived))
        bSelfFinish = true;
    } // if errcode == PDR_NORMAL
    else
    {
      if (errcode == PDR_SOCKERR_NEEDREINIT)
      {
        L2G_("Thread need to be reinitialized.. Starting reinitialization..\n");
        if (m_msReinit)
          msleep(m_msReinit);
      }
      else if (errcode == PDR_SOCKERR_NEEDWAITREINIT)
      {
        L2G_("Thread need to be waitreinitialized.. Starting wait and reinitialization..\n");
        if (m_msWaitReinit)
          msleep(m_msWaitReinit);
      }
      else if (errcode == PDR_SOCKERR_NEEDMANUALREINIT)
      {
        L2G_("Thread need to be manualreinitialized.. Starting wait and reinitialization..\n");
        errcode = PDR_SOCKERR_BADINIT;
      }
      errcode = m_pReceiver->initReceiver(initmode);
      initmode = IM_DEFAULT;
      bSelfFinish = errcode == PDR_SOCKERR_BADINIT;
    }
  }
  m_pReceiver->terminate();
  m_pReceiver->closeReceiver();
  if (m_bFinBox)
  {
    char*	databuffer;
    m_pBox->innerGetMemory(&databuffer);
    m_pBox->innerToOuter(m_nFinBoxCode);
  }
  if (errcode == PDR_SOCKERR_BADINIT)
    L1G_("Terminated.. (bad-inited)\n");
  else
    L1G_("Terminated..\n");
}

void XTransferer::terminate()
{
  m_bFinish = true;
}
