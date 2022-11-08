#ifndef BSHALFCMDHANDLER_H
#define BSHALFCMDHANDLER_H

#include "bsicmdhandler.h"
#include <QThread>
#include <QHostAddress>
#include "xchg/bslog.h"
#include "xchg/bsqthandler.h"

class BSTHalfCmdHandler : public BSTHandlerRUN, public BSICmdHandler
{
  Q_OBJECT
public:
  LOG                       bslog;
private:	
  struct BSTHalfCmdHandler_impl*   pImpl;
public:
  enum			{	HCH_RECEIVER, HCH_SENDER, HCH_SNDRCV	};
public:
  // TCP realization, server
  explicit BSTHalfCmdHandler(int mode, unsigned short port, int mstolisten, QObject *parent = 0);
  // TCP realization, client
  explicit BSTHalfCmdHandler(int mode, QHostAddress address, unsigned short port, int mstowait, QObject *parent = 0);
  // UDP realization
  explicit BSTHalfCmdHandler(int mode, unsigned short selfport, QHostAddress address, unsigned short port, QObject *parent = 0);
  void			run();
public:
  virtual bool	prehandleSendedCommand(cmd_t&){		return true;	}
  virtual void	handleReceivedCommand(cmd_t&){}
public:
  void			sendCommand(const cmd_t& cmd);
  void      selfSendCommand(const cmd_t& cmd);
};


#endif // BSHALFCMDHANDLER_H
