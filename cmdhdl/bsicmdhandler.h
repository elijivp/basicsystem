#ifndef BSICMDHANDLER_H
#define BSICMDHANDLER_H

#include "xchg/bscmd.h"

class BSICmdHandler
{
public:
  virtual void  sendCommand(const cmd_t&)=0;
  virtual void  selfSendCommand(const cmd_t&)=0;
  virtual ~BSICmdHandler(){}
protected:
  virtual bool	prehandleSendedCommand(cmd_t&)=0;
  virtual void	handleReceivedCommand(cmd_t&)=0;
};

#endif // BSICMDHANDLER_H
