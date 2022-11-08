/***********************************************************************/
// Обозначение файла:            BS3DMDDReceiverUDPOnceCrazy.h
// Назначение:             Класс получения данных через UDP сокет, основанный на одном пакете метаданных
//							и нескольких пакетах данных
// Входные данные:					указатель на приёмный буффер, указатель на будущий размер, таймаут
// Выходные данные:					нет
// :              Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   BS	- HydroSearch
//										3D	- диспетчер прибора 6
//				MDD - Meta Data, Data. Получ. инф-я разбивается на заголовок и сами данные
/***********************************************************************/
#ifndef BSMDDRECEIVERUDPONCECRAZY_H
#define BSMDDRECEIVERUDPONCECRAZY_H

//#define TIME_LOOK
//#define TIMEINFILE
#ifdef TIME_LOOK
#include <QTime>
#endif

#include "bsmddreceiverudp.h"
#include "xchg/bssnake.h"

#define LOG_USEPRINTF
#include "xchg/bslog.h"

class BSMDDReceiverUDPOnceCrazy: public BSMDDReceiverUDPSnake
{
private:
	const BSSnake      *m_pSnakes;
	bool                m_bPrereadedHeader;
#ifdef __unix__
	FILE* 		fd_transfer_log;
#endif
	
	LOG_CLASSDECLARE(25);
public:
	LOG_MCLASSINIT(25)
public:
	BSMDDReceiverUDPOnceCrazy(int localport, char* datagrammbuffer, unsigned int datagrammbufferlen, int mstimeoutStoS, int mstimeoutdrop, int mstimeoutInS, const BSSnake* snakes):
									BSMDDReceiverUDPSnake(localport, datagrammbuffer, datagrammbufferlen, mstimeoutStoS, mstimeoutdrop, mstimeoutInS), m_pSnakes(snakes), m_bPrereadedHeader(false)
		{
			LOG_CLASSINIT(25, "UDP-OC", 2);
#ifdef TIMEINFILE
			char tmp[255];
			for (int i=0; localport != 0; i++)
			{
				tmp[i] = 48 + (localport%10);
				tmp[i+1]=0;
				localport /= 10;
			}
			strcat(tmp, ".txt");
			fd_transfer_log = fopen(tmp, "w");
#endif
		}

	PDR_RESULT receiveData(int*	resultcode, char* data, int* dsize)
	{
		*dsize = 0;
		
		if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
		{
			return innerError;
		}
		innerError = PDR_NORMAL;
		
		const BPSnake *snake = NULL;
		unsigned long	offset = 0;
		
#ifdef	TIME_LOOK
		QTime	ttl;
		ttl.start();
#endif
#ifdef	TIMEINFILE
		timespec tm_mdreceived, tm_dreceived;
		clock_gettime(CLOCK_REALTIME, &tm_mdreceived);
#endif
		*resultcode = 0;
		do 
		{
			
			if (m_bPrereadedHeader == false)
			{
				applySnakeToSnakeTimeout();
				readDgrToDgrammBuffer();
				
	//			L2G_2(25, "Pdgrsize = %d, innerError = %d", (int)nDgrSize, (int)innerError);
									// 1. First-level error analysing
				if (nDgrSize <= 0)
				{
					if (innerError == PDR_DATAERR_INSNAKETIMEOUT)
						innerError = PDR_DATAERR_SNAKETOSNAKETIMEOUT;
					else if (innerError == PDR_DATAERR_BADDATA)
						innerError = PDR_DATAERR_BADHEADER;
	//				L2G_1(25, "Returning %d", (int)innerError);
					return innerError;
				}
			}
			else
			{
	//			L2G_(25, "Prereaded... ");
				m_bPrereadedHeader = false;
			}
		
			BSHeader& hh = (BSHeader&)(*pDgrammBuffer);
			
									// 2. Analysing header.. catching errors
			if (snake == NULL)
			{
				snake = m_pSnakes->analyseHeader(hh.nHeader);
				if (snake == NULL)
				{
					L2G_2(25, "Wrong metaheader! Readed header: %d, Readed pckgnum: %d\n", (int)hh.nHeader, (int)hh.nPkgnum);
					return PDR_DATAERR_BADHEADER;
				}
				
			}
			else
			{
				if (snake->HEADER != hh.nHeader)
				{
					L2G_2(25, "Wrong sequence metaheader! Readed header: %d, Readed pckgnum: %d\n", (int)hh.nHeader, (int)hh.nPkgnum);
					return PDR_DATAERR_BADHEADER;
				}	
			}
			
			{
				if (hh.nPkgnum != 0)
				{
					L2G_2(25, "Wrong metapckgnum! Readed header: %d, Readed pckgnum: %d\n", (int)hh.nHeader, (int)hh.nPkgnum);
					return PDR_DATAERR_BADHEADER;
				}
				
				if (nDgrSize - sizeof(BSHeaderMD) > (qint64)snake->nMDLimitSize)
				{
					L2G_2(25, "Wrong size! HeaderMD too long: size %d, maximum: %d\n", (int)(nDgrSize - sizeof(BSHeaderMD)), (int)snake->nMDLimitSize);
					return PDR_DATAERR_BADHEADER;
				}
			}
			
			BSHeaderMD hhm = *((BSHeaderMD*)(pDgrammBuffer));
			memcpy(data + offset, pDgrammBuffer + sizeof(BSHeaderMD), nDgrSize - sizeof(BSHeaderMD));
//			snake->nMDRealSize = nDgrSize - sizeof(BSHeaderMD);
			L3G_2(25, "Header readed. Pckgcount = %d, pckgsize = %d\n", (int)hhm.nPkgcnt, (int)hhm.nPkgSizeBytes);
	//		L3G_1(25, "Data size in bytes = %d", (int)(hhm.nPkgSizeBytes - sizeof(BSHeaderD)));

							// 3. Preparing to read snake-tail messages
			
			applyInSnakeTimeout();
			if (snake->bMDStrict)
				offset += snake->nMDLimitSize;
			else
				offset += nDgrSize - sizeof(BSHeaderMD);
			
			unsigned long offsetpoint = offset;
			for (int i=1; i < hhm.nPkgcnt; i++)
			{
				// 1. Storing data, which will be replased by header
				BSHeaderD	restore = *((BSHeaderD*)(data + offset - sizeof(BSHeaderD)));
				
				// 2. Reading datagramm to pDgrammBuffer
				char*	restoreBuffer = pDgrammBuffer;
				unsigned int restoreBufferLen = nDgrammBufferLen;
				pDgrammBuffer = (char*)data + offset - sizeof(BSHeaderD);
				nDgrammBufferLen = snake->nDLimitSize - (offset - offsetpoint) + sizeof(BSHeaderD);
				
				readDgrToDgrammBuffer();
				pDgrammBuffer = restoreBuffer;
				nDgrammBufferLen = restoreBufferLen;
				
				if (nDgrSize <= 0)
				{
	//				L1G_(25, "WTF??");
					return innerError;
				}
				
				BSHeaderD*	phhd = (BSHeaderD*)(data + offset - sizeof(BSHeaderD));
	
				
				// 3. Received data analysis
				{	
					if (phhd->nHeader != snake->HEADER)
					{
						L2G_2(25, "Wrong dataheader! Readed header: %d, Readed pckgnum: %d\n", (int)phhd->nHeader, (int)phhd->nPkgnum);
						return PDR_DATAERR_BADDATA;
					}
					if (nDgrSize != hhm.nPkgSizeBytes)
					{
						L3G_3(25, "Err in sizes: nDgrSize = %d, pckgsize = %d, pckgnum: %d\n", (int)nDgrSize, (int)hhm.nPkgSizeBytes, (int)phhd->nPkgnum);
					}
					
					if (phhd->nPkgnum != i)
					{
						L2G_2(25, "Wrong datanum! Waited: %d, Readed pckgnum: %d\n", (int)i, (int)phhd->nPkgnum);
						return PDR_DATAERR_BADDATA;
					}
				}
				
				// 4. Restoring data, which was replased by header
				*(BSHeaderD*)(data + offset - sizeof(BSHeaderD)) = restore;
				
				// 5. Preparing to next step (to next package)
				offset += nDgrSize - sizeof(BSHeaderD);
			}
			if (snake->bMDStrict)
				offset = offsetpoint + snake->nDLimitSize;
			
		*resultcode |= snake->nResultCode;
		}
		while ( (snake = snake->pSnakeNext) != NULL );
		
		*dsize = (int)offset;
#ifdef TIME_LOOK
		int elapsed = (int)ttl.elapsed();
		L3G_2(25, "Time, elapsed from mdata to last data = %01d'%03d s\n", elapsed/1000, elapsed%1000);
#endif
#ifdef TIMEINFILE
		clock_gettime(CLOCK_REALTIME, &tm_dreceived);
		unsigned int *iter = (unsigned int*)data;
		fprintf(fd_transfer_log, "%d\t%d:%d\t%d:%d\n", *iter, (int)tm_mdreceived.tv_sec, (int)tm_mdreceived.tv_nsec, (int)tm_dreceived.tv_sec, (int)tm_dreceived.tv_nsec);
#endif
		return PDR_NORMAL;
	}
	
	virtual void	dropDataPackage()
	{
		//L2G_(25, "Called drop package");
		applyDropTimeout();
		
		while (true)
		{
			readDgrToDgrammBuffer();
			if (nDgrSize <= 0)
			{
//				if (innerError == PDR_DATAERR_INSNAKETIMEOUT)
//				{
//					innerError = PDR_NORMAL;
//					return;
//				}
//				innerError = PDR_NORMAL;
//				L2G_(25, "Normal (timedrop) exit");
				m_bPrereadedHeader = false;
				break;
			}
			
			BSHeader& hh = (BSHeader&)(*pDgrammBuffer);
			
									// 2. Analysing header.. catching errors
			const BPSnake* snake = m_pSnakes->analyseHeader(hh.nHeader);
			
			{
				if (snake == NULL)
				{
					continue;
				}
				
				if (hh.nPkgnum != 0)
				{
					continue;
				}
				
//				innerError = PDR_NORMAL;
				m_bPrereadedHeader = true;
				break;
			}
		}
		innerError = PDR_NORMAL;
	}
};


#endif // BSMDDRECEIVERUDPONCECRAZY_H
