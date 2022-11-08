#include "VRTechCmdHandler.h"

BSDECL_TFIND_INGLOBCPP_LISTFIND(VRTTechCmdHandler)

VRTTechCmdHandler *g_pTechCmdHandler = NULL;

VRTTechCmdHandler::VRTTechCmdHandler(int port, int mstolisten, int mstoconnect, QObject *parent) : 
		BSTFullCmdHandler(port, mstolisten, mstoconnect, parent)
{
}

VRTTechCmdHandler::VRTTechCmdHandler(QHostAddress address, int port, int mstowait, int mstoconnect, QObject *parent):
		BSTFullCmdHandler(address, port, mstowait, mstoconnect, parent)
{
}

bool	VRTTechCmdHandler::prehandleSendedCommand(cmd_t&)
{
	return true;
}

void	VRTTechCmdHandler::handleReceivedCommand(cmd_t& cmd)
{
	int *pcode = (int*)cmd.buffer;
    char* content = cmd.buffer + sizeof(int);
    if (BSCODEFINDLIST<tplistTech>(this, *pcode, content) == false)
    {
        L1G_1(52, "Command received but not found in list. Code: %X\n", *pcode);
    }
}

void    VRTTechCmdHandler::requested(VRCtrlSrvMain)
{
    
}

void    VRTTechCmdHandler::requested(VRCtrlSrvASC)
{
    
}

void VRTTechCmdHandler::requested(VRCtrlSrvPing p)
{
    static VRCtrlSrvPing   ping;
    ping.nPing = p.nPing;
    
    cmd_t cmd;
    FILL_RQSTBASE(cmd.buffer, VRCtrlSrvPing::code);
    memcpy(cmd.buffer + sizeof(int), (char*)&ping, sizeof(VRCtrlSrvPing));
    readySend(cmd);
}
