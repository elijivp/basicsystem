#ifndef BSWSINGLES_H
#define BSWSINGLES_H

#include <QWidget>
#include <QList>
#include <QVariant>
class QBoxLayout;
class QPushButton;

struct QxSinglesPrecision
{
  int       prec, sso;
  QxSinglesPrecision(int p=0, int s=0): prec(p), sso(s) {}
};

struct QxSinglesView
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
  } spin;
  int         lbl_tauid;
  QxSinglesView(): btn_add {0, "+"}, btns_rm {0, "-"}, spin{0, 0, 0}, lbl_tauid(0) {}
  QxSinglesView(int tauid_add, const char* title_add, int tauid_rms, const char* title_rms, int tauid_col): 
                    btn_add {tauid_add }, btns_rm {tauid_rms}, spin{tauid_col, 0, 0}, lbl_tauid(0) 
    {
      strcpy(btn_add.title, title_add);
      strcpy(btns_rm.title, title_rms);
    }
  QxSinglesView(int tauid_add, const char* title_add, int tauid_rms, const char* title_rms, int tauid_col, int minwidth, int tauid_lbl=0): 
                    btn_add {tauid_add }, btns_rm {tauid_rms}, spin{tauid_col, minwidth, 0}, lbl_tauid(tauid_lbl) 
    {
      strcpy(btn_add.title, title_add);
      strcpy(btns_rm.title, title_rms);
    }
};

enum SINGLESMODE { SM_I, SM_F };  // bit sequence

class QxSinglesBase: public QWidget
{
  Q_OBJECT
protected:
  const int         m_mode;
  int               m_singlelimits[2];
  union
  {
    int     as_int[2];
    float   as_float[2];
  }                 m_ranges;
  
  QxSinglesPrecision  m_pxps;
  QxSinglesView       m_lview;
  QPushButton*        m_btnadd;
  QBoxLayout*         m_lay;
private:
  void  construct(int minsingles, int maxsingles);
protected:
  QxSinglesBase(int min, int max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent=nullptr);
  QxSinglesBase(float min, float max, int minsingles, int maxsingles, QxSinglesView qpxv, QWidget* parent=nullptr);
protected:
  void    addUninitialized();
  int     findMyRow(QWidget* wdg);
public:
  int     minSingles() const { return m_singlelimits[0]; }
  int     maxSingles() const { return m_singlelimits[1]; }
public:
  void    setPrecision(QxSinglesPrecision pp);  // only for new
  void    applyProperty(QxSinglesView qpv);
protected slots:
  void    int_valueChanged(int);
  void    double_valueChanged(double);
  void    slt_remove_single();
  void    slt_append_single();
signals:
  void    localChanged(int);
  void    globalChanged();
protected:
  virtual void  singles_remove(int idx)=0;
  virtual void  singles_append()=0;
  virtual void  singles_change(int idx, int value)=0;
  virtual void  singles_change(int idx, float value)=0;
};


class QxSinglesLV: public QxSinglesBase
{
  Q_OBJECT
  QList<QVariant>   m_singles;
public:
  QxSinglesLV(int min, int max, int minsingles, int maxsingles, QxSinglesView qpxv=QxSinglesView(), QWidget* parent=nullptr);
  QxSinglesLV(float min, float max, int minsingles, int maxsingles, QxSinglesView qpxv=QxSinglesView(), QWidget* parent=nullptr);
public:
  const QList<QVariant>&  singles() const { return m_singles; }
  QList<QVariant>&        singles() { return m_singles; }
  void                    setSingles(const QList<QVariant>& pp, bool signalafter=true);
  void                    setSingles(unsigned int count, const void* nativeptr, bool signalafter=true);
protected:
  void    inner_updateSingles(bool remit);
protected:
  virtual void  singles_remove(int idx);
  virtual void  singles_append();
  virtual void  singles_change(int idx, int value);
  virtual void  singles_change(int idx, float value);
};

QVariant singlecast_forward_lv(int);
QVariant singlecast_forward_lv(float);
void singlecast_backward_lv(const QVariant&, int*);
void singlecast_backward_lv(const QVariant&, float*);


class QxSinglesLS: public QxSinglesBase
{
  Q_OBJECT
  struct spl_t
  {
    union
    {
      int     as_int;
      float   as_float;
    }         typed;
    QString   pstr;
  };
  QVector<spl_t>  m_spls;
  QStringList     m_singles;
public:
  QxSinglesLS(int min, int max, int minsingles, int maxsingles, QxSinglesView qpxv=QxSinglesView(), QWidget* parent=nullptr);
  QxSinglesLS(float min, float max, int minsingles, int maxsingles, QxSinglesView qpxv=QxSinglesView(), QWidget* parent=nullptr);
public:
  const QStringList&      singles() const { return m_singles; }
  void                    setSingles(const QStringList& pp, bool signalafter=true);
  void                    setSingles(unsigned int count, const void* nativeptr, bool signalafter=true);
protected:
  void    inner_updateSingles(bool remit);
protected:
  virtual void  singles_remove(int idx);
  virtual void  singles_append();
  virtual void  singles_change(int idx, int value);
  virtual void  singles_change(int idx, float value);
};

QString singlecast_forward_s(int);
QString singlecast_forward_s(float);
void singlecast_backward_s(QString&, int*);
void singlecast_backward_s(QString&, float*);

#endif // BSWSINGLES_H
