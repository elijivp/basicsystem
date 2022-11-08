#ifndef VRTECHCMDHANDLER_H
#define VRTECHCMDHANDLER_H

//#include "cmdhdl/BSqHalfCmdHandler.h"
#include "xchg/BScmdloki.h"
#include "cmdhdl/BSqFullCmdHandler.h"
#include "veerbase/structs/VRcmds.h"

class VRTTechCmdHandler: public BSTFullCmdHandler
{
Q_OBJECT
public:
    explicit VRTTechCmdHandler(int port, int mstolisten, int mstoconnect=200, QObject *parent = 0);
	explicit VRTTechCmdHandler(QHostAddress address, int port, int mstowait, int mstoconnect=200, QObject *parent = 0);
protected:
	bool	prehandleSendedCommand(cmd_t&);
	void	handleReceivedCommand(cmd_t&);
protected:
    BSDECL_TFIND_INCLASSH_COMPARE_OFUNC(requested)
    BSDECL_TFIND_INCLASSH_NOPUBLIC(VRTTechCmdHandler)
//signals:    
protected:
    void    requested(VRCtrlSrvMain);
    void    requested(VRCtrlSrvASC);
    void    requested(VRCtrlSrvPing);
//private slots:
//    void    replyPing(VRCtrlSrvPing);
};


inline void registerTechCmdHandler(VRTTechCmdHandler* obj) 
{
	extern VRTTechCmdHandler *g_pTechCmdHandler;
	g_pTechCmdHandler = obj;	
}

inline VRTTechCmdHandler* cmdConnect()
{
    extern VRTTechCmdHandler *g_pTechCmdHandler;
    return g_pTechCmdHandler;
}

#define WRITE_CMD_TO_SORD(HSStructType, hsStr) \
					{ \
						extern VRTTechCmdHandler *g_pTechCmdHandler; \
                                                if (g_pTechCmdHandler != NULL) \
                                                { \
                                                    cmd_t cmd; \
                                                    FILL_RQSTBASE(cmd.buffer, HSStructType::code) \
                                                    memcpy(cmd.buffer + sizeof(int), (char*)&hsStr, sizeof(hsStr)); \
                                                    g_pTechCmdHandler->sendCommand(cmd); \
                                                }\
					}

#define WRITE_CMD_TO_SORD_FAST(cmd)	\
                    { \
						extern VRTTechCmdHandler *g_pTechCmdHandler; \
						g_pTechCmdHandler->sendCommand(cmd); \
                    }


#endif // VRTECHCMDHANDLER_H
