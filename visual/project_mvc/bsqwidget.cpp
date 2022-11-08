#include "bsqwidget.h"

// bsqlayout includes
#include <QSplitter>
#include <QFormLayout>
#include <QStackedLayout>
#include <QScrollArea>
#include <QTabBar>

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

#include "visual/builder/bsqbuilder.h"

#include <QTime>
#include <QMessageBox>
#include <QSettings>
#include <QTimer>
#include <QScrollBar>
//#include <QStack>
#include <QGraphicsView>
#include <QImage>

#include <QDebug>
#include <QPair>

#include "visual/logger/BSqLogger.h"

#include "ez/BSBufler.h"
#include "xchg/BSMemory.h"

#include <QValidator>

#include "bsdrawgraph.h"
#include "palettes/bspalettes_adv.h"

inline QWidget* BSFEATSdecorator(const BSFieldSetup& fs, QWidget* wdg){ BSAPPLY_FEATS(wdg, fs) return wdg; }

//////////////
//#include <QDialog>
//////////////////
#define THINSTATUS 4

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
//  m_timerDraw = new QTimer;
//  m_timerDraw ->setSingleShot(true);
//  m_timerDraw->setInterval(50);
//  connect(m_timerDraw , SIGNAL(timeout()), this, SLOT(draw()));
  
  setWindowTitle(QString::fromUtf8("Машина состояний"));

  settings =  new QSettings("config.cfg", QSettings::IniFormat);
  bsb = new BSBuilder;
  bsb->setSettings(settings, true, BSBuilder::WRITE_IMMEDIATE);

  {
    unsigned int lastW = settings->value("geometry/width", QVariant(1200)).toUInt();
    unsigned int lastH = settings->value("geometry/height", QVariant(1000)).toUInt();
    this->resize(int(lastW),int(lastH));
    
    unsigned int xoffs = settings->value("geometry/xoffs", QVariant(this->x())).toUInt();
    unsigned int yoffs = settings->value("geometry/yoffs", QVariant(this->y())).toUInt();
    this->move(int(xoffs), int(yoffs));
  }
  
//  m_logger = new QLoggerTable(LGO_CULT | LGT_PLUSDOTEND | LGA_RIGHT, 200, true);
//  m_logger->setUserOptions(Qt::AlignCenter, 1);
//  m_logger->setUser("statemachine");
  m_logger = new QLoggerEdit(LGO_CUTL | LGT_PLUSDOTEND | LGA_CENTER);
  m_logger->setUser("<statemachine>");

  QHBoxLayout *mainLayout = new QHBoxLayout();
  mainLayout->setContentsMargins(0,0,0,0);
  mainLayout->setSpacing(0);

  {
    const unsigned int    btnUniWidth = 100;
    const unsigned int    btnMiniWidth = 50;
    const unsigned int    btnMaxiWidth = 200;
    const unsigned int    edMinWidth = 100, edMaxWidth = 120;
    const unsigned int    specWidth = 40;
    
    QFont fntSTD = QFont(this->font());
    QFont fntBIG = QFont(this->font());
    fntBIG.setPixelSize(18);
    fntBIG.setLetterSpacing(QFont::AbsoluteSpacing, 1);
    
    BSFieldSetup eds(&fntSTD, 0, btnMiniWidth, btnMaxiWidth);
    BSFieldSetup edm(&fntSTD, 0, btnMiniWidth, btnUniWidth);
  
    BSLAYOUT_DECL(mainLayout)

    BS_START_LAYOUT(QHBoxLayout)
//      m_ctorMain = new QGraphicsView(this);
//      m_ctorMain->setFixreconedit(STATIC_WIDTH);
//      m_ctorMain->setFixedHeight(STATIC_HEIGHT);
//      QGraphicsScene* gc = new QGraphicsScene(this);
//      gc->setSceneRect(0, 0, STATIC_WIDTH, STATIC_HEIGHT);
//      m_ctorMain->setScene(gc);
//      m_ctorMain = new QLabel();
//      m_ctorMain->setFixreconedit(STATIC_WIDTH);
//      m_ctorMain->setFixedHeight(STATIC_HEIGHT);
//      BSADD(m_ctorMain);
//      BS_START_FRAME_E(BS_FRAME_PANEL, 2)
//      {
//        m_ctorMain  = BSWIDGET;
//        m_ctorMain->setLayout(new QVBoxLayout());
//      }  
//      BS_STOP
      m_graph = new DrawGraph(1000, 1, graphopts_t(graphopts_t::GT_LINDOWN, 0.0f, 0x11111111), DrawGraph::DC_DOWNBASE);
      m_graph->setDataPalette(&palette_idl_spectral);
      BSADD(m_graph)
    BS_STOP
              
    BS_START_LAYOUT_HMIN_VMAX(QVBoxLayout)
        
        /// INPUT section
      BS_START_FRAME_V_HMIN_VMAX(BS_FRAME_PANEL, 2)
      {
        BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_BOX, 1)
          BSAUTO_TEXT_ADD(tr("Global settings:"), 0, Qt::AlignCenter)
            
          BS_START_LAYOUT_HMAX_VMIN(QHBoxLayout)
            BS_CHEAT_VMIN
            BSAUTO_TEXT_ADD("IP:", 0, Qt::AlignLeft);
            BSADD(BSFEATSdecorator(eds, bsb->addEditIP("m_editip", "192.168.056.151", BSBuilder::BSE_NONE, &m_editip)), 0, Qt::AlignRight);
          BS_STOP
          BS_START_LAYOUT_HMAX_VMIN(QHBoxLayout)
            BS_CHEAT_VMIN
            BSAUTO_TEXT_ADD("m_globedit1:", 0, Qt::AlignLeft);
            BSADD(BSFEATSdecorator(eds, bsb->addEditUInt("m_globedit1", 500, BSBuilder::BSE_NONE, &m_globedit1)));
          BS_STOP
          BS_START_LAYOUT_HMAX_VMIN(QHBoxLayout)
            BS_CHEAT_VMIN
            BSAUTO_TEXT_ADD("m_globedit2:", 0, Qt::AlignLeft);
            BSADD(BSFEATSdecorator(eds, bsb->addEditUInt("m_globedit2", 500, BSBuilder::BSE_NONE, &m_globedit2)));
          BS_STOP
        BS_STOP
            
        BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_BOX, 1)
          BSAUTO_TEXT_ADD(tr("Local view settings:"), 0, Qt::AlignCenter)
          BS_START_LAYOUT_HMIN_VMIN(QHBoxLayout)
            BSADD(bsb->addCheckBox("", "m_locedit1", false, BSBuilder::BSE_SIMPLE, &m_locedit1, NULL, true, -1));
          BS_STOP
        BS_STOP
            
            
            
        BS_START_FRAME_V_HMIN_VMIN(BS_FRAME_BOX, 1)
          QObject::connect(this, SIGNAL(re_block(bool)), BSWIDGET, SLOT(setDisabled(bool)));
          BSAUTO_TEXT_ADD(tr("Request:"), 0, Qt::AlignCenter)
          BSAUTO_TEXT_ADD(tr("ButtonGroup"), 0, Qt::AlignLeft)
          
          BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_BOX, 1)
            unsigned int SCALES[] = { 1, 2, 4, 8, 16, 32 };
            QButtonGroup* qbg = new QButtonGroup(this);
//            connect(qbg, SIGNAL(buttonClicked(int)), this, SLOT(ctrl_buttons(int)));
            BS_FORFOR_P(3, i, s, sizeof(SCALES)/sizeof(int))
            {
              BS_START_LAYOUT_HMAX_VMIN(QHBoxLayout)
              BS_CHEAT_VMIN
                for (int j=0; j<s; j++)
                  BSAUTO_BTN_ADDGROUPED(BSFieldSetup(QString::number(SCALES[i + j]), &fntBIG, i + j, BFS_CHECKABLE, btnMiniWidth), qbg, 0, Qt::AlignHCenter);
              BS_STOP
            }
          BS_STOP
          
          BSAUTO_TEXT_ADD(tr("SignalMapper"), 0, Qt::AlignLeft)
          QSignalMapper* qsm = new QSignalMapper(this);
//          connect(qsm, SIGNAL(mapped(int)), this, SLOT(ctrl_buttons(int)));
          BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_BOX, 1)
            BSFieldSetup mvbtns[] = { 
                BSFieldSetup(tr("A"), &fntSTD, 0, BFS_NONE, btnMiniWidth),
                BSFieldSetup(tr("B"), &fntSTD, 0, BFS_NONE, btnMiniWidth)
            };
            BS_START_LAYOUT_HMIN_VMIN(QHBoxLayout)
              BSADD(BSFEATSdecorator(edm, bsb->addEditFloat("m_ctrl1", 100, BSBuilder::BSE_NONE, &m_ctrl1)));
              for (unsigned int i=0; i<sizeof(mvbtns)/sizeof(BSFieldSetup); i++)
              {
                mvbtns[i].mappedvalue = 0 + i;
                BSAUTO_BTN_ADDMAPPED(mvbtns[i], qsm);
              }
            BS_STOP
            BS_START_LAYOUT_HMIN_VMIN(QHBoxLayout)
              BSADD(BSFEATSdecorator(edm, bsb->addEditFloat("m_ctrl2", 100, BSBuilder::BSE_NONE, &m_ctrl2)));
              for (unsigned int i=0; i<sizeof(mvbtns)/sizeof(BSFieldSetup); i++)
              {
                mvbtns[i].mappedvalue = 0 + i;
                BSAUTO_BTN_ADDMAPPED(mvbtns[i], qsm);
              }
            BS_STOP
          BS_STOP
        BS_STOP
      }
      BS_STOP
    
        /// OUTPUT section
      BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_PANEL, 2)
      {
        BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_PANEL, 1)
          BSAUTO_TEXT_ADD(tr("Reply:"), 0, Qt::AlignCenter)
          BS_START_LAYOUT_HMAX_VMIN(QHBoxLayout)
            BSADD(BSFEATSdecorator(edm, bsb->addEditFloat("m_out1", 0.5, BSBuilder::BSE_READONLY_FROMPTR, &m_out1)));
            BSADD(BSFEATSdecorator(edm, bsb->addEditFloat("m_out2", 0.5, BSBuilder::BSE_READONLY_FROMPTR, &m_out2)));
          BS_STOP
        BS_STOP
        BSAUTO_BTN(QPushButton, btn, BSFieldSetup(tr("Test"), &fntSTD, 0, BFS_NONE, btnMiniWidth));
        BSADD(btn);
        QObject::connect(btn, SIGNAL(clicked()), this, SLOT(timeout()));
      }
      BS_STOP
      BS_STRETCH
      
      BS_START_FRAME_V_HMAX_VMIN(BS_FRAME_BOX, 1)
        BSAUTO_BTN(QPushButton, clrlog, BSFieldSetup(tr("ClearLog"), &fntSTD, 0, BFS_NONE, btnMiniWidth));
        QObject::connect(clrlog, SIGNAL(clicked()), m_logger, SLOT(clear()));
        BSADD(clrlog)
      BS_STOP
      
    BS_STOP
  } // content creation
  
  {
    QWidget* emptyForm = new QWidget(this);
    emptyForm->setLayout(mainLayout);
    this->setCentralWidget(emptyForm);
//    this->setLayout(mainLayout);
  }
#if THINSTATUS > 0
  this->statusBar()->setSizeGripEnabled(false);
  m_logger->setMaximumHeight(44 + THINSTATUS*18); // min 60 needed
  this->statusBar()->addWidget(m_logger, 1);
#endif
  
  
  {   
    /// EXternal connects
    ssm.st_CONNECT()->addTransition(this, SIGNAL(st_connected()), ssm.st_UPDATING());
    {
      ssm.st_CONNECT()->assignProperty(m_logger, "appendLog", "State: connect;");
      QObject::connect(ssm.st_CONNECT(), SIGNAL(entered()), this, SLOT(view_block()));
      QObject::connect(ssm.st_CONNECT(), SIGNAL(exited()), this, SLOT(view_unblock()));
    }
    ssm.st_UPDATING()->addTransition(this, SIGNAL(st_disconnected()), ssm.st_CONNECT());
    ssm.st_UPDATED()->addTransition(this, SIGNAL(st_disconnected()), ssm.st_RELEASECONNECT());
    ssm.st_RELEASE()->addTransition(this, SIGNAL(st_disconnected()), ssm.st_RELEASECONNECT());
    {
      ssm.st_RELEASECONNECT()->assignProperty(m_logger, "appendLog", "State: release connect;");
    }
    
    
    /// INternal connects
    ssm.st_EMPTY()->addTransition(this, SIGNAL(sm_connect()), ssm.st_CONNECT());
    {
      ssm.st_EMPTY()->assignProperty(m_logger, "appendLog", "State: empty;");
    }
    ssm.st_UPDATING()->addTransition(this, SIGNAL(sm_updated()), ssm.st_UPDATED());
    {
      ssm.st_UPDATING()->assignProperty(m_logger, "appendLog", "State: updating;");
    }
    ssm.st_UPDATED()->addTransition(this, SIGNAL(sm_updated()), ssm.st_UPDATED());
    {
      ssm.st_UPDATED()->assignProperty(m_logger, "appendLog", "State: updated;");
    }
    
    ssm.st_UPDATING()->addTransition(this, SIGNAL(sm_clear()), ssm.st_UPDATING());
    ssm.st_UPDATED()->addTransition(this, SIGNAL(sm_clear()), ssm.st_RELEASE());
    ssm.st_RELEASE()->addTransition(this, SIGNAL(sm_released()), ssm.st_UPDATING());
    
    {
      QObject::connect(ssm.st_RELEASECONNECT(), SIGNAL(entered()), this, SLOT(slt_releaseconnect()));
    }
    ssm.st_RELEASECONNECT()->addTransition(this, SIGNAL(sm_releasedconnect()), ssm.st_CONNECT());
    
    
//    {
//      const QMetaObject* qmo = m_logger->metaObject();
//      for (int i=0; i<qmo->propertyCount(); i++)
//      {
//        QMetaProperty prop = qmo->property(i);
//        qDebug()<<prop.name();
//      }
//    }
    {
      ssm.start();
      QTimer::singleShot(0, this, SIGNAL(sm_connect()));
    }
  }
}

MainWindow::~MainWindow()
{
  delete bsb;
  delete settings;
}

void MainWindow::timeout()
{
  m_out1 = m_out1 + 0.4f;
  m_out2 = m_out2 + 0.3f;
  emit bsb->update_readonlies(0);
  emit constructed();
}

void MainWindow::slt_updated()
{
  BSUOD_MEM* bsuod = (BSUOD_MEM*)sender()->userData(1);
  char* buffer;
  bsuod->pmem->outerGetMemory(buffer);
  m_graph->setData((const float*)buffer);
  bsuod->pmem->outerReleaseMemory();
  emit sm_updated();
}

void MainWindow::slt_releaseconnect()
{
  emit sm_releasedconnect();
}

void MainWindow::closeEvent(QCloseEvent *)
{
//  {
//    settings->setValue(QString("usage/") + QString::number(asdasda), QVariant(0));
//    settings->sync();
//  }
  ssm.stop();
}

void MainWindow::view_block(){    emit re_block(true);  }
void MainWindow::view_unblock(){    emit re_block(false);  }

void MainWindow::resizeEvent(QResizeEvent *re)
{
  settings->setValue("geometry/width", QVariant(re->size().width()));
  settings->setValue("geometry/height", QVariant(re->size().height()));
  settings->sync();    
}

void MainWindow::moveEvent(QMoveEvent *me)
{
  settings->setValue("geometry/xoffs", QVariant(me->pos().x()));
  settings->setValue("geometry/yoffs", QVariant(me->pos().y()));
  settings->sync();    
}
