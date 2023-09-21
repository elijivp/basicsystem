#include "bswpairs.h"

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


void QxPairsBase::construct(int minpairs, int maxpairs)
{
  m_pairlimits[0] = minpairs;
  m_pairlimits[1] = maxpairs;
  
  BS_INIT(QVBoxLayout)
  BS_START_LAYOUT_HMAX_VMAX(QVBoxLayout)
    m_lay = BSLAYOUT;
    for (int i=0; i<m_pairlimits[0]; i++)
      addUninitializedPair();
  BS_STOP
  BS_SPACING(8);
  
  {
    TAUI_BTN_ADD(m_btnadd, TauSetup(m_lview.btn_add.title, m_lview.btn_add.tauid, 0, 0), 0, Qt::AlignHCenter);
#if QT_VERSION >= 0x050000    
    QObject::connect(m_btnadd, &QPushButton::clicked, this, &QxPairsLV::slt_append_pair);
#else
    QObject::connect(m_btnadd, SIGNAL(clicked()), this, SLOT(slt_append_pair()));
#endif
    m_btnadd->setDefault(false);
    m_btnadd->setAutoDefault(false);
  }
  BS_STRETCH
  this->setLayout(BSLAYOUT);
}

#define CAST_RANGE(COL, type) m_ranges[COL-1].as_##type[0] = min##COL; m_ranges[COL-1].as_##type[1] = max##COL;

QxPairsBase::QxPairsBase(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent):
      QWidget(parent), m_mode(PM_II), m_lview(qpxv) { CAST_RANGE(1, int); CAST_RANGE(2, int);  construct(minpairs, maxpairs);  }
QxPairsBase::QxPairsBase(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent):
      QWidget(parent), m_mode(PM_IF), m_lview(qpxv) { CAST_RANGE(1, int); CAST_RANGE(2, float); m_pxps[1] = QxPairsPrecision(1,1); construct(minpairs, maxpairs);  }
QxPairsBase::QxPairsBase(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent):
      QWidget(parent), m_mode(PM_FI), m_lview(qpxv) { CAST_RANGE(1, float); CAST_RANGE(2, int); m_pxps[0] = QxPairsPrecision(1,1); construct(minpairs, maxpairs);  }
QxPairsBase::QxPairsBase(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent):
      QWidget(parent), m_mode(PM_FF), m_lview(qpxv) { CAST_RANGE(1, float); CAST_RANGE(2, float); m_pxps[0] = m_pxps[1] = QxPairsPrecision(1,1); construct(minpairs, maxpairs);  }


void QxPairsBase::addUninitializedPair()
{
  int current_count = m_lay->count();
  BS_INIT_FOR(m_lay)
  BS_START_WIDGET_HMAX_VMAX(QHBoxLayout)
  {
    TAU_NUMI_ADD(m_lview.lbl_tauid, current_count, 0, Qt::AlignRight | Qt::AlignVCenter);
    
    QxPairsView::spin_t* pspins_by_columns[] = { &m_lview.spin_first, &m_lview.spin_second };
    
    for (int c=0; c<2; c++)
    {
      QAbstractSpinBox* qsba = nullptr;
      if (m_mode & (1<<c))
      {
        QDoubleSpinBox* qsb = new QDoubleSpinBox();
        {
          qsb->setDecimals(m_pxps[c].prec);
          if (m_pxps[c].sso >= 0 && m_pxps[c].sso < 5)
          {
            const float ss[] = { 1.0, 0.1, 0.01, 0.001, 0.0001  };
            qsb->setSingleStep(ss[m_pxps[c].sso]);
          }
          else if (m_pxps[c].sso < 0 && m_pxps[c].sso > -5)
          {
            const float ss[] = { 1, 10, 100, 100, 1000  };
            qsb->setSingleStep(ss[-m_pxps[c].sso]);
          }
        }
        qsb->setRange(m_ranges[c].as_float[0], m_ranges[c].as_float[1]);
        TAU_PROPERTY(qsb, pspins_by_columns[c]->tauid);
        if (pspins_by_columns[c]->width_min)  qsb->setMinimumWidth(pspins_by_columns[c]->width_min);
        if (pspins_by_columns[c]->width_max)  qsb->setMaximumWidth(pspins_by_columns[c]->width_max);
#if QT_VERSION >= 0x050000
        if (c == 0)
          QObject::connect(qsb, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &QxPairsLV::double_valueChanged_column0);
        else
          QObject::connect(qsb, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &QxPairsLV::double_valueChanged_column1);
#else
        if (c == 0)
          QObject::connect(qsb, SIGNAL(valueChanged(double)), this, SLOT(double_valueChanged_column0(double)));
        else
          QObject::connect(qsb, SIGNAL(valueChanged(double)), this, SLOT(double_valueChanged_column1(double)));
#endif
        qsba = qsb;
      }
      else
      {
        QSpinBox* qsb = new QSpinBox();
        qsb->setRange(m_ranges[c].as_int[0], m_ranges[c].as_int[1]);
        TAU_PROPERTY(qsb, pspins_by_columns[c]->tauid);
        if (pspins_by_columns[c]->width_min)  qsb->setMinimumWidth(pspins_by_columns[c]->width_min);
        if (pspins_by_columns[c]->width_max)  qsb->setMaximumWidth(pspins_by_columns[c]->width_max);
#if QT_VERSION >= 0x050000
        if (c == 0)
          QObject::connect(qsb, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged), this, &QxPairsLV::int_valueChanged_column0);
        else
          QObject::connect(qsb, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged), this, &QxPairsLV::int_valueChanged_column1);
#else
        if (c == 0)
          QObject::connect(qsb, SIGNAL(valueChanged(int)), this, SLOT(int_valueChanged_column0(int)));
        else
          QObject::connect(qsb, SIGNAL(valueChanged(int)), this, SLOT(int_valueChanged_column1(int)));
#endif
        qsba = qsb;
      }
      qsba->setAlignment(Qt::AlignRight);
      qsba->setProperty("COL", c);
      BSADD(qsba)
    } // for
    
    BS_SPACING(8);
    
    TAU_BTN(rm, TauSetup(m_lview.btns_rm.title, m_lview.btns_rm.tauid));
    rm->setDefault(false);
    rm->setAutoDefault(false);
#if QT_VERSION >= 0x050000    
    QObject::connect(rm, &QPushButton::clicked, this, &QxPairsLV::slt_remove_pair);
#else
    QObject::connect(rm, SIGNAL(clicked()), this, SLOT(slt_remove_pair()));
#endif
    BSADD(rm)
  }
  BS_STOP
}

int QxPairsBase::findMyRow(QWidget* wdg)
{
  for (int i=0; i<m_lay->count(); i++)
    if (m_lay->itemAt(i)->widget() == wdg)
      return i;
  return -1;
}

void QxPairsBase::setPrecisions(QxPairsPrecision pp1, QxPairsPrecision pp2)
{
  m_pxps[0] = pp1;
  m_pxps[1] = pp2;
}

void QxPairsBase::applyProperty(QxPairsView qpv)
{
  m_lview = qpv;
  
  TAU_PROPERTY(m_btnadd, qpv.btn_add.tauid);
  m_btnadd->setText(qpv.btn_add.title);
  int count = m_lay->count();
  for (int i=0; i<count; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    TAU_PROPERTY(lay_inside_widget->itemAt(1 + 0)->widget(), qpv.spin_first.tauid);
    TAU_PROPERTY(lay_inside_widget->itemAt(1 + 1)->widget(), qpv.spin_second.tauid);
    // spacing
    TAU_PROPERTY(lay_inside_widget->itemAt(1 + 3)->widget(), qpv.btns_rm.tauid);
    ((QPushButton*)lay_inside_widget->itemAt(1 + 3)->widget())->setText(qpv.btns_rm.title);
  }
}

void QxPairsBase::int_valueChanged_column0(int v)
{
  int row = findMyRow((QWidget*)sender()->parent());
  pairs_change_first(row, v);
  emit localChanged(row);
}

void QxPairsBase::int_valueChanged_column1(int v)
{
  int row = findMyRow((QWidget*)sender()->parent());
  pairs_change_second(row, v);
  emit localChanged(row);
}

void QxPairsBase::double_valueChanged_column0(double v)
{
  int row = findMyRow((QWidget*)sender()->parent());
  pairs_change_first(row, float(v));
  emit localChanged(row);
}

void QxPairsBase::double_valueChanged_column1(double v)
{
  int row = findMyRow((QWidget*)sender()->parent());
  pairs_change_second(row, float(v));
  emit localChanged(row);
}

void QxPairsBase::slt_remove_pair()
{
  if (m_lay->count() > m_pairlimits[0])
  {
    int row = findMyRow((QWidget*)(sender()->parent()));
    this->pairs_remove(row);
    m_lay->takeAt(row)->widget()->deleteLater();
    emit globalChanged();
  }
}

void QxPairsBase::slt_append_pair()
{
  if (m_lay->count() < m_pairlimits[1])
  {
    addUninitializedPair();
    this->pairs_append();
    emit localChanged(m_lay->count()-1);
  }
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////


#if 0

#define EXPAND_LV_PAIRCAST(type_1, type_2) \
                        QVariant paircast_forward_lv(type_1 first, type_2 second) \
                        { \
                          return QVariant::fromValue(QPair<type_1, type_2>(first, second)); \
                        } \
                        void paircast_backward_lv(const QVariant& v, QPair<type_1, type_2>* presult) \
                        { \
                          *presult = v.value<QPair<type_1, type_2>>(); \
                        }

EXPAND_LV_PAIRCAST(int, int)
EXPAND_LV_PAIRCAST(int, float);
EXPAND_LV_PAIRCAST(float, int);
EXPAND_LV_PAIRCAST(float, float);


QxPairsLV::QxPairsLV(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }

void QxPairsLV::setPairs(const QList<QVariant>& pp)
{
  m_pairs = pp;
  inner_updatePairs(true);
}

void QxPairsLV::setPairs(unsigned int count, const void* nativeptr)
{
  m_pairs.clear();
#define EXPAND_LV_SETPAIRS(PM, type_1, type_2) \
                        else if (m_mode == PM) \
                        { \
                          const std::pair<type_1, type_2>* ptr = (const std::pair<type_1, type_2>*)nativeptr; \
                          for (unsigned int i=0; i<count; i++) \
                            m_pairs.push_back(paircast_forward_lv(ptr[i].first, ptr[i].second)); \
                        }
  
  if (false){}
  EXPAND_LV_SETPAIRS(PM_II, int, int)
  EXPAND_LV_SETPAIRS(PM_IF, int, float)
  EXPAND_LV_SETPAIRS(PM_FI, float, int)
  EXPAND_LV_SETPAIRS(PM_FF, float, float)
  inner_updatePairs(true);
}

void QxPairsLV::inner_updatePairs(bool remit)
{  
  int count_v = m_pairs.count();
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
        addUninitializedPair();
    }
  }
  
  for (int i=0; i<count_v; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    if (m_mode == PM_II)
    {
      QPair<int, int> value = m_pairs[i].value<QPair<int, int>>();
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
    else if (m_mode == PM_IF)
    {
      QPair<int, float>   value = m_pairs[i].value<QPair<int, float>>();
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
    else if (m_mode == PM_FI)
    {
      QPair<float, int>   value = m_pairs[i].value<QPair<float, int>>();
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
    else if (m_mode == PM_FF)
    {
      QPair<float, float>   value = m_pairs[i].value<QPair<float, float>>();
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
  }
  
  if (remit)
    emit globalChanged();
}

void QxPairsLV::pairs_remove(int idx)
{
  m_pairs.removeAt(idx);
}

void QxPairsLV::pairs_append()
{
  if (m_mode == PM_II)        m_pairs.push_back(QVariant::fromValue(QPair<int,int>()));
  else if (m_mode == PM_IF)   m_pairs.push_back(QVariant::fromValue(QPair<int,float>()));
  else if (m_mode == PM_FI)   m_pairs.push_back(QVariant::fromValue(QPair<float,int>()));
  else if (m_mode == PM_FF)   m_pairs.push_back(QVariant::fromValue(QPair<float,float>()));
}

#define EXPAND_LV_INTCHANGED(PM, type1, type2, COL) \
                        else if (m_mode == PM) \
                        { \
                          QPair<type1, type2> value = m_pairs[row].value<QPair<type1, type2>>(); \
                          value.COL = v; \
                          m_pairs[row] = QVariant::fromValue(value); \
                        }

void QxPairsLV::pairs_change_first(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, first)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, first)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, first)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, first)
}

void QxPairsLV::pairs_change_first(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, first)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, first)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, first)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, first)
}

void QxPairsLV::pairs_change_second(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, second)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, second)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, second)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, second)
}

void QxPairsLV::pairs_change_second(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, second)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, second)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, second)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, second)
}

#else


#define EXPAND_LV_PAIRCAST(type_1, type_2) \
                        QVariant paircast_forward_lv(type_1 first, type_2 second) \
                        { \
                          QList<QVariant> ll{QVariant(first), QVariant(second)}; \
                          return QVariant::fromValue(ll); \
                        } \
                        void paircast_backward_lv(const QVariant& v, QPair<type_1, type_2>* presult) \
                        { \
                          QList<QVariant> ll = v.value<QList<QVariant>>(); \
                          presult->first = ll[0].value<type_1>(); \
                          presult->second = ll[1].value<type_2>(); \
                        }

EXPAND_LV_PAIRCAST(int, int)
EXPAND_LV_PAIRCAST(int, float);
EXPAND_LV_PAIRCAST(float, int);
EXPAND_LV_PAIRCAST(float, float);


QxPairsLV::QxPairsLV(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }

void QxPairsLV::setPairs(const QList<QVariant>& pp)
{
  m_pairs = pp;
  inner_updatePairs(true);
}

void QxPairsLV::setPairs(unsigned int count, const void* nativeptr)
{
  m_pairs.clear();
#define EXPAND_LV_SETPAIRS(PM, type_1, type_2) \
                        else if (m_mode == PM) \
                        { \
                          const std::pair<type_1, type_2>* ptr = (const std::pair<type_1, type_2>*)nativeptr; \
                          for (unsigned int i=0; i<count; i++) \
                            m_pairs.push_back(paircast_forward_lv(ptr[i].first, ptr[i].second)); \
                        }
  
  if (false){}
  EXPAND_LV_SETPAIRS(PM_II, int, int)
  EXPAND_LV_SETPAIRS(PM_IF, int, float)
  EXPAND_LV_SETPAIRS(PM_FI, float, int)
  EXPAND_LV_SETPAIRS(PM_FF, float, float)
  inner_updatePairs(true);
}

void QxPairsLV::inner_updatePairs(bool remit)
{  
  int count_v = m_pairs.count();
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
        addUninitializedPair();
    }
  }
  
  for (int i=0; i<count_v; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    QWidget* w0 = lay_inside_widget->itemAt(1 + 0)->widget();
    QWidget* w1 = lay_inside_widget->itemAt(1 + 1)->widget();
    
    w0->blockSignals(true);
    w1->blockSignals(true);
    
    QList<QVariant> ll = m_pairs[i].value<QList<QVariant>>();
    if (m_mode == PM_II)
    {
      ((QSpinBox*)w0)->setValue(ll[0].value<int>());
      ((QSpinBox*)w1)->setValue(ll[1].value<int>());
    }
    else if (m_mode == PM_IF)
    {
      ((QSpinBox*)w0)->setValue(ll[0].value<int>());
      ((QDoubleSpinBox*)w1)->setValue(ll[1].value<float>());
    }
    else if (m_mode == PM_FI)
    {
      ((QDoubleSpinBox*)w0)->setValue(ll[0].value<float>());
      ((QSpinBox*)w1)->setValue(ll[1].value<int>());
    }
    else if (m_mode == PM_FF)
    {
      ((QDoubleSpinBox*)w0)->setValue(ll[0].value<float>());
      ((QDoubleSpinBox*)w1)->setValue(ll[1].value<float>());
    }
    
    w0->blockSignals(false);
    w1->blockSignals(false);
  }
  
  if (remit)
    emit globalChanged();
}

void QxPairsLV::pairs_remove(int idx)
{
  m_pairs.removeAt(idx);
}

void QxPairsLV::pairs_append()
{
  QList<QVariant> empty;
  if (m_mode == PM_II || m_mode == PM_IF) 
    empty.append(int(0));
  else if (m_mode == PM_FI || m_mode == PM_FF) 
    empty.append(float(0));
  
  if (m_mode == PM_II || m_mode == PM_FI)
    empty.append(int(0));
  else if (m_mode == PM_IF || m_mode == PM_FF)
    empty.append(float(0));
  
  m_pairs.push_back(empty);
}

#define EXPAND_LV_INTCHANGED(PMA, PMB, type, COL) \
                        else if (m_mode == PMA || m_mode == PMB) \
                        { \
                          QList<QVariant> ll = m_pairs[row].value<QList<QVariant>>(); \
                          ll[COL] = QVariant::fromValue<type>(v); \
                          m_pairs[row] = ll; \
                        }

void QxPairsLV::pairs_change_first(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, PM_IF, int, 0)
  EXPAND_LV_INTCHANGED(PM_FI, PM_FF, float, 0)
}

void QxPairsLV::pairs_change_first(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, PM_IF, int, 0)
  EXPAND_LV_INTCHANGED(PM_FI, PM_FF, float, 0)
}

void QxPairsLV::pairs_change_second(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, PM_IF, int, 1)
  EXPAND_LV_INTCHANGED(PM_FI, PM_FF, float, 1)
}

void QxPairsLV::pairs_change_second(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, PM_IF, int, 1)
  EXPAND_LV_INTCHANGED(PM_FI, PM_FF, float, 1)
}


#endif


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////

#define EXPAND_LS_PAIRCAST(type_1, type_2) \
                        QString paircast_forward_s(type_1 first, type_2 second) \
                        { \
                          return QString("{ %1, %2 }").arg(first).arg(second); \
                        } \
                        void paircast_backward_s(QString& v, QPair<type_1, type_2>* presult) \
                        { \
                          QTextStream qts(&v); \
                          QChar brace, zap; qts >> brace; \
                          qts >> presult->first; qts >> zap;  qts >> presult->second; \
                        }

EXPAND_LS_PAIRCAST(int, int);
EXPAND_LS_PAIRCAST(int, float);
EXPAND_LS_PAIRCAST(float, int);
EXPAND_LS_PAIRCAST(float, float);


QxPairsLS::QxPairsLS(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){  m_spls.reserve(maxpairs); m_pairs.reserve(maxpairs); }
QxPairsLS::QxPairsLS(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){  m_spls.reserve(maxpairs); m_pairs.reserve(maxpairs); }
QxPairsLS::QxPairsLS(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){  m_spls.reserve(maxpairs); m_pairs.reserve(maxpairs); }
QxPairsLS::QxPairsLS(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){  m_spls.reserve(maxpairs); m_pairs.reserve(maxpairs); }

#define PAIRS_LS_PUSH_BY(idx)   m_pairs.push_back(QString("{ " + m_spls[idx].pstr[0] + ", " + m_spls[idx].pstr[1] + " }"));
#define PAIRS_LS_ASSIGN(idx)    m_pairs[idx] = QString("{ " + m_spls[idx].pstr[0] + ", " + m_spls[idx].pstr[1] + " }");
                       

void QxPairsLS::setPairs(const QStringList& pp)
{
  m_spls.resize(pp.count());
  m_pairs.clear();  // !!
  
  QChar zap;
  int iv1, iv2;
  float fv1, fv2;
  for (int i=0; i<pp.count(); i++)
  {
    QString str = pp[i];
    str = str.mid(2, str.length()-4);
    QTextStream qts(&str);
    
    if (m_mode == PM_II)
    {
      qts >> iv1; qts >> zap; qts >> iv2;
      m_spls[i].typed[0].as_int = iv1;
      m_spls[i].pstr[0] = QString::number(iv1);
      m_spls[i].typed[1].as_int = iv2;
      m_spls[i].pstr[1] = QString::number(iv2);
    }
    else if (m_mode == PM_IF)
    {
      qts >> iv1; qts >> zap; qts >> fv2;
      m_spls[i].typed[0].as_int = iv1;
      m_spls[i].pstr[0] = QString::number(iv1);
      m_spls[i].typed[1].as_float = fv1;
      m_spls[i].pstr[1] = QString::number(fv2);
    }
    else if (m_mode == PM_FI)
    {
      qts >> fv1; qts >> zap; qts >> iv2;
      m_spls[i].typed[0].as_float = fv1;
      m_spls[i].pstr[0] = QString::number(fv1);
      m_spls[i].typed[1].as_int = iv2;
      m_spls[i].pstr[1] = QString::number(iv2);
    }
    else if (m_mode == PM_FF)
    {
      qts >> fv1; qts >> zap; qts >> fv2;
      m_spls[i].typed[0].as_float = fv1;
      m_spls[i].pstr[0] = QString::number(fv1);
      m_spls[i].typed[1].as_float = fv2;
      m_spls[i].pstr[1] = QString::number(fv2);
    }
    
    PAIRS_LS_PUSH_BY(i);
  }
  inner_updatePairs(true);
}

void QxPairsLS::setPairs(unsigned int count, const void* nativeptr)
{
  m_spls.resize(count);
  m_pairs.clear();
  
#define EXPAND_LS_SETPAIRS(PM, type_1, type_2) \
                        else if (m_mode == PM) \
                        { \
                          const std::pair<type_1, type_2>* ptr = (const std::pair<type_1, type_2>*)nativeptr; \
                          for (unsigned int i=0; i<count; i++) \
                          { \
                            m_spls[i].typed[0].as_##type_1 = ptr[i].first; \
                            m_spls[i].pstr[0] = QString::number(ptr[i].first); \
                            m_spls[i].typed[1].as_##type_2 = ptr[i].second; \
                            m_spls[i].pstr[1] = QString::number(ptr[i].second); \
                            PAIRS_LS_PUSH_BY(i); \
                          } \
                        }
  
  if (false){}
  EXPAND_LS_SETPAIRS(PM_II, int, int)
  EXPAND_LS_SETPAIRS(PM_IF, int, float)
  EXPAND_LS_SETPAIRS(PM_FI, float, int)
  EXPAND_LS_SETPAIRS(PM_FF, float, float)
  inner_updatePairs(true);
}


void QxPairsLS::inner_updatePairs(bool remit)
{  
  int count_v = m_pairs.count();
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
        addUninitializedPair();
    }
  }
  
  for (int i=0; i<count_v; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    QWidget* w0 = lay_inside_widget->itemAt(1 + 0)->widget();
    QWidget* w1 = lay_inside_widget->itemAt(1 + 1)->widget();
    
    w0->blockSignals(true);
    w1->blockSignals(true);
    if (m_mode == PM_II)
    {
      ((QSpinBox*)w0)->setValue(m_spls[i].typed[0].as_int);
      ((QSpinBox*)w1)->setValue(m_spls[i].typed[1].as_int);
    }
    else if (m_mode == PM_IF)
    {
      ((QSpinBox*)w0)->setValue(m_spls[i].typed[0].as_int);
      ((QDoubleSpinBox*)(w1))->setValue(m_spls[i].typed[1].as_float);
    }
    else if (m_mode == PM_FI)
    {
      ((QDoubleSpinBox*)w0)->setValue(m_spls[i].typed[0].as_float);
      ((QSpinBox*)w1)->setValue(m_spls[i].typed[1].as_int);
    }
    else if (m_mode == PM_FF)
    {      
      ((QDoubleSpinBox*)w0)->setValue(m_spls[i].typed[0].as_float);
      ((QDoubleSpinBox*)w1)->setValue(m_spls[i].typed[1].as_float);
    }
    w0->blockSignals(false);
    w1->blockSignals(false);
  }
  
  if (remit)
    emit globalChanged();
}

void QxPairsLS::pairs_remove(int idx)
{
  m_spls.removeAt(idx);
  m_pairs.removeAt(idx);
}

void QxPairsLS::pairs_append()
{
  spl_t spl;
  spl.typed[0].as_int = spl.typed[1].as_int = 0;
  spl.pstr[0] = "0";
  spl.pstr[1] = "0";
  m_spls.push_back(spl);
  PAIRS_LS_PUSH_BY(m_spls.count()-1);
}

#define EXPAND_LS_INTCHANGED(PM, type, COL) \
                        else if (m_mode == PM) \
                        { \
                          m_spls[row].typed[COL].as_##type = v; \
                          m_spls[row].pstr[COL] = QString::number(v); \
                          PAIRS_LS_ASSIGN(row); \
                        }

void QxPairsLS::pairs_change_first(int row, int v)
{
  if (false) {}
  EXPAND_LS_INTCHANGED(PM_II, int, 0)
  EXPAND_LS_INTCHANGED(PM_IF, int, 0)
  EXPAND_LS_INTCHANGED(PM_FI, float, 0)
  EXPAND_LS_INTCHANGED(PM_FF, float, 0)
}

void QxPairsLS::pairs_change_first(int row, float v)
{
  if (false) {}
  EXPAND_LS_INTCHANGED(PM_II, int, 0)
  EXPAND_LS_INTCHANGED(PM_IF, int, 0)
  EXPAND_LS_INTCHANGED(PM_FI, float, 0)
  EXPAND_LS_INTCHANGED(PM_FF, float, 0)
}

void QxPairsLS::pairs_change_second(int row, int v)
{
  if (false) {}
  EXPAND_LS_INTCHANGED(PM_II, int, 1)
  EXPAND_LS_INTCHANGED(PM_IF, int, 1)
  EXPAND_LS_INTCHANGED(PM_FI, float, 1)
  EXPAND_LS_INTCHANGED(PM_FF, float, 1)
}

void QxPairsLS::pairs_change_second(int row, float v)
{
  if (false) {}
  EXPAND_LS_INTCHANGED(PM_II, int, 1)
  EXPAND_LS_INTCHANGED(PM_IF, int, 1)
  EXPAND_LS_INTCHANGED(PM_FI, float, 1)
  EXPAND_LS_INTCHANGED(PM_FF, float, 1)
}












/*
public:
  void    setRange_column0(int valuemin, int valuemax);
  void    setRange_column0(float valuemin, float valuemax);
  void    setRange_column1(int valuemin, int valuemax);
  void    setRange_column1(float valuemin, float valuemax);
  
  
  
void QxPairsBase::setRange_column0(int valuemin, int valuemax)
{
  for (int i=0; i<m_lay->count(); i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    if (m_mode == PM_II || m_mode == PM_IF)
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setRange(valuemin, valuemax);
    else if (m_mode == PM_FI || m_mode == PM_FF)
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setRange(valuemin, valuemax);
  }
}

void QxPairsBase::setRange_column0(float valuemin, float valuemax)
{
  for (int i=0; i<m_lay->count(); i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    if (m_mode == PM_II || m_mode == PM_IF)
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setRange(valuemin, valuemax);
    else if (m_mode == PM_FI || m_mode == PM_FF)
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setRange(valuemin, valuemax);
  }
}

void QxPairsBase::setRange_column1(int valuemin, int valuemax)
{
  for (int i=0; i<m_lay->count(); i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    if (m_mode == PM_II || m_mode == PM_FI)
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setRange(valuemin, valuemax);
    else if (m_mode == PM_IF || m_mode == PM_FF)
    {
      QDoubleSpinBox* ptr = ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()));
      qDebug()<<"MEMMFE"<<ptr->value();
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setRange(valuemin, valuemax);
    }
  }
}

void QxPairsBase::setRange_column1(float valuemin, float valuemax)
{
  for (int i=0; i<m_lay->count(); i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    if (m_mode == PM_II || m_mode == PM_FI)
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setRange(valuemin, valuemax);
    else if (m_mode == PM_IF || m_mode == PM_FF)
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setRange(valuemin, valuemax);
  }
}
*/



/***/
/*
 * 
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////


//#define EXPAND_LV_SETPAIRS(PM, type_1, type_2) \
//                        else if (m_mode == PM) \
//                        { \
//                          const std::pair<type_1, type_2>* ptr = (const std::pair<type_1, type_2>*)nativeptr; \
//                          for (unsigned int i=0; i<count; i++) \
//                          { \
//                            QPair<type_1, type_2>   value = QPair<type_1, type_2>(ptr[i].first, ptr[i].second); \
//                            m_pairs[i] = QVariant::fromValue(value); \
//                          } \
//                        }



#define EXPAND_LV_PAIRCAST(type_1, type_2) \
                        QVariant paircast_forward_lv(type_1 first, type_2 second) \
                        { \
                          return QVariant::fromValue(QPair<type_1, type_2>(first, second)); \
                        } \
                        void paircast_backward_lv(const QVariant& v, QPair<type_1, type_2>* presult) \
                        { \
                          *presult = v.value<QPair<type_1, type_2>>(); \
                        }

EXPAND_LV_PAIRCAST(int, int)
EXPAND_LV_PAIRCAST(int, float);
EXPAND_LV_PAIRCAST(float, int);
EXPAND_LV_PAIRCAST(float, float);


QxPairsLV::QxPairsLV(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }
QxPairsLV::QxPairsLV(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent): 
    QxPairsBase(min1, max1, min2, max2, minpairs, maxpairs, qpxv, parent){ m_pairs.reserve(maxpairs); }

void QxPairsLV::setPairs(const QList<QVariant>& pp)
{
  m_pairs = pp;
  inner_updatePairs(true);
}

void QxPairsLV::setPairs(unsigned int count, const void* nativeptr)
{
  m_pairs.clear();
#define EXPAND_LV_SETPAIRS(PM, type_1, type_2) \
                        else if (m_mode == PM) \
                        { \
                          const std::pair<type_1, type_2>* ptr = (const std::pair<type_1, type_2>*)nativeptr; \
                          for (unsigned int i=0; i<count; i++) \
                            m_pairs.push_back(paircast_forward_lv(ptr[i].first, ptr[i].second)); \
                        }
  
  if (false){}
  EXPAND_LV_SETPAIRS(PM_II, int, int)
  EXPAND_LV_SETPAIRS(PM_IF, int, float)
  EXPAND_LV_SETPAIRS(PM_FI, float, int)
  EXPAND_LV_SETPAIRS(PM_FF, float, float)
  inner_updatePairs(true);
}

void QxPairsLV::inner_updatePairs(bool remit)
{  
  int count_v = m_pairs.count();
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
        addUninitializedPair();
    }
  }
  
  for (int i=0; i<count_v; i++)
  {
    QBoxLayout* lay_inside_widget = (QBoxLayout*)m_lay->itemAt(i)->widget()->layout();
    if (m_mode == PM_II)
    {
      QPair<int, int> value = m_pairs[i].value<QPair<int, int>>();
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
    else if (m_mode == PM_IF)
    {
      QPair<int, float>   value = m_pairs[i].value<QPair<int, float>>();
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
    else if (m_mode == PM_FI)
    {
      QPair<float, int>   value = m_pairs[i].value<QPair<float, int>>();
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
    else if (m_mode == PM_FF)
    {
      QPair<float, float>   value = m_pairs[i].value<QPair<float, float>>();
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 0)->widget()))->setValue(value.first);
      ((QDoubleSpinBox*)(lay_inside_widget->itemAt(1 + 1)->widget()))->setValue(value.second);
    }
  }
  
  if (remit)
    emit globalChanged();
}

void QxPairsLV::pairs_remove(int idx)
{
  m_pairs.removeAt(idx);
}

void QxPairsLV::pairs_append()
{
  if (m_mode == PM_II)        m_pairs.push_back(QVariant::fromValue(QPair<int,int>()));
  else if (m_mode == PM_IF)   m_pairs.push_back(QVariant::fromValue(QPair<int,float>()));
  else if (m_mode == PM_FI)   m_pairs.push_back(QVariant::fromValue(QPair<float,int>()));
  else if (m_mode == PM_FF)   m_pairs.push_back(QVariant::fromValue(QPair<float,float>()));
}

#define EXPAND_LV_INTCHANGED(PM, type1, type2, COL) \
                        else if (m_mode == PM) \
                        { \
                          QPair<type1, type2> value = m_pairs[row].value<QPair<type1, type2>>(); \
                          value.COL = v; \
                          m_pairs[row] = QVariant::fromValue(value); \
                        }

void QxPairsLV::pairs_change_first(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, first)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, first)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, first)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, first)
}

void QxPairsLV::pairs_change_first(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, first)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, first)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, first)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, first)
}

void QxPairsLV::pairs_change_second(int row, int v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, second)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, second)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, second)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, second)
}

void QxPairsLV::pairs_change_second(int row, float v)
{
  if (false) {}
  EXPAND_LV_INTCHANGED(PM_II, int, int, second)
  EXPAND_LV_INTCHANGED(PM_IF, int, float, second)
  EXPAND_LV_INTCHANGED(PM_FI, float, int, second)
  EXPAND_LV_INTCHANGED(PM_FF, float, float, second)
}
*/
