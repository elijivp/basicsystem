/***********************************************************************/
// Обозначение файла:            BSMDDReceiverUDPOnceStrict.h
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


class BSMDDReceiverUDPOnceStrict: public BSMDDReceiverUDPSnake
{
private:
	BSSnake	*m_pSnakes;
public:
	BSMDDReceiverUDPOnceStrict(int localport, char* datagrammbuffer, unsigned int datagrammbufferlen, int mstimeoutStoS, int mstimeoutdrop, int mstimeoutInS, BSSnake* snakes):
									BSMDDReceiverUDPSnake(localport, datagrammbuffer, datagrammbufferlen, mstimeoutStoS, mstimeoutdrop, mstimeoutInS), m_pSnakes(snakes)
											{}

	PDR_RESULT receiveData(int*	resultcode, char* data, int* dsize)
	{
		LOG_INIT(25, "UDP-OS");
		*dsize = 0;
		
		if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
		{
			return innerError;
		}
		innerError = PDR_NORMAL;
		
		applySnakeToSnakeTimeout();
		readDgrToDgrammBuffer();
		
								// 1. First-level error analysing
		if (nDgrSize <= 0)
		{
			if (innerError == PDR_DATAERR_INSNAKETIMEOUT)
				innerError = PDR_DATAERR_SNAKETOSNAKETIMEOUT;
			else if (innerError == PDR_DATAERR_BADDATA)
				innerError = PDR_DATAERR_BADHEADER;
			return innerError;
		}
	
		BSHeader& hh = (BSHeader&)(*pDgrammBuffer);
		
								// 2. Analysing header.. catching errors
		const BPSnake* snake = m_pSnakes->analyseHeader(hh.nHeader);
		
		{
			if (snake == NULL)
			{
				L2G_2(25, "Wrong metaheader! Readed header: %d, Readed pckgnum: %d", (int)hh.nHeader, (int)hh.nPkgnum);
				return PDR_DATAERR_BADHEADER;
			}
			
			if (hh.nPkgnum != 0)
			{
				L2G_2(25, "Wrong pckgnum! Readed header: %d, Readed pckgnum: %d", (int)hh.nHeader, (int)hh.nPkgnum);
				return PDR_DATAERR_BADHEADER;
			}
			
			if (nDgrSize - sizeof(BSHeaderMD) > snake->nMDLimitSize)
			{
				L2G_2(25, "Wrong size! HeaderMD too long: size %d, maximum: %d", (int)(nDgrSize - sizeof(BSHeaderMD)), (int)snake->nMDLimitSize);
				return PDR_DATAERR_BADHEADER;
			}
		}
		
		BSHeaderMD hhm = *((BSHeaderMD*)(pDgrammBuffer));
		memcpy(data, pDgrammBuffer + sizeof(BSHeaderMD), nDgrSize - sizeof(BSHeaderMD));
		*dsize = nDgrSize - sizeof(BSHeaderMD);

		L3G_2(25, "Header readed. Pckgcount = %d, pckgsize = %d", (int)hhm.nPkgcnt, (int)hhm.nPkgSizeBytes);
		L3G_1(25, "Data size in bytes = %d", (int)(hhm.nPkgSizeBytes - sizeof(BSHeaderD)));
		
		
		
						// 3. Preparing to read snake-tail messages
#ifdef	TIME_LOOK
		QTime	ttl;
		ttl.start();
#endif
		applyInSnakeTimeout();
		char*	ddata = data;
		if (snake->bMDStrict)
			ddata += snake->nMDLimitSize;
		else
			ddata += nDgrSize - sizeof(BSHeaderMD);

		unsigned short	nDataSizeBytes = hhm.nPkgSizeBytes - sizeof(BSHeaderD);
		L3G_1(25, "Data size in bytes = %d", (int)nDataSizeBytes);

		// 2. Выяснение размера предстоящих данных и их чтение
		for (int i=1; i < hhm.nPkgcnt; i++)
		{
			// 1. Reading datagramm to pDgrammBuffer
			readDgrToDgrammBuffer();
			
			BSHeaderD& hhd = (BSHeaderD&)(*pDgrammBuffer);
			
			// 2. Received data analysis
			{
				if (nDgrSize <= 0)
				{
					return innerError;
				}
				
#ifndef	NDEBUG
				if (hhd.nPkgnum > hhm.nPkgcnt)
				{
					L3G_2(25, "Pckgnum overflow! Readed pckgnum: %d, pckgcount: %d\n", (int)hhd.nPkgnum, (int)(hhm.nPkgcnt-1));
					return PDR_DATAERR_BADDATA;
				}
#endif	
						
				if (hhd.nHeader != snake->nHEADER)
				{
					L2G_2(25, "Wrong dataheader! Readed header: %d, Readed pckgnum: %d\n", (int)hhd.nHeader, (int)hhd.nPkgnum);
					return PDR_DATAERR_BADDATA;
				}
			}
		
			memcpy(ddata + (hhd.nPkgnum-1) * nDataSizeBytes, pDgrammBuffer + sizeof(BSHeaderD), nDgrSize - sizeof(BSHeaderD));
			*dsize += nDgrSize - sizeof(BSHeaderD);
		}
#ifdef TIME_LOOK
		int elapsed = (int)ttl.elapsed();
		L3G_2(25, "Time, elapsed from mdata to last data = %01d'%03d s", elapsed/1000, elapsed%1000);
#endif
		L3G_2(25, "Reading finished. %d packages readed, %d packages of data\n", (int)hhm.nPkgcnt, (int)(hhm.nPkgcnt-1));
		*resultcode = snake->nResultCode;
		return PDR_NORMAL;
	}

};



#endif // BSMDDRECEIVERUDPONCENOSTRICT_H
