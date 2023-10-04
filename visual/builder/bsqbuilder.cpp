#include "bsqbuilder.h"

#include <QHash>
#include <QPair>

// elements
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QSlider>
#include <QRadioButton>
#include <QButtonGroup>
#include <QComboBox>
#include <QListWidget>
#include <QTabBar>
#include <QTabWidget>
#include <QSplitter>
#include <QFile>

#include <QVariant>
#include <QValidator>
#include <QSettings>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <stdarg.h>

#include "bswsingles.h"
#include "bswpairs.h"

#define REG_PAIR(metaname, type_1, type_2) \
    using metaname=QPair<type_1,type_2>; \
    Q_DECLARE_METATYPE(metaname); \
    QDataStream& operator<<(QDataStream& out, const metaname& v){ out<<v.first<<v.second; return out; } \
    QDataStream& operator>>(QDataStream& in, metaname& v){  in >> v.first;  in >> v.second; return in; }


REG_PAIR(p_ii_t, int, int)
REG_PAIR(p_if_t, int, float)
REG_PAIR(p_fi_t, float, int)
REG_PAIR(p_ff_t, float, float)

//#include <QDebug>

#ifndef BHBKEY_OWNPACK
/// int
template <> int       bhbkey_pack<int>(const int& key){ return key; }
template <> int       bhbkey_unpack<int>(const QString& str){ return str.toInt(); }
template <> int       bhbkey_emptyvalue<int>()
{      
#ifdef BHBKEY_EMPTY
  return  BHBKEY_EMPTY;
#else
  return -1;
#endif
}
template <> int       bhbkey_fromproperty(const QVariant& var){ return var.toInt(); }

// QString
//template <> QString   bhbkey_pack<QString>(const QString& key){ return key; }
template <> QString   bhbkey_pack<QString>(const QString& key){ return key; }
template <> QString   bhbkey_unpack<QString>(const QString& str){ return str; }
template <> QString   bhbkey_emptyvalue<QString>(){ return ""; }
template <> QString   bhbkey_fromproperty(const QVariant& var){ return var.toString(); }
#endif


typedef void  (*qstr2qvar_fn)(const QString& src, QVariant* dst);
union bhbdataex_t
{
  int           additiv;
  qstr2qvar_fn  cvtFunc;
  int           limit;
};

typedef void  (*updateptr_fn)(const QVariant& src, void* dst);
typedef void  (*updatewdg_fn)(const QVariant& from, const bhbdataex_t&, QObject* result);
typedef void  (*updatevar_fn)(const void* src, QVariant* dst);

struct bhbelem_t
{
  QString             writedesc;
  
  /// act_ fields sets by connectActions
  int                 act_conseqidx;
  int                 act_remit;
  int                 act_remidx;
  
  /// 0 - no, 1 - yes, 2 - only yes (example: click buttons)
  enum  { BANNED_BY_NOWIDGET=0x1, BANNED_MANUAL=0x2 }; // ign_true in use as bitmask
  int                 serialize_banned;
  
  QVariant            data;
  bhbdataex_t         dataex;
  
  updatewdg_fn        restoration_func;       // can be null
  QObject*            restoration_widget;     // can be null
  bool                restoration_locked;
  
  updateptr_fn        ptrupdater_func;
  void*               ptrupdater_address;
};

Q_DECLARE_TYPEINFO(bhbelem_t, Q_MOVABLE_TYPE);



template <typename T>   class BSBcaster
{
public:  
  typedef T       variant_type;
  static  T       cast(const T& value){ return value;  }
};
template <>             class BSBcaster<float>
{
public:    
  typedef double  variant_type;
  static  double  cast(const float& value){ return (double)value;  }
};


template <class T>                     void  fillptr_fn(const QVariant& src, void* dst);


#define FILLPTR_FN(type, Type)  template <>   void  fillptr_fn<type>(const QVariant& src, void* dst){  *(type*)dst = src.to##Type(); }
template <>   void  fillptr_fn<char*>(const QVariant& src, void* dst){  strcpy((char*)dst, src.toByteArray().data()); }

FILLPTR_FN(int, Int)
FILLPTR_FN(unsigned, UInt)
FILLPTR_FN(short, Int)
FILLPTR_FN(unsigned short, UInt)
FILLPTR_FN(float, Float)   FILLPTR_FN(double, Double)
FILLPTR_FN(bool, Bool)
FILLPTR_FN(QString, String)
FILLPTR_FN(QStringList, StringList)
FILLPTR_FN(QByteArray, ByteArray)

FILLPTR_FN(QLine, Line)
FILLPTR_FN(QRect, Rect)
FILLPTR_FN(QPoint, Point)
FILLPTR_FN(QSize, Size)


#define FILLPTR_QVS_FN(type)              template <class T>  void  fillvar_lv_fn(const void* src, QVariant* dst); \
                                          template <>    void fillvar_lv_fn<QVector<type>>(const void* src, QVariant* dst) \
                                          { \
                                            const QVector<type>* casted_src = (const QVector<type>*)src; \
                                            int count = casted_src->count(); \
                                            QList<QVariant> list; \
                                            list.reserve(count); \
                                            for (int i=0; i<count; i++) \
                                              list.push_back(singlecast_forward_lv((*casted_src)[i])); \
                                            dst->setValue(list); \
                                          } \
                                          template <class T>  void  fillptr_lv_fn(const QVariant& src, void* dst); \
                                          template <>  void  fillptr_lv_fn<QVector<type>>(const QVariant& src, void* dst) \
                                          { \
                                            QList<QVariant> list = src.toList(); \
                                            int count = list.count(); \
                                            QVector<type>* casted_dst = (QVector<type>*)dst; \
                                            casted_dst->resize(count); \
                                            for (int i=0; i<count; i++) \
                                              singlecast_backward_lv(list[i], &(*casted_dst)[i]); \
                                          } \
                                          template <class T>  void  fillvar_ls_fn(const void* src, QVariant* dst); \
                                          template <>    void fillvar_ls_fn<QVector<type>>(const void* src, QVariant* dst) \
                                          { \
                                            const QVector<type>* casted_src = (const QVector<type>*)src; \
                                            int count = casted_src->count(); \
                                            QStringList list; \
                                            list.reserve(count); \
                                            for (int i=0; i<count; i++) \
                                              list.push_back(singlecast_forward_s((*casted_src)[i])); \
                                            dst->setValue(list); \
                                          } \
                                          template <class T>  void  fillptr_ls_fn(const QVariant& src, void* dst); \
                                          template <>  void  fillptr_ls_fn<QVector<type>>(const QVariant& src, void* dst) \
                                          { \
                                            QStringList list = src.toStringList(); \
                                            int count = list.count(); \
                                            QVector<type>* casted_dst = (QVector<type>*)dst; \
                                            casted_dst->resize(count); \
                                            for (int i=0; i<count; i++) \
                                              singlecast_backward_s(list[i], &(*casted_dst)[i]);  \
                                          } \

FILLPTR_QVS_FN(int)
FILLPTR_QVS_FN(float)




#define FILLPTR_QVP_FN(type_1, type_2)    template <class T>  void  fillvar_lv_fn(const void* src, QVariant* dst); \
                                          template <>    void fillvar_lv_fn<QVector<QPair<type_1, type_2>>>(const void* src, QVariant* dst) \
                                          { \
                                            const QVector<QPair<type_1, type_2>>* casted_src = (const QVector<QPair<type_1, type_2>>*)src; \
                                            int count = casted_src->count(); \
                                            QList<QVariant> list; \
                                            list.reserve(count); \
                                            for (int i=0; i<count; i++) \
                                              list.push_back(paircast_forward_lv((*casted_src)[i].first, (*casted_src)[i].second)); \
                                            dst->setValue(list); \
                                          } \
                                          template <class T>  void  fillptr_lv_fn(const QVariant& src, void* dst); \
                                          template <>  void  fillptr_lv_fn<QVector<QPair<type_1, type_2>>>(const QVariant& src, void* dst) \
                                          { \
                                            QList<QVariant> list = src.toList(); \
                                            int count = list.count(); \
                                            QVector<QPair<type_1, type_2>>* casted_dst = (QVector<QPair<type_1, type_2>>*)dst; \
                                            casted_dst->resize(count); \
                                            for (int i=0; i<count; i++) \
                                              paircast_backward_lv(list[i], &(*casted_dst)[i]); \
                                          } \
                                          template <class T>  void  fillvar_ls_fn(const void* src, QVariant* dst); \
                                          template <>    void fillvar_ls_fn<QVector<QPair<type_1, type_2>>>(const void* src, QVariant* dst) \
                                          { \
                                            const QVector<QPair<type_1, type_2>>* casted_src = (const QVector<QPair<type_1, type_2>>*)src; \
                                            int count = casted_src->count(); \
                                            QStringList list; \
                                            list.reserve(count); \
                                            for (int i=0; i<count; i++) \
                                              list.push_back(paircast_forward_s((*casted_src)[i].first, (*casted_src)[i].second)); \
                                            dst->setValue(list); \
                                          } \
                                          template <class T>  void  fillptr_ls_fn(const QVariant& src, void* dst); \
                                          template <>  void  fillptr_ls_fn<QVector<QPair<type_1, type_2>>>(const QVariant& src, void* dst) \
                                          { \
                                            QStringList list = src.toStringList(); \
                                            int count = list.count(); \
                                            QVector<QPair<type_1, type_2>>* casted_dst = (QVector<QPair<type_1, type_2>>*)dst; \
                                            casted_dst->resize(count); \
                                            for (int i=0; i<count; i++) \
                                              paircast_backward_s(list[i], &(*casted_dst)[i]);  \
                                          } \

FILLPTR_QVP_FN(int,int)
FILLPTR_QVP_FN(int,float)
FILLPTR_QVP_FN(float,int)
FILLPTR_QVP_FN(float,float)


template <class T>      void   qstr2qvar(const QString& src, QVariant* dst);
template <class T>      void   updatewdg_edit(const QVariant& src, const bhbdataex_t&, QObject* dst){  ((QLineEdit*)dst)->setText(src.toString()); }
#define TEXT2VAR_FN(type, Type) \
          template <>   void  qstr2qvar<type>(const QString& src, QVariant* dst){  dst->setValue(src.to##Type());  } \
          template <>   void  updatewdg_edit<type>(const QVariant& from, const bhbdataex_t&, QObject* result){ ((QLineEdit*)result)->setText(QString::number(from.to##Type())); }
TEXT2VAR_FN(int, Int)
TEXT2VAR_FN(unsigned, UInt)
TEXT2VAR_FN(short, Int)
TEXT2VAR_FN(unsigned short, UInt)
TEXT2VAR_FN(float, Float) //TEXT2VAR_FN(Bool)
TEXT2VAR_FN(double, Double) //TEXT2VAR_FN(Bool)

template <>   void    qstr2qvar<QString>(const QString& src, QVariant* dst){  dst->setValue(src);  }

struct hexfake_t{  int value; };
template <>   void  qstr2qvar<hexfake_t>(const QString& src, QVariant* dst){  bool good; unsigned int result = src.toUInt(&good, 16); if (good) dst->setValue(result); }

template <>   void  updatewdg_edit<hexfake_t>(const QVariant& from, const bhbdataex_t&, QObject* result)
{
  ((QLineEdit*)result)->setText(QString("%1X").arg(from.toInt(), 8, 16, QChar('0')));
}

template <>   void  qstr2qvar<char*>(const QString& src, QVariant* dst){  dst->setValue(src.toUtf8()); }

template <>   void  updatewdg_edit<char*>(const QVariant& from, const bhbdataex_t&, QObject* result)
{
  ((QLineEdit*)result)->setText(from.toByteArray().data());
}


static void updatewdg_abchecked_bool(const QVariant& from, const bhbdataex_t&, QObject* result)
{ 
  ((QAbstractButton*)result)->setChecked(from.toBool());
}
static void updatewdg_abchecked_int(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  ((QAbstractButton*)result)->setChecked(from.toInt() - dex.additiv);
}
static void updatewdg_btngroup(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  int idchecked = from.toInt() - dex.additiv;
  if (idchecked != ((QButtonGroup*)result)->checkedId())
  {
//    ((QButtonGroup*)result)->button(idchecked)->setChecked(true);
    ((QButtonGroup*)result)->button(idchecked)->click();
  }
}
static void updatewdg_spinbox(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  ((QSpinBox*)result)->setValue(from.toInt() - dex.additiv);
}
static void updatewdg_doublespinbox(const QVariant& from, const bhbdataex_t& /*dex*/, QObject* result)
{
  ((QDoubleSpinBox*)result)->setValue(from.toDouble());
}
static void updatewdg_combobox(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  int id = from.toInt() - dex.additiv;
  if (id != ((QComboBox*)result)->currentIndex())
    ((QComboBox*)result)->setCurrentIndex(id);
}
static void updatewdg_tabbar(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  int id = from.toInt() - dex.additiv;
  if (id != ((QTabBar*)result)->currentIndex())
    ((QTabBar*)result)->setCurrentIndex(id);
}
static void updatewdg_tabwidget(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  int id = from.toInt() - dex.additiv;
//  if (id != ((QTabWidget*)result)->currentIndex())
  ((QTabWidget*)result)->setCurrentIndex(id);
}
static void updatewdg_slider_int(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
  int id = from.toInt() - dex.additiv;
    ((QAbstractSlider*)result)->setValue(id);
}
static void updatewdg_slider_float(const QVariant& from, const bhbdataex_t& dex, QObject* result)
{
//  int id = puod->c_rmin + int(from.toFloat()*(puod->c_rmax - puod->c_rmin));
  int id = int(from.toFloat()*(dex.additiv));
  ((QAbstractSlider*)result)->setValue(id);
}
static void updatewdg_splitter(const QVariant& from, const bhbdataex_t& /*dex*/, QObject* result)
{
  QLine line = from.toLine();
  QList<int> slist = { line.x1(), line.y1(), line.x2(), line.y2() };
  ((QSplitter*)result)->setSizes(slist);
}

static void updatewdg_pairs_lv(const QVariant& from, const bhbdataex_t& /*dex*/, QObject* result)
{
  ((QxPairsLV*)result)->setPairs(from.toList());
}
static void updatewdg_pairs_s(const QVariant& from, const bhbdataex_t& /*dex*/, QObject* result)
{
  ((QxPairsLS*)result)->setPairs(from.toStringList());
}

#include <QDebug>

#define FLAGFALSE(flag)  ((flag) == 0)

class BSBuilderPrivate
{
public:
  BSBuilder*                  pbsb;
  QHash<bhbkey_t, bhbelem_t>  srswImage;
  typedef QList<bhbkey_t>     bhblist_t;
  QString                     strSectionPrefix;
  QString                     strInitialSectionPref;
  QStringList                 strCachedSectionPrefs;
public:
  QSettings*                  fileSets;
  int                         setsMode;
  BSBuilder::BS_WRITEMODE     setsModeWrite;
  bool                        setsDirectWrite;
public:
  int                   counterConseq;
  int                   sectionIndexCurrent;
  enum  { SMS_UNDEFINED=-2, SMS_BEFORE=-1 };
  
  enum  { CA_CLICK, CA_CHECKBOOL, CA_CHECKINT };
public:
  QIntValidator         validatorInt, validatorUInt;
  QDoubleValidator      validatorDouble, validatorUDouble;
public:
//  QSignalMapper         mapperEvent;
//  QObject* parent;
  BSBuilderPrivate(BSBuilder* father, QObject *): pbsb(father), fileSets(NULL), 
    counterConseq(0), sectionIndexCurrent(0)
  {
    QLocale locale(QLocale::C);
    locale.setNumberOptions(QLocale::RejectGroupSeparator);
    validatorDouble.setLocale(locale);
    validatorUDouble.setLocale(locale);
    
    validatorUDouble.setBottom(0.0);
    validatorUInt.setBottom(0);
  }
protected:
  QIntValidator&  castValidator(unsigned int){  return validatorUInt; }
  QIntValidator&  castValidator(int){  return validatorInt; }
  QIntValidator&  castValidator(unsigned short){  return validatorUInt; }
  QIntValidator&  castValidator(short){  return validatorInt; }
public:
  template <class T>
  void    connectHash(const bhbkey_t &key, T* value, T* valueRemote, bool dropToDefault, bool ptrIsLocal);
  template <class T>
  void    connectHash(const bhbkey_t &key, T* value, T* valueRemote, const T& vdiapMin, const T& vdiapMax, bool dropToDefault, bool ptrIsLocal);
  template <class T>
  void    connectHashQxList(const bhbkey_t &key, T* value, T* valueRemote, 
                              updatevar_fn upvar_fn, updateptr_fn upptr_fn, bool dropToDefault, bool ptrIsLocal);
  
  void    connectHashString(const bhbkey_t &key, char* value, char* valueRemote, int maxlen, bool dropToDefault, bool ptrIsLocal);
  template <class T>
  void    manupHash(const bhbkey_t &key, const T& valueDef, T* valueWatch, bool ptrIsLocal);
  template <class T>
  T       watchHash(const bhbkey_t &key, const T& valueDef);
  
  void    connectActionsZero(const bhbkey_t &key);
  
  template <class T>
  void    connectActions(const bhbkey_t &key, int bs_action, QLineEdit* result, int group);
  
  void    connectActions(const bhbkey_t &key, int bs_action, QAbstractButton* result, int btnspecs, int group, int additiv=0);
  void    connectActions(const bhbkey_t &key, int bs_action, QSpinBox* result, int group);
  void    connectActions(const bhbkey_t &key, int bs_action, QDoubleSpinBox* result, int group);
  void    connectActions(const bhbkey_t &key, int bs_action, QButtonGroup* result, int group, int additiv, bool uncheckable);
  void    connectActions(const bhbkey_t &key, int bs_action, QAbstractSlider* result, int group, bool slider_int, int additiv);
  void    connectActions(const bhbkey_t &key, int bs_action, QComboBox* result, int group, int additiv=0);
  void    connectActions(const bhbkey_t &key, int bs_action, QTabBar* result, int group, int additiv=0);
  void    connectActions(const bhbkey_t &key, int bs_action, QTabWidget* result, int group, int additiv=0);
  void    connectActions(const bhbkey_t &key, int bs_action, QSplitter* result, int splitcount=0);
  
  void    connectActions(const bhbkey_t &key, int bs_action, QxSinglesLV* result, int group);
  void    connectActions(const bhbkey_t &key, int bs_action, QxSinglesLS* result, int group);
  void    connectActions(const bhbkey_t &key, int bs_action, QxPairsLV* result, int group);
  void    connectActions(const bhbkey_t &key, int bs_action, QxPairsLS* result, int group);
public:
  void    serialize(const bhbelem_t& bhb)
  {
    if (fileSets && !bhb.serialize_banned)
      fileSets->setValue(strCachedSectionPrefs[sectionIndexCurrent] + bhb.writedesc, bhb.data);
  }
  void    reserializeCurrentSection()
  {
//    qDebug()<<"RCS";
    bhblist_t   bhblist(srswImage.keys());
    for (bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
    {
      if (*iter == bhbkey_emptyvalue<bhbkey_t>())
        continue;
      bhbelem_t& elem = srswImage[*iter];
//      qDebug()<<*iter;
      if (!elem.serialize_banned)
        fileSets->setValue(strCachedSectionPrefs[sectionIndexCurrent] + elem.writedesc, elem.data);
    }
    fileSets->sync();
  }
public:  
  QAbstractButton* addButton(const bhbkey_t& key, const QString &text, int bs_action, int sigidx, QAbstractButton *result, bool applysets);
  
  template <class BTN>
  QAbstractButton* addCheckerBool(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets);
  template <class T, class BTN>
  QAbstractButton* addCheckerIntegral(const bhbkey_t& key, int startsfrom, const QString &text, T value, T* pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets);
  
  template <class T>
  QSpinBox*       addSpinBoxIntegral(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QSpinBox *result, bool applysets, const T& range_min, const T& range_max);
  template <class T>
  QDoubleSpinBox* addSpinBoxFloating(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets, const T& range_min, const T& range_max, int precision, int singlesteporder);
  
  QLineEdit* addEditText(const bhbkey_t& key, QString value, QString* pvalue, int bs_action, int sigidx, QLineEdit* result);
  QLineEdit* addEditTextIP(const bhbkey_t& key, QString value, QString* pvalue, int bs_action, int sigidx, QLineEdit* result);
  QLineEdit* addEditTextHex(const bhbkey_t& key, int value, int *pvalue, int bs_action, int sigidx, QLineEdit* result, bool applysets);
  QLineEdit* addEditText(const bhbkey_t& key, const char* value, char* pvalue, int maxlen, int bs_action, int sigidx, QLineEdit* result);
  
  template <class T>
  QLineEdit* addEditFloating(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets, bool POSITIVE);
  template <class T>
  QLineEdit* addEditIntegral(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets);
  
  template <class T>
  QAbstractSlider* addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets);
  template <class T>
  QAbstractSlider* addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int precision, int bs_action, int sigidx, QAbstractSlider* result, bool applysets);
  
  
  template <class T>
  QComboBox* addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, T value, T *pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets);
  template <class T>
  QComboBox* addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets);
  template <class T>
  QComboBox* addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, T value, T* pvalue, int bs_action, int sigidx);
  
  QButtonGroup* addRadioGroup(const bhbkey_t& key, int startsfrom, int value, int* pvalue, int bs_action, int sigidx, int count, ...);
  
  template <class T>
  QButtonGroup* addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T *pvalue, int bs_action, int sigidx);
  template <class T>
  QButtonGroup* addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx);
  template <class T>
  QButtonGroup* addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result);
  template <class T>
  QButtonGroup* addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result);
  template <class T>
  QButtonGroup* addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result);
  template <class T>
  QButtonGroup* addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result);
  
  
  template <typename T, class R>
  R* addSingles(const bhbkey_t& key, int maxcount, T min, T max, 
                                QVector<T>* pvalue, int bs_action, int sigidx, R *result, QxSinglesPrecision pps);
  template <typename T, class R>
  R* addSingles(const bhbkey_t& key, int mincount, int maxcount, T min, T max, 
                                QVector<T> value, QVector<T>* pvalue, int bs_action, int sigidx, R *result, QxSinglesPrecision pps);
  
  template <typename T1, typename T2, class R>
  R* addPairs(const bhbkey_t& key, int maxcount, T1 min1, T1 max1, T2 min2, T2 max2, 
                                QVector<QPair<T1, T2>>* pvalue, int bs_action, int sigidx, R *result, QxPairsPrecision pps1, QxPairsPrecision pps2);
  template <typename T1, typename T2, class R>
  R* addPairs(const bhbkey_t& key, int mincount, int maxcount, T1 min1, T1 max1, T2 min2, T2 max2, 
                                QVector<QPair<T1, T2>> value, QVector<QPair<T1, T2>>* pvalue, int bs_action, int sigidx, R *result, 
                                                                                                      QxPairsPrecision pps1, QxPairsPrecision pps2);
};



BSBuilder::BSBuilder(QObject *parent) : QObject(parent)
{
  pImpl = new BSBuilderPrivate(this, parent);
  pImpl->setsModeWrite = WRITE_OFF;
}

BSBuilder::~BSBuilder()
{
  delete pImpl;
}

bool BSBuilder::setSettingsNoLoad(QString fname, QString prefix, QString firstGroup, BS_WRITEMODE writemode, bool directwrite)
{
  if (fname.isEmpty())
    return false;
  return setSettingsNoLoad(new QSettings(fname, QSettings::IniFormat), prefix, firstGroup, writemode, directwrite);
}

bool BSBuilder::setSettings(QString fname, QString prefix, QString firstGroup, BS_WRITEMODE writemode, int section_to_read, bool directwrite)
{
  if (fname.isEmpty())
    return false;
  return setSettings(new QSettings(fname, QSettings::IniFormat), prefix, firstGroup, writemode, section_to_read, directwrite);
}

bool BSBuilder::setSettingsNoLoad(QSettings *psets, QString prefix, QString firstGroup, BS_WRITEMODE writemode, bool directwrite)
{
  if (psets == nullptr)
    return false;
  if (psets->isWritable() == false)
    return false;
  pImpl->fileSets = psets;
  if (psets->parent() == nullptr)
    psets->setParent(this);
  pImpl->setsModeWrite = writemode;
  pImpl->setsDirectWrite = directwrite;
  pImpl->strSectionPrefix = prefix;
  
  pImpl->strInitialSectionPref = pImpl->strSectionPrefix == "" && firstGroup == ""? "initial/" : 
                                          pImpl->strSectionPrefix + firstGroup + "/";
  
  pImpl->sectionIndexCurrent = 0;
  settingsSectionsReview();
//  qDebug()<<pImpl->strCachedSectionPrefs;
  if (pImpl->strCachedSectionPrefs.isEmpty())
  {
    pImpl->strCachedSectionPrefs.append(pImpl->strInitialSectionPref);
//    if (directwrite)
//      pImpl->reserializeCurrentSection();
  }
  return true;
}

bool BSBuilder::setSettings(QSettings *psets, QString prefix, QString firstGroup, BS_WRITEMODE writemode, int section_to_read, bool directwrite)
{
  if (setSettingsNoLoad(psets, prefix, firstGroup, writemode, directwrite) == false)
    return false;
  if (pImpl->strCachedSectionPrefs.isEmpty() == false)
  {
    if (section_to_read == READ_LAST)
      settingsLoadLast();
    else if (section_to_read >= 0 && section_to_read < pImpl->strCachedSectionPrefs.count())
      settingsLoad(section_to_read);
  }
  return true;
}

//bool BSBuilder::setSettings(const BSBuilder* cpy, bool autoread, BS_WRITEMODE sm, bool directwrite)
//{
//  if (cpy == nullptr)
//    return false;
//  if (cpy->pImpl->fileSets == nullptr)
//    return false;
//  pImpl->fileSets = cpy->pImpl->fileSets;
//  pImpl->setsModeWrite = sm;
//  pImpl->setsDirectWrite = directwrite;
//  pImpl->strSectionPrefix = cpy->pImpl->strSectionPrefix;
//  pImpl->sectionIndexCurrent = cpy->pImpl->sectionIndexCurrent;
//  pImpl->sectionMaxStored = cpy->pImpl->sectionMaxStored;
//  pImpl->strCachedSectionPrefs.append(cpy->pImpl->strCachedSectionPrefs[0]);
// asdasdv settingsSectionsReview();
//  if (autoread) settingsLoad();
//  return true;
//}

QSettings* BSBuilder::detachSettings()
{
  QSettings* result = pImpl->fileSets;
  if (pImpl->fileSets != nullptr)
  {
    pImpl->fileSets->sync();
    pImpl->fileSets = nullptr;
  }
  return result;
}

bool BSBuilder::settingsWStore()
{
  if (pImpl->fileSets == NULL || pImpl->setsModeWrite == WRITE_OFF)
    return false;
  pImpl->reserializeCurrentSection();
  return true;
}

bool BSBuilder::settingsWStoreNew(QString groupname)
{
  if (pImpl->fileSets == NULL || pImpl->setsModeWrite == WRITE_OFF)
    return false;
  
  pImpl->reserializeCurrentSection();
  int indexof = settingsSectionIndex(groupname);
  if (indexof != -1)
  {
    settingsLoad(indexof);
    return true;
  }
  pImpl->strCachedSectionPrefs.append(pImpl->strSectionPrefix + groupname + "/");
  pImpl->sectionIndexCurrent = pImpl->strCachedSectionPrefs.count()-1;
  pImpl->reserializeCurrentSection();
  return true;
}

int BSBuilder::settingsRemove(QString groupname)
{
  return settingsRemove(settingsSectionIndex(groupname));
}

int BSBuilder::settingsRemove(int section_index)
{
  if (pImpl->fileSets == NULL)
    return -1;
  int scount = settingsSectionsCount();
  if (scount <= 1)
    return -1;
  if (section_index < 0 || section_index >= scount)
    return -1;
  
  pImpl->fileSets->sync();
  QStringList childKeys;
  QVariantList childValues;
  
  pImpl->fileSets->beginGroup(pImpl->strCachedSectionPrefs[section_index]);
  pImpl->fileSets->remove("");
  pImpl->fileSets->endGroup();
  //pImpl->fileSets->sync();
  pImpl->strCachedSectionPrefs.removeAt(section_index);
  
//    {
//      QFile f(pImpl->fileSets->fileName());
//      if (f.open(QFile::ReadWrite))
//      {
//        char line[2048];
//        const int maxs = sizeof(line);
//        while (true)
//        {
//          int readed = f.read(line, maxs);
//          if (readed < maxs)
//            break;
//        }
//      }
//    }
  
  if (section_index > pImpl->sectionIndexCurrent)
    ;
  else
  {
    pImpl->sectionIndexCurrent -= 1;
    if (pImpl->sectionIndexCurrent < 0)
      pImpl->sectionIndexCurrent = 0;
    settingsLoad(pImpl->sectionIndexCurrent, true);
  }
  return pImpl->sectionIndexCurrent;
}

/// CONTRACT:
/// -1 if filesets not specified
/// else result is >= 0
int BSBuilder::settingsSectionsCount() const
{
  if (pImpl->fileSets == NULL)
    return -1;
  
  return pImpl->strCachedSectionPrefs.count();

//  if (pImpl->sectionIndexStoredMax == BSBuilderPrivate::SMS_UNDEFINED)
//  {
//    QStringList qsl = pImpl->fileSets->childGroups();
//    int maxvalue = -1;
//    QString first = pImpl->strCachedSectionPrefs.front();
//    pImpl->strCachedSectionPrefs.clear();
//    for (QStringList::iterator iter=qsl.begin(); iter != qsl.end(); ++iter)
//      if (iter->startsWith(pImpl->strSectionPrefix))
//      {
//        pImpl->strCachedSectionPrefs.append(*iter + "/");
//        maxvalue++;
//      }
//    if (maxvalue == -1)
//    {
//      pImpl->strCachedSectionPrefs.append(first);
//      pImpl->sectionIndexCurrent = 0;
//      pImpl->sectionIndexStoredMax = BSBuilderPrivate::SMS_BEFORE;
//    }
//    else
//    {
//      pImpl->sectionIndexCurrent = maxvalue;
//      pImpl->sectionIndexStoredMax = maxvalue;
//    }
//  }
//  return pImpl->sectionIndexStoredMax + 1; // for SMS_BEFORE this cause -1+1= 0
}

int BSBuilder::settingsSectionCurrent() const
{
  if (pImpl->fileSets == NULL)
    return -1;
  return pImpl->sectionIndexCurrent;
}

const QString&    BSBuilder::settingsSectionPrefix() const
{
  return pImpl->strSectionPrefix;
}

void BSBuilder::settingsSectionsReview()
{
  if (pImpl->fileSets == NULL)
    return;

  QStringList qsl = pImpl->fileSets->childGroups();
  //QString first = pImpl->strCachedSectionPrefs.front();
  pImpl->strCachedSectionPrefs.clear();
  //pImpl->strCachedSectionPrefs.append(first);
  for (QStringList::iterator iter=qsl.begin(); iter != qsl.end(); ++iter)
    if (iter->startsWith(pImpl->strSectionPrefix))
      pImpl->strCachedSectionPrefs.append(*iter + "/");
}

QStringList BSBuilder::settingsSectionsNames()
{
  QStringList result;
  if (settingsSectionsCount() >= 0)
  {
    int split = pImpl->strSectionPrefix.length();
    for (QStringList::const_iterator iter=pImpl->strCachedSectionPrefs.begin(); iter != pImpl->strCachedSectionPrefs.end(); ++iter)
    {
      int curlength = iter->length();
      result.append(iter->mid(split, curlength - split - 1));
    }
  }
  return result;
}

int BSBuilder::settingsSectionIndex(QString groupname)
{
  if (pImpl->fileSets != NULL && groupname.length() != 0)
    return pImpl->strCachedSectionPrefs.indexOf(pImpl->strSectionPrefix + groupname + "/");
  return -1;
}

bool BSBuilder::settingsLoadLast(bool restorewdgs)
{
  int count = settingsSectionsCount();
  return settingsLoad(count-1, restorewdgs);
}

bool BSBuilder::settingsLoad(QString groupname, bool restorewdgs)
{
  return settingsLoad(settingsSectionIndex(groupname), restorewdgs);
}

//bool BSBuilder::settingsLoad(QString groupname, bool restorewdgs)
//{
//  int scount = settingsSectionsCount();
//  if (scount > 0)
//  {
//    int split = pImpl->strSectionPrefix.length();
////    for (QStringList::const_iterator iter=pImpl->strCachedSectionPrefs.begin(); iter != pImpl->strCachedSectionPrefs.end(); ++iter)
//    for (int i=0; i<scount; i++)
//    {
//      const QString& str = pImpl->strCachedSectionPrefs[i];
//      int curlength = str.length();
//      if (str.mid(split, curlength - split - 1) == groupname)
//        return settingsLoad(i, restorewdgs);
//    }
//  }
//  return false;
//}



bool BSBuilder::settingsLoad(int section_index, bool restorewdgs)
{
  if (pImpl->fileSets == NULL)
    return false;
  int scount = settingsSectionsCount();
  if (section_index < 0 || scount == 0 || section_index >= scount)
    return false;
  
  pImpl->fileSets->sync();
  
  pImpl->sectionIndexCurrent = section_index;
  
  QStringList childKeys;
  QVariantList childValues;
  pImpl->fileSets->beginGroup(pImpl->strCachedSectionPrefs[section_index]);
  childKeys = pImpl->fileSets->childKeys();
  childValues.reserve(childKeys.count());
  for (int i=0; i<childKeys.size(); i++)
    childValues.append(pImpl->fileSets->value(childKeys[i]));
  pImpl->fileSets->endGroup();

  for (int i=0; i<childKeys.size(); i++)
  {
    bhbkey_t key = bhbkey_unpack<bhbkey_t>(childKeys[i]);
    bool updated = false;
    bhbelem_t elem;
    if (pImpl->srswImage.contains(key))
    {
      elem = pImpl->srswImage.value(key);
      updated = true;
    }
    else
    {
      elem.act_conseqidx = 0;
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      elem.act_remit = BSE_NONE;
      elem.act_remidx = 0;
      
      elem.dataex.additiv = 0;
      
      elem.restoration_func = nullptr;
      elem.restoration_widget = nullptr;
      elem.restoration_locked = true;
      elem.ptrupdater_func = nullptr;
      elem.ptrupdater_address = nullptr;
    }
    elem.data = childValues[i];
    pImpl->srswImage.insert(key, elem);
//        qDebug()<<"Readed: "<<key<<" ["<<pImpl->srswImage.count(key)<<"] "<<elem.data<<";  update = "<<updated<<"        "<<(restorewdgs ? "with update" : "");
    if (updated)
    {
      if (restorewdgs)
        do_updateView(&elem);
      do_updatePointer(&elem);
      do_updateEmit(key, &elem, true);
    }
  }
  
  if (pImpl->setsDirectWrite)
    pImpl->reserializeCurrentSection();
    
  emit  sectionLoaded(pImpl->sectionIndexCurrent);
  return true;
}

void BSBuilder::settingsClearAll()
{
  if (pImpl->fileSets)
  {
    pImpl->fileSets->clear();
    pImpl->strCachedSectionPrefs.clear();
    pImpl->strCachedSectionPrefs.append(pImpl->strInitialSectionPref);
    pImpl->sectionIndexCurrent = 0;
  }
}

inline QString bshbSetsGetGroup(QSettings* fsets, const QString& group)
{
  QString result;
  fsets->beginGroup(group);
  {
    QStringList childKeys = fsets->childKeys();
    for (QStringList::const_iterator iter = childKeys.begin(); iter != childKeys.end(); ++iter)
      result += fsets->value(*iter).toString() + "; ";
  }
  fsets->endGroup();
  return result;
}

QString BSBuilder::settingsRepresent(int section)
{
  QString result;
  if (pImpl->fileSets)
  {
    int scount = settingsSectionsCount();
    if (scount == 0)
      result = QString(";");
    else
    {
      if (section == -1 || section >= scount)
        section = scount - 1;
      result = bshbSetsGetGroup(pImpl->fileSets, pImpl->strCachedSectionPrefs[section]);
    }
  }
  return result;
}

QStringList BSBuilder::settingsRepresent()
{
  QStringList result;
  if (pImpl->fileSets)
  {
    int scount = settingsSectionsCount();
    if (scount == 0)
      result.append(QString(";"));
    else
    {
      for (int g=0; g<scount; g++)
        result.append(bshbSetsGetGroup(pImpl->fileSets, pImpl->strCachedSectionPrefs[g]));
    }
  }
  return result;
}

bool BSBuilder::hasValue(const bhbkey_t& key) const
{
  return pImpl->srswImage.contains(key);
}

QVariant BSBuilder::getValue(const bhbkey_t &key) const
{
  return pImpl->srswImage.value(key).data;
}

const QObject* BSBuilder::getValueLinkedObject(const bhbkey_t &key) const
{
  return pImpl->srswImage.value(key).restoration_widget;
}

QObject*  BSBuilder::getValueLinkedObject(const bhbkey_t& key)
{
  return pImpl->srswImage.value(key).restoration_widget;
}

bool BSBuilder::isIgnoredOnWrite(const bhbkey_t &key) const
{
  return pImpl->srswImage[key].serialize_banned != 0;
}

void BSBuilder::setIgnoredOnWrite(const bhbkey_t &key, bool ignored)
{
  if (ignored)
    pImpl->srswImage[key].serialize_banned |= bhbelem_t::BANNED_MANUAL;
  else
    pImpl->srswImage[key].serialize_banned &= ~bhbelem_t::BANNED_MANUAL;
}

////////////////////////////////////////

QComboBox*  BSBuilder::addStaticSettingsBox(QComboBox* result, unsigned int minWidth, int preselectedIdx)
{
  int curcount = settingsSectionsCount();
  if (result == NULL)
    result = new QComboBox();
  if (minWidth)
    result->setMinimumWidth(int(minWidth));
  if (curcount != -1)
  {
    QStringList names = settingsSectionsNames();
    for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
      result->addItem(*iter);
    if (preselectedIdx >= 0 && preselectedIdx < curcount)
    {
      settingsLoad(preselectedIdx);
      result->setCurrentIndex(preselectedIdx);
    }
    else
    {
      int cur = settingsSectionCurrent();
      result->setCurrentIndex(cur < 0 ? -1 : cur);
    }
  }
  QObject::connect(result, SIGNAL(currentIndexChanged(int)), this, SLOT(settingsLoad(int)));
  return result;  
}

bool BSBuilder::updateStaticSettingsBox(QComboBox* qcb, bool doSectionNamesUpdate)
{
  if (doSectionNamesUpdate)
    settingsSectionsReview();
  
  bool blckd = qcb->blockSignals(true), result = false;
  qcb->clear();
  int curcount = settingsSectionsCount();
  if (curcount != -1)
  {
    qcb->addItems(settingsSectionsNames());
    int cur = settingsSectionCurrent();
    qcb->setCurrentIndex(cur < 0 ? -1 : cur);
    result = true;
  }
  qcb->blockSignals(blckd);
  return result;
}

////////////////////////////////////////



QAbstractButton* BSBuilder::addButton(const bhbkey_t& key, const QString &text, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addButton(key, text, bs_action, sigidx, result, applysets); }

QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerBool<QPushButton>(key, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned int, QPushButton>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, int value, int *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<int, QPushButton>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, unsigned short value, unsigned short* pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned short, QPushButton>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, short value, short* pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<short, QPushButton>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }

QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerBool<QCheckBox>(key, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned int, QCheckBox>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, int value, int *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<int, QCheckBox>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned short value, unsigned short* pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned short, QCheckBox>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, short value, short* pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<short, QCheckBox>(key, startsfrom, text, value, pvalue, bs_action, sigidx, result, applysets); }

QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, (unsigned int)0, (unsigned int)(value < 100? 100 : value)); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, int value, int *pvalue, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, value < 0? value : 0, value < 100? 100 : value); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short *pvalue, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, (unsigned short)0, value < 100? (unsigned short)100 : value); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, short value, short* pvalue, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, value < 0? value : (short)0, value < 100? (short)100 : value); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int *pvalue, unsigned int range_min, unsigned int range_max, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, int value, int *pvalue, int range_min, int range_max, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short *pvalue, unsigned short range_min, unsigned short range_max, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, short value, short* pvalue, short range_min, short range_max, int bs_action, int sigidx, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max); }

QDoubleSpinBox* BSBuilder::addSpinBox(const bhbkey_t& key, float value, float* pvalue, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, value < 0? value : 0.0f, value < 100.0f? 100.0f : value, precision, singlesteporder); }
QDoubleSpinBox* BSBuilder::addSpinBox(const bhbkey_t& key, double value, double* pvalue, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, value < 0? value : 0.0, value < 100? 100 : value, precision, singlesteporder); }
QDoubleSpinBox*BSBuilder::addSpinBox(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, precision, singlesteporder); }
QDoubleSpinBox*BSBuilder::addSpinBox(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, precision, singlesteporder); }

QDoubleSpinBox*BSBuilder::addSpinBoxPA(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 0, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 0, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 0, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 0, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 0, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 0, 2); }

QDoubleSpinBox*BSBuilder::addSpinBoxP1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 1, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 1, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP11(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 1, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP11(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 1, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP12(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 1, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP12(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 1, 2); }

QDoubleSpinBox*BSBuilder::addSpinBoxP2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 2, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 2, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP21(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 2, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP21(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 2, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP22(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 2, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP22(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 2, 2); }

QDoubleSpinBox*BSBuilder::addSpinBoxP3(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 3, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP3(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 3, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP32(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 3, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP32(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 3, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP33(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 3, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP33(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 3, 3); }

QDoubleSpinBox*BSBuilder::addSpinBoxP4(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 4, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP4(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 4, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP42(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 4, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP42(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 4, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP43(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 4, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP43(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 4, 3); }

QDoubleSpinBox*BSBuilder::addSpinBoxP5(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 5, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP5(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 5, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP53(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 5, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP53(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 5, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP54(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 5, 4); }
QDoubleSpinBox*BSBuilder::addSpinBoxP54(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, bs_action, sigidx, result, applysets, range_min, range_max, 5, 4); }



QLineEdit* BSBuilder::addEdit(const bhbkey_t& key, QString value, QString* pvalue, int bs_action, int sigidx, QLineEdit* result)
{   return pImpl->addEditText(key, value, pvalue, bs_action, sigidx, result); }
QLineEdit* BSBuilder::addEditIP(const bhbkey_t& key, QString value, QString* pvalue, int bs_action, int sigidx, QLineEdit* result)
{   return pImpl->addEditTextIP(key, value, pvalue, bs_action, sigidx, result); }
QLineEdit* BSBuilder::addEditHex(const bhbkey_t& key, int value, int *pvalue, int bs_action, int sigidx, QLineEdit* result, bool applysets)
{   return pImpl->addEditTextHex(key, value, pvalue, bs_action, sigidx, result, applysets); }
QLineEdit* BSBuilder::addEdit(const bhbkey_t& key, const char* value, char* pvalue, int maxlen, int bs_action, int sigidx, QLineEdit* result)
{   return pImpl->addEditText(key, value, pvalue, maxlen, bs_action, sigidx, result); }

QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, float value, float* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{   return pImpl->addEditFloating(key, value, pvalue, bs_action, sigidx, result, applysets, false); }
QLineEdit*BSBuilder::addEditUFloat(const bhbkey_t& key, float value, float* pvalue, int bs_action, int sigidx, QLineEdit* result, bool applysets)
{  return pImpl->addEditFloating(key, value, pvalue, bs_action, sigidx, result, applysets, true); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, double value, double *pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{   return pImpl->addEditFloating(key, value, pvalue, bs_action, sigidx, result, applysets, false); }
QLineEdit*BSBuilder::addEditUDouble(const bhbkey_t& key, double value, double* pvalue, int bs_action, int sigidx, QLineEdit* result, bool applysets)
{  return pImpl->addEditFloating(key, value, pvalue, bs_action, sigidx, result, applysets, true); }

QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, bs_action, sigidx, result, applysets); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, int value, int* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, bs_action, sigidx, result, applysets); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, unsigned short value, unsigned short *pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, bs_action, sigidx, result, applysets); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, short value, short *pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, bs_action, sigidx, result, applysets); }

QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, unsigned int value, unsigned int *pvalue, unsigned int minvalue, unsigned int maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, bs_action, sigidx, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, int value, int *pvalue, int minvalue, int maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, bs_action, sigidx, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, unsigned short value, unsigned short* pvalue, unsigned short minvalue, unsigned short maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, bs_action, sigidx, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, short value, short* pvalue, short minvalue, short maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, bs_action, sigidx, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, float value, float* pvalue, float minvalue, float maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets, int precision)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, precision, bs_action, sigidx, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, double value, double* pvalue, double minvalue, double maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets, int precision)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, precision, bs_action, sigidx, result, applysets); }



QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, unsigned int value, unsigned int* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, bs_action, sigidx, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, int value, int* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, bs_action, sigidx, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, unsigned short value, unsigned short *pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, bs_action, sigidx, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, short value, short *pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, bs_action, sigidx, result, applysets); }


QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result, applysets); }


QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, unsigned int value, unsigned int* pvalue, int bs_action, int sigidx)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, bs_action, sigidx); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, int value, int* pvalue, int bs_action, int sigidx)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, bs_action, sigidx); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, unsigned short value, unsigned short* pvalue, int bs_action, int sigidx)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, bs_action, sigidx); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, short value, short* pvalue, int bs_action, int sigidx)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, bs_action, sigidx); }


//QButtonGroup* BSBuilder::addRadioGroup(const bhbkey_t& key, int value, int* pvalue, int bs_action, int sigidx, int count, ...)

QButtonGroup *BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx); }
QButtonGroup *BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, int value, int *pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx); }
QButtonGroup *BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned short value, unsigned short *pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx); }
QButtonGroup *BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, short value, short *pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx); }


QButtonGroup* BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx); }  
QButtonGroup* BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx); }  
QButtonGroup* BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx); }  
QButtonGroup* BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue, int bs_action, int sigidx)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx); }  

QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }
QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, int value, int *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }
QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned short value, unsigned short *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }
QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, short value, short *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }

QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }
QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }
QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }
QButtonGroup* BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }


QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }
QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList &names, int value, int *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }
QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned short value, unsigned short *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }
QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList &names, short value, short *pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, names, value, pvalue, bs_action, sigidx, result); }

QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }
QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }
QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }
QButtonGroup* BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, itemscount, items, value, pvalue, bs_action, sigidx, result);  }


QTabBar*  BSBuilder::addTabBar(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QTabBar *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QTabBar();
  
  pImpl->connectHash(key, &value, pvalue, (unsigned int)startsfrom, (unsigned int)(startsfrom + names.count()), bs_action & BSE_GOTODEFAULT, bs_action & BSE_PTRLOCAL);
  
  if (applysets)
    for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
      result->addTab(*iter);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->setCurrentIndex(int(value) - startsfrom);
  pImpl->connectActions(key, bs_action, result, sigidx);
  return result;
}

QTabBar*  BSBuilder::addTabBar(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue, int bs_action, int sigidx, QTabBar *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QTabBar();
  
  pImpl->connectHash(key, &value, pvalue, (unsigned int)startsfrom, (unsigned int)(startsfrom + itemscount), bs_action & BSE_GOTODEFAULT, bs_action & BSE_PTRLOCAL);
  
  if (applysets)
    for (unsigned int i=0; i<itemscount; i++)
      result->addTab(items[i]);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->setCurrentIndex(int(value) - startsfrom);
  pImpl->connectActions(key, bs_action, result, sigidx);
  return result;
}

QTabWidget* BSBuilder::connectTabWidget(QTabWidget* result, const bhbkey_t& key, unsigned int value, unsigned int *pvalue, int bs_action, int sigidx)
{
  if (result == NULL)
    return result;
  pImpl->connectHash(key, &value, pvalue, (unsigned int)0, (unsigned int)result->count(), bs_action & BSE_GOTODEFAULT, bs_action & BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->setCurrentIndex(value);
  pImpl->connectActions(key, bs_action, result, sigidx);
  return result;
}

QSplitter* BSBuilder::connectSplitter(QSplitter* result, const bhbkey_t& key)
{
  if (result == NULL)
    return result;
  QLine value;
  {
    QList<int> lst(result->sizes());
    switch(lst.size())
    {
    case 1: value.setLine(lst[0], 0,0,0); break;
    case 2: value.setLine(lst[0], lst[1],0,0); break;
    case 3: value.setLine(lst[0], lst[1], lst[2],0); break;
    case 4: value.setLine(lst[0], lst[1], lst[2], lst[3]); break;
    default: Q_ASSERT(lst.size() > 4);
    }
  }
  pImpl->connectHash(key, &value, (QLine*)nullptr, false, true);
  QList<int> lst = { value.x1(), value.y1(), value.x2(), value.y2() };
  result->setSizes(lst);
  pImpl->connectActions(key, BSE_NONE, result, result->count());
  return result;
}


QxSinglesLS* BSBuilder::addSinglesLS(const bhbkey_t& key, int maxpairs, int min, int max, QVector<int>*  pvalue, int bs_action, int sigidx, QxSinglesLS* result)
{   return (QxSinglesLS*)pImpl->addSingles(key, maxpairs, min, max, pvalue, bs_action, sigidx, result, QxSinglesPrecision(0,0)); }
QxSinglesLS* BSBuilder::addSinglesLS(const bhbkey_t& key, int maxpairs, float min, float max, QVector<float>*  pvalue, int bs_action, int sigidx, QxSinglesLS* result, int precision, int singlesteporder)
{   return (QxSinglesLS*)pImpl->addSingles(key, maxpairs, min, max, pvalue, bs_action, sigidx, result, QxSinglesPrecision(precision, singlesteporder)); }

QxSinglesLS* BSBuilder::addSinglesLS(const bhbkey_t& key, int minpairs, int maxpairs, int min, int max, QVector<int> value, QVector<int>*  pvalue, int bs_action, int sigidx, QxSinglesLS* result)
{   return (QxSinglesLS*)pImpl->addSingles(key, minpairs, maxpairs, min, max, value, pvalue, bs_action, sigidx, result, QxSinglesPrecision(0,0)); }
QxSinglesLS* BSBuilder::addSinglesLS(const bhbkey_t& key, int minpairs, int maxpairs, float min, float max, QVector<float> value, QVector<float>*  pvalue, int bs_action, int sigidx, QxSinglesLS* result, int precision, int singlesteporder)
{   return (QxSinglesLS*)pImpl->addSingles(key, minpairs, maxpairs, min, max, value, pvalue, bs_action, sigidx, result, QxSinglesPrecision(precision, singlesteporder)); }




QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int maxpairs, int min1, int max1, int min2, int max2, QVector<QPair<int,int>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(0,0)); }
QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int maxpairs, int min1, int max1, float min2, float max2, QVector<QPair<int,float>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(1,1)); }
QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int maxpairs, float min1, float max1, int min2, int max2, QVector<QPair<float,int>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(1,1), QxPairsPrecision(0,0)); }
QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int maxpairs, float min1, float max1, float min2, float max2, QVector<QPair<float, float>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(1,1), QxPairsPrecision(1,1)); }

QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, int min1, int max1, int min2, int max2, QVector<QPair<int,int>> value, QVector<QPair<int,int>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(0,0)); }
QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, int min1, int max1, float min2, float max2, QVector<QPair<int,float>> value, QVector<QPair<int,float>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(1,1)); }
QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, float min1, float max1, int min2, int max2, QVector<QPair<float,int>> value, QVector<QPair<float,int>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(1,1), QxPairsPrecision(0,0)); }
QxPairsLV* BSBuilder::addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, float min1, float max1, float min2, float max2, QVector<QPair<float, float>> value, QVector<QPair<float, float>>*  pvalue, int bs_action, int sigidx, QxPairsLV* result)
{   return (QxPairsLV*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(1,1), QxPairsPrecision(1,1)); }

QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int maxpairs, int min1, int max1, int min2, int max2, QVector<QPair<int,int>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result)
{   return (QxPairsLS*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(0,0)); }
QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int maxpairs, int min1, int max1, float min2, float max2, QVector<QPair<int,float>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result, int precision, int singlesteporder)
{   return (QxPairsLS*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(precision, singlesteporder)); }
QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int maxpairs, float min1, float max1, int min2, int max2, QVector<QPair<float,int>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result, int precision, int singlesteporder)
{   return (QxPairsLS*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(precision, singlesteporder), QxPairsPrecision(0,0)); }
QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int maxpairs, float min1, float max1, float min2, float max2, QVector<QPair<float, float>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result, int precision1, int singlesteporder1, int precision2, int singlesteporder2)
{   return (QxPairsLS*)pImpl->addPairs(key, maxpairs, min1, max1, min2, max2, pvalue, bs_action, sigidx, result, QxPairsPrecision(precision1, singlesteporder1), QxPairsPrecision(precision2, singlesteporder2)); }

QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, int min1, int max1, int min2, int max2, QVector<QPair<int,int>> value, QVector<QPair<int,int>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result)
{   return (QxPairsLS*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(0,0)); }
QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, int min1, int max1, float min2, float max2, QVector<QPair<int,float>> value, QVector<QPair<int,float>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result, int precision, int singlesteporder)
{   return (QxPairsLS*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(0,0), QxPairsPrecision(precision, singlesteporder)); }
QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, float min1, float max1, int min2, int max2, QVector<QPair<float,int>> value, QVector<QPair<float,int>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result, int precision, int singlesteporder)
{   return (QxPairsLS*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(precision, singlesteporder), QxPairsPrecision(0,0)); }
QxPairsLS* BSBuilder::addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, float min1, float max1, float min2, float max2, QVector<QPair<float, float>> value, QVector<QPair<float, float>>*  pvalue, int bs_action, int sigidx, QxPairsLS* result, int precision1, int singlesteporder1, int precision2, int singlesteporder2)
{   return (QxPairsLS*)pImpl->addPairs(key, minpairs, maxpairs, min1, max1, min2, max2, value, pvalue, bs_action, sigidx, result, QxPairsPrecision(precision1, singlesteporder1), QxPairsPrecision(precision2, singlesteporder2)); }


//////////////////////////////////////////////////////////////

bool BSBuilder::watchBool(const bhbkey_t& key, bool value){ return pImpl->watchHash(key, value); }
int BSBuilder::watchInt(const bhbkey_t& key, int value){ return pImpl->watchHash(key, value); }
int BSBuilder::watchHex(const bhbkey_t& key, int value){ return pImpl->watchHash(key, value); }
unsigned int BSBuilder::watchUInt(const bhbkey_t& key, unsigned int value){ return pImpl->watchHash(key, value); }
float BSBuilder::watchFloat(const bhbkey_t& key, float value){ return pImpl->watchHash(key, value); }
float BSBuilder::watchUFloat(const bhbkey_t& key, float value){ return pImpl->watchHash(key, value); }
double BSBuilder::watchDouble(const bhbkey_t& key, double value){ return pImpl->watchHash(key, value); }
QString BSBuilder::watchText(const bhbkey_t& key, const QString& value){ return pImpl->watchHash(key, value); }
QStringList BSBuilder::watchStrings(const bhbkey_t& key, const QStringList& value){  return pImpl->watchHash(key, value);  }
QByteArray BSBuilder::watchBytes(const bhbkey_t& key, const QByteArray& value){  return pImpl->watchHash(key, value);  }
QRect BSBuilder::watchRect(const bhbkey_t& key, QRect value){ return pImpl->watchHash(key, value); }
QPoint BSBuilder::watchPoint(const bhbkey_t& key, QPoint value){ return pImpl->watchHash(key, value); }
QSize BSBuilder::watchSize(const bhbkey_t& key, QSize value){ return pImpl->watchHash(key, value); }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


bool BSBuilder::manualUpdate(const bhbkey_t& key, const QVariant& value, bool wdgSet)
{
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = value;
  if (wdgSet)
    do_updateView(&be);
  
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
      pImpl->serialize(be);
    
    do_updatePointer(&be);
    do_updateEmit(key, &be);
  }
  return true;
}

bool BSBuilder::manualUpdateIfContains(const bhbkey_t& key, const QVariant& value, bool wdgSet)
{
  if (pImpl->srswImage.contains(key) == false)
    return false;
  return manualUpdate(key, value, wdgSet);
}

BSBuilderManualUpdater*   BSBuilder::createManualUpdater(const bhbkey_t& key, bool ptrlocal, QObject* parent)
{
  if (pImpl->srswImage.contains(key) == false)
    return NULL;
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return NULL;
  
  bhbelem_t& be = pImpl->srswImage[key];
  be.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  BSBuilderManualUpdater* result = new BSBuilderManualUpdater(pImpl, key, false, false, parent);
  return result;
}

#define BSB_RETEMPLATE_CBMU   pImpl->manupHash(key, value, pvalue, ptrlocal); \
  bhbelem_t& be = pImpl->srswImage[key];  be.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET; \
  BSBuilderManualUpdater* result = new BSBuilderManualUpdater(pImpl, key, false, false, parent); return result;

BSBuilderManualUpdater*  BSBuilder::createManualUpdaterBool(const bhbkey_t& key, bool value, bool* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterInt(const bhbkey_t& key, int value, int* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterHex(const bhbkey_t& key, int value, int* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterUInt(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterShort(const bhbkey_t& key, short value, short* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterUShort(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterFloat(const bhbkey_t& key, float value, float* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterUFloat(const bhbkey_t& key, float value, float* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterDouble(const bhbkey_t& key, double value, double* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterText(const bhbkey_t& key, const QString& value, QString* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterStrings(const bhbkey_t& key, const QStringList& value, QStringList* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterBytes(const bhbkey_t& key, const QByteArray& value, QByteArray* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterRect(const bhbkey_t& key, QRect value, QRect* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterPoint(const bhbkey_t& key, QPoint value, QPoint* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::createManualUpdaterSize(const bhbkey_t& key, QSize value, QSize* pvalue, bool ptrlocal, QObject* parent){ BSB_RETEMPLATE_CBMU }



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//void BSBuilder::update_readonlies()
//{
//  pImpl->updateReadonlies(0);
//}

//void BSBuilder::update_readonlies(int sigidx)
//{
//  pImpl->updateReadonlies(sigidx);
//}

void BSBuilder::detachWidgets()
{
  BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswImage.keys());
  for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
  {
    bhbelem_t& elem = pImpl->srswImage[*iter];
    elem.restoration_func = nullptr;
    elem.restoration_widget = nullptr;
    elem.restoration_locked = true;
  }
}

void BSBuilder::detachNotifications()
{
  BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswImage.keys());
  for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
  {
    bhbelem_t& elem = pImpl->srswImage[*iter];
    elem.act_remit = BSE_NONE;
    elem.ptrupdater_func = nullptr;
    elem.ptrupdater_address = nullptr;
  }
}

void BSBuilder::detachAll()
{
  BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswImage.keys());
  for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
  {
    bhbelem_t& elem = pImpl->srswImage[*iter];
    elem.act_remit = BSE_NONE;
    elem.restoration_func = nullptr;
    elem.restoration_widget = nullptr;
    elem.restoration_locked = true;
    elem.ptrupdater_func = nullptr;
    elem.ptrupdater_address = nullptr;
  }
}


////////////////////////////////////////

void BSBuilder::slt_changedtext(const QString& text)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.dataex.cvtFunc(text, &be.data);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changededit()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.dataex.cvtFunc(((QLineEdit*)sender())->text(), &be.data);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedbool(bool checked)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = BSBcaster<bool>::variant_type(checked);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedint(bool checked)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = BSBcaster<int>::variant_type(checked? 1 : 0);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateEmit(key, &be);
}


void BSBuilder::slt_changedidx(int idx)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = BSBcaster<int>::variant_type(idx + be.dataex.additiv);
  //qDebug()<<pImpl->strCachedSectionPrefs[pImpl->sectionCurrent]<<"CLICK bg"<<idx<<be.dataex.additiv;
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedidxucx(int idx)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  if (be.data == be.dataex.additiv + (1+idx))
    be.data = be.dataex.additiv;
  else if (be.data == be.dataex.additiv)
    be.data = be.dataex.additiv + (1+idx);
  else
  {
    int previdx = be.data.toInt() - 1 - be.dataex.additiv;
    if (previdx >= 0)
      ((QButtonGroup*)sender())->button(previdx)->setChecked(false);
    be.data = be.dataex.additiv + (1+idx);
  }
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedreslider(int idx)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
//  be.data = (idx - puod->c_rmin)/float(puod->c_rmax - puod->c_rmin);
  be.data = BSBcaster<float>::variant_type(idx/float(be.dataex.additiv));
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changeddouble(double value)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = BSBcaster<double>::variant_type(value);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedsplitter(int /*pos*/, int /*index*/)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  QList<int> sizes(((QSplitter*)sender())->sizes());
  switch (sizes.count())
  {
  case 1: be.data = QLine(sizes[0], 0,0,0); break;
  case 2: be.data = QLine(sizes[0], sizes[1],0,0); break;
  case 3: be.data = QLine(sizes[0], sizes[1], sizes[2],0); break;
  case 4: be.data = QLine(sizes[0], sizes[1], sizes[2], sizes[3]); break;
  default: break;
  }
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);    /// ???
}


void BSBuilder::slt_changedsingles_lv_local(int row)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxSinglesLV*)sender())->singles();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedsingles_lv_global()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxSinglesLV*)sender())->singles();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedsingles_ls_local(int row)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxSinglesLS*)sender())->singles();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);    /// nto nto nto
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedsingles_ls_global()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxSinglesLS*)sender())->singles();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedpairs_lv_local(int row)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxPairsLV*)sender())->pairs();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedpairs_lv_global()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxPairsLV*)sender())->pairs();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedpairs_ls_local(int row)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxPairsLS*)sender())->pairs();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);    /// nto nto nto
  do_updateEmit(key, &be);
}

void BSBuilder::slt_changedpairs_ls_global()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  bhbelem_t& be = pImpl->srswImage[key];
  be.data = ((QxPairsLS*)sender())->pairs();
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateEmit(key, &be);
}

//void BSBuilder::slt_changedscb(int idx)
//{
//  BSUOD_BHB* puod = (BSUOD_BHB*)sender()->userData(12);
//  bhbelem_t& be = pImpl->srswImage[puod->key];
  
//  be.data = false;
//  if (puod->key != bhbkey_emptyvalue<bhbkey_t>())
//    if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
//      pImpl->serialize(be);
  
//  settingsLoad(idx);
  
//  be.data = true;
  
//  if (puod->key != bhbkey_emptyvalue<bhbkey_t>())
//  {
//    if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
//      pImpl->serialize(be);
//    locfunc_remit(puod->key, &be);
//  }
//}

void BSBuilder::do_updateView(bhbelem_t* be)
{
  if (be->restoration_func)
  {
    Q_ASSERT(be->restoration_widget != nullptr);
    if (be->restoration_locked)  be->restoration_widget->blockSignals(true);
    be->restoration_func(be->data, be->dataex, be->restoration_widget);
    if (be->restoration_locked)  be->restoration_widget->blockSignals(false);
  }
}

void BSBuilder::do_updatePointer(bhbelem_t *be)
{
  if (be->ptrupdater_address)
    be->ptrupdater_func(be->data, be->ptrupdater_address);
}

void BSBuilder::do_updateEmit(const bhbkey_t &key, bhbelem_t *be, bool massremit)
{
  if (be->act_remidx < 0)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event(-be->act_remidx, key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced(-be->act_remidx, be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple(-be->act_remidx);
  }
  else if (be->act_remidx == 0)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event0(key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced0(be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple0();
  }
  else if (be->act_remidx == 1)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event1(key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced1(be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple1();
  }
  else if (be->act_remidx == 2)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event2(key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced2(be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple2();
  }
  else if (be->act_remidx == 3)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event3(key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced3(be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple3();
  }
  else if (be->act_remidx == 4)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event4(key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced4(be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple4();
  }
  else if (be->act_remidx == 5)
  {
    if (be->act_remit & BSE_EVENT)         emit sig_event5(key);
    if (be->act_remit & BSE_CONSEQUENCED)  emit sig_consequenced5(be->act_conseqidx);
    if (!massremit && be->act_remit & BSE_SIMPLE)        emit sig_simple5();
  }
  else
  {
    Q_ASSERT(be->act_remidx <= 5);
  }
}

//////////////////////////////////////////////////////



template <class T>
void BSBuilderPrivate::connectHash(const bhbkey_t& key, T* value, T* valueRemote, bool dropToDefault, bool ptrIsLocal)
{
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    if (srswImage.contains(key))
    {
      bhbelem_t& elem = srswImage[key];
      elem.writedesc = bhbkey_pack(key);
      elem.ptrupdater_func = fillptr_fn<T>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      if (dropToDefault)
        elem.data = typename BSBcaster<T>::variant_type(*value);
      else
        *value = elem.data.value<T>();
    }
    else
    {
      bhbelem_t elem;
      elem.writedesc = bhbkey_pack(key);
      elem.data = typename BSBcaster<T>::variant_type(*value);
      memset(&elem.dataex, 0, sizeof(bhbdataex_t));
      elem.ptrupdater_func = fillptr_fn<T>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      srswImage.insert(key, elem);
      if (fileSets && setsDirectWrite)
        serialize(elem);
    }
  }
  
  if (valueRemote != nullptr)
    *valueRemote = *value;
}

template <class T>
void BSBuilderPrivate::connectHash(const bhbkey_t& key, T* value, T* valueRemote, const T& vdiapMin, const T& vdiapMax, bool dropToDefault, bool ptrIsLocal)
{
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    if (srswImage.contains(key))
    {
      bhbelem_t& elem = srswImage[key];
      elem.writedesc = bhbkey_pack(key);
      elem.ptrupdater_func = fillptr_fn<T>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      
      if (dropToDefault)
      {
//        Q_ASSERT(vdiapMin <= *value && *value < vdiapMax);
        elem.data = typename BSBcaster<T>::variant_type(*value);
      }
      else
      {
        T svalue = elem.data.value<T>();
        if (svalue < vdiapMin){       svalue = vdiapMin;  elem.data = typename BSBcaster<T>::variant_type(svalue);  }     // economy!!
        else if (svalue >= vdiapMax){ svalue = vdiapMax;  elem.data = typename BSBcaster<T>::variant_type(svalue);  }     // waw, hes programmist
        *value = svalue;
      }
    }
    else
    {
//      Q_ASSERT(vdiapMin <= *value && *value < vdiapMax);
      bhbelem_t elem;
      elem.writedesc = bhbkey_pack(key);
      elem.data = typename BSBcaster<T>::variant_type(*value);
      memset(&elem.dataex, 0, sizeof(bhbdataex_t));
      elem.ptrupdater_func = fillptr_fn<T>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      srswImage.insert(key, elem);
      if (fileSets && setsDirectWrite)
        serialize(elem);
    }
  }
  
  if (valueRemote != nullptr)
    *valueRemote = *value;
}

template <class T>
void BSBuilderPrivate::connectHashQxList(const bhbkey_t& key, T* value, T* valueRemote, 
                                            updatevar_fn upvar_fn, 
                                            updateptr_fn upptr_fn, bool dropToDefault, bool ptrIsLocal)
{ 
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    if (srswImage.contains(key))
    {
      bhbelem_t& elem = srswImage[key];
      elem.writedesc = bhbkey_pack(key);
      elem.ptrupdater_func = upptr_fn;//fillptr_fn<T*>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      
      if (dropToDefault)
        upvar_fn(value, &elem.data);
      else
        upptr_fn(elem.data, value);
      if (valueRemote != nullptr)
        *valueRemote = *value;
    }
    else
    {
//      Q_ASSERT(vdiapMin <= *value && *value < vdiapMax);
      bhbelem_t elem;
      elem.writedesc = bhbkey_pack(key);
      upvar_fn(value, &elem.data);
      memset(&elem.dataex, 0, sizeof(bhbdataex_t));
      elem.ptrupdater_func = upptr_fn; //fillptr_fn<T*>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      
      if (valueRemote != nullptr)
        *valueRemote = *value;
//      if (valueRemote != nullptr)
//        fillptr_fn<T*>(elem.data, valueRemote);
      
      srswImage.insert(key, elem);
      if (fileSets && setsDirectWrite)
        serialize(elem);
    }
  }
}

void BSBuilderPrivate::connectHashString(const bhbkey_t& key, char* value, char* valueRemote, int maxlen, bool dropToDefault, bool ptrIsLocal)
{
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    if (srswImage.contains(key))
    {
      bhbelem_t& elem = srswImage[key];
      elem.writedesc = bhbkey_pack(key);
      elem.dataex.limit = maxlen;
      elem.ptrupdater_func = fillptr_fn<char*>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      if (dropToDefault == false)
        strcpy(value, elem.data.toByteArray().data());
    }
    else
    {
      bhbelem_t elem;
      elem.writedesc = bhbkey_pack(key);
      elem.data.setValue(QByteArray(value, maxlen));
      memset(&elem.dataex, 0, sizeof(bhbdataex_t));
      elem.dataex.limit = maxlen;
      elem.ptrupdater_func = fillptr_fn<char*>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueRemote;
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      srswImage.insert(key, elem);
      if (fileSets && setsDirectWrite)
        serialize(elem);
    }
  }
  
  if (valueRemote != nullptr)
    strcpy(valueRemote, value);
}



template <class T>
void BSBuilderPrivate::manupHash(const bhbkey_t& key, const T& valueDef, T* valueWatch, bool ptrIsLocal)
{
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    if (srswImage.contains(key))
    {
      bhbelem_t& elem = srswImage[key];
      elem.writedesc = bhbkey_pack(key);
//      elem.onRemoteWrite = onfillptr_fnarg_t(nullptr, nullptr);
//      elem.onRemoteRead = onfillvrt_fnarg_t(nullptr, nullptr);
      
      elem.ptrupdater_func = fillptr_fn<T>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueWatch;
      if (valueWatch)  *valueWatch = elem.data.value<T>();
    }
    else
    {
      bhbelem_t elem;
      elem.writedesc = bhbkey_pack(key);
      elem.data = typename BSBcaster<T>::variant_type(valueDef);
      memset(&elem.dataex, 0, sizeof(bhbdataex_t));
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      elem.act_conseqidx = 0;
      elem.act_remit = BSBuilder::BSE_NONE;
      elem.act_remidx = 0;
      elem.restoration_func = nullptr;
      elem.restoration_widget = nullptr;
      elem.restoration_locked = true;
      
      elem.ptrupdater_func = fillptr_fn<T>;
      elem.ptrupdater_address = ptrIsLocal ? nullptr : valueWatch;
      
      srswImage.insert(key, elem);
      if (fileSets && setsDirectWrite)
        serialize(elem);
      
      if (valueWatch)  *valueWatch = valueDef;
    }
  }
}

template <class T>
T BSBuilderPrivate::watchHash(const bhbkey_t& key, const T& valueDef)
{
  if (key != bhbkey_emptyvalue<bhbkey_t>())
    if (srswImage.contains(key))
      return srswImage[key].data.value<T>();
  return valueDef;
}


void BSBuilderPrivate::connectActionsZero(const bhbkey_t& key)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
    
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = 0;
  elem.act_remit = BSBuilder::BSE_NONE;
  elem.act_remidx = 0;
  elem.serialize_banned |= bhbelem_t::BANNED_BY_NOWIDGET;
  elem.restoration_func = nullptr;
  elem.restoration_widget = nullptr;
  elem.restoration_locked = true;
}

template <class T>
void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QLineEdit* result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  elem.restoration_func = updatewdg_edit<T>;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  
  elem.dataex.cvtFunc = qstr2qvar<T>;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QLineEdit::editingFinished, pbsb, &BSBuilder::slt_changededit);
#else
  QObject::connect(result, SIGNAL(editingFinished()), pbsb, SLOT(slt_changededit()));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QAbstractSlider* result, int group, bool slider_int, int additiv)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.dataex.additiv = additiv;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  result->setProperty("bhbkey", QVariant(key));
  if (slider_int)
  {
    elem.restoration_func = updatewdg_slider_int;
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractSlider::sliderMoved, pbsb, &BSBuilder::slt_changedidx);
#else
    QObject::connect(result, SIGNAL(sliderMoved(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
  }
  else
  {
    elem.restoration_func = updatewdg_slider_float;
//    result->setUserData(12, new BSUOD_BHB(key, result->minimum(), result->maximum(), additiv));
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractSlider::sliderMoved, pbsb, &BSBuilder::slt_changedreslider);
#else
    QObject::connect(result, SIGNAL(sliderMoved(int)), pbsb, SLOT(slt_changedreslider(int)));
#endif
  }
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QAbstractButton* result, int btnspecs, int group, int additiv)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned = btnspecs == CA_CLICK? bhbelem_t::BANNED_MANUAL : (elem.serialize_banned & ~bhbelem_t::BANNED_BY_NOWIDGET);
  elem.dataex.additiv = additiv;
  
  elem.restoration_func = btnspecs == CA_CLICK? nullptr : btnspecs == CA_CHECKBOOL? updatewdg_abchecked_bool : updatewdg_abchecked_int;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  result->setProperty("bhbkey", QVariant(key));
  if (btnspecs == CA_CHECKINT)
  {
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractButton::clicked, pbsb, &BSBuilder::slt_changedint);
#else
    QObject::connect(result, SIGNAL(clicked(bool)), pbsb, SLOT(slt_changedint(bool)));
#endif
  }
  else
  {
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractButton::clicked, pbsb, &BSBuilder::slt_changedbool);
#else
    QObject::connect(result, SIGNAL(clicked(bool)), pbsb, SLOT(slt_changedbool(bool)));
#endif
  }
}

void BSBuilderPrivate::connectActions(const bhbkey_t &key, int bs_action, QSpinBox *result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_spinbox;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged), pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(valueChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QDoubleSpinBox* result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_doublespinbox;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), pbsb, &BSBuilder::slt_changeddouble);
#else
  QObject::connect(result, SIGNAL(valueChanged(double)), pbsb, SLOT(slt_changeddouble(double)));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t &key, int bs_action, QButtonGroup *result, int group, int additiv, bool uncheckable)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.dataex.additiv = additiv;
  elem.restoration_func = updatewdg_btngroup;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  result->setProperty("bhbkey", QVariant(key));
  
  if (uncheckable == false)
  {
#if QT_VERSION >= 0x060000
    QObject::connect(result, &QButtonGroup::idPressed, pbsb, &BSBuilder::slt_changedidx);
#elif QT_VERSION >= 0x050000
    QObject::connect(result, static_cast<void (QButtonGroup::*)(int)>(&QButtonGroup::buttonPressed), pbsb, &BSBuilder::slt_changedidx);
#else
    QObject::connect(result, SIGNAL(buttonPressed(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
  }
  else
  {
#if QT_VERSION >= 0x060000
    QObject::connect(result, &QButtonGroup::idPressed, pbsb, &BSBuilder::slt_changedidxucx);
#elif QT_VERSION >= 0x050000
    QObject::connect(result, static_cast<void (QButtonGroup::*)(int)>(&QButtonGroup::buttonPressed), pbsb, &BSBuilder::slt_changedidxucx);
#else
    QObject::connect(result, SIGNAL(buttonPressed(int)), pbsb, SLOT(slt_changedidxucx(int)));
#endif
  }
}

void BSBuilderPrivate::connectActions(const bhbkey_t &key, int bs_action, QComboBox *result, int group, int additiv)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_combobox;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  elem.dataex.additiv = additiv;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(currentIndexChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t &key, int bs_action, QTabBar *result, int group, int additiv)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_tabbar;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  elem.dataex.additiv = additiv;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QTabBar::currentChanged, pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(currentChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t &key, int bs_action, QTabWidget *result, int group, int additiv)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_tabwidget;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  elem.dataex.additiv = additiv;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QTabWidget::currentChanged, pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(currentChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QSplitter* result, int splitcount)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = 0;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_splitter;
  elem.restoration_widget = result;
  elem.restoration_locked = true;
  elem.dataex.limit = splitcount;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QSplitter::splitterMoved, pbsb, &BSBuilder::slt_changedsplitter);
#else
  QObject::connect(result, SIGNAL(splitterMoved(int, int)), pbsb, SLOT(slt_changedsplitter(int, int)));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QxSinglesLV* result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_pairs_lv;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QxSinglesLV::localChanged, pbsb, &BSBuilder::slt_changedsingles_lv_local);
  QObject::connect(result, &QxSinglesLV::globalChanged, pbsb, &BSBuilder::slt_changedsingles_lv_global);
#else
  QObject::connect(result, SIGNAL(localChanged(int)), pbsb, SLOT(slt_changedsingles_lv_local(int)));
  QObject::connect(result, SIGNAL(globalChanged()), pbsb, SLOT(slt_changedsingles_lv_global()));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QxSinglesLS* result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_pairs_s;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QxSinglesLS::localChanged, pbsb, &BSBuilder::slt_changedsingles_ls_local);
  QObject::connect(result, &QxSinglesLS::globalChanged, pbsb, &BSBuilder::slt_changedsingles_ls_global);
#else
  QObject::connect(result, SIGNAL(localChanged(int)), pbsb, SLOT(slt_changedsingles_ls_local(int)));
  QObject::connect(result, SIGNAL(globalChanged()), pbsb, SLOT(slt_changedsingles_ls_global()));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QxPairsLV* result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_pairs_lv;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QxPairsLV::localChanged, pbsb, &BSBuilder::slt_changedpairs_lv_local);
  QObject::connect(result, &QxPairsLV::globalChanged, pbsb, &BSBuilder::slt_changedpairs_lv_global);
#else
  QObject::connect(result, SIGNAL(localChanged(int)), pbsb, SLOT(slt_changedpairs_lv_local(int)));
  QObject::connect(result, SIGNAL(globalChanged()), pbsb, SLOT(slt_changedpairs_lv_global()));
#endif
}

void BSBuilderPrivate::connectActions(const bhbkey_t& key, int bs_action, QxPairsLS* result, int group)
{
  if (key == bhbkey_emptyvalue<bhbkey_t>())
    return;
  
  bhbelem_t& elem = srswImage[key];
  elem.act_conseqidx = counterConseq++;
  elem.act_remit = bs_action;
  elem.act_remidx = group;
  elem.serialize_banned &= ~bhbelem_t::BANNED_BY_NOWIDGET;
  
  elem.restoration_func = updatewdg_pairs_s;
  elem.restoration_widget = result;
  elem.restoration_locked = false;
  result->setProperty("bhbkey", QVariant(key));
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QxPairsLS::localChanged, pbsb, &BSBuilder::slt_changedpairs_ls_local);
  QObject::connect(result, &QxPairsLS::globalChanged, pbsb, &BSBuilder::slt_changedpairs_ls_global);
#else
  QObject::connect(result, SIGNAL(localChanged(int)), pbsb, SLOT(slt_changedpairs_ls_local(int)));
  QObject::connect(result, SIGNAL(globalChanged()), pbsb, SLOT(slt_changedpairs_ls_global()));
#endif
}

////////////////////////////////////////////////////////////////////

QAbstractButton* BSBuilderPrivate::addButton(const bhbkey_t& key, const QString &text, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QPushButton();
  
  connectActions(key, bs_action, result, BSBuilderPrivate::CA_CLICK, sigidx);
  
  if (applysets)
    result->setText(text);
  
  return result;
}

template <class BTN>
QAbstractButton* BSBuilderPrivate::addCheckerBool(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new BTN();

  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
  {
    result->setText(text);
//    result->setLayoutDirection(Qt::RightToLeft);
    result->setCheckable(true);
  }
  result->setChecked(value);
  
  connectActions(key, bs_action, result, BSBuilderPrivate::CA_CHECKBOOL, sigidx);
  return result;
}

template <class T, class BTN>
QAbstractButton* BSBuilderPrivate::addCheckerIntegral(const bhbkey_t& key, int startsfrom, const QString &text, T value, T* pvalue, int bs_action, int sigidx, QAbstractButton *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new BTN;
  
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
  {
    result->setText(text);
    result->setCheckable(true);
  }
  result->setChecked(value);
  
  connectActions(key, bs_action, result, BSBuilderPrivate::CA_CHECKINT, sigidx, startsfrom);
  return result;
}

template <class T>
QSpinBox* BSBuilderPrivate::addSpinBoxIntegral(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QSpinBox *result, bool applysets, const T& range_min, const T& range_max)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QSpinBox();
  
  connectHash(key, &value, pvalue, range_min, range_max, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
  }
  result->setRange(range_min, range_max); // /!@#?
  result->setValue(value);
  
  connectActions(key, bs_action, result, sigidx);
  return result;
}


template <class T>
int loc_decimals(T value)
{
  int lv = int((value - long(value))*1000000);
  if (lv)
  {
    if (lv < 0) lv = -lv;
    
    if (lv % 10 == 9)
    {
      for (int dc=5; dc>=0; dc--)
      {
        lv /= 10;
        if ((lv % 10) != 9)
          return dc+1;
      }
    }
    else
    {
      for (int dc=5; dc>=0; dc--)
      {
        lv /= 10;
        if (lv % 10)
          return dc+1;
      }
    }
  }
  return 0;
}

template <class T>
QDoubleSpinBox* BSBuilderPrivate::addSpinBoxFloating(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QDoubleSpinBox* result, bool applysets, const T& range_min, const T& range_max, int precision, int singlesteporder)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QDoubleSpinBox();
  
  connectHash(key, &value, pvalue, /*range_min, range_max, */bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
    
    if (precision < 0)
    {
      int dcmin = loc_decimals(range_min);
      int dcmax = loc_decimals(range_max);
      int dcv = loc_decimals(value);
      if (dcv < dcmin)
        dcv = dcmin;
      if (dcv < dcmax)
        dcv = dcmax;
      if (dcv)
        result->setDecimals(dcv);
    }
    else
      result->setDecimals(precision);
    
    if (singlesteporder >= 0 && singlesteporder < 5)
    {
      const float ss[] = { 1.0, 0.1, 0.01, 0.001, 0.0001  };
      result->setSingleStep(ss[singlesteporder]);
    }
    else if (singlesteporder < 0 && singlesteporder > -5)
    {
      const float ss[] = { 1, 10, 100, 100, 1000  };
      result->setSingleStep(ss[-singlesteporder]);
    }
//    result->setRange(value < 0? value : 0.0, value < 100? 100 : value);
    result->setRange(range_min, range_max);
  }
  result->setValue(value);
//  qDebug()<<value<<result->minimum()<<result->maximum()<<result->value();
  
  connectActions(key, bs_action, result, sigidx);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditText(const bhbkey_t& key, QString value, QString* pvalue, int bs_action, int sigidx, QLineEdit* result)
{
  if (result == NULL)
    result = new QLineEdit();
  
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setText(value);
  connectActions<QString>(key, bs_action, result, sigidx);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditTextIP(const bhbkey_t& key, QString value, QString* pvalue, int bs_action, int sigidx, QLineEdit* result)
{
  if (result == NULL)
    result = new QLineEdit();
  
  {
//    QString ipRange = "(?:[0-1]?[0-9]?[0-9]|2[0-4][0-9]|25[0-5])";
//    QRegExp ipRegex("^" + ipRange + "\\." + ipRange + "\\." + ipRange + "$");
//    result->setValidator(new QRegExpValidator(ipRegex));
    result->setInputMask("000.000.000.000;_");
  }
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setText(value);
  connectActions<QString>(key, bs_action, result, sigidx);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditTextHex(const bhbkey_t& key, int value, int *pvalue, int bs_action, int sigidx, QLineEdit* result, bool applysets)
{
  if (result == NULL)
    result = new QLineEdit();
  
  if (applysets)
  {
//    QString ipRange = "(?:[0-1]?[0-9]?[0-9]|2[0-4][0-9]|25[0-5])";
//    QRegExp ipRegex("^" + ipRange + "\\." + ipRange + "\\." + ipRange + "$");
//    result->setValidator(new QRegExpValidator(ipRegex));
//    result->
    result->setInputMask("HHHHHHHH");
  }
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setText(QString("%1X").arg(value, 8, 16, QChar('0')));
  connectActions<hexfake_t>(key, bs_action, result, sigidx);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditText(const bhbkey_t& key, const char* value, char* pvalue, int maxlen, int bs_action, int sigidx, QLineEdit* result)
{
  if (result == NULL)
  {
    result = new QLineEdit();
    if (maxlen > 20)
      result->setMinimumWidth((maxlen < 40? maxlen : 40)*6);
  }
  
  char tmpbuf[1024];
  strcpy(tmpbuf, value);
  connectHashString(key, tmpbuf, pvalue, maxlen, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setText(tmpbuf);
  connectActions<char*>(key, bs_action, result, sigidx);
  return result;
}


template <class T>
QLineEdit* BSBuilderPrivate::addEditFloating(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets, bool POSITIVE)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QLineEdit();
  
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
    result->setValidator(POSITIVE? &validatorUDouble : &validatorDouble);
  }
  result->setText(QString::number(value));
  connectActions<double>(key, bs_action, result, sigidx);
  return result;
}

template <class T>
QLineEdit *BSBuilderPrivate::addEditIntegral(const bhbkey_t& key, T value, T* pvalue, int bs_action, int sigidx, QLineEdit *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QLineEdit();
  
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
    result->setValidator(&castValidator(value));
  }
  result->setText(QString::number(value));
  connectActions<T>(key, bs_action, result, sigidx);
  return result;
}



template <class T>
QAbstractSlider* BSBuilderPrivate::addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int bs_action, int sigidx, QAbstractSlider* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QSlider(horizontal? Qt::Horizontal : Qt::Vertical);
  
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  result->setRange(minvalue, maxvalue);
  if (value < minvalue)       value = minvalue;
  else if (value > maxvalue)  value = maxvalue;
  result->setValue(value);
  connectActions(key, bs_action, result, sigidx, true, 0);    // version with additiv connects to int_ slot
  return result;
}

template <class T>
QAbstractSlider* BSBuilderPrivate::addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int precision, int bs_action, int sigidx, QAbstractSlider* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QSlider(horizontal? Qt::Horizontal : Qt::Vertical);
  
  int pps[] = { 1, 10, 100, 1000, 10000 };
  if (precision < 1)  precision = 1;
  if (precision > 4)  precision = 4;
  result->setRange(int(minvalue*pps[precision]), int(maxvalue*pps[precision]));
  
  connectHash(key, &value, pvalue, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (value < minvalue)       value = minvalue;
  else if (value > maxvalue)  value = maxvalue;
  result->setValue(value*pps[precision]);
  connectActions(key, bs_action, result, sigidx, false, pps[precision]);   // version without additiv connects to float_ slot
  return result;
}



template <class T>
QComboBox* BSBuilderPrivate::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, T value, T *pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
  {
    result = new QComboBox();
  }
  
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + items.count()), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
    for (QStringList::const_iterator iter = items.begin(); iter != items.end(); ++iter)
      result->addItem(*iter);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->setCurrentIndex(value - startsfrom);
  connectActions(key, bs_action, result, sigidx, startsfrom);
  return result;
}

template <class T>
QComboBox* BSBuilderPrivate::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx, QComboBox* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
  {
    result = new QComboBox();
  }
  
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + itemscount), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  
  if (applysets)
    for (unsigned int i=0; i<itemscount; i++)
      result->addItem(items[i]);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->setCurrentIndex(value - startsfrom);
  connectActions(key, bs_action, result, sigidx, startsfrom);
  return result;
}

template <class T>
QComboBox* BSBuilderPrivate::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, T value, T* pvalue, int bs_action, int sigidx)
{
  Q_ASSERT(result->count() > 0);
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + result->count()), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->setCurrentIndex(value - startsfrom);
  connectActions(key, bs_action, result, sigidx, startsfrom);
  return result;
}

QButtonGroup* BSBuilderPrivate::addRadioGroup(const bhbkey_t& key, int startsfrom, int value, int* pvalue, int bs_action, int sigidx, int count, ...)
{
  va_list vl;
  va_start( vl, count );
  
  QButtonGroup* result = new QButtonGroup();
  for (int i=0; i<count; i++)
  {
    QAbstractButton* qab = reinterpret_cast<QAbstractButton*>(va_arg(vl, void*));
    Q_ASSERT(qab != nullptr);
    result->addButton(qab, i);
  }
  
  connectHash(key, &value, pvalue, startsfrom, startsfrom + count, bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->button(value-startsfrom)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, 0, false);
  
  va_end(vl);
  
  return result;
}

template <class T>
QButtonGroup *BSBuilderPrivate::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T *pvalue, int bs_action, int sigidx)
{
  QButtonGroup* result = new QButtonGroup();
  int count = names.count();
  for (int i=0; i<count; i++)
  {
    QAbstractButton* qab = new QRadioButton(names[i]);
    if (qab == nullptr)
      continue;
    result->addButton(qab, i);
  }
  
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + names.count()), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->button(value - startsfrom)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, startsfrom, false);
  return result;
}

template <class T>
QButtonGroup* BSBuilderPrivate::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx)
{
  QButtonGroup* result = new QButtonGroup();
  for (int i=0; i<int(itemscount); i++)
  {
    QAbstractButton* qab = new QRadioButton(items[i]);
    if (qab == nullptr)
      continue;
    result->addButton(qab, i);
  }
  
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + itemscount), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->button((int)value - startsfrom)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, startsfrom, false);
  return result;
}

template <class T>
QButtonGroup* BSBuilderPrivate::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{
  if (result == NULL)
    result = new QButtonGroup();
  int idxctr=0;
  for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
  {
    QPushButton* pb = new QPushButton(*iter);
    pb->setCheckable(true);
    result->addButton(pb, idxctr++);
  }
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + names.count()), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->button((int)value - startsfrom)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, startsfrom, false);
  return result;
}

template <class T>
QButtonGroup* BSBuilderPrivate::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{
  if (result == NULL)
    result = new QButtonGroup();
  for (unsigned int i=0; i<itemscount; i++)
  {
    QPushButton* pb = new QPushButton(items[i]);
    pb->setCheckable(true);
    result->addButton(pb, i);
  }
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + itemscount), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    result->button((int)value - startsfrom)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, startsfrom, false);
  return result;
}

/////

template <class T>
QButtonGroup* BSBuilderPrivate::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{
  if (result == NULL)
    result = new QButtonGroup();
  result->setExclusive(false);
  int idxctr=0;
  for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
  {
    QPushButton* pb = new QPushButton(*iter);
    pb->setCheckable(true);
    result->addButton(pb, idxctr++);
  }
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + names.count()), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    if ((int)value - startsfrom > 0)
    result->button((int)value - startsfrom - 1)->setChecked(true);
//  int setv = int(value) - 1 - startsfrom;
//  if (setv >= 0 && setv < names.count() && FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
//    result->button(setv)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, startsfrom, true);
  return result;
}

template <class T>
QButtonGroup* BSBuilderPrivate::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int bs_action, int sigidx, QButtonGroup *result)
{
  if (result == NULL)
    result = new QButtonGroup();
  result->setExclusive(false);
  for (unsigned int i=0; i<itemscount; i++)
  {
    QPushButton* pb = new QPushButton(items[i]);
    pb->setCheckable(true);
    result->addButton(pb, i);
  }
  connectHash(key, &value, pvalue, (T)startsfrom, (T)(startsfrom + itemscount), bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
//  int setv = int(value) - 1 - startsfrom;
//  if (setv >= 0 && setv < itemscount && FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
//    result->button(setv)->setChecked(true);
  if (FLAGFALSE(bs_action & BSBuilder::BSE_DONTPRESELECT))
    if ((int)value - startsfrom > 0)
    result->button((int)value - startsfrom - 1)->setChecked(true);
  connectActions(key, bs_action, result, sigidx, startsfrom, true);
  return result;
}



template <typename T> class SingleClassTraits;
template <> class SingleClassTraits<QxSinglesLV> { public:
                                               template <typename TX> static updatevar_fn get_updatevar_fn(){ return fillvar_lv_fn<TX>; } 
                                               template <typename TX> static updateptr_fn get_updateptr_fn(){ return fillptr_lv_fn<TX>; } 
};
template <> class SingleClassTraits<QxSinglesLS> { public:
                                               template <typename TX> static updatevar_fn get_updatevar_fn(){ return fillvar_ls_fn<TX>; } 
                                               template <typename TX> static updateptr_fn get_updateptr_fn(){ return fillptr_ls_fn<TX>; } 
};



template<typename T, class R>
R* BSBuilderPrivate::addSingles(const bhbkey_t& key, int maxcount, T min, T max, QVector<T>* pvalue, int bs_action, int sigidx, R* result, QxSinglesPrecision pps)
{
  if (result == NULL)
    result = new R(min, max, 0, maxcount);
  result->setPrecision(pps);
  
  QVector<T>  value;
  connectHashQxList(key, &value, pvalue, 
                      SingleClassTraits<R>::template get_updatevar_fn<QVector<T>>(), 
                      SingleClassTraits<R>::template get_updateptr_fn<QVector<T>>(), 
                      bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setSingles(value.size(), value.data());
  connectActions(key, bs_action, result, sigidx);
  return result;
}

template<typename T, class R>
R* BSBuilderPrivate::addSingles(const bhbkey_t& key, int mincount, int maxcount, T min, T max, QVector<T> value, QVector<T>* pvalue, int bs_action, int sigidx, R* result, QxSinglesPrecision pps)
{
  if (result == NULL)
    result = new R(min, max, mincount, maxcount);
  result->setPrecision(pps);
  
  connectHashQxList(key, &value, pvalue, 
                      SingleClassTraits<R>::template get_updatevar_fn<QVector<T>>(), 
                      SingleClassTraits<R>::template get_updateptr_fn<QVector<T>>(), 
                      bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setSingles(value.size(), value.data());
  connectActions(key, bs_action, result, sigidx);
  return result;
}



template <typename T> class PairClassTraits;
template <> class PairClassTraits<QxPairsLV> { public:
                                               template <typename TX> static updatevar_fn get_updatevar_fn(){ return fillvar_lv_fn<TX>; } 
                                               template <typename TX> static updateptr_fn get_updateptr_fn(){ return fillptr_lv_fn<TX>; } 
};
template <> class PairClassTraits<QxPairsLS> { public:
                                               template <typename TX> static updatevar_fn get_updatevar_fn(){ return fillvar_ls_fn<TX>; } 
                                               template <typename TX> static updateptr_fn get_updateptr_fn(){ return fillptr_ls_fn<TX>; } 
};

template<typename T1, typename T2, class R>
R* BSBuilderPrivate::addPairs(const bhbkey_t& key, int maxcount, T1 min1, T1 max1, T2 min2, T2 max2, QVector<QPair<T1, T2>>* pvalue, int bs_action, int sigidx, R* result, QxPairsPrecision pps1, QxPairsPrecision pps2)
{
  if (result == NULL)
    result = new R(min1, max1, min2, max2, 0, maxcount);
  result->setPrecisions(pps1, pps2);
  
  QVector<QPair<T1, T2>>  value;
  connectHashQxList(key, &value, pvalue, 
                      PairClassTraits<R>::template get_updatevar_fn<QVector<QPair<T1,T2>>>(), 
                      PairClassTraits<R>::template get_updateptr_fn<QVector<QPair<T1,T2>>>(), 
                      bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setPairs(value.size(), value.data());
  connectActions(key, bs_action, result, sigidx);
  return result;
}

template<typename T1, typename T2, class R>
R* BSBuilderPrivate::addPairs(const bhbkey_t& key, int mincount, int maxcount, T1 min1, T1 max1, T2 min2, T2 max2, QVector<QPair<T1, T2>> value, QVector<QPair<T1, T2>>* pvalue, int bs_action, int sigidx, R* result, QxPairsPrecision pps1, QxPairsPrecision pps2)
{
  if (result == NULL)
    result = new R(min1, max1, min2, max2, mincount, maxcount);
  result->setPrecisions(pps1, pps2);
  
  connectHashQxList(key, &value, pvalue, 
                      PairClassTraits<R>::template get_updatevar_fn<QVector<QPair<T1,T2>>>(), 
                      PairClassTraits<R>::template get_updateptr_fn<QVector<QPair<T1,T2>>>(), 
                      bs_action & BSBuilder::BSE_GOTODEFAULT, bs_action & BSBuilder::BSE_PTRLOCAL);
  result->setPairs(value.size(), value.data());
  connectActions(key, bs_action, result, sigidx);
  return result;
}






////////////////////////////////////////////////////////////////////

BSBuilderManualUpdater::BSBuilderManualUpdater(BSBuilderPrivate* bsbp, const bhbkey_t& _key, bool updateWidget, bool doRemit, QObject* parent):
  QObject(parent), pImpl(bsbp), key(_key), upWdg(updateWidget), upRemit(doRemit)
{
}

void BSBuilderManualUpdater::update(const QVariant& value)
{
  bhbelem_t& be = pImpl->srswImage[key];
  if (be.data != value)
  {
    be.data = value;
    if (upWdg && be.restoration_func != nullptr)
    {
      Q_ASSERT(be.restoration_widget != nullptr);
      if (be.restoration_locked)  be.restoration_widget->blockSignals(true);
      be.restoration_func(be.data, be.dataex, be.restoration_widget);
      if (be.restoration_locked)  be.restoration_widget->blockSignals(false);
    }
    if (pImpl->setsModeWrite == BSBuilder::WRITE_IMMEDIATE)
      pImpl->serialize(be);
  //  if (upRemit)
  //    locfunc_remit(key, &be);
    if (be.ptrupdater_address)
      be.ptrupdater_func(be.data, be.ptrupdater_address);
  }
}

const QVariant& BSBuilderManualUpdater::watch() const
{
  const bhbelem_t& be = pImpl->srswImage[key];
  return be.data;
}

void BSBuilderManualUpdater::updateBool(bool value){   update(value);     }
void BSBuilderManualUpdater::updateInt(int value){   update(value);     }
void BSBuilderManualUpdater::updateUInt(unsigned int value){   update(value);     }
void BSBuilderManualUpdater::updateShort(short value){   update(value);     }
void BSBuilderManualUpdater::updateUShort(unsigned short value){   update(value);     }
void BSBuilderManualUpdater::updateFloat(float value){   update(value);     }
void BSBuilderManualUpdater::updateUFloat(float value){   update(value);     }
void BSBuilderManualUpdater::updateDouble(double value){   update(value);     }
void BSBuilderManualUpdater::updateText(const QString& value){   update(value);     }
void BSBuilderManualUpdater::updateStrings(const QStringList& value){ update(value);  }
void BSBuilderManualUpdater::updateBytes(const QByteArray& value){ update(value);  }

void BSBuilderManualUpdater::updateRect(const QRect& value){ update(value);  }
void BSBuilderManualUpdater::updatePoint(const QPoint& value){   update(value);     }
void BSBuilderManualUpdater::updateSize(const QSize& value){   update(value);     }


bool            BSBuilderManualUpdater::watchBool() const { return watch().value<bool>();  }
int             BSBuilderManualUpdater::watchInt() const { return watch().value<int>();  }
int             BSBuilderManualUpdater::watchHex() const { return watch().value<int>();  }
unsigned int    BSBuilderManualUpdater::watchUInt() const { return watch().value<unsigned int>();  }
short           BSBuilderManualUpdater::watchShort() const { return watch().value<short>();  }
unsigned short  BSBuilderManualUpdater::watchUShort() const { return watch().value<unsigned short>();  }
float           BSBuilderManualUpdater::watchFloat() const { return watch().value<float>();  }
float           BSBuilderManualUpdater::watchUFloat() const { return watch().value<float>();  }
double          BSBuilderManualUpdater::watchDouble() const { return watch().value<double>();  }
QString         BSBuilderManualUpdater::watchText() const { return watch().value<QString>();  }
QStringList     BSBuilderManualUpdater::watchStrings() const { return watch().value<QStringList>();  }
QByteArray      BSBuilderManualUpdater::watchBytes() const { return watch().value<QByteArray>();  }

QRect           BSBuilderManualUpdater::watchRect() const { return watch().value<QRect>();  }
QPoint          BSBuilderManualUpdater::watchPoint() const { return watch().value<QPoint>();  }
QSize           BSBuilderManualUpdater::watchSize() const { return watch().value<QSize>();  }
