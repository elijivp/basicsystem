#include "VRSordCmdHandler.h"

BSDECL_TFIND_INGLOBCPP_LISTFIND(VRTSordCmdHandler)

VRTSordCmdHandler *g_pSordCmdHandler = NULL;

VRTSordCmdHandler::VRTSordCmdHandler(int port, int mstolisten, int mstoconnect, QObject *parent) : 
		BSTFullCmdHandler(port, mstolisten, mstoconnect, parent)
{
}

VRTSordCmdHandler::VRTSordCmdHandler(QHostAddress address, int port, int mstowait, int mstoconnect, QObject *parent):
		BSTFullCmdHandler(address, port, mstowait, mstoconnect, parent)
{
}

bool	VRTSordCmdHandler::prehandleSendedCommand(cmd_t&)
{
	return true;
}

void	VRTSordCmdHandler::handleReceivedCommand(cmd_t& cmd)
{
	int *pcode = (int*)cmd.buffer;
    char* content = cmd.buffer + sizeof(int);
    if (BSCODEFINDLIST<tplistSord>(this, *pcode, content) == false)
    {
        L1G_1(52, "Command received but not found in list. Code: %X\n", *pcode);
    }
}

void VRTSordCmdHandler::sendPing()
{
    static VRCtrlSrvPing   ping;
    ping.nPing++;
    
    cmd_t cmd;
    FILL_RQSTBASE(cmd.buffer, VRCtrlSrvPing::code)
    memcpy(cmd.buffer + sizeof(int), (char*)&ping, sizeof(VRCtrlSrvPing));
    if (readySend(cmd) == false)
        ping.nPing--;
}
