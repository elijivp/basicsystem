#ifndef BSQWIDGETBASE_H
#define BSQWIDGETBASE_H

#include <QString>
#include <QMainWindow>
class QTextEdit;
class QLabel;
class QSettings;

#include "statemachine/BSStandardMachines.h"


class BSWidgetBase: public QMainWindow
{
  Q_OBJECT
public:
  BSWidgetBase(QWidget *parent = 0);
  ~BSWidgetBase();
  QWidget*      getCtorWidget();
private:
  enum    BTNMAP { BM_CONNECT, BM_DISCONNECT, BM_DEBUG_GENERATE, BM_DEBUG_CLEAR, BM_SEND, BM_KITLEFT, BM_KITRIGHT };
//  enum    STATEMACHINE {   SM_EMPTY, SM_CONNECTING, SM_CONNECTEDEMPTY, SM_CONSTRUCTED, SM_DISCONNECTING }   ssm;
  QTextEdit*    areaStatus;
  QLabel*       areaValid;
  QLabel*       leKitport;
  
  QSettings*    settings;
  BS_MACHINE_EXTERN_MASTER    ssm;
private:
  QWidget*      m_ctorMain;
private:
  /// Methods description:
  /// localmodel:
  /// globalmodel:
  /// view:
private slots:
  void    ssm_changed(int newssm);
  void    view_mapBM(int);
  void    view_UOD1(bool);
  void    view_addlog(const QString& str);
private slots:
  bool    internm_timeout();
public slots:
  void    externm_smcontact(int newstatus);
  void    externm_sended(bool successfully);
  
  void    delegm_smcontact(int newstatus);
signals:
  void    externm_linkup(bool,QString,int);
  void    externm_linkdown();
signals:
  void    enableWorkingButton(bool  ev);
  void    enablePlayerButtons(bool ws);
  void    view_switchlinkpage(int pgidx);
  void    stepped(int percentage);
  
  void    delegm_send();
  void    delegm_clear();
  void    delegm_debuggen();
  void    glob_exit();
protected:
  void    moveEvent(QMoveEvent *);
  void    resizeEvent(QResizeEvent *);
  void    closeEvent(QCloseEvent *event);
};

#endif // BSQWIDGETBASE_H
