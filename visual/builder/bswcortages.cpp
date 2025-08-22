#include "bswcortages.h"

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
#include <QScrollBar>

#include <QDebug>

inline void   applyPrecision(QDoubleSpinBox* qsb, int prec, int sso)
{
  qsb->setDecimals(prec);
  if (sso >= 0 && sso < 5)
  {
    const float ss[] = { 1.0, 0.1, 0.01, 0.001, 0.0001  };
    qsb->setSingleStep(ss[sso]);
  }
  else if (sso < 0 && sso > -5)
  {
    const float ss[] = { 1, 10, 100, 100, 1000  };
    qsb->setSingleStep(ss[-sso]);
  }
}

QxCortages::QxCortages(int columns, int mode, int rowsmin, int rowsmax, QWidget* parent): 
    QWidget(parent), m_cortage(columns, mode), m_lay(nullptr), m_connectedScrollBar(nullptr), m_timer(nullptr) 
{
  m_cortage.reserve(rowsmax);
  
  BS_INIT_V
  BS_START_LAY_V_HMAX_VMAX
    m_lay = BSLAYOUT;
  BS_STOP
  BS_SPACING(8);
  {
    TAUI_BTN_ADD(m_btnadd, TauSetup(m_properties.btn_add.title, m_properties.btn_add.tauid, 0, 0), 0, Qt::AlignHCenter);
#if QT_VERSION >= 0x050000    
    QObject::connect(m_btnadd, &QPushButton::clicked, this, &QxCortages::slt_append);
#else
    QObject::connect(m_btnadd, SIGNAL(clicked()), this, SLOT(slt_append()));
#endif
    m_btnadd->setDefault(false);
    m_btnadd->setAutoDefault(false);
  }
  BS_STRETCH
  this->setLayout(BSLAYOUT);
  
  Q_ASSERT(rowsmin <= rowsmax);
  m_rowsmin = rowsmin;
  m_rowsmax = rowsmax;
  construct(rowsmin);
  formChanged();
}

void    QxCortages::setRange(int column, int min, int max, int def)
{
  m_diap[column].as_int[R_MIN] = min;
  m_diap[column].as_int[R_MAX] = max;
  m_diap[column].as_int[R_DEF] = def;
  Q_ASSERT(m_cortage.is_int(column) == true);
  for (int r=0; r<m_cortage.rows(); r++)
    ((QSpinBox*)m_cortview[r].items[column])->setRange(min, max);
}

void    QxCortages::setRange(int column, float min, float max, float def)
{
  m_diap[column].as_float[R_MIN] = min;
  m_diap[column].as_float[R_MAX] = max;
  m_diap[column].as_float[R_DEF] = def;
  Q_ASSERT(m_cortage.is_float(column) == true);
  for (int r=0; r<m_cortage.rows(); r++)
    ((QDoubleSpinBox*)m_cortview[r].items[column])->setRange(min, max);
}

void QxCortages::setRange(const void* nativeptr_min, const void* nativeptr_max, const void* nativeptr_def)
{
  const char* pmover_min = (const char*)nativeptr_min;
  const char* pmover_max = (const char*)nativeptr_max;
  const char* pmover_def = (const char*)nativeptr_def;
  for (int c=0; c<m_cortage.columns(); c++)
  {
    if (m_cortage.is_int(c))
    {
      setRange(c, *(int*)pmover_min, *(int*)pmover_max, *(int*)pmover_def);
      pmover_min += sizeof(int);
      pmover_max += sizeof(int);
      pmover_def += sizeof(int);
    }
    else
    {
      setRange(c, *(float*)pmover_min, *(float*)pmover_max, *(float*)pmover_def);
      pmover_min += sizeof(float);
      pmover_max += sizeof(float);
      pmover_def += sizeof(float);
    }
  }
}

int QxCortages::construct(int rows)
{
  if (rows < m_rowsmin) rows = m_rowsmin;
  if (rows > m_rowsmax) rows = m_rowsmax;
  
  Q_ASSERT(m_cortage.count() == m_cortview.count());
  int rcur = m_cortage.count();
  if (rcur > rows)
  {
    for (int i=rows; i<rcur; i++)
      m_lay->takeAt(rows)->widget()->deleteLater();
    m_cortage.remove(rows, rcur - rows);
    m_cortview.remove(rows, rcur - rows);
  }
  else if (rcur < rows)
  {
    for (int i=rcur; i<rows; i++)
      addRow();
  }
//  m_lay->invalidate();
  return rows;
}

void QxCortages::addRow()
{
  int current_count = m_lay->count();
  BS_INIT_FOR(m_lay)
  BS_START_WIDGET_H_HMIN_VMAX
  {
    BSLAYOUT->setSpacing(6);
    QLabel* lblNum = new QLabel(QString::number(current_count + 1));
    lblNum->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    TAU_PROPERTY(lblNum, m_properties.lbl_tauid);
    lblNum->setMinimumWidth(24);
    BSADD(lblNum)
    
    int idx = m_cortage.addRow();
    m_cortview.push_back(cortview_t());
    Q_ASSERT(m_cortage.size() == m_cortview.size());
    
    for (int c=0; c<m_cortage.columns(); c++)
    {
      m_cortview[idx].items[c] = nullptr;
      if (m_cortage.is_int(c))
      {
        QSpinBox* qsb = new QSpinBox();
        qsb->setRange(m_diap[c].as_int[R_MIN], m_diap[c].as_int[R_MAX]);
        qsb->setValue(m_diap[c].as_int[R_DEF]);
        TAU_PROPERTY(qsb, m_properties.spins[c].tauid);
#if QT_VERSION >= 0x050000
        QObject::connect(qsb, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged), this, &QxCortages::int_valueChanged);
#else
        QObject::connect(qsb, SIGNAL(valueChanged(int)), this, SLOT(int_valueChanged(int)));
#endif
        m_cortview[idx].items[c] = qsb;
        m_cortage.set(idx, c, m_diap[c].as_int[R_DEF]);
      }
      else
      {
        QDoubleSpinBox* qsb = new QDoubleSpinBox();
        applyPrecision(qsb, m_pxps[c].prec, m_pxps[c].sso);
        qsb->setRange(m_diap[c].as_float[R_MIN], m_diap[c].as_float[R_MAX]);
        qsb->setValue(m_diap[c].as_float[R_DEF]);
        TAU_PROPERTY(qsb, m_properties.spins[c].tauid);
#if QT_VERSION >= 0x050000
        QObject::connect(qsb, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &QxCortages::double_valueChanged);
#else
        QObject::connect(qsb, SIGNAL(valueChanged(double)), this, SLOT(double_valueChanged(double)));
#endif
        m_cortview[idx].items[c] = qsb;
        m_cortage.set(idx, c, m_diap[c].as_float[R_DEF]);
      }
      
      if (m_properties.spins[c].width_min)
        m_cortview[idx].items[c]->setMinimumWidth(m_properties.spins[c].width_min);
      if (m_properties.spins[c].width_max)
        m_cortview[idx].items[c]->setMaximumWidth(m_properties.spins[c].width_max);
      m_cortview[idx].items[c]->setAlignment(Qt::AlignRight);
      BSADD(m_cortview[idx].items[c])
    } // for
    
    BS_SPACING(4);
    
    TAUI_BTN_ADD(m_cortview[idx].rmbtn, TauSetup(m_properties.btns_rm.title, m_properties.btns_rm.tauid));
    m_cortview[idx].rmbtn->setDefault(false);
    m_cortview[idx].rmbtn->setAutoDefault(false);
#if QT_VERSION >= 0x050000    
    QObject::connect(m_cortview[idx].rmbtn, &QPushButton::clicked, this, &QxCortages::slt_remove);
#else
    QObject::connect(m_cortview[idx].rmbtn, SIGNAL(clicked()), this, SLOT(slt_remove()));
#endif
//    BS_STRETCH
  }
  BS_STOP
}

bool QxCortages::findMyPos(QAbstractSpinBox* wdg, int* row, int* column)
{
  for (int r=0; r<m_cortage.rows(); r++)
    for (int c=0; c<m_cortage.columns(); c++)
      if (m_cortview[r].items[c] == wdg)
      {
        *row = r;
        *column = c;
        return true;
      }
  return false;
}

void QxCortages::formChanged()
{
//  this->updateGeometry();
}

void QxCortages::setPrecision(int column, QxPrecision pp)
{
  m_pxps[column] = pp;
  if (m_cortage.is_float(column))
  {
    for (int r=0; r<m_cortage.rows(); r++)
      applyPrecision((QDoubleSpinBox*)m_cortview[r].items[column], m_pxps[column].prec, m_pxps[column].sso);
  }
  
}

void QxCortages::applyProperty(QxCortagesProperties qpv)
{
  m_properties = qpv;
  
  TAU_PROPERTY(m_btnadd, qpv.btn_add.tauid);
  m_btnadd->setText(qpv.btn_add.title);
  for (int r=0; r<m_cortage.rows(); r++)
  {
    for (int c=0; c<m_cortage.columns(); c++)
    {
      TAU_PROPERTY(m_cortview[r].items[c], qpv.spins[c].tauid);
      if (m_properties.spins[c].width_min)
        m_cortview[r].items[c]->setMinimumWidth(m_properties.spins[c].width_min);
      if (m_properties.spins[c].width_max)
        m_cortview[r].items[c]->setMaximumWidth(m_properties.spins[c].width_max);
    }
    TAU_PROPERTY(m_cortview[r].rmbtn, qpv.btns_rm.tauid);
    m_cortview[r].rmbtn->setText(qpv.btns_rm.title);
  }
}

void QxCortages::int_valueChanged(int v)
{
  int row, column;
  if (findMyPos((QAbstractSpinBox*)sender(), &row, &column))
  {
    m_cortage.set(row, column, v);
    emit localChanged(row);
  }
}

void QxCortages::double_valueChanged(double v)
{
  int row, column;
  if (findMyPos((QAbstractSpinBox*)sender(), &row, &column))
  {
    m_cortage.set(row, column, (float)v);
    emit localChanged(row);
  }
}

void QxCortages::slt_append()
{
  if (m_cortage.size() < m_rowsmax)
  {
    addRow();
    formChanged();
    emit localChanged(m_cortage.size()-1);
    emit rowAdded();
  }
}

void QxCortages::slt_remove()
{
  if (m_cortage.size() <= m_rowsmin)
    return;
    
  QWidget* rmbtn = (QWidget*)sender();
  int row = m_lay->indexOf((QWidget*)rmbtn->parent());
  if (row == -1)    // situation of double-click
    return;
  m_lay->takeAt(row)->widget()->deleteLater();
  m_cortage.remove(row);
  m_cortview.remove(row);
  Q_ASSERT(m_cortage.count() == m_cortview.count());
  formChanged();
  emit globalChanged();
}

void QxCortages::slt_timeout()
{
  m_connectedScrollBar->setSliderPosition(m_connectedScrollBar->maximum());
}

#define   ASSIGN_NEW_VALUE(rfrom, rto) \
              { \
                m_cortview[rto].items[c]->blockSignals(true); \
                if (m_cortage.is_int(c)) \
                { \
                  int v = cpy.int_at(rfrom, c); \
                  m_cortage.set(rto, c, v); \
                  ((QSpinBox*)m_cortview[rto].items[c])->setValue(v); \
                } \
                else \
                { \
                  float v = cpy.float_at(rfrom, c); \
                  m_cortage.set(rto, c, v); \
                  ((QDoubleSpinBox*)m_cortview[rto].items[c])->setValue(v); \
                } \
                m_cortview[rto].items[c]->blockSignals(false); \
              }

#define   BACKTRACE_NEW_VALUE(row) \
              { \
                m_cortview[row].items[c]->blockSignals(true); \
                if (m_cortage.is_int(c)) \
                  ((QSpinBox*)m_cortview[row].items[c])->setValue(m_cortage.int_at(row, c)); \
                else \
                  ((QDoubleSpinBox*)m_cortview[row].items[c])->setValue(m_cortage.float_at(row, c)); \
                m_cortview[row].items[c]->blockSignals(false); \
              }

//qDebug()<<"Assign float "<<v<<((QDoubleSpinBox*)m_cortview[r].items[c])->minimum()<<((QDoubleSpinBox*)m_cortview[r].items[c])->maximum();


void QxCortages::setCortages(const BSCortages& cpy)
{
  int rcount = construct(cpy.count());
  if (rcount > cpy.count())
    rcount = cpy.count();
  
  Q_ASSERT(rcount <= m_cortage.rows());
  
  if (m_cortage.columns() == 1)
  {
    int c=0;
    for (int r=0; r<rcount; r++)
      ASSIGN_NEW_VALUE(r,r);
  }
  else
  {
    for (int r=0; r<rcount; r++)
      for (int c=0; c<m_cortage.columns(); c++)
        ASSIGN_NEW_VALUE(r,r)
  }
  formChanged();
  emit globalChanged();
}


void QxCortages::addCortages(const BSCortages& cpy)
{
  int scount = m_cortage.count();
  int rcount = construct(scount + cpy.count());
  Q_ASSERT(rcount <= m_cortage.rows());
  rcount -= scount;
  
  if (m_cortage.columns() == 1)
  {
    int c=0;
    for (int r=0; r<rcount; r++)
      ASSIGN_NEW_VALUE(r, scount+r);
  }
  else
  {
    for (int r=0; r<rcount; r++)
      for (int c=0; c<m_cortage.columns(); c++)
        ASSIGN_NEW_VALUE(r, scount+r);
  }
  formChanged();
  emit globalChanged();
}

void QxCortages::clearCortages()
{
  construct(0);
  formChanged();
  emit globalChanged();
}

void QxCortages::sortByFirst(bool descending)
{
  m_cortage.sortByFirst(descending);
  int scount = m_cortage.count();
  if (m_cortage.columns() == 1)
  {
    int c=0;
    for (int r=0; r<scount; r++)
      BACKTRACE_NEW_VALUE(r);
  }
  else
  {
    for (int r=0; r<scount; r++)
      for (int c=0; c<m_cortage.columns(); c++)
        BACKTRACE_NEW_VALUE(r)
  }
}

const BSCortages&   QxCortages::cortages() const
{
  return m_cortage;
}

bool QxCortages::emptyOrMinimal() const
{
  return m_cortage.count() == m_rowsmin;
}

void QxCortages::connectScrollBar(QScrollBar* qsb)
{
  m_connectedScrollBar = qsb;
  if (m_timer == nullptr)
  {
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(100);
#if QT_VERSION >= 0x050000
    QObject::connect(this, &QxCortages::rowAdded, m_timer, static_cast<void (QTimer::*)()>(&QTimer::start));
    QObject::connect(m_timer, &QTimer::timeout, this, &QxCortages::slt_timeout);
#else
    QObject::connect(this, SIGNAL(rowAdded()), m_timer, SLOT(start()));
    QObject::connect(m_timer, SIGNAL(timeout()), this, SLOT(slt_timeout()));
#endif
  }
}

void QxCortages::clear()
{
  clearCortages();
}

void QxCortages::sortDescending()
{
  sortByFirst(true);
}

void QxCortages::sortAscending()
{
  sortByFirst(false);
}



//void QxCortages::setCortages(const QString& s)
//{
//  QStringList qsl = s.split(";");
//  int rcount = construct(qsl.count());
//  if (rcount > qsl.count())
//    rcount = qsl.count();
  
//  if (m_columnscount == 1)
//  {
//    for (int r=0; r<rcount; r++)
//      ASSIGN_NEW_VALUE(0, qmb_to_int(qsl[r]), qmb_to_float(qsl[r]));
//  }
//  else
//  {
//    for (int r=0; r<rcount; r++)
//    {
//      QStringList qsub = qsl[r].split(",");
//      int msize = qMin(m_columnscount, qsub.size());
//      for (int c=0; c<msize; c++)
//        ASSIGN_NEW_VALUE(c, qmb_to_int(qsub[c]), qmb_to_float(qsub[c]));
//      for (int c=msize; c<m_columnscount; c++)
//        ASSIGN_NEW_VALUE(c, m_diap[c].as_int[R_DEF], m_diap[c].as_float[R_DEF]);
//    }
//  }
//  _updated_pstr();
//  emit globalChanged();
//}

//void QxCortages::setCortages(unsigned int count, const void* nativeptr)
//{
//  int rcount = construct(count);
//  if (rcount > count)
//    rcount = count;
  
//  if (m_columnscount == 1)
//  {
//    for (int r=0; r<rcount; r++)
//      ASSIGN_NEW_VALUE(0, ((const int*)nativeptr)[r], ((const float*)nativeptr)[r]);
//  }
//  else
//  {
//    const char* pmover = (const char*)nativeptr;
//    for (int r=0; r<rcount; r++)
//    {
//      for (int c=0; c<m_columnscount; c++)
//      {
//        ASSIGN_NEW_VALUE(c, *(const int*)pmover, *(const float*)pmover);
//        if (IS_FIELD_INT(c))
//          pmover += sizeof(int);
//        else
//          pmover += sizeof(float);
//      }
//    }
//  }
//  _updated_pstr();
//  emit globalChanged();
//}


void connectVertical(QScrollArea* area, QxCortages* ctg)
{
  if (ctg->parentWidget() == nullptr || ctg->parentWidget() == area)
    ctg->connectScrollBar(area->verticalScrollBar());
}
