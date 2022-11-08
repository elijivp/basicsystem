#ifndef BSFULLCMDHANDLER_H
#define BSFULLCMDHANDLER_H

#include "bsicmdhandler.h"
#include <QThread>
#include "bstcp.h"
#include "xchg/bslog.h"
#include "xchg/bsqthandler.h"

class BSTFullCmdHandlerT : public BSTHandlerEXEC, public BSICmdHandler
{
  Q_OBJECT
public:
  LOG       bslog;
private:
  BSTcp           m_bstcp;
  QHostAddress    ml_address;
  int             ml_port;
  int             ml_mstolisten;
  int             ml_mstoconnect;
  bool            m_beServer;
public:
  explicit BSTFullCmdHandlerT(int port, int mstolisten, int mstoconnect=200, QObject *parent = 0);
  explicit BSTFullCmdHandlerT(QHostAddress address, int port, int mstowait, int mstoconnect=200, QObject *parent = 0);
signals:
  bool    innerReadySend(cmd_t cmd);
  void    innerSelfSend(cmd_t cmd);
  void    innerTryConnect();
private slots:
  void    readyRead();
  void    tryConnect();
  void    disconnected();
protected slots:
  void    selfSend(cmd_t cmd);
  bool    readySend(cmd_t cmd);
public:
  void    sendCommand(const cmd_t& cmd);
  void    selfSendCommand(const cmd_t& cmd);
protected:
  void	run();
  virtual bool	prehandleSendedCommand(cmd_t&){		return true;	}
  virtual void	handleReceivedCommand(cmd_t&){}
};


class QUdpSocket;
class BSTFullCmdHandlerU : public BSTHandlerEXEC, public BSICmdHandler
{
  Q_OBJECT
public:
  LOG       bslog;
private:
  QUdpSocket*     m_pSocket;
  QHostAddress    ml_remoteaddress;
  unsigned short  ml_remoteport, ml_selfport;
  int             ml_mstoreconnect;
public:
  explicit BSTFullCmdHandlerU(unsigned short selfport, QHostAddress remoteaddress, unsigned short remoteport, int mstoreconnect, QObject *parent = 0);
signals:
  bool    innerReadySend(cmd_t cmd);
  void    innerSelfSend(cmd_t cmd);
  void    innerTryConnect();
private slots:
  void    readyRead();
  void    tryConnect();
  void    close();
protected slots:
  void    selfSend(cmd_t cmd);
  bool    readySend(cmd_t cmd);
public:
  void    sendCommand(const cmd_t &cmd);
  void    selfSendCommand(const cmd_t& cmd);
protected:
  void	run();
  virtual bool	prehandleSendedCommand(cmd_t&){		return true;	}
  virtual void	handleReceivedCommand(cmd_t&){}
};

#endif // BSFULLCMDHANDLER_H
