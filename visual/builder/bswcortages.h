#ifndef BSWMULTI_H
#define BSWMULTI_H

#include <QWidget>
#include "bswprecision.h"
#include "bsvst_cortage.h"

class QBoxLayout;
class QPushButton;
class QAbstractSpinBox;

enum  { MVTYPE_I=0x0, MVTYPE_F=0x1 };

struct QxCortagesProperties
{
  int         lbl_tauid;
  struct button_t
  {
    int       tauid;
    char      title[64];
  } btn_add, btns_rm;
  struct spin_t
  {
    int       tauid;
    int       width_min, width_max;
  } spins[BSCortages::CORTAGE_MVMAX];
  QxCortagesProperties(): lbl_tauid(0), btn_add {0, "+"}, btns_rm {0, "-"}{ memset(spins, 0, sizeof(spins)); }
  QxCortagesProperties(int tauid_add, const char* title_add, int tauid_rms, const char* title_rms): lbl_tauid(0), btn_add {tauid_add }, btns_rm {tauid_rms}
    {
      strcpy(btn_add.title, title_add);
      strcpy(btns_rm.title, title_rms);
      memset(spins, 0, sizeof(spins));
    }
};

class QxCortages: public QWidget
{
  Q_OBJECT
protected:
  BSCortages              m_cortage;
  int                     m_rowsmin;
  int                     m_rowsmax;
  enum  { R_MIN, R_MAX, R_DEF, _R_COUNT };
  union
  {
    int   as_int[_R_COUNT];
    float as_float[_R_COUNT];
  }                       m_diap[BSCortages::CORTAGE_MVMAX];
  QxPrecision             m_pxps[BSCortages::CORTAGE_MVMAX];
  QxCortagesProperties    m_properties;
  QPushButton*            m_btnadd;
  QBoxLayout*             m_lay;
  
  struct            cortview_t
  {
    QAbstractSpinBox*     items[BSCortages::CORTAGE_MVMAX];
    QPushButton*          rmbtn;
  };
  QVector<cortview_t>     m_cortview;
public:
  QxCortages(int columns, int mode, int rowsmin, int rowsmax, QWidget* parent=nullptr);
  void    setRange(int column, int min, int max, int def);
  void    setRange(int column, float min, float max, float def);
  void    setRange(const void* nativeptr_min, const void* nativeptr_max, const void* nativeptr_def);
protected:
  int     construct(int rows);
  void    addRow();
  bool    findMyPos(QAbstractSpinBox* wdg, int* row, int* column);
  int     findMyRower(QWidget* wdg);
  void    formChanged();
public:
  int     minCount() const { return m_rowsmin; }
  int     maxCount() const { return m_rowsmax; }
public:
  void    setPrecision(int column, QxPrecision pp);  // only for new
  void    applyProperty(QxCortagesProperties qpv);
public:
  void                setCortages(const BSCortages& s);
  void                addCortages(const BSCortages& s);
  void                clearCortages();
  const BSCortages&   cortages() const;
  bool                emptyOrMinimal() const;
protected slots:
  void    int_valueChanged(int);
  void    double_valueChanged(double);
  void    slt_append();
  void    slt_remove();
signals:
  void    localChanged(int);
  void    globalChanged();

//  template <typename T1, typename T2>
//  static QString  bswxcast_forward(const QPair<T1, T2>& v)
//  {
//    return QString("{ %1, %2 }").arg(v.first).arg(v.second);
//  }
  
//  template <typename T1, typename T2>
//  static void     bswxcast_backward(const QString& v, QPair<T1, T2>* presult)
//  {
//    QStringList qsl = v.split(",");
//    if (qsl.count() < 2)   return;
//    for (int s=0; s<2; s++)
//    {
//      int lf=0, rf=0;
//      for (int i=0; i<qsl[s].count(); i++, lf++)  if (qsl[s].at(i).isDigit()) break;
//      for (int j=0; j<qsl[s].count(); j++, rf++)  if (qsl[s].at(qsl[s].count() - 1 - j).isDigit()) break;
//      qsl[s] = qsl[s].mid(lf, qsl[s].count() - lf - rf);
//    }
//    presult->first  = bswxcast_sub<T1>(qsl[0]);
//    presult->second = bswxcast_sub<T2>(qsl[1]);
  //  }
};


#endif // BSWMULTI_H
