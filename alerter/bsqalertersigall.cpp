#include "BSqAlerterSigAll.h"

BSAlerterSigAll::BSAlerterSigAll(QObject *parent) : QObject(parent), BSAlerter()
{
}


void	BSAlerterSigAll::processNEEDREINIT()
{
  emit errReceiverNotInited();
}

void	BSAlerterSigAll::processNEEDWAITREINIT()
{
  emit errReceiverNotInited();
}

void	BSAlerterSigAll::processBADINIT()
{
  emit errReceiverNotInited();
}

void	BSAlerterSigAll::processNORMAL(int resultcode, BSMemory* pmem)
{
  this->pMemory = pmem;
  emit dataReady(resultcode, pmem);
}

void	BSAlerterSigAll::processSHORT()
{
}

void	BSAlerterSigAll::processSNAKETOSNAKETIMEOUT()
{
  emit errReceiverBadMDD(true);	
}

void	BSAlerterSigAll::processINSNAKETIMEOUT()
{
  emit errReceiverBadMDD(false);
}

void	BSAlerterSigAll::processBADHEADER()
{
  emit errReceiverBadMDD(true);
}

void	BSAlerterSigAll::processBADDATA()
{
  emit errReceiverBadMDD(false);	
}

void	BSAlerterSigAll::processSWITCH()
{
  emit dataFinished();
}
