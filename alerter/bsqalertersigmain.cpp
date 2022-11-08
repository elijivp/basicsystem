#include "BSqAlerterSigMain.h"
#include <QDebug>

BSAlerterSigMain::BSAlerterSigMain(QObject *parent) :
  QObject(parent), BSAlerter()
{
}


void	BSAlerterSigMain::processINITED()
{
  emit	sigInited();
}

void	BSAlerterSigMain::processNORMAL(int resultcode, BSMemory* pmem)
{
  this->pMemory = pmem;
  emit	dataReady(resultcode, pmem);
}

void	BSAlerterSigMain::processSHORT(int resultcode, BSMemory* pmem)
{
  this->pMemory = pmem;
  emit	dataReady(resultcode, pmem);
}

void	BSAlerterSigMain::processCLOSED(bool finally)
{
  emit sigFinished(finally);
}


//void	BSAlerterSigMain::processNEEDREINIT()
//{
//	emit	dataError("Transferer error. Reinitializing");
//}

//void	BSAlerterSigMain::processNEEDWAITREINIT()
//{
//	emit	dataError("Transferer error. Reinitializing after wait");
//}

//void	BSAlerterSigMain::processBADINIT()
//{
//	emit	dataError("Transferer error. Need restart");
//}

//void	BSAlerterSigMain::processNORMAL(int resultcode, BSMemory* pmem)
//{
//	this->pMemory = pmem;
//	emit	dataReady(resultcode, pmem);
//}

//void	BSAlerterSigMain::processSHORT()
//{

//}

//void	BSAlerterSigMain::processSNAKETOSNAKETIMEOUT()
//{
////    qDebug()<<"sn-to-sn timeout";
//    emit dataError(1);
//}

//void	BSAlerterSigMain::processINSNAKETIMEOUT()
//{
////    qDebug()<<"in-sn timeout";
//    emit dataError(2);
//}

//void	BSAlerterSigMain::processBADHEADER()
//{
//    emit dataError(3);
//}

//void	BSAlerterSigMain::processBADDATA()
//{
//    emit dataError(4);
//}

//void	BSAlerterSigMain::processSWITCH()
//{

//}
