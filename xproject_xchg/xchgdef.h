#ifndef BSXCHGDEF_H
#define BSXCHGDEF_H

enum  XCHG_INIT_MODE        // 0 - do not force initialization, 1 - force, 2 - force initialization in parallel
{
      XIM_DEFAULT,
      XIM_FORCED,
      XIM_PARALLEL
};

enum  XCHG_RESULT
{
      XCR_SOCKERR_BADINIT=-3,            // 
      XCR_SOCKERR_NEEDREINIT=-2,         // Структура не инициализирована, получение данных невозможно
      XCR_SOCKERR_NEEDWAITREINIT=-1,     //
      XCR_NORMAL=0,                      // Получение данных произошло успешно
      XCR_SWITCH,                        // Получение данных с переключением
      XCR_DATAERR_SNAKETOSNAKETIMEOUT,   // Получение данных не произошло из-за таймаута
      XCR_DATAERR_INSNAKETIMEOUT,        // Получение данных не произошло из-за таймаута
      XCR_DATAERR_BADHEADER,             // Получение данных не произошло из-за неправильного заголовка
      XCR_DATAERR_BADDATA,               // Получение данных не произошло из-за сбоя в порядке данных
      XCR_SOCKEX_CLOSED,
      XCR_SOCKEX_ABORTED,
      XCR_SOCKEX_FINISHED
};

enum  XCHG_CTRL
{
      XCC_NOTHING=0,
      XCC_CLOSE,
      XCC_ABORT,
      XCC_RECONNECT,
      XCC_RECONNECT_PARALLEL,
      XCC_FINISH,
      
      XCC_BOX,
      XCC_FILE
};


class XElementarySender
{
public:
  virtual ~XElementarySender(){}
  virtual XCHG_RESULT   init(XCHG_INIT_MODE im = XIM_DEFAULT) = 0;
  virtual void          close(bool /*abort*/=false){}
public:
  virtual	XCHG_RESULT   sendData(const char* data) =0;
};

class XElementaryReceiver
{
public:
  virtual ~XElementaryReceiver(){}
  virtual XCHG_RESULT   init(XCHG_INIT_MODE im = XIM_DEFAULT) = 0;
  virtual void          close(bool /*abort*/=false){}
  virtual void          terminate(){}
public:
  virtual void          dropDataPackage()=0;
  virtual	XCHG_RESULT   receiveData(char* data, int* dsize) =0;
};


#endif // BSXCHGDEF_H
