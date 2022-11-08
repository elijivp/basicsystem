#ifndef BSQMODEL_H
#define BSQMODEL_H

#include <QObject>
#include <QVector>
class QWidget;
class KIT_MEMDelivery;
class KIT_ObjectHolding;
class QTimer;
class BSMemory;

class BSWidgetDelegated: public QObject
{
  Q_OBJECT
private:
  QWidget*            m_widget;
  KIT_MEMDelivery*    m_activeDelivery;
  QTimer*             m_validTimer;
  int                 m_validState;
  BSMemory*           m_pInputMem, *m_pOutputMem;
public:
  BSWidgetDelegated(BSMemory* memin, BSMemory* memout);
  void            setWidget(QWidget*);
private:
  void            deployDelivery(KIT_ObjectHolding&, bool raw);
private slots:
  void            outputTextChanged(const QString &text);
  void            validAnalysisTimeout();
public slots:
  void            constructDelivery();
  void            destructDelivery();
  void            validateSendDelivery();
  void            debugGenerateDelivery();
  void            validateCheck();
signals:
  void            sendDelivery();
  void            delegmStateChanged(int state);
};

#endif // BSQMODEL_H
