/***********************************************************************/
// Обозначение файла:            BSMDDReceiverUDPOnceNoStrict.h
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
#ifndef BSMDDRECEIVERUDPONCENOSTRICT_H
#define BSMDDRECEIVERUDPONCENOSTRICT_H

#include "bsmddreceiverudp.h"
#include "xchg/bssnake.h"

#define LOG_USEPRINTF
#include "xchg/bslog.h"

class BSMDDReceiverUDPOnceNoStrict: public BSMDDReceiverUDPSnake
{
private:
	BSSnake	*m_pSnakes;
public:
	BSMDDReceiverUDPOnceNoStrict(int localport, char* datagrammbuffer, unsigned int datagrammbufferlen, int mstimeoutStoS, int mstimeoutdrop, int mstimeoutInS, BSSnake* snakes):
			BSMDDReceiverUDPSnake(localport, datagrammbuffer, datagrammbufferlen, mstimeoutStoS, mstimeoutdrop, mstimeoutInS), m_pSnakes(snakes)
					{}

	PDR_RESULT receiveData(int*	resultcode, char* data, int* dsize)
	{
		*dsize = 0;

		LOG_INIT(25, "UDP-ONS", 3);
		if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
		{
			return innerError;
		}
		innerError = PDR_NORMAL;
		
		applySnakeToSnakeTimeout();
		readDgrToDgrammBuffer();
		
		int dcount=0, dwaitingcount=-1;
		const BPSnake* psnake = NULL;
		
		applyInSnakeTimeout();
		while (true)
		{
			// 1. First-level error analysing
			if (nDgrSize <= 0)
			{
//				if (innerError == PDR_DATAERR_INSNAKETIMEOUT)
//					innerError = PDR_DATAERR_SNAKETOSNAKETIMEOUT;
//				else if (innerError == PDR_DATAERR_BADDATA)
//					innerError = PDR_DATAERR_BADHEADER;
				return innerError;
			}
			
			BSHeader& hh = (BSHeader&)(*pDgrammBuffer);
			
			// 2. Analysing header.. catching errors
			if (psnake == NULL)
			{
				psnake = m_pSnakes->analyseHeader(hh.nHeader);
				if (snake == NULL)
				{
					L2G_2(25, "Unknown header! Readed header: %d, Readed pckgnum: %d", (int)hh.nHeader, (int)hh.nPkgnum);
					return PDR_DATAERR_BADHEADER;
				}
			}
			
			if (hh.nPkgnum == 0)
			{
				if (nDgrSize - sizeof(BSHeaderMD) > snake->nMDLimitSize)
				{
					L2G_2(25, "Wrong size! HeaderMD too long: size %d, maximum: %d", (int)(nDgrSize - sizeof(BSHeaderMD)), (int)snake->nMDLimitSize);
					return PDR_DATAERR_BADHEADER;
				}
				
				memcpy(data, pDgrammBuffer + sizeof(BSHeaderMD), nDgrSize - sizeof(BSHeaderMD));
				*dsize += nDgrSize - sizeof(BSHeaderMD);
				
				dwaitingcount = ((BSHeaderMD*)(pDatagrammBuffer))->nPkgcnt - 1;
				if (dwaitingcount == 0)
					break;
			}
			else
			{
				BSHeaderD& hhd = (BSHeaderD&)pDgrammBuffer;
				memcpy(data + psnake->nMDLimitSize + (hhd.nPkgnum - 1) * (nDgrSize - sizeof(BSHeaderD))
						,pDgrammBuffer + sizeof(BSHeaderD), nDgrSize - sizeof(BSHeaderD));
				
				dcount++;
				
				*dsize += nDgrSize - sizeof(BSHeaderD);
				
				if (dwaitingcount > 0)
				{
					if (dcount >= dwaitingcount)
					{
						break;
					}
				}
			}
			
			// 4. Start next cycle
			readDgrToDgrammBuffer();			
		}
		
		*resultcode = psnake->nResultCode;		
		return PDR_NORMAL;
	}
};


#endif // BSMDDRECEIVERUDPONCENOSTRICT_H
