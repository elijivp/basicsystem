#include "bswsingles.h"

#include "../../visual/layout/bsqlayout.h"
#include <QWidget>
#include <QLabel>
#include <QSignalMapper>
#include <QPushButton>
#include <QCheckBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTime>
#include <QTimer>

// bsqlayout includes
#include <QSplitter>
#include <QFormLayout>
#include <QStackedLayout>
#include <QScrollArea>
#include <QTabBar>
#include <QGroupBox>
#include <QSpinBox>
#include <QLineEdit>
#include <QRadioButton>
#include <QButtonGroup>
#include <QMouseEvent>
#include <QTextStream>

#include <QDebug>


void QxSinglesBase::construct(int minsingles, int maxsingles)
{
  m_singlelimits[0] = minsingles;
  m_singlelimits[1] = maxsingles;
  
  BS_INIT(QVBoxLayout)
  BS_START_LAYOUT_HMAX_VMAX(QVBoxLayout)
    m_lay = BSLAYOUT;
    for (int i=0; i<m_singlelimits[0]; i++)
      addUninitialized();
  BS_STOP
  BS_SPACING(8);
  
  {
    TAUI_BTN_ADD(m_btnadd, TauSetup(m_lview.btn_add.title, m_lview.btn_add.tauid, 0, 0), 0, Qt::AlignHCenter);
#if QT_VERSION >= 0x050000    
    QObject::connect(m_btnadd, &QPushButton::clicked, this, &QxSinglesLV::slt_append_single);
#else
    QObject::connect(m_btnadd, SIGNAL(clicked()), this, SLOT(slt_append_single()));
#endif
    m_btnadd->setDefault(false);
    m_btnadd->setAutoDefault(false);
  }
  BS_STRETCH
  this->setLayout(BSLAYOUT);
}

#define CAST_RANGE(type) m_ranges.as_##type[0] = min; m_ranges.as_##type[1] = max;

QxSinglesBase::QxSinglesBase(int min, int max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent):
      QWidget(parent), m_mode(SM_I), m_lview(qpxv) { CAST_RANGE(int); construct(minsingles, maxsingles);  }
QxSinglesBase::QxSinglesBase(float min, float max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent):
      QWidget(parent), m_mode(SM_F), m_lview(qpxv) { CAST_RANGE(float); m_pxps = QxSinglesPrecision(1,1); construct(minsingles, maxsingles);  }


void QxSinglesBase::addUninitialized()
{
  int current_count = m_lay->count();
  BS_INIT_FOR(m_lay)
  BS_START_WIDGET_HMAX_VMAX(QHBoxLayout)
  {
    TAU_NUMI_ADD(m_lview.lbl_tauid, current_count, 0, Qt::AlignRight | Qt::AlignVCenter);
    
    QAbstractSpinBox* qsba = nullptr;
    if (m_mode)
    {
      QDoubleSpinBox* qsb = new QDoubleSpinBox();
      {
        qsb->setDecimals(m_pxps.prec);
        if (m_pxps.sso >= 0 && m_pxps.sso < 5)
        {
          const float ss[] = { 1.0, 0.1, 0.01, 0.001, 0.0001  };
          qsb->setSingleStep(ss[m_pxps.sso]);
        }
        else if (m_pxps.sso < 0 && m_pxps.sso > -5)
        {
          const float ss[] = { 1, 10, 100, 100, 1000  };
          qsb->setSingleStep(ss[-m_pxps.sso]);
        }
      }
      qsb->setRange(m_ranges.as_float[0], m_ranges.as_float[1]);
      TAU_PROPERTY(qsb, m_lview.spin.tauid);
      if (m_lview.spin.width_min)  qsb->setMinimumWidth(m_lview.spin.width_min);
      if (m_lview.spin.width_max)  qsb->setMaximumWidth(m_lview.spin.width_max);
#if QT_VERSION >= 0x050000
      QObject::connect(qsb, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &QxSinglesLV::double_valueChanged);
#else
      QObject::connect(qsb, SIGNAL(valueChanged(double)), this, SLOT(double_valueChanged(double)));
#endif
      qsba = qsb;
    }
    else
    {
      QSpinBox* qsb = new QSpinBox();
      qsb->setRange(m_ranges.as_int[0], m_ranges.as_int[1]);
      TAU_PROPERTY(qsb, m_lview.spin.tauid);
      if (m_lview.spin.width_min)  qsb->setMinimumWidth(m_lview.spin.width_min);
      if (m_lview.spin.width_max)  qsb->setMaximumWidth(m_lview.spin.width_max);
#if QT_VERSION >= 0x050000
      QObject::connect(qsb, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged), this, &QxSinglesLV::int_valueChanged);
#else
      QObject::connect(qsb, SIGNAL(valueChanged(int)), this, SLOT(int_valueChanged(int)));
#endif
      qsba = qsb;
    }
    qsba->setAlignment(Qt::AlignRight);
    BSADD(qsba)
    
    BS_SPACING(8);
    
    TAU_BTN(rm, TauSetup(m_lview.btns_rm.title, m_lview.btns_rm.tauid));
    rm->setDefault(false);
    rm->setAutoDefault(false);
#if QT_VERSION >= 0x050000    
    QObject::connect(rm, &QPushButton::clicked, this, &QxSinglesLV::slt_remove_single);
#else
    QObject::connect(rm, SIGNAL(clicked()), this, SLOT(slt_remove_single()));
#endif
    BSADD(rm)
  }
  BS_STOP
}

int QxSinglesBase::findMyRow(QWidget* wdg)
{
  for (int i=0; i<m_lay->count(); i++)
    if (m_lay->itemAt(i)->widget() == wdg)
      return i;
  return -1;
}

void QxSinglesBase::setPrecision(QxSinglesPrecision pp)
{
  m_pxps = pp;
}

void QxSinglesBase::applyProperty(QxSinglesView qpv)
{
  m_lview = qpv;
  
  TAU_PROPERTY(m_btnadd, qpv.btn_add.tauid);
  m_btnadd->setText(qpv.btn_add.title);
  int count = m_lay->count();
  for (int i=0; i<count; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    TAU_PROPERTY(lay_inside_widget->itemAt(1 + 0)->widget(), qpv.spin.tauid);
    // spacing
    TAU_PROPERTY(lay_inside_widget->itemAt(1 + 2)->widget(), qpv.btns_rm.tauid);
    ((QPushButton*)lay_inside_widget->itemAt(1 + 2)->widget())->setText(qpv.btns_rm.title);
  }
}

void QxSinglesBase::int_valueChanged(int v)
{
  int row = findMyRow((QWidget*)sender()->parent());
  singles_change(row, v);
  emit localChanged(row);
}

void QxSinglesBase::double_valueChanged(double v)
{
  int row = findMyRow((QWidget*)sender()->parent());
  singles_change(row, float(v));
  emit localChanged(row);
}

void QxSinglesBase::slt_remove_single()
{
  if (m_lay->count() > m_singlelimits[0])
  {
    int row = findMyRow((QWidget*)(sender()->parent()));
    this->singles_remove(row);
    m_lay->takeAt(row)->widget()->deleteLater();
    emit globalChanged();
  }
}

void QxSinglesBase::slt_append_single()
{
  if (m_lay->count() < m_singlelimits[1])
  {
    addUninitialized();
    this->singles_append();
    emit localChanged(m_lay->count()-1);
  }
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////



#define EXPAND_LV_SINGLECAST(type) \
                        QVariant singlecast_forward_lv(type first) \
                        { \
                          return QVariant::fromValue(first); \
                        } \
                        void singlecast_backward_lv(const QVariant& v, type* presult) \
                        { \
                          *presult = v.value<type>(); \
                        }

EXPAND_LV_SINGLECAST(int)
EXPAND_LV_SINGLECAST(float);


QxSinglesLV::QxSinglesLV(int min, int max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent): 
    QxSinglesBase(min, max, minsingles, maxsingles, qpxv, parent){ m_singles.reserve(maxsingles); }
QxSinglesLV::QxSinglesLV(float min, float max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent): 
    QxSinglesBase(min, max, minsingles, maxsingles, qpxv, parent){ m_singles.reserve(maxsingles); }

void QxSinglesLV::setSingles(const QList<QVariant>& pp, bool signalafter)
{
  m_singles = pp;
  inner_updateSingles(signalafter);
}

void QxSinglesLV::setSingles(unsigned int count, const void* nativeptr, bool signalafter)
{
  m_singles.clear();
#define EXPAND_LV_SETSINGLES(SM, type) \
                        else if (m_mode == SM) \
                        { \
                          const type* ptr = (const type*)nativeptr; \
                          for (unsigned int i=0; i<count; i++) \
                            m_singles.push_back(singlecast_forward_lv(ptr[i])); \
                        }
  
  if (false){}
  EXPAND_LV_SETSINGLES(SM_I, int)
  EXPAND_LV_SETSINGLES(SM_F, float)
  inner_updateSingles(signalafter);
}

void QxSinglesLV::inner_updateSingles(bool remit)
{  
  int count_v = m_singles.count();
  {
    int count_l = m_lay->count();
    if (count_l > count_v)
    {
      for (int i=count_v; i<count_l; i++)
        m_lay->takeAt(count_v)->widget()->deleteLater();
    }
    else if (count_l < count_v)
    {
      for (int i=count_l; i<count_v; i++)
        addUninitialized();
    }
  }
  
  for (int i=0; i<count_v; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    QWidget* w = lay_inside_widget->itemAt(1 + 0)->widget();
    
    w->blockSignals(true);
    if (m_mode == SM_I)
    {
      ((QSpinBox*)w)->setValue(m_singles[i].value<int>());
    }
    else if (m_mode == SM_F)
    {
      ((QDoubleSpinBox*)w)->setValue(m_singles[i].value<float>());
    }
    w->blockSignals(false);
  }
  
  if (remit)
    emit globalChanged();
}

void QxSinglesLV::singles_remove(int idx)
{
  m_singles.removeAt(idx);
}

#define EXPAND_LV_INTAPPEND(SM, type) \
                        else if (m_mode == SM) \
                        { \
                          empty = m_ranges.as_##type[0]; \
                        }

void QxSinglesLV::singles_append()
{
  QVariant empty;
  if (false) {}
  EXPAND_LV_INTAPPEND(SM_I, int)
  EXPAND_LV_INTAPPEND(SM_F, float)
  m_singles.push_back(empty);
}

#define EXPAND_LV_INTCHANGED(SM, type) \
                        else if (m_mode == SM) \
                        { \
                          m_singles[row] = QVariant::fromValue<type>(v); \
                        }

void QxSinglesLV::singles_change(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(SM_I, int)
  EXPAND_LV_INTCHANGED(SM_F, float)
}

void QxSinglesLV::singles_change(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(SM_I, int)
  EXPAND_LV_INTCHANGED(SM_F, float)
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////

#define EXPAND_LS_SINGLECAST(type) \
                        QString singlecast_forward_s(type v) \
                        { \
                          return QString(" %1 ").arg(v); \
                        } \
                        void singlecast_backward_s(QString& v, type* presult) \
                        { \
                          QTextStream qts(&v); \
                          qts >> *presult; \
                        }

EXPAND_LS_SINGLECAST(int);
EXPAND_LS_SINGLECAST(float);

QxSinglesLS::QxSinglesLS(int min, int max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent): 
    QxSinglesBase(min, max, minsingles, maxsingles, qpxv, parent){  m_spls.reserve(maxsingles); m_singles.reserve(maxsingles); }
QxSinglesLS::QxSinglesLS(float min, float max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent): 
    QxSinglesBase(min, max, minsingles, maxsingles, qpxv, parent){  m_spls.reserve(maxsingles); m_singles.reserve(maxsingles); }

#define SINGLES_LS_PUSH_BY(idx)   m_singles.push_back(m_spls[idx].pstr);
#define SINGLES_LS_ASSIGN(idx)    m_singles[idx] = QString(m_spls[idx].pstr);
                       

void QxSinglesLS::setSingles(const QStringList& pp, bool signalafter)
{
  m_spls.resize(pp.count());
  m_singles.clear();  // !!
  
//  int iv;
//  float fv;
  for (int i=0; i<pp.count(); i++)
  {
    if (m_mode == SM_I)
    {
      m_spls[i].typed.as_int = pp[i].toInt();
      m_spls[i].pstr = QString::number(m_spls[i].typed.as_int);
    }
    else if (m_mode == SM_F)
    {
      m_spls[i].typed.as_float = pp[i].toFloat();
      m_spls[i].pstr = QString::number(m_spls[i].typed.as_float);
    }
    SINGLES_LS_PUSH_BY(i);
  }
  
//  for (int i=0; i<pp.count(); i++)
//  {
//    QString str = pp[i];
//    QTextStream qts(&str);
    
//    if (m_mode == SM_I)
//    {
//      qts >> iv;
//      m_spls[i].typed.as_int = iv;
//    }
//    else if (m_mode == SM_F)
//    {
//      qts >> fv;
//      m_spls[i].typed.as_float = fv;
//    }
    
//    SINGLES_LS_PUSH_BY(i);
//  }
  inner_updateSingles(signalafter);
}

void QxSinglesLS::setSingles(unsigned int count, const void* nativeptr, bool signalafter)
{
  m_spls.resize(count);
  m_singles.clear();
  
#define EXPAND_LS_SETSINGLES(SM, type) \
                        else if (m_mode == SM) \
                        { \
                          const type* ptr = (const type*)nativeptr; \
                          for (unsigned int i=0; i<count; i++) \
                          { \
                            m_spls[i].typed.as_##type = ptr[i]; \
                            m_spls[i].pstr = QString::number(ptr[i]); \
                            SINGLES_LS_PUSH_BY(i); \
                          } \
                        }
  
  if (false){}
  EXPAND_LS_SETSINGLES(SM_I, int)
  EXPAND_LS_SETSINGLES(SM_F, float)
  inner_updateSingles(signalafter);
}


void QxSinglesLS::inner_updateSingles(bool remit)
{  
  int count_v = m_singles.count();
  {
    int count_l = m_lay->count();
    if (count_l > count_v)
    {
      for (int i=count_v; i<count_l; i++)
        m_lay->takeAt(count_v)->widget()->deleteLater();
    }
    else if (count_l < count_v)
    {
      for (int i=count_l; i<count_v; i++)
        addUninitialized();
    }
  }
  
  for (int i=0; i<count_v; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    QWidget* w = lay_inside_widget->itemAt(1 + 0)->widget();
    
    w->blockSignals(true);
    if (m_mode == SM_I)
    {
      ((QSpinBox*)w)->setValue(m_spls[i].typed.as_int);
    }
    else if (m_mode == SM_F)
    {      
      ((QDoubleSpinBox*)w)->setValue(m_spls[i].typed.as_float);
    }
    w->blockSignals(false);
  }
  
  if (remit)
    emit globalChanged();
}

void QxSinglesLS::singles_remove(int idx)
{
  m_spls.removeAt(idx);
  m_singles.removeAt(idx);
}

#define EXPAND_LS_INTAPPEND(SM, type) \
                        else if (m_mode == SM) \
                        { \
                          spl.typed.as_##type = m_ranges.as_##type[0]; \
                          spl.pstr = QString::number(spl.typed.as_##type); \
                        }

void QxSinglesLS::singles_append()
{
  spl_t spl;
  if (false) {}
  EXPAND_LS_INTAPPEND(SM_I, int)
  EXPAND_LS_INTAPPEND(SM_F, float)
  m_spls.push_back(spl);
  SINGLES_LS_PUSH_BY(m_spls.count()-1);
}

#define EXPAND_LS_INTCHANGED(SM, type) \
                        else if (m_mode == SM) \
                        { \
                          m_spls[row].typed.as_##type = v; \
                          m_spls[row].pstr = QString::number(v); \
                          SINGLES_LS_ASSIGN(row); \
                        }

void QxSinglesLS::singles_change(int row, int v)
{
  if (false) {}
  EXPAND_LS_INTCHANGED(SM_I, int)
  EXPAND_LS_INTCHANGED(SM_F, float)
}

void QxSinglesLS::singles_change(int row, float v)
{
  if (false) {}
  EXPAND_LS_INTCHANGED(SM_I, int)
  EXPAND_LS_INTCHANGED(SM_F, float)
}
