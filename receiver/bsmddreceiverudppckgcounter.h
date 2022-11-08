/**********************************************************************/
// Обозначение файла:            BSMDDReceiverUDPPckgCounter.h
// Назначение:             Класс получения данных через UDP сокет, основанный на одном пакете метаданных
//							и нескольких пакетах данных
// Входные данные:					указатель на приёмный буффер, указатель на будущий размер, таймаут
// Выходные данные:					нет
// Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSMDDRECEIVERUDPPCKGCOUNTER_H
#define BSMDDRECEIVERUDPPCKGCOUNTER_H

#include "bsmddreceiverudp.h"

#define LOG_USEPRINTF
#include "xchg/bslog.h"

class BSMDDReceiverUDPPckgCounter: public BSMDDReceiverUDP
{
private:
	unsigned short	HEADER;
public:
	BSMDDReceiverUDPPckgCounter(int localport, char* datagrammbuffer, unsigned int datagrammbufferlen, unsigned short header):
									BSMDDReceiverUDP(localport, datagrammbuffer, datagrammbufferlen), HEADER(header)
									{}

        PDR_RESULT receiveData(int*, char* , int*)
	{

		LOG_INIT(27, "UDP-PC", 3);
		if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
		{
			return innerError;
		}

		// 1. Чтение заголовка данных, проверка его на корректность
		// Возможны выходы: по таймауту, по некорректному заголовку

		L1G_(27, "Waiting datagramms");
		int waitingcount = -1, arrivedcount = 0;
		
//		int lc = 0;
		while (true)
		{
			readDgrToDgrammBuffer();
			BSHeader& hh = (BSHeader&)(*pDgrammBuffer);
			
			if (hh.nHeader != HEADER)
			{
				L1G_2(27, "Bad header. WTF?! I want %x. I receved %x. Returning.. :(\n", (int)HEADER, (int)hh.nHeader);
				return PDR_DATAERR_BADDATA;
			}
			
			if (hh.nPkgnum == 0)
			{
				L1G_(27, "Header received\n");
				BSHeaderMD& hhm = (BSHeaderMD&)(*pDgrammBuffer);
				L1G_2(27, "Data pckgs sizes = %d, Data pckgs count = %d\n", (int)hhm.nPkgSizeBytes, (int)hhm.nPkgcnt);

				waitingcount = hhm.nPkgcnt - 1;

//				counter = 1;
			}
			else
			{
//				BSHeaderD& hhd = (BSHeaderD&)(*pDgrammBuffer);
//				if (counter != -1 && counter != hhd.nPkgnum)
//				{
//			        L1G_2(27, "Error!! Num and counter brakes! On %d. Received %d\n", (int)counter, (int)hhd.nPkgnum);
//					counter = -1;
//				}
//				else
//				{
//					L1G_1(27, "%d", hhd.nPkgnum);
//					counter++;
//				}
				arrivedcount++;
				
				if (arrivedcount % 10 == 0)
				{
					if (arrivedcount % 100 == 0)
						L1G_1(27, "CENTAL #%d\n", arrivedcount/100);
					else
						L1G_1(27, "decimal #%d\n", arrivedcount/10);
				}
			}
			
			if (waitingcount != -1)
			{
				if (arrivedcount >= waitingcount)
					break;
			}
		}
		L1G_2(27, "Nicevanama!! Waited: %d. Received %d\n", waitingcount, arrivedcount);
		return PDR_DATAERR_BADDATA;
	}

	virtual void dropDataPackage(){}
};



#endif // BSMDDRECEIVERUDPPCKGCOUNTER_H
