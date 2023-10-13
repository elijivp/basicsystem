#ifndef BSWPAIRS_H
#define BSWPAIRS_H

#include <QWidget>
#include <QList>
#include <QVariant>
class QBoxLayout;
class QPushButton;

struct QxPairsPrecision
{
  int       prec, sso;
  QxPairsPrecision(int p=0, int s=0): prec(p), sso(s) {}
};

struct QxPairsView
{
  struct button_t
  {
    int       tauid;
    char      title[64];
  } btn_add, btns_rm;
  struct spin_t
  {
    int       tauid;
    int       width_min, width_max;
  } spin_first, spin_second;
  int         lbl_tauid;
  QxPairsView(): btn_add {0, "+"}, btns_rm {0, "-"}, spin_first{0, 0, 0}, spin_second{0, 0, 0}, lbl_tauid(0) {}
  QxPairsView(int tauid_add, const char* title_add, int tauid_rms, const char* title_rms, int tauid_col1, int tauid_col2): 
                    btn_add {tauid_add }, btns_rm {tauid_rms}, spin_first{tauid_col1, 0, 0}, spin_second{tauid_col2, 0, 0}, lbl_tauid(0) 
    {
      strcpy(btn_add.title, title_add);
      strcpy(btns_rm.title, title_rms);
    }
  QxPairsView(int tauid_add, const char* title_add, int tauid_rms, const char* title_rms, int tauid_col1, int minwidth1, int tauid_col2, int minwidth2, int tauid_lbl=0): 
                    btn_add {tauid_add }, btns_rm {tauid_rms}, spin_first{tauid_col1, minwidth1, 0}, spin_second{tauid_col2, minwidth2, 0}, lbl_tauid(tauid_lbl) 
    {
      strcpy(btn_add.title, title_add);
      strcpy(btns_rm.title, title_rms);
    }
};

enum PAIRSMODE { PM_II, PM_IF, PM_FI, PM_FF };  // bit sequence

class QxPairsBase: public QWidget
{
  Q_OBJECT
protected:
  const int         m_mode;
  int               m_pairlimits[2];
  union
  {
    int     as_int[2];
    float   as_float[2];
  }                 m_ranges[2];
  
  QxPairsPrecision  m_pxps[2];
  QxPairsView       m_lview;
  QPushButton*      m_btnadd;
  QBoxLayout*       m_lay;
private:
  void  construct(int minpairs, int maxpairs);
protected:
  QxPairsBase(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent=nullptr);
  QxPairsBase(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent=nullptr);
  QxPairsBase(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent=nullptr);
  QxPairsBase(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv, QWidget* parent=nullptr);
protected:
  void    addUninitializedPair();
  int     findMyRow(QWidget* wdg);
public:
  int     minPairs() const { return m_pairlimits[0]; }
  int     maxPairs() const { return m_pairlimits[1]; }
public:
  void    setPrecisions(QxPairsPrecision pp1, QxPairsPrecision pp2);  // only for new
  void    applyProperty(QxPairsView qpv);
protected slots:
  void    int_valueChanged_column0(int);
  void    int_valueChanged_column1(int);
  void    double_valueChanged_column0(double);
  void    double_valueChanged_column1(double);
  void    slt_remove_pair();
  void    slt_append_pair();
signals:
  void    localChanged(int);
  void    globalChanged();
protected:
  virtual void  pairs_remove(int idx)=0;
  virtual void  pairs_append()=0;
  virtual void  pairs_change_first(int idx, int value)=0;
  virtual void  pairs_change_first(int idx, float value)=0;
  virtual void  pairs_change_second(int idx, int value)=0;
  virtual void  pairs_change_second(int idx, float value)=0;
};


class QxPairsLV: public QxPairsBase
{
  Q_OBJECT
  QList<QVariant>   m_pairs;
public:
  QxPairsLV(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
  QxPairsLV(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
  QxPairsLV(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
  QxPairsLV(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
public:
  const QList<QVariant>&  pairs() const { return m_pairs; }
  QList<QVariant>&        pairs() { return m_pairs; }
  void                    setPairs(const QList<QVariant>& pp, bool signalafter=true);
  void                    setPairs(unsigned int count, const void* nativeptr, bool signalafter=true);
protected:
  void    inner_updatePairs(bool remit);
protected:
  virtual void  pairs_remove(int idx);
  virtual void  pairs_append();
  virtual void  pairs_change_first(int idx, int value);
  virtual void  pairs_change_first(int idx, float value);
  virtual void  pairs_change_second(int idx, int value);
  virtual void  pairs_change_second(int idx, float value);
};

QVariant paircast_forward_lv(int, int);
QVariant paircast_forward_lv(int, float);
QVariant paircast_forward_lv(float, int);
QVariant paircast_forward_lv(float, float);
void paircast_backward_lv(const QVariant&, QPair<int, int>*);
void paircast_backward_lv(const QVariant&, QPair<int, float>*);
void paircast_backward_lv(const QVariant&, QPair<float, int>*);
void paircast_backward_lv(const QVariant&, QPair<float, float>*);


class QxPairsLS: public QxPairsBase
{
  Q_OBJECT
  struct spl_t
  {
    union
    {
      int     as_int;
      float   as_float;
    }         typed[2];
    QString   pstr[2];
  };
  QVector<spl_t>  m_spls;
  QStringList     m_pairs;
public:
  QxPairsLS(int min1, int max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
  QxPairsLS(int min1, int max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
  QxPairsLS(float min1, float max1, int min2, int max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
  QxPairsLS(float min1, float max1, float min2, float max2, int minpairs, int maxpairs, QxPairsView qpxv=QxPairsView(), QWidget* parent=nullptr);
public:
  const QStringList&      pairs() const { return m_pairs; }
  void                    setPairs(const QStringList& pp, bool signalafter=true);
  void                    setPairs(unsigned int count, const void* nativeptr, bool signalafter=true);
protected:
  void    inner_updatePairs(bool remit);
protected:
  virtual void  pairs_remove(int idx);
  virtual void  pairs_append();
  virtual void  pairs_change_first(int idx, int value);
  virtual void  pairs_change_first(int idx, float value);
  virtual void  pairs_change_second(int idx, int value);
  virtual void  pairs_change_second(int idx, float value);
};

QString paircast_forward_s(int, int);
QString paircast_forward_s(int, float);
QString paircast_forward_s(float, int);
QString paircast_forward_s(float, float);
void paircast_backward_s(QString&, QPair<int, int>*);
void paircast_backward_s(QString&, QPair<int, float>*);
void paircast_backward_s(QString&, QPair<float, int>*);
void paircast_backward_s(QString&, QPair<float, float>*);

#endif // BSWPAIRS_H
