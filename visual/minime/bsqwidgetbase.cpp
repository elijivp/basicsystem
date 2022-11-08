#include "BSqWidgetBase.h"

// bsqlayout includes
#include <QSplitter>
#include <QFormLayout>
#include <QStackedLayout>
#include <QScrollArea>

// elements
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>

// button includes
#include <QProgressBar>
#include <QStatusBar>
#include <QButtonGroup>

// events
#include <QMoveEvent>
#include <QResizeEvent>

#include <QSignalMapper>

#include "visual/layout/bsqlayout.h"

#include <QTime>
#include <QMessageBox>
#include <QSettings>
#include <QTimer>
#include <QScrollBar>
//#include <QStack>

#include <QDebug>


//////////////
//#include <QDialog>

//////////////////
#define GENERATOR
#define THINSTATUS 3

BSWidgetBase::BSWidgetBase(QWidget *parent) : QMainWindow(parent)
{
#ifdef BSDO_QTIMER
  QTimer* validTimer = new QTimer;
  validTimer->setSingleShot(true);
  connect(validTimer, SIGNAL(timeout()), this, SLOT(internm_validate()));
#endif
  
  const unsigned int    btnUniWidth = 100;

  settings =  new QSettings("config.cfg", QSettings::IniFormat);
  {             // printing
//   settings->beginGroup("mapping");
//   QStringList mapkeys = settings->allKeys();
//   for (unsigned int i=0; i<mapkeys.size(); i++)
//   {
//     mapping_t   mapping = { mapkeys[i].length(), mapkeys[i] };
//     fpfxMap.insert(mapping, settings->value(mapkeys[i]).toString());
//     qDebug()<<"Readed: "<<mapkeys[i]<<settings->value(mapkeys[i]).toString();
//   }
//   settings->endGroup();
  }
  unsigned int lastW = settings->value("geometry/width", QVariant(660)).toUInt();
  unsigned int lastH = settings->value("geometry/height", QVariant(720)).toUInt();
 
  setWindowTitle(QString::fromUtf8("Программа удалённого ввода данных"));
  this->resize(lastW,lastH);
  
#ifdef BSDO_MOVEMYNEXTWINDOW
    unsigned int xoffs = settings->value("geometry/xoffs", QVariant(this->x())).toUInt();
    unsigned int yoffs = settings->value("geometry/yoffs", QVariant(this->y())).toUInt();
    xoffs += 60;
    yoffs += 20;
    settings->setValue("geometry/xoffs", QVariant(xoffs));
    settings->setValue("geometry/yoffs", QVariant(yoffs));
    this->move(xoffs, yoffs);
    settings->sync();
#endif
  
  bool mywindow_message = false;
  if (mywindow_message)
  {
    QMessageBox msgBox;
    msgBox.setText(QString::fromUtf8("Нет свободных портов"));
    //msgBox.setInformativeText("Do you want to save your changes?");
    msgBox.setStandardButtons(QMessageBox::Close);
    msgBox.setIcon(QMessageBox::Critical);
    // msgBox.setDefaultButton(QMessageBox::Save);
    int ret = msgBox.exec();
  }

  QVBoxLayout *mainLayout = new QVBoxLayout();
  mainLayout->setContentsMargins(0,0,0,0);
  mainLayout->setSpacing(0);

  int     g_faultBlocked = 0;

  {
    QFont fntSTD = QFont(this->font());
    QFont fntLabel = QFont(this->font());
    fntLabel.setPixelSize(14);
    fntLabel.setLetterSpacing(QFont::AbsoluteSpacing, 1);
  
    QSignalMapper*  dmMapper = new QSignalMapper(this);
    BSLAYOUT_DECL(mainLayout)
        
    BS_START_LAYOUT(QVBoxLayout)
      BS_START_FRAME_E(BS_FRAME_PANEL, 2)
      {
        m_ctorMain  = BSWIDGET;
        m_ctorMain->setLayout(new QVBoxLayout());
      }  
      BS_STOP
              
      BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_PANEL, 2)
        areaValid = new QLabel("");
        areaValid->setFrameStyle(QFrame::Box | QFrame::Plain);
        areaValid->setMinimumWidth(220);
        BSADD(areaValid, 0, Qt::AlignCenter)
        //BS_STRETCH
    
        BS_START_LAYOUT(QHBoxLayout)
        BSFieldSetup rtsbtns[] = { 
  #ifdef GENERATOR
            BSFieldSetup("Генератор", &fntSTD, BM_DEBUG_GENERATE, 0, btnUniWidth),
            BSFieldSetup("Очистить", &fntSTD, BM_DEBUG_CLEAR, 0, btnUniWidth),
  #endif
            BSFieldSetup("Отправить", &fntSTD, BM_SEND, 0, btnUniWidth), 
        };
        for (unsigned int i=0; i<sizeof(rtsbtns) / sizeof(BSFieldSetup); i++)
        {
          BSNEW_BTN_ADDMAPPED(rtsbtns[i], dmMapper, 0, Qt::AlignHCenter);
        }
          
//        BS_STRETCH
        QString btnText = QString::fromUtf8("Повтор");
        QCheckBox*    pButtonStart = new QCheckBox(btnText);
        BSADD(pButtonStart);
              
        QLineEdit*    pLe = new QLineEdit("200");
        pLe->setMaximumWidth(50);
        BSADD(pLe);
        QLabel*    pLa = new QLabel(QString::fromUtf8("мс"));
        BSADD(pLa)
  #ifndef GENERATOR
        connect(this, SIGNAL(enablePlayerButtons(bool)), BSWIDGET, SLOT(setVisible(bool)), Qt::QueuedConnection);
  #endif
        BS_STOP
      BS_STOP
                  
      BS_START_FRAME_H_HMAX_VMIN(BS_FRAME_PANEL, 2)
      {
//        BSWIDGET->setContentsMargins(2,2,2,2);
        BS_START_LAYOUT_HMIN_VMIN(QHBoxLayout)
          BSWIDGET->setDisabled(g_faultBlocked);
          const char* lblNames[] = { "Установите соединение: ", "Соединение установлено" };
          BSFieldSetup  playerbtns[] = { BSFieldSetup(" Подключиться ", &fntSTD, BM_CONNECT, 0,btnUniWidth),
                                          BSFieldSetup("Отключиться ", &fntSTD, BM_DISCONNECT, 0,btnUniWidth), 
                                     };
                  
          BS_START_STACK_HMIN_VMIN
            for (unsigned int i=0; i<sizeof(playerbtns) / sizeof(BSFieldSetup); i++)
            {
              BS_START_LAYOUT(QHBoxLayout)
                QLabel* lbl = new QLabel(QString::fromUtf8(lblNames[i]));
                BSADD(lbl, 0, Qt::AlignHCenter)
                BSNEW_BTN_ADDMAPPED(playerbtns[i], dmMapper, 0, Qt::AlignHCenter)
              BS_STOP
            }
            connect(this, SIGNAL(view_switchlinkpage(int)), BSLAYOUT, SLOT(setCurrentIndex(int)));
          BS_STOP
                  
          BS_ALIGN_HCENTER
          BS_START_FRAME_H_HMIN_VMIN(BS_FRAME_SUNKEN, 1)
            QLabel* lbl = new QLabel(QString::fromUtf8("Кит-порт:"));
            BSADD(lbl)
            leKitport = new QLabel(QString::number(0));
            leKitport->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
            leKitport->setMaximumWidth(30);
            
            BSNEW_BTN_ADDMAPPED(BSFieldSetup("<", NULL, BM_KITLEFT, 0,-1, 18), dmMapper, 0, Qt::AlignHCenter);
            BSADD(leKitport)
            BSNEW_BTN_ADDMAPPED(BSFieldSetup(">", NULL, BM_KITRIGHT, 0,-1, 18), dmMapper, 0, Qt::AlignHCenter);
            
            connect(this, SIGNAL(enablePlayerButtons(bool)), BSWIDGET, SLOT(setDisabled(bool)));
//            connect(this, SIGNAL(enablePlayerButtons(bool)), &lrbtns[1], SLOT(setDisabled(bool)));
            BSWIDGET->setMaximumHeight(40);
#ifdef BSDO_NONEED
            BSWIDGET->setVisible(false);
#endif
          BS_STOP
        BS_STOP
      }
      BS_STOP
    BS_STOP
    
    connect(dmMapper, SIGNAL(mapped(int)), this, SLOT(view_mapBM(int)));
  }

  {
    QWidget* emptyForm = new QWidget(this);
    emptyForm->setLayout(mainLayout);
    this->setCentralWidget(emptyForm);
//    this->setLayout(mainLayout);
  }
#if THINSTATUS > 0
  this->statusBar()->setSizeGripEnabled(false);
  areaStatus = new QTextEdit("");
  areaStatus->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
  areaStatus->setReadOnly(true);
  areaStatus->setMaximumHeight(44 + THINSTATUS*18); // min 60 needed
  this->statusBar()->addWidget(areaStatus, 1);
#endif
  emit    ssm_changed(EMM_EMPTY);
}

BSWidgetBase::~BSWidgetBase()
{
}

QWidget*      BSWidgetBase::getCtorWidget()
{
  return m_ctorMain;
}

void BSWidgetBase::closeEvent(QCloseEvent *event)
{
#ifdef BSDO_SETTINGS_WRITE
  {
    settings->setValue(QString("usage/") + QString::number(externm_dynamic_port), QVariant(0));
    settings->sync();
  }
#endif
  emit glob_exit();
}

void BSWidgetBase::resizeEvent(QResizeEvent *re)
{
  settings->setValue("geometry/width", QVariant(re->size().width()));
  settings->setValue("geometry/height", QVariant(re->size().height()));
  settings->sync();    
}

void BSWidgetBase::moveEvent(QMoveEvent *me)
{
#ifdef BSDO_MOVEMYNEXTWINDOW
    settings->setValue("geometry/xoffs", QVariant(me->pos().x()));
    settings->setValue("geometry/yoffs", QVariant(me->pos().y()));
    settings->sync();    
#endif
}


void BSWidgetBase::ssm_changed(int newssm)
{
  QString statusString;
  switch (newssm)
  {
  case EMM_EMPTY:
  {
    emit    view_switchlinkpage(0);
    emit    enablePlayerButtons(false);
    break;
  }
  case EMM_CONNECT:
  {
    statusString = QString::fromUtf8("Попытка соединения с сервером: ") +  QString::number(1123) + QString("...");
    emit    externm_linkup(true,"ASdasd", 23232);
    break;
  }
  case EMM_WORK_EMPTY:
  {
    emit    view_switchlinkpage(1);
    break;
  }
  case EMM_WORK_HIEND:
  {
//    statusString = QString::fromUtf8("Формирование структур");
    emit    enablePlayerButtons(true);
    break;
  }
  case EMM_WORK_RELEASE:
  {
    statusString = QString::fromUtf8("Отключение от сервера");
    emit  externm_linkdown();
    break;
  }
  }    
  ssm = (BS_MACHINE_EXTERN_MASTER)newssm;
  if (statusString.length())
    view_addlog(statusString);
}

void BSWidgetBase::view_mapBM(int bm)
{
  if (bm == BM_CONNECT)
    emit    ssm_changed(EMM_CONNECT);
  else if (bm == BM_DISCONNECT)
    emit    ssm_changed(EMM_WORK_RELEASE);
  else if (bm == BM_DEBUG_GENERATE)
    emit    delegm_debuggen();
  else if (bm == BM_DEBUG_CLEAR)
    emit    delegm_clear();
  else if (bm == BM_SEND)
  {
    emit delegm_send();
  }
  else if (bm == BM_KITLEFT || bm == BM_KITRIGHT)
  {
  }
}

void BSWidgetBase::view_UOD1(bool t)
{
  BSUOD_1*     uod = (BSUOD_1*)sender()->userData(1);
  ((QPushButton*)sender())->setText(t? uod->textes[0] : uod->textes[1]);
}

bool BSWidgetBase::internm_timeout()
{
  return false;
}

void BSWidgetBase::view_addlog(const QString &str)
{
#if THINSTATUS > 0
  QString logstr;
  logstr = QTime::currentTime().toString(Qt::DefaultLocaleShortDate);
  logstr.append("                         ");
  logstr.append(str);
//  areaStatus->append(logstr);
//  statusBar()->showMessage(logstr);
  areaStatus->append(logstr);
#endif
}

/*****************************************************************************************/
/*****************************************************************************************/
/*****************************************************************************************/
/**************************   GLOBAL MODEL              **********************************/
/*****************************************************************************************/
/*****************************************************************************************/
/*****************************************************************************************/
/*****************************************************************************************/

#include "statemachine/BSStandardMachines.h"
void BSWidgetBase::externm_smcontact(int newstatus)
{
  QString     statusString;
  switch  (newstatus)
  {
  case    LM_CONNECTED:
  {
    statusString = QString::fromUtf8("Соединение установлено");
    emit ssm_changed(EMM_WORK_EMPTY);
    break;
  }
  case    LM_NOTCONNECTED:
  {
    statusString = QString::fromUtf8("Сервер не отвечает");
    emit ssm_changed(EMM_EMPTY);
    break;
  }
  case    LM_NOTRESOLVED:
  {
    statusString = QString::fromUtf8("Сервер не обнаружен");
    emit ssm_changed(EMM_EMPTY);
    break;
  }
  case    LM_DISCONNECTED:
  {
    statusString = QString::fromUtf8("Соединение закрыто");
    emit ssm_changed(EMM_EMPTY);
    break;
  }
  case    LM_ABORTED:
  {
    statusString = QString::fromUtf8("Соединение потеряно");
    emit ssm_changed(EMM_EMPTY);
    break;
  }
  }
  if (statusString.length() > 0)
    view_addlog(statusString);
}

void BSWidgetBase::externm_sended(bool successfully)
{
  view_addlog(QString::fromUtf8(successfully? "Данные отправлены" : "Ошибка! Данные не отправлены"));
}

void    BSWidgetBase::delegm_smcontact(int newstatus)
{
  QString     statusString;
  switch  (newstatus)
  {
  case    DM_CONSTRUCTED:
  {
    statusString = QString::fromUtf8("Структуры сформированы");
    emit ssm_changed(ssm == EMM_WORK_EMPTY? EMM_WORK_READY : EMM_EMPTY);
    break;
  }
  case    DM_DESTROYED:
  {
    statusString = QString::fromUtf8("Структуры очищены");
    emit ssm_changed(ssm == EMM_WORK_EMPTY || ssm == EMM_WORK_READY ? EMM_WORK_EMPTY : EMM_EMPTY);
    break;
  }
  case    DM_ONVALIDATION:{    areaValid->setText(QString::fromUtf8("")); break;  }
  case    DM_VALIDATED:{    areaValid->setText(QString::fromUtf8("Данные корректны")); break;  }
  case    DM_NOTVALID:{    areaValid->setText(QString::fromUtf8("Обнаружена ошибка в данных!")); break;  }
  case    DM_TRANSFERRED:
  {
    statusString = QString::fromUtf8("Данные отправлены");
    break;
  }
  default: break;
  }
  if (statusString.length() > 0)
    view_addlog(statusString);
}
