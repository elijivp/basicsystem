#ifndef BSQKITPROTOCLIENT_H
#define BSQKITPROTOCLIENT_H

#include <QString>
#include <QThread>
class QTcpSocket;
class BSMemory;

class BSKITProtoClient : public QThread
{
  Q_OBJECT
private:
  enum          { MAX_BUFFER_SIZE = 70 };
  QTcpSocket*     m_pTcpSocket;
  bool            ml_resolve;
  QString         ml_address;
  int             ml_port;
  int             ml_mstowait;
  int             ml_mstoconnect;
  int             rmstate;
  unsigned int    rrSize;
  BSMemory*       m_pInputMem, *m_pOutputMem;
public:
  BSKITProtoClient(BSMemory* memin, BSMemory* memout, int mstowait=200, int mstoconnect=200, QObject *parent = 0);
signals:
  void          innerTryConnect();
  void          linkStatusUpdated(int lmstate);
  void          dataReady();
  void          dataSended(bool successfullt);
public slots:
  void          doLinkUp(bool resolve, QString addr, int port);
  void          doLinkDown();
  void          doSendData();
protected slots:
  void          readyRead();
  void          tryConnect();
  void          disconnected();
protected:
  void          run();
};

#endif //BSQKITPROTOCLIENT_H
