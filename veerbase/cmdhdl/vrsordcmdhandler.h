#ifndef VRSORDCMDHANDLER_H
#define VRSORDCMDHANDLER_H

//#include "cmdhdl/BSqHalfCmdHandler.h"
#include "xchg/BScmdloki.h"
#include "cmdhdl/BSqFullCmdHandler.h"
#include "veerbase/structs/VRcmds.h"

class VRTSordCmdHandler: public BSTFullCmdHandler
{
Q_OBJECT
public:
    explicit VRTSordCmdHandler(int port, int mstolisten, int mstoconnect=200, QObject *parent = 0);
	explicit VRTSordCmdHandler(QHostAddress address, int port, int mstowait, int mstoconnect=200, QObject *parent = 0);
protected:
	bool	prehandleSendedCommand(cmd_t&);
	void	handleReceivedCommand(cmd_t&);
protected:
    BSDECL_TFIND_INCLASSH_COMPARE_OEMIT(reply)
    BSDECL_TFIND_INCLASSH_NOPUBLIC(VRTSordCmdHandler)
signals:    
    void    reply(VRReplySrvPing);
    void    reply(VRExtraError);
public slots:
    void    sendPing();
};


inline void registerSordCmdHandler(VRTSordCmdHandler* obj) 
{
	extern VRTSordCmdHandler *g_pSordCmdHandler;
	g_pSordCmdHandler = obj;	
}

inline VRTSordCmdHandler* cmdConnect()
{
    extern VRTSordCmdHandler *g_pSordCmdHandler;
    return g_pSordCmdHandler;
}

#define WRITE_CMD_TO_TECH(HSStructType, hsStr) \
					{ \
						extern VRTSordCmdHandler *g_pSordCmdHandler; \
                                                if (g_pSordCmdHandler != NULL) \
                                                { \
                                                    cmd_t cmd; \
                                                    FILL_RQSTBASE(cmd.buffer, HSStructType::code) \
                                                    memcpy(cmd.buffer + sizeof(int), (char*)&hsStr, sizeof(hsStr)); \
                                                    g_pSordCmdHandler->sendCommand(cmd); \
                                                }\
					}

#define WRITE_CMD_TO_TECH_FAST(cmd)	\
                    { \
						extern VRTSordCmdHandler *g_pSordCmdHandler; \
						g_pSordCmdHandler->sendCommand(cmd); \
                    }
					
#endif // VRSORDCMDHANDLER_H
