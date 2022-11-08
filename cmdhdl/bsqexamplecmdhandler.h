#ifndef BSQEXAMPLECMDHANDLER_H
#define BSQEXAMPLECMDHANDLER_H

//#include "cmdhdl/BSqHalfCmdHandler.h"
#include "xchg/bscmdloki.h"
#include "cmdhdl/bsqfullcmdhandler.h"
#include "veerbase/structs/vrcmds.h"

class BSTExampleCmdHandler: public BSTFullCmdHandlerT
{
  Q_OBJECT
public:
  explicit BSTExampleCmdHandler(int port, int mstolisten, int mstoconnect=200, QObject *parent = 0);
  explicit BSTExampleCmdHandler(QHostAddress address, int port, int mstowait, int mstoconnect=200, QObject *parent = 0);
protected:
  bool	prehandleSendedCommand(cmd_t&);
  void	handleReceivedCommand(cmd_t&);
protected:
  BSDECL_TFIND_INCLASSH_COMPARE_OEMIT(example)
  BSDECL_TFIND_INCLASSH_NOPUBLIC(BSTExampleCmdHandler)
  signals:    
};
  
  inline void registerExampleCmdHandler(BSTExampleCmdHandler* obj) 
  {
    extern BSTExampleCmdHandler *g_pExampleCmdHandler;
    g_pExampleCmdHandler = obj;	
  }
  
  inline BSTExampleCmdHandler* cmdConnect()
  {
    extern BSTExampleCmdHandler *g_pExampleCmdHandler;
    return g_pExampleCmdHandler;
  }
  
#define WRITE_CMD_TO_EXAMPLE(HSStructType, hsStr) \
                          { \
                            extern BSTExampleCmdHandler *g_pExampleCmdHandler; \
                            if (g_pExampleCmdHandler != NULL) \
                            { \
                              cmd_t cmd; \
                              FILL_RQSTBASE(cmd.buffer, HSStructType::code) \
                              memcpy(cmd.buffer + sizeof(int), (char*)&hsStr, sizeof(hsStr)); \
                              g_pExampleCmdHandler->sendCommand(cmd); \
                            }\
                          }
  
#define WRITE_CMD_TO_EXAMPLE_FAST(cmd)	\
                          extern BSTExampleCmdHandler *g_pExampleCmdHandler; \
                          g_pExampleCmdHandler->sendCommand(cmd);
  
  
#endif // BSQEXAMPLECMDHANDLER_H
  
