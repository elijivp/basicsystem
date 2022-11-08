#ifndef BSQWIDGETBASE_H
#define BSQWIDGETBASE_H

#include <QString>
#include <QMainWindow>
class QTextEdit;
class QLabel;
class QLineEdit;
class QSettings;
class QTimer;
class QCheckBox;
class QGraphicsView;

class BSBuilder;

class QLoggerEdit;
class QLoggerTable;
class DrawGraph;

#include "statemachine/BSqMachine.h"

class MainWindow: public QMainWindow
{
  Q_OBJECT
public:
  MainWindow(QWidget *parent = 0);
  ~MainWindow();
private:
  QLoggerEdit* m_logger;
//  QLoggerTable* m_logger;
  QLabel*       m_areaValid;
  
  QSettings*    settings;
  BSBuilder*    bsb;
private:
  QString       m_editip;
  unsigned int  m_globedit1;
  unsigned int  m_globedit2;
  bool          m_locedit1;
  
  float         m_ctrl1;
  float         m_ctrl2;
  
  /// output
  float         m_out1;
  float         m_out2;
  
  DrawGraph*    m_graph;
private slots:
  void          timeout();
protected:
  void    moveEvent(QMoveEvent *);
  void    resizeEvent(QResizeEvent *);
  void    closeEvent(QCloseEvent *event);
private:
  BSMachineMVC_EXTERN   ssm;
private slots:
  void    view_block();
  void    view_unblock();
signals:
  void    re_block(bool);
signals:  // INPUT (EXTERNAL) signals
  void    st_connected();
  void    st_disconnected();
  void    st_finish();
private:
signals:  // INNER (MANUAL DIRECTION) signals
  void    constructed();
  void    sm_connect();
  void    sm_updated();
  void    sm_clear();
  void    sm_released();
  void    sm_releasedconnect();
  void    sm_finish();
public slots:
  void    slt_updated();
private slots:
  void    slt_releaseconnect();
};

#endif // BSQWIDGETBASE_H
