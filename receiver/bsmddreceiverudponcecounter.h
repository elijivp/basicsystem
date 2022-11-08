#ifndef BSMDDRECEIVERUDPONCECOUNTER_H
#define BSMDDRECEIVERUDPONCECOUNTER_H

#include "bsmddreceiverudp.h"
#include "xchg/bssnake.h"

//#define TIME_LOOK
#define LOG_USEPRINTF
#include "xchg/bslog.h"

class BSMDDReceiverUDPOnceCounter: public BSMDDReceiverUDPSnake
{
private:
	BSSnake	*m_pSnakes;
	
#ifdef __unix__
	FILE*		fd_transfer_log;
#endif
	LOG_CLASSDECLARE(27);
public:
	LOG_MCLASSINIT(27)
public:
	BSMDDReceiverUDPOnceCounter(int localport, char* datagrammbuffer, unsigned int datagrammbufferlen, int mstimeoutStoS, int mstimeoutdrop, int mstimeoutInS, BSSnake* snakes):
	BSMDDReceiverUDPSnake(localport, datagrammbuffer, datagrammbufferlen, mstimeoutStoS, mstimeoutdrop, mstimeoutInS), m_pSnakes(snakes)
			{
				LOG_CLASSINIT(27, "Some", 3);
#ifdef __unix__
				fd_transfer_log = fopen("tmp.txt", "w");
#endif
			}

	PDR_RESULT receiveData(int*, char* , int*)
	{

		if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
		{
			return innerError;
		}
		innerError = PDR_NORMAL;
        
		size_t receivedPckgs = 0;
        size_t receivedBytes = 0;
        size_t receivedMD = 0;
        size_t receivedD = 0;
		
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
				L2G_2(27, "Wrong metaheader! Readed header: %d, Readed pckgnum: %d\n", (int)hh.nHeader, (int)hh.nPkgnum);
				return PDR_DATAERR_BADHEADER;
			}
			
			if (hh.nPkgnum != 0)
			{
				L2G_2(27, "Wrong metapckgnum! Readed header: %d, Readed pckgnum: %d\n", (int)hh.nHeader, (int)hh.nPkgnum);
				return PDR_DATAERR_BADHEADER;
			}
			
			if ( nDgrSize - sizeof(BSHeaderMD) > (qint64)snake->nMDLimitSize)
			{
				L2G_2(27, "Wrong size! HeaderMD too long: size %d, maximum: %d\n", (int)(nDgrSize - sizeof(BSHeaderMD)), (int)snake->nMDLimitSize);
				return PDR_DATAERR_BADHEADER;
			}
		}
		
		BSHeaderMD hhm = *((BSHeaderMD*)(pDgrammBuffer));
		L3G_2(27, "Header readed. Pckgcount = %d, pckgsize = %d\n", (int)hhm.nPkgcnt, (int)hhm.nPkgSizeBytes);
		L3G_1(27, "Data size in bytes = %d\n", (int)(hhm.nPkgSizeBytes - sizeof(BSHeaderD)));
        
		receivedPckgs++;
        receivedBytes += nDgrSize;
        receivedMD += nDgrSize - sizeof(BSHeaderMD);

#ifdef __unix__
		timespec tm_mdreceived; //, tm_dreceived;
		clock_gettime(CLOCK_REALTIME, &tm_mdreceived);
#endif
						// 3. Preparing to read snake-tail messages
#ifdef	TIME_LOOK
		QTime	ttl;
		ttl.start();
#endif
		applyInSnakeTimeout();
//		int	offset = 0;
		bool recheck = true;
		for (int i=1; i < hhm.nPkgcnt; i++)
		{
			// 1. Reading datagramm to pDgrammBuffer
			readDgrToDgrammBuffer();
			
			BSHeaderD& hhd = (BSHeaderD&)(*pDgrammBuffer);
			
			// 2. Received data analysis
			{
				if (nDgrSize <= 0)
				{
                    L2G_2(27, "Read failed (DgrSize<=0), iteration (pckgs): %d, innerError: %d\n", (int)i, (int)innerError);
					return innerError;
				}
				
#ifdef			DEBUG_
				if (hhd.nPkgnum > hhm.nPkgcnt)
				{
					L3G_2(27, "Pckgnum overflow! Readed pckgnum: %d, pckgcount: %d\n", (int)hhd.nPkgnum, (int)(hhm.nPkgcnt-1));
					return PDR_DATAERR_BADDATA;
				}
#endif	
				
				if (hhd.nHeader != snake->nHEADER)
				{
					L2G_2(27, "Wrong dataheader! Readed header: %d, Readed pckgnum: %d\n", (int)hhd.nHeader, (int)hhd.nPkgnum);
					return PDR_DATAERR_BADDATA;
				}
				
				if (recheck && hhd.nPkgnum != i)
				{
					L2G_2(27, "Wrong datanum! Waited: %d, Readed pckgnum: %d\n", i, (int)hhd.nPkgnum);
					recheck = false;
				}
                
			}
            receivedPckgs++;
            receivedBytes += nDgrSize;
            receivedD += nDgrSize - sizeof(BSHeaderD);
		}
#ifdef TIME_LOOK
		L3G_1(27, "Finished. Elapsed: %d", ttl.elapsed());
#endif
#ifdef __unix__
//		unsigned int* pnum = ()
//		clock_gettime(CLOCK_REALTIME, &tm_dreceived);
//		fprintf(fd_transfer_log, "%d\t%d:%d\t%d:%d\n", iter, (int)tm_mdreceived.tv_sec, (int)tm_mdreceived.tv_nsec, (int)tm_dreceived.tv_sec, (int)tm_dreceived.tv_nsec);
#endif
        L2G_2(27, "Finished. Packages received (MDD+D) = %ull, Bytes received (Headers+MDD+D) = %ull\n", receivedPckgs, receivedBytes);
        L2G_2(27, "\t MDD size = %ull, D size = %ull\n", receivedMD, receivedD);
        
        
		return PDR_NORMAL;
	}

};

#endif // BSMDDRECEIVERUDPONCECOUNTER_H
