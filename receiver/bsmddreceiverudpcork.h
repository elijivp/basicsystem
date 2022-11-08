#ifndef BSMDDRECEIVERUDPCORK_H
#define BSMDDRECEIVERUDPCORK_H

#include "bsmddreceiverudp.h"

class BSMDDReceiverUDPCork: public BSMDDReceiverUDP
{
public:
	BSMDDReceiverUDPCork(int localport, char* datagrammbuffer, unsigned int datagrammbufferlen):
									BSMDDReceiverUDP(localport, datagrammbuffer, datagrammbufferlen)
									{}

	PDR_RESULT receiveData(int*, char* , int*)
	{
		if (innerError == PDR_SOCKERR_BADINIT || innerError == PDR_SOCKERR_NEEDREINIT || innerError == PDR_SOCKERR_NEEDWAITREINIT)
		{
			return innerError;
		}
		
		while (true)
		{
			readDgrToDgrammBuffer();
		}
		return PDR_DATAERR_BADDATA;
	}

};

#endif // BSMDDRECEIVERUDPCORK_H
