#ifndef BSXCHGRESULT_H
#define BSXCHGRESULT_H

enum INIT_MODE { IM_DEFAULT, IM_FORCED, IM_PARALLEL };

enum PDR_RESULT{ 
  PDR_SOCKERR_BADINIT=-4,	// 
  PDR_SOCKERR_NEEDMANUALREINIT=-3,//
  PDR_SOCKERR_NEEDWAITREINIT=-2,//
  PDR_SOCKERR_NEEDREINIT=-1,  // Структура не инициализирована, получение данных невозможно
  PDR_NORMAL=0,                          // Получение данных произошло успешно
  PDR_SHORT=1,                           // Получены данные в ограниченном объёме
  PDR_SWITCH,                            // Получение данных не произошло из-за получения признака конца данных
  PDR_DATAERR_SNAKETOSNAKETIMEOUT,	// Получение данных не произошло из-за таймаута
  PDR_DATAERR_INSNAKETIMEOUT,		// Получение данных не произошло из-за таймаута
  PDR_DATAERR_BADHEADER,             // Получение данных не произошло из-за неправильного заголовка
  PDR_DATAERR_BADDATA,               // Получение данных не произошло из-за сбоя в порядке данных
  PDR_SOCKEX_CLOSED,
  PDR_SOCKEX_ABORTED,
  PDR_SOCKEX_FINISHED
};

enum PC_CTRL
{
  PCC_NOTHING=0,
  PCC_CLOSE,
  PCC_ABORT,
  PCC_RECONNECT,
  PCC_RECONNECT_PARALLEL,
  PCC_FINISH,
  
  PCC_BOX,
  PCC_FILE
};

#endif // BSXCHGRESULT_H
