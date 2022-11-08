#include "bsqexamplecmdhandler.h"

BSDECL_TFIND_INGLOBCPP_LISTFIND(BSTExampleCmdHandler)

BSTExampleCmdHandler *g_pExampleCmdHandler = NULL;

BSTExampleCmdHandler::BSTExampleCmdHandler(int port, int mstolisten, int mstoconnect, QObject *parent) : 
  BSTFullCmdHandlerT(port, mstolisten, mstoconnect, parent)
{
}

BSTExampleCmdHandler::BSTExampleCmdHandler(QHostAddress address, int port, int mstowait, int mstoconnect, QObject *parent):
  BSTFullCmdHandlerT(address, port, mstowait, mstoconnect, parent)
{
}

bool	BSTExampleCmdHandler::prehandleSendedCommand(cmd_t&)
{
  return true;
}

void	BSTExampleCmdHandler::handleReceivedCommand(cmd_t& cmd)
{
  int *pcode = (int*)cmd.buffer;
  char* content = cmd.buffer + sizeof(int);
  if (BSCODEFINDLIST< ::Loki::NullType>(this, *pcode, content) == false)
  {
    L1G_1("Command received but not found in list. Code: %X\n", *pcode);
  }
}
