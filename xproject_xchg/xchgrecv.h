/***********************************************************************/
// Обозначение файла:		BS3DMDDReceiver.h
// Назначение:				Базовый класс получения данных через UDP сокет
// Входные данные:					порт, буффер под внутреннюю транспортировку
// Выходные данные:					нет
// Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSMDDRECEIVER_H
#define BSMDDRECEIVER_H

#include "xchg/BSxchgResult.h"

class BSMDDReceiver
{
public:
  virtual PDR_RESULT initReceiver(INIT_MODE im = IM_DEFAULT) = 0;    // 0 - do not force initialization, 1 - force, 2 - force initialization in parallel
  virtual void dropDataPackage()=0;
  virtual void terminate(){}
  virtual void closeReceiver(bool abort=false){}
public:	
  virtual	int	msecdelay(){	return 0;	}
public:
  virtual	PDR_RESULT receiveData(int* resultcode, char* data, int* dsize) =0;
};


#endif // BSMDDRECEIVER_H
