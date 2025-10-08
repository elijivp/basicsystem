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

#include "bswcortages.h"

#include <QDebug>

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
        /// QString
template <> QString   bhbkey_pack<QString>(const QString& key){ return key; }
template <> QString   bhbkey_unpack<QString>(const QString& str){ return str; }
template <> QString   bhbkey_emptyvalue<QString>(){ return ""; }
template <> QString   bhbkey_fromproperty(const QVariant& var){ return var.toString(); }
#endif



enum  { SD_ELEMENTARY, SD_CORTAGE, SD_VECTOR, SD_STRINGLIST, SD_BYTEARRAY, SD_VST, SD_READED_BUT_UNKNOWN, SD_  };



struct bhbdataex_t;
struct hexfake_t{  unsigned int v; };
struct bsszmem_t{  void* v; };
inline void  deploy(bsszmem_t** p, unsigned int limit)
{
  unsigned long deplsize = limit + sizeof(unsigned int);
  char* mem = new char[deplsize + 1];
  {
    char* mv = mem;
    *((unsigned int*)mv) = limit;
    mv += sizeof(unsigned int);
    *mv = '\0';
    *(mv + limit) = '\0';
  }
  (*p)->v = mem;
}
inline void         release(bsszmem_t* p){  delete [](char*)p->v;  }
inline char*        str(bsszmem_t* p){  return ((char*)p->v + sizeof(unsigned int));  }
inline const char*  str(const bsszmem_t* p){  return ((const char*)p->v + sizeof(unsigned int));  }
inline int          limit(const bsszmem_t* p){  return *(unsigned int*)p->v;  }
void  copy(bsszmem_t* p, const bsszmem_t* cpy)
{
  strncpy(str(p), str(cpy), limit(p));
}
void  copy(bsszmem_t* p, const char* cpy)
{
  strncpy(str(p), cpy, limit(p));
}
void  copy(char* dst, const bsszmem_t* p)
{
  strcpy(dst, str(p));
}


Q_DECLARE_TYPEINFO(vstpack_i_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_f_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_ii_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_if_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_fi_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_ff_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_iii_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_iif_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_ifi_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_iff_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_fff_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_iiii_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_iiif_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_iiff_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_ifff_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_ffii_t, Q_PRIMITIVE_TYPE);
Q_DECLARE_TYPEINFO(vstpack_ffff_t, Q_PRIMITIVE_TYPE);


template <typename T>
void  local_recopier_fromstring(const QString& src, void* data);
template <typename T>
void  local_recopier_tostring(const void* data, QString* dst);

#define SIMPLE_TYPE_CASTER(type, oper) \
  template <> void  local_recopier_fromstring<type>(const QString& src, void* data){  *(type*)data = src.to##oper();  } \
  template <> void  local_recopier_tostring<type>(const void* data, QString* dst){  *dst = QString("%1").arg(*(type*)data).toUtf8(); }
SIMPLE_TYPE_CASTER(int, Int)
SIMPLE_TYPE_CASTER(unsigned, UInt)
SIMPLE_TYPE_CASTER(short, Int)
SIMPLE_TYPE_CASTER(unsigned short, UInt)
SIMPLE_TYPE_CASTER(float, Float)
SIMPLE_TYPE_CASTER(double, Double)
//  template <> void  local_recopier_fromstring<QString>(const QString& src, void* data){  *(QString*)data = src;  }
//  template <> void  local_recopier_tostring<QString>(const void* data, QString* dst){  *dst = *(QString*)data; }
  template <> void  local_recopier_fromstring<bool>(const QString& src, void* data){ if (src == QLatin1String("true")) *(bool*)data = true; else if (src == QLatin1String("false")) *(bool*)data = false; else *(bool*)data = src.toInt() != 0;  }
  template <> void  local_recopier_tostring<bool>(const void* data, QString* dst){  *dst = *(const bool*)data? "true" : "false"; }
  template <> void  local_recopier_fromstring<hexfake_t>(const QString& src, void* data){  ((hexfake_t*)data)->v = src.toUInt(nullptr, 16); }
  template <> void  local_recopier_tostring<hexfake_t>(const void* data, QString* dst){  *dst = QString("%1").arg(((hexfake_t*)data)->v, 0, 16, QChar('0')); }
  template <> void  local_recopier_fromstring<char*>(const QString& src, void* data){  strcpy((char*)data, src.toUtf8().data());  }
  template <> void  local_recopier_tostring<char*>(const void* data, QString* dst){  *dst = (const char*)data; }
//  template <> void  local_recopier_fromstring<vstpack_i_t>(const QString& src, void* data){  ((vstpack_i_t*)data)->v = src.toInt(nullptr, 16);  }
//  template <> void  local_recopier_tostring<vstpack_i_t>(const void* data, QString* dst){  *dst = QString("%1").arg(((vstpack_i_t*)data)->v); }
  template <> void  local_recopier_fromstring<vstpack_f_t>(const QString& src, void* data){  ((vstpack_f_t*)data)->v = src.toInt(nullptr, 16);  }
  template <> void  local_recopier_tostring<vstpack_f_t>(const void* data, QString* dst){  *dst = QString("%1").arg(((vstpack_f_t*)data)->v); }
  template <> void  local_recopier_fromstring<bsszmem_t>(const QString& src, void* data){ copy((bsszmem_t*)data, src.toUtf8().data()); }
  template <> void  local_recopier_tostring<bsszmem_t>(const void* data, QString* dst){  *dst = str((const bsszmem_t*)data); }

template <typename T>
void  local_recopier_fromfile(const QString& src, void* dst){  return local_recopier_fromstring<T>(src, dst);  }
template <typename T>
void  local_recopier_tofile(const void* data, QString* dst){  return local_recopier_tostring<T>(data, dst);  }


typedef void            (*fnp_ttmove_t)(const void* same_type_src, void* same_type_dst);
typedef void            (*fnp_assign_dealloc_t)(void* dst);
typedef void            (*fnp_assign_in2out_t)(const void* src, void* dst);
typedef void            (*fnp_assign_out2in_t)(const void* src, void* dst);

typedef void            (*fnp_fromstring_t)(const QString& src, void* data);
typedef void            (*fnp_tostring_t)(const void* data, QString* dst);
typedef void            (*fnp_fromfile_t)(const QString& src, void* data);
typedef void            (*fnp_tofile_t)(const void* data, QString* dst);

typedef int             (*fnp_toint_t)(const void* data);
typedef void            (*fnp_fromint_t)(int, void* data);
typedef bool            (*fnp_tobool_t)(const void* data);
typedef void            (*fnp_frombool_t)(bool, void* data);
typedef float           (*fnp_tofloat_t)(const void* data);
typedef void            (*fnp_fromfloat_t)(float, void* data);
typedef double          (*fnp_todouble_t)(const void* data);
typedef void            (*fnp_fromdouble_t)(double, void* data);
typedef short           (*fnp_toshort_t)(const void* data);
typedef void            (*fnp_fromshort_t)(short, void* data);
typedef unsigned int    (*fnp_touint_t)(const void* data);
typedef void            (*fnp_fromuint_t)(unsigned int, void* data);
typedef unsigned short  (*fnp_toushort_t)(const void* data);
typedef void            (*fnp_fromushort_t)(unsigned short, void* data);




struct dataops_t
{
  int                 _sd_debug;
  fnp_ttmove_t        fnp_ttmove;
  fnp_fromstring_t    fnp_fromstring;
  fnp_tostring_t      fnp_tostring;
  QString*            fnp_tostring_preallocated;
//  fnp_fromfile_t      fnp_fromfile;
//  fnp_tofile_t        fnp_tofile;
  
  fnp_toint_t         fnp_toint;
  fnp_fromint_t       fnp_fromint;
  fnp_tobool_t        fnp_tobool;
  fnp_frombool_t      fnp_frombool;
  fnp_tofloat_t       fnp_tofloat;
  fnp_fromfloat_t     fnp_fromfloat;
  fnp_todouble_t      fnp_todouble;
  fnp_fromdouble_t    fnp_fromdouble;
  fnp_toshort_t       fnp_toshort;
  fnp_fromshort_t     fnp_fromshort;
  fnp_touint_t        fnp_touint;
  fnp_fromuint_t      fnp_fromuint;
  fnp_toushort_t      fnp_toushort;
  fnp_fromushort_t    fnp_fromushort;
};

typedef void  (*fnp_towidget_t)(const void* data, const dataops_t&, const bhbdataex_t&, bool* noaction, QObject* result);


template <typename T>
void  fn_copy(const void*  data, void* dst){  *(T*)dst = *(const T*)data;  }
template <typename T>
void  fn_fromstring(const QString& src, void* data);
template <typename T>
void  fn_tostring(const void* data, QString* dst);

//template <typename T>
//class BSEssentiallyConvertable
//{
//public:
//  static T&         cast(const void* data){ return *(T*)data; }
//  static const T&   ccast(const void* data){ return *(const T*)data; }
  
//  static int              fn_toint(const void* data){  return *(const T*)data;  }
//  static void             fn_fromint(int v, void* data){ *(T*)data = v; }
//  static bool             fn_tobool(const void* data){  return *(const T*)data;  }
//  static void             fn_frombool(bool v, void* data){ *(T*)data = v; }
//  static float            fn_tofloat(const void* data){  return *(const T*)data;  }
//  static void             fn_fromfloat(float v, void* data){ *(T*)data = v; }
//  static double           fn_todouble(const void* data){  return *(const T*)data;  }
//  static void             fn_fromdouble(double v, void* data){ *(T*)data = v; }
//  static short            fn_toshort(const void* data){  return *(const T*)data;  }
//  static void             fn_fromshort(short v, void* data){ *(T*)data = v; }
//  static unsigned int     fn_touint(const void* data){  return *(const T*)data;  }
//  static void             fn_fromuint(unsigned int v, void* data){ *(T*)data = v; }
//  static unsigned short   fn_toushort(const void* data){  return *(const T*)data;  }
//  static void             fn_fromushort(unsigned short v, void* data){ *(T*)data = v; }
//};


template <typename T>
class BSInTraits
{
public:
  static const int  SD = SD_ELEMENTARY;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(T*)same_type_dst = *(const T*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data){ local_recopier_fromstring<T>(src, data); }
  static void             fn_tostring(const void* data, QString* dst){ local_recopier_tostring<T>(data, dst); }
//  static void             fn_fromfile(const QString& src, void* data){ local_recopier_fromfile<T>(src, data); }
//  static void             fn_tofile(const void* data, QString* dst){ local_recopier_tofile<T>(data, dst); }
public:
  static int              fn_toint(const void* data){  return *(const T*)data;  }
  static void             fn_fromint(int v, void* data){ *(T*)data = v; }
  static bool             fn_tobool(const void* data){  return *(const T*)data;  }
  static void             fn_frombool(bool v, void* data){ *(T*)data = v; }
  static float            fn_tofloat(const void* data){  return *(const T*)data;  }
  static void             fn_fromfloat(float v, void* data){ *(T*)data = v; }
  static double           fn_todouble(const void* data){  return *(const T*)data;  }
  static void             fn_fromdouble(double v, void* data){ *(T*)data = v; }
  static short            fn_toshort(const void* data){  return *(const T*)data;  }
  static void             fn_fromshort(short v, void* data){ *(T*)data = v; }
  static unsigned int     fn_touint(const void* data){  return *(const T*)data;  }
  static void             fn_fromuint(unsigned int v, void* data){ *(T*)data = v; }
  static unsigned short   fn_toushort(const void* data){  return *(const T*)data;  }
  static void             fn_fromushort(unsigned short v, void* data){ *(T*)data = v; }
};

template <typename T>
class BSSubTraitsExtracteable
{
public:
  static const int  SD = SD_ELEMENTARY;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(T*)same_type_dst = *(const T*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data){ local_recopier_fromstring<T>(src, data); }
  static void             fn_tostring(const void* data, QString* dst){ local_recopier_tostring<T>(data, dst); }
//  static void             fn_fromfile(const QString& src, void* data){ local_recopier_fromfile<T>(src, data); }
//  static void             fn_tofile(const void* data, QString* dst){ local_recopier_tofile<T>(data, dst); }
public:
  static int              fn_toint(const void* data){  return ((const T*)data)->v;  }
  static void             fn_fromint(int v, void* data){ ((T*)data)->v = v; }
  static bool             fn_tobool(const void* data){  return ((const T*)data)->v;  }
  static void             fn_frombool(bool v, void* data){ ((T*)data)->v = v; }
  static float            fn_tofloat(const void* data){  return ((const T*)data)->v;  }
  static void             fn_fromfloat(float v, void* data){ ((T*)data)->v = v; }
  static double           fn_todouble(const void* data){  return ((const T*)data)->v;  }
  static void             fn_fromdouble(double v, void* data){ ((T*)data)->v = v; }
  static short            fn_toshort(const void* data){  return ((const T*)data)->v;  }
  static void             fn_fromshort(short v, void* data){ ((T*)data)->v = v; }
  static unsigned int     fn_touint(const void* data){  return ((const T*)data)->v;  }
  static void             fn_fromuint(unsigned int v, void* data){ ((T*)data)->v = v; }
  static unsigned short   fn_toushort(const void* data){  return ((const T*)data)->v;  }
  static void             fn_fromushort(unsigned short v, void* data){ ((T*)data)->v = v; }
};

template <> 
class BSInTraits<hexfake_t>: public BSSubTraitsExtracteable<hexfake_t>
{};
//template <> class BSInTraits<vstpack_i_t>: public BSSubTraitsExtracteable<vstpack_i_t>
//{};
//template <> class BSInTraits<vstpack_f_t>: public BSSubTraitsExtracteable<vstpack_f_t>
//{};

class BSSubTraitsNotnumeric
{
public:
  static int              fn_toint(const void*){  return 0;  }
  static void             fn_fromint(int, void*){  }
  static bool             fn_tobool(const void*){  return 0;  }
  static void             fn_frombool(bool, void*){  }
  static float            fn_tofloat(const void*){  return 0;  }
  static void             fn_fromfloat(float, void*){  }
  static double           fn_todouble(const void*){  return 0;  }
  static void             fn_fromdouble(double, void*){  }
  static short            fn_toshort(const void*){  return 0;  }
  static void             fn_fromshort(short, void*){  }
  static unsigned int     fn_touint(const void*){  return 0;  }
  static void             fn_fromuint(unsigned int, void*){  }
  static unsigned short   fn_toushort(const void*){  return 0;  }
  static void             fn_fromushort(unsigned short, void*){  }
};


template <>
class BSInTraits<QString>
{
public:
  static const int  SD = SD_ELEMENTARY;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(QString*)same_type_dst = *(const QString*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data){ *(QString*)data = src; }
  static void             fn_tostring(const void* data, QString* dst){ *dst = *(const QString*)data; }
//  static void             fn_fromfile(const QString& src, void* data){ *(QString*)data = src; }
//  static void             fn_tofile(const void* data, QString* dst){ *dst = *(const QString*)data; }
public:
  static int              fn_toint(const void* data){  return ((QString*)data)->toInt();  }
  static void             fn_fromint(int v, void* data){ *(QString*)data = QString::number(v); }
  static bool             fn_tobool(const void* data){  return ((QString*)data)->toInt();  }
  static void             fn_frombool(bool v, void* data){ *(QString*)data = v? "1" : "0"; }
  static float            fn_tofloat(const void* data){ return ((QString*)data)->toFloat();  }
  static void             fn_fromfloat(float v, void* data){ *(QString*)data = QString::number(v); }
  static double           fn_todouble(const void* data){  return ((QString*)data)->toDouble(); }
  static void             fn_fromdouble(double v, void* data){ *(QString*)data = QString::number(v); }
  static short            fn_toshort(const void* data){  return ((QString*)data)->toShort();  }
  static void             fn_fromshort(short v, void* data){ *(QString*)data = QString::number(v); }
  static unsigned int     fn_touint(const void* data){  return ((QString*)data)->toUInt(); }
  static void             fn_fromuint(unsigned int v, void* data){ *(QString*)data = QString::number(v); }
  static unsigned short   fn_toushort(const void* data){  return ((QString*)data)->toUShort();  }
  static void             fn_fromushort(unsigned short v, void* data){ *(QString*)data = QString::number(v); }
};

template <>
class BSInTraits<bsszmem_t>: public BSSubTraitsNotnumeric 
{
public:
  static const int  SD = SD_ELEMENTARY;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ copy((bsszmem_t*)same_type_dst, (const bsszmem_t*)same_type_src); }
  static void             fn_fromstring(const QString& src, void* data){ local_recopier_fromstring<bsszmem_t>(src, data); }
  static void             fn_tostring(const void* data, QString* dst){ local_recopier_tostring<bsszmem_t>(data, dst); }
//  static void             fn_fromfile(const QString& src, void* data){ local_recopier_fromfile<bsszmem_t>(src, data); }
//  static void             fn_tofile(const void* data, QString* dst){ local_recopier_tofile<bsszmem_t>(data, dst); }
};

template <> class BSInTraits<QStringList>: public BSSubTraitsNotnumeric 
{
public:
  static const int  SD = SD_STRINGLIST;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(QStringList*)same_type_dst = *(const QStringList*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data)
  {
    QStringList* dst = (QStringList*)data;
    dst->clear();
    int idx=0, lidx=-1;
    while (idx < src.size())
    {
      idx = src.indexOf("\\;", lidx+1);
      if (idx == -1)
      {
        if (src.size() - (lidx+1) > 0)
          dst->append(src.mid(lidx+1));
        break;
      }
      dst->append(src.mid(lidx+1, idx - (lidx+1)));
      lidx = idx + 1;
    }
//    qDebug()<<"FROMstring: "<<*dst;
  }
  static void             fn_tostring(const void* data, QString* dst)
  {
    const QStringList* src = (const QStringList*)data;
    dst->clear();
    dst->reserve(2048);
    for (int i=0; i<src->size(); i++)
    {
      dst->append((*src)[i]);
      dst->append("\\;");
    }
    dst->chop(2);
//    qDebug()<<"TOstring: "<<*dst;
  }
};

template <> class BSInTraits<QByteArray>: public BSSubTraitsNotnumeric 
{
public:
  static const int  SD = SD_BYTEARRAY;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(QByteArray*)same_type_dst = *(const QByteArray*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data)
  {
    QByteArray* dst = (QByteArray*)data;
    dst->clear();
    QByteArray bsrc(src.toLatin1());
    int idx = bsrc.startsWith("\\xx") ? 4 : 0;
    int len = bsrc.length() % 2 ? bsrc.length() - 1 : bsrc.length();
    for (int i=idx; i<len;)
    {
      char bp[2];
      for (int j=0; j<2; j++, i++)
        bp[j] =   bsrc[i] >= '0' && bsrc[i] <= '9' ? bsrc[i] - '0' : 
                  bsrc[i] >= 'a' && bsrc[i] <= 'f' ? bsrc[i] - 'a' + 10 : 
                  bsrc[i] >= 'A' && bsrc[i] <= 'F' ? bsrc[i] - 'A' + 10 : 0;
      dst->push_back(bp[0] | (bp[1] << 4));
    }
  }
  static void             fn_tostring(const void* data, QString* dst)
  {
    const QByteArray* src = (const QByteArray*)data;
    dst->clear();
    dst->reserve(src->length()*2 + 12);
    dst->push_back("\\xx");
    for (int i=0; i<src->count(); i++)
    {
      char bp[] = { (char)(src->at(i) & 0xF), (char)((src->at(i)>>4) & 0xF) };
      for (int j=1; j>=0; j--)
        dst->push_back( bp[j] < 10 ? char('0' + bp[j]) : char('A' + (bp[j]-10)));
    }
  }
};

template <> class BSInTraits<QVector<int>>: public BSSubTraitsNotnumeric
{
public:
  static const int  SD = SD_VECTOR;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(QByteArray*)same_type_dst = *(const QByteArray*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data){ Q_ASSERT(false); /*??? VSTraits<int>::convert(src, (int*)data);*/ }
  static void             fn_tostring(const void* data, QString* dst){ Q_ASSERT(false); /*???  VSTraits<int>::convert(*(const int*)data, dst);*/ }
};
template <> class BSInTraits<QVector<float>>: public BSSubTraitsNotnumeric
{
public:
  static const int  SD = SD_VECTOR;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(QByteArray*)same_type_dst = *(const QByteArray*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data){ Q_ASSERT(false); /*???  VSTraits<float>::convert(src, (float*)data);*/ }
  static void             fn_tostring(const void* data, QString* dst){  Q_ASSERT(false); /*??? VSTraits<float>::convert(*(const float*)data, dst);*/ }
};


template <typename T>
class BSInTraitsVST: public BSSubTraitsNotnumeric
{
public:
  static const int  SD = SD_VST;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(T*)same_type_dst = *(const T*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* dst){ VSTraits<T>::convert(src, (T*)dst); }
  static void             fn_tostring(const void* src, QString* dst){ VSTraits<T>::convert(*(const T*)src, dst); }
};

template <> class BSInTraits<vstpack_i_t>: public BSInTraitsVST<vstpack_i_t> {};
template <> class BSInTraits<vstpack_f_t>: public BSInTraitsVST<vstpack_f_t> {};
template <> class BSInTraits<vstpack_ii_t>: public BSInTraitsVST<vstpack_ii_t> {};
template <> class BSInTraits<vstpack_if_t>: public BSInTraitsVST<vstpack_if_t> {};
template <> class BSInTraits<vstpack_fi_t>: public BSInTraitsVST<vstpack_fi_t> {};
template <> class BSInTraits<vstpack_ff_t>: public BSInTraitsVST<vstpack_ff_t> {};
template <> class BSInTraits<vstpack_iii_t>: public BSInTraitsVST<vstpack_iii_t> {};
template <> class BSInTraits<vstpack_iif_t>: public BSInTraitsVST<vstpack_iif_t> {};
template <> class BSInTraits<vstpack_ifi_t>: public BSInTraitsVST<vstpack_ifi_t> {};
template <> class BSInTraits<vstpack_iff_t>: public BSInTraitsVST<vstpack_iff_t> {};
template <> class BSInTraits<vstpack_fff_t>: public BSInTraitsVST<vstpack_fff_t> {};
template <> class BSInTraits<vstpack_iiii_t>: public BSInTraitsVST<vstpack_iiii_t> {};
template <> class BSInTraits<vstpack_iiif_t>: public BSInTraitsVST<vstpack_iiif_t> {};
template <> class BSInTraits<vstpack_iiff_t>: public BSInTraitsVST<vstpack_iiff_t> {};
template <> class BSInTraits<vstpack_ifff_t>: public BSInTraitsVST<vstpack_ifff_t> {};
template <> class BSInTraits<vstpack_ffii_t>: public BSInTraitsVST<vstpack_ffii_t> {};
template <> class BSInTraits<vstpack_ffff_t>: public BSInTraitsVST<vstpack_ffff_t> {};


template <> class BSInTraits<BSCortages>: public BSSubTraitsNotnumeric 
{
public:
  static const int  SD = SD_CORTAGE;
public:
  static void             fn_ttmove(const void* same_type_src, void* same_type_dst){ *(BSCortages*)same_type_dst = *(const BSCortages*)same_type_src; }
  static void             fn_fromstring(const QString& src, void* data){ ((BSCortages*)data)->extractString(src); }
  static void             fn_tostring(const void* data, QString* dst){ *dst = ((BSCortages*)data)->collectString(); }
};





template <typename T>
class   ConnectAllocator
{
  const T&  valdef;
  T*        valrem;
public:
  ConnectAllocator(const T& valueDefault, T* valueRemote): valdef(valueDefault), valrem(valueRemote){}
  typedef   T             interface_src_type_t;
  typedef   T             interface_dst_type_t;
  typedef   T             inner_type_t;
  void*            allocate(){ return new T; }
  static void      fn_assign_deallocate(void* ptr){ delete (T*)ptr; }
  static void      fn_assign_in2out(const void* src, void* dst){ BSInTraits<T>::fn_ttmove(src, dst); }
  static void      fn_assign_out2in(const void* src, void* dst){ BSInTraits<T>::fn_ttmove(src, dst); }
  
  const interface_src_type_t*   valueDefault(){ return &valdef; }
  interface_dst_type_t*         valueRemote(){ return valrem; }
  void             transferDefaultRemote(){ if (valrem) *(T*)valrem = valdef; }
};

template <>
class   ConnectAllocator<char*>
{
  const char* valdef;
  char*       valrem;
  int         limit;
public:
  ConnectAllocator(const char* valueDefault, char* valueRemote, int maxstrlen): 
          valdef(valueDefault), valrem(valueRemote), limit(maxstrlen) {}
  typedef   const char*   interface_src_type_t;
  typedef   char*         interface_dst_type_t;
  typedef   bsszmem_t     inner_type_t;
  void*            allocate(){ bsszmem_t* result = new bsszmem_t;  deploy(&result, limit); return result; }    
  static void      fn_assign_deallocate(void* ptr){ release((bsszmem_t*)ptr); delete (bsszmem_t*)ptr; }
  static void      fn_assign_in2out(const void* src, void* dst){ copy((char*)dst, (bsszmem_t*)src); }
  static void      fn_assign_out2in(const void* src, void* dst){ copy((bsszmem_t*)dst, (const char*)src); }
  
  interface_src_type_t    valueDefault(){ return valdef; }
  interface_dst_type_t    valueRemote(){ return valrem; }
  void             transferDefaultRemote(){ if (valrem) strcpy(valrem, valdef); }
};

template <typename T>
class   ConnectAllocatorCortageVST
{
  const QVector<T>&  valdef;
  QVector<T>*        valrem;
public:
  ConnectAllocatorCortageVST(const QVector<T>& valueDefault, QVector<T>* valueRemote): valdef(valueDefault), valrem(valueRemote){}
public:
  typedef   QVector<T>    interface_src_type_t;
  typedef   QVector<T>    interface_dst_type_t;
  typedef   BSCortages    inner_type_t;
  void*            allocate(){ return new BSCortages(VSTraits<T>::FIELDS, VSTraits<T>::MODE); }
  static void      fn_assign_deallocate(void* ptr){ delete (BSCortages*)ptr; }
  static void      fn_assign_in2out(const void* insrc, void* outdst)
  {
    interface_dst_type_t*  vector = (interface_dst_type_t*)outdst;
    const BSCortages* insrc_ctg = (const BSCortages*)insrc;
    vector->resize(insrc_ctg->size());
    insrc_ctg->getCortagesRaw(insrc_ctg->size(), vector->data()); 
  }
  static void      fn_assign_out2in(const void* outsrc, void* indst)
  { 
    const interface_dst_type_t*  vector = (const interface_dst_type_t*)outsrc;
    ((inner_type_t*)indst)->setCortagesRaw(vector->size(), vector->data()); 
  }
  
  const interface_src_type_t*   valueDefault(){ return &valdef; }
  interface_dst_type_t*         valueRemote(){ return valrem; }
  void             transferDefaultRemote(){ if (valrem) *valrem = valdef; }
};


template <> class   ConnectAllocator<QVector<int>>: public ConnectAllocatorCortageVST<int> { public: ConnectAllocator(const QVector<int>& vd, QVector<int>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<float>>: public ConnectAllocatorCortageVST<float>  { public: ConnectAllocator(const QVector<float>& vd, QVector<float>* vr): ConnectAllocatorCortageVST(vd, vr){} };

template <> class   ConnectAllocator<QVector<vstpack_i_t>>: public ConnectAllocatorCortageVST<vstpack_i_t> { public: ConnectAllocator(const QVector<vstpack_i_t>& vd, QVector<vstpack_i_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_f_t>>: public ConnectAllocatorCortageVST<vstpack_f_t> { public: ConnectAllocator(const QVector<vstpack_f_t>& vd, QVector<vstpack_f_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_ii_t>>: public ConnectAllocatorCortageVST<vstpack_ii_t> { public: ConnectAllocator(const QVector<vstpack_ii_t>& vd, QVector<vstpack_ii_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_if_t>>: public ConnectAllocatorCortageVST<vstpack_if_t> { public: ConnectAllocator(const QVector<vstpack_if_t>& vd, QVector<vstpack_if_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_fi_t>>: public ConnectAllocatorCortageVST<vstpack_fi_t> { public: ConnectAllocator(const QVector<vstpack_fi_t>& vd, QVector<vstpack_fi_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_ff_t>>: public ConnectAllocatorCortageVST<vstpack_ff_t> { public: ConnectAllocator(const QVector<vstpack_ff_t>& vd, QVector<vstpack_ff_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_iii_t>>: public ConnectAllocatorCortageVST<vstpack_iii_t> { public: ConnectAllocator(const QVector<vstpack_iii_t>& vd, QVector<vstpack_iii_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_iif_t>>: public ConnectAllocatorCortageVST<vstpack_iif_t> { public: ConnectAllocator(const QVector<vstpack_iif_t>& vd, QVector<vstpack_iif_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_ifi_t>>: public ConnectAllocatorCortageVST<vstpack_ifi_t> { public: ConnectAllocator(const QVector<vstpack_ifi_t>& vd, QVector<vstpack_ifi_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_iff_t>>: public ConnectAllocatorCortageVST<vstpack_iff_t> { public: ConnectAllocator(const QVector<vstpack_iff_t>& vd, QVector<vstpack_iff_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_fff_t>>: public ConnectAllocatorCortageVST<vstpack_fff_t> { public: ConnectAllocator(const QVector<vstpack_fff_t>& vd, QVector<vstpack_fff_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_iiii_t>>: public ConnectAllocatorCortageVST<vstpack_iiii_t> { public: ConnectAllocator(const QVector<vstpack_iiii_t>& vd, QVector<vstpack_iiii_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_iiif_t>>: public ConnectAllocatorCortageVST<vstpack_iiif_t> { public: ConnectAllocator(const QVector<vstpack_iiif_t>& vd, QVector<vstpack_iiif_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_iiff_t>>: public ConnectAllocatorCortageVST<vstpack_iiff_t> { public: ConnectAllocator(const QVector<vstpack_iiff_t>& vd, QVector<vstpack_iiff_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_ifff_t>>: public ConnectAllocatorCortageVST<vstpack_ifff_t> { public: ConnectAllocator(const QVector<vstpack_ifff_t>& vd, QVector<vstpack_ifff_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_ffii_t>>: public ConnectAllocatorCortageVST<vstpack_ffii_t> { public: ConnectAllocator(const QVector<vstpack_ffii_t>& vd, QVector<vstpack_ffii_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };
template <> class   ConnectAllocator<QVector<vstpack_ffff_t>>: public ConnectAllocatorCortageVST<vstpack_ffff_t> { public: ConnectAllocator(const QVector<vstpack_ffff_t>& vd, QVector<vstpack_ffff_t>* vr): ConnectAllocatorCortageVST(vd, vr){} };



struct  bhbdataex_t
{
  int           additiv;
  int           special;
  bool          esup_check;
  bool          esup_register_next_action;
};

struct bhbelem_t
{
  QString             writedesc;
  
  /// act_ fields sets by connect_widget
  IBSFeedback*        feedback;
  
  /// 0 - no, 1 - yes, 2 - only yes (example: click buttons)
  enum  { BANNED_BY_NOWIDGET=0x1, BANNED_MANUAL=0x2 }; // ign_true in use as bitmask
  int                 serialize_banned;
  
  void*               default_data_copy;
  void*               data;
  bool                data_contains;
  QString             data_origin;
  bool                data_prer;
  bhbdataex_t         dataex;
  dataops_t           dataops;
  
  fnp_assign_dealloc_t  fnp_assign_dealloc;
  fnp_assign_in2out_t   fnp_assign_in2out;
  fnp_assign_out2in_t   fnp_assign_out2in;
  void*                 param_assign_in2out_outaddress;
  
  fnp_towidget_t        fnp_towidget;               // can be null
  QObject*              param_towidget_widget;      // can be null
  bool                  param_towidget_ntbelocked;
  
};

Q_DECLARE_TYPEINFO(bhbelem_t, Q_MOVABLE_TYPE);

template <class T>
void   updatewdg_edit(const void* data, const dataops_t& cc, const bhbdataex_t&, bool*, QObject* dst)
{
  QString text;
  cc.fnp_tostring(data, &text);
  ((QLineEdit*)dst)->setText(text);
}

//template <>   void  updatewdg_edit<char*>(const QVariant& from, const bhbdataex_t&, QObject* result)
//{
//  ((QLineEdit*)result)->setText(from.toByteArray().data());
//}

static void updatewdg_abchecked_bool(const void* data, const dataops_t& cc, const bhbdataex_t&, bool*, QObject* result)
{ ((QAbstractButton*)result)->setChecked(cc.fnp_tobool(data));  }
static void updatewdg_abchecked_int(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool*, QObject* result)
{ ((QAbstractButton*)result)->setChecked(cc.fnp_toint(data) - dex.additiv);  }
static void updatewdg_btngroup(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool* noaction, QObject* result)
{
  int idchecked = cc.fnp_toint(data) - dex.additiv;
  if (idchecked != ((QButtonGroup*)result)->checkedId())
//    ((QButtonGroup*)result)->button(idchecked)->setChecked(true);
    ((QButtonGroup*)result)->button(idchecked)->click();
  else
    *noaction = true;
}
static void updatewdg_btngroupucx(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool* noaction, QObject* result)
{
  int idata = cc.fnp_toint(data);
  int cid = ((QButtonGroup*)result)->checkedId();
//  qDebug()<<idata<<dex.special<<dex.additiv<<"            "<<cid;
  if (idata == dex.special)
  {
    if (cid != -1)
      ((QButtonGroup*)result)->button(cid)->click();
    else
      *noaction = true;
  }
  else
  {
    int idchecked = idata - dex.additiv;
    if (cid != idchecked)
    {
      if (cid != -1)
      {
        ((QButtonGroup*)result)->blockSignals(true);
        ((QButtonGroup*)result)->button(cid)->click();
        ((QButtonGroup*)result)->blockSignals(false);
      }
      ((QButtonGroup*)result)->button(idchecked)->click();
    }
    else
      *noaction = true;
//    qDebug()<<"CHEEEEEEEEEEEEKING: "<<idchecked<<((QButtonGroup*)result)->button(idchecked)->text();
  }
}
static void updatewdg_buttonsbits(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool* noaction, QObject* result)
{
  int bitset = cc.fnp_toint(data) - dex.additiv;
  if (bitset != ((QButtonsBits*)result)->bitset())
//    ((QButtonGroup*)result)->button(idchecked)->setChecked(true);
    ((QButtonsBits*)result)->setBitset(bitset);
  else
    *noaction = true;
}
static void updatewdg_spinbox(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool*, QObject* result)
{ ((QSpinBox*)result)->setValue(cc.fnp_toint(data) - dex.additiv); }
static void updatewdg_doublespinbox(const void* data, const dataops_t& cc, const bhbdataex_t& /*dex*/, bool*, QObject* result)
{ ((QDoubleSpinBox*)result)->setValue(cc.fnp_todouble(data)); }
static void updatewdg_combobox(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool* noaction, QObject* result)
{
  int id = cc.fnp_toint(data) - dex.additiv;
  if (id != ((QComboBox*)result)->currentIndex())
    ((QComboBox*)result)->setCurrentIndex(id);
  else
    *noaction = true;
}
static void updatewdg_tabbar(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool* noaction, QObject* result)
{
  int id = cc.fnp_toint(data) - dex.additiv;
  if (id != ((QTabBar*)result)->currentIndex())
    ((QTabBar*)result)->setCurrentIndex(id);
  else
    *noaction = true;
}
static void updatewdg_tabwidget(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool*, QObject* result)
{
  int id = cc.fnp_toint(data) - dex.additiv;
  ((QTabWidget*)result)->setCurrentIndex(id);
}
static void updatewdg_slider_int(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool*, QObject* result)
{
  int id = cc.fnp_toint(data) - dex.additiv;
  ((QAbstractSlider*)result)->setValue(id);
}
static void updatewdg_slider_float(const void* data, const dataops_t& cc, const bhbdataex_t& dex, bool*, QObject* result)
{
  int id = int(cc.fnp_tofloat(data)*(dex.additiv));
  ((QAbstractSlider*)result)->setValue(id);
}
static void updatewdg_splitter(const void* data, const dataops_t& cc, const bhbdataex_t& /*dex*/, bool*, QObject* result)
{
  Q_ASSERT(cc._sd_debug == SD_CORTAGE);
//  const QVector<vstpack_i_t>* vp = (const QVector<vstpack_i_t>*)data;
//  QList<int> slist;
//  for (int i=0; i<vp->size(); i++)
//    slist.append((*vp)[i].v);
//  ((QSplitter*)result)->setSizes(slist);
  const BSCortages* vp = (const BSCortages*)data;
  QList<int> slist;
  for (int i=0; i<vp->size(); i++)
    slist.append(vp->int_at(i, 0));
  ((QSplitter*)result)->setSizes(slist);
}
static void updatewdg_cortages(const void* data, const dataops_t& cc, const bhbdataex_t& /*dex*/, bool*, QObject* result)
{
  Q_ASSERT(cc._sd_debug == SD_CORTAGE);
  ((QxCortages*)result)->setCortages(*(BSCortages*)data);
}

#define FLAGFALSE(flag)  ((flag) == 0)
class BSBP_connect_finalize;

typedef   QHash<bhbkey_t, bhbelem_t>::iterator  hash_iterator_t;

class BSBuilderPrivate
{
public:
  BSBuilder*                  pbsb;
  QHash<bhbkey_t, bhbelem_t>  srswHash;
  QVector<IBSFeedback*>       srswLoadback;
  typedef QList<bhbkey_t>     bhblist_t;
  QString                     strSectionPrefix;
  QString                     strInitialSection;
  QStringList                 strCachedSectionPrefs;
public:
  QSettings*                  fileSets;
  int                         setsMode;
  BSBuilder::BS_WRITEMODE     setsModeWrite;
  bool                        setsDirectWrite;
public:
  int                         counterConseq;
  int                         sectionIndexCurrent;
  enum  { SMS_UNDEFINED=-2, SMS_BEFORE=-1 };
  
  enum  { CA_CLICK, CA_CHECK };
public:
  unsigned int                userActivations;
public:
  QIntValidator               validatorInt, validatorUInt;
  QDoubleValidator            validatorDouble, validatorUDouble;
protected:
  QIntValidator&  castValidator(unsigned int){  return validatorUInt; }
  QIntValidator&  castValidator(int){  return validatorInt; }
  QIntValidator&  castValidator(unsigned short){  return validatorUInt; }
  QIntValidator&  castValidator(short){  return validatorInt; }
public:
  template <class T>
  hash_iterator_t   connectHashBase(const bhbkey_t &key, ConnectAllocator<T> allocator, bool dropToDefault, bool ptrIsLocal, BSBP_connect_finalize* bpaf, IBSFeedback* feedback);
  template <class T>
  hash_iterator_t   connectHash(const bhbkey_t &key, const T& valueDefault, bool dropToDefault, T* valueRemote, bool ptrIsLocal, IBSFeedback* feedback);
  template <class T>
  hash_iterator_t   connectHash(const bhbkey_t &key, const T& valueDefault, const T& vdiapMin, const T& vdiapMax, bool dropToDefault, T* valueRemote, bool ptrIsLocal, IBSFeedback* feedback);
  template <class T>
  hash_iterator_t   connectHash(const bhbkey_t &key, const T& valueDefault, const T& vdiapMin, const T& vdiapMax, const T& vdiapException, bool dropToDefault, T* valueRemote, bool ptrIsLocal, IBSFeedback* feedback);
  template <class T>
  hash_iterator_t   connectHash(const bhbkey_t &key, const QVector<T>& valueDefault, bool dropToDefault, QVector<T>* valueRemote, bool ptrIsLocal, IBSFeedback* feedback);
  template <class T>
  hash_iterator_t   connectHash(const bhbkey_t &key, const QVector<T>& valueDefault, const T& vdiapMin, const T& vdiapMax, bool dropToDefault, QVector<T>* valueRemote, bool ptrIsLocal, IBSFeedback* feedback);
  
  hash_iterator_t   connectHash(const bhbkey_t &key, const char* value, int maxlen, bool dropToDefault, char* valueRemote, bool ptrIsLocal, IBSFeedback* feedback);
  
public:
  void    connectWidgetZero(hash_iterator_t);
  template <class T>
  void    connectWidget(hash_iterator_t, int flags, QLineEdit* result);
  void    connectWidget(hash_iterator_t, int flags, QAbstractButton* result, int btnspecs, int additiv=0);
  void    connectWidget(hash_iterator_t, int flags, QSpinBox* result);
  void    connectWidget(hash_iterator_t, int flags, QDoubleSpinBox* result);
  void    connectWidget(hash_iterator_t, int flags, QButtonGroup* result, int additiv, bool uncheckable, int uncheckedidx);
  void    connectWidget(hash_iterator_t, int flags, QButtonsBits* result, int additiv=0);
  void    connectWidget(hash_iterator_t, int flags, QAbstractSlider* result, bool slider_int, int additiv);
  void    connectWidget(hash_iterator_t, int flags, QComboBox* result, int additiv=0);
  void    connectWidget(hash_iterator_t, int flags, QTabBar* result, int additiv=0);
  void    connectWidget(hash_iterator_t, int flags, QTabWidget* result, int additiv=0);
  void    connectWidget(hash_iterator_t, int flags, QSplitter* result, int splitcount=0);
  void    connectWidget(hash_iterator_t, int flags, QxCortages* result);
public:
  void    serialize(const bhbelem_t& elem)
  {
    if (fileSets && !elem.serialize_banned && elem.data != nullptr)
    {
      QString result;
      elem.dataops.fnp_tostring(elem.data, &result);
      fileSets->setValue(strCachedSectionPrefs[sectionIndexCurrent] + elem.writedesc, result);
    }
  }
  void    reserializeCurrentSection()
  {
//    qDebug()<<"RCS";
    bhblist_t   bhblist(srswHash.keys());
    for (bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
    {
      if (*iter == bhbkey_emptyvalue<bhbkey_t>())
        continue;
      bhbelem_t& elem = srswHash[*iter];
//      qDebug()<<*iter;
      if (!elem.serialize_banned)
      {
        if (elem.data == nullptr)
          continue;
        QString result;
        elem.dataops.fnp_tostring(elem.data, &result);
        fileSets->setValue(strCachedSectionPrefs[sectionIndexCurrent] + elem.writedesc, result);
      }
    }
    fileSets->sync();
  }
public:  
  QAbstractButton* addButton(const bhbkey_t& key, const QString &text, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets);
  
  template <class BTN>
  QAbstractButton* addCheckerBool(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets);
  template <class T, class BTN>
  QAbstractButton* addCheckerIntegral(const bhbkey_t& key, int startsfrom, const QString &text, T value, T* pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets);
  template <class T, class BTN>
  QButtonsBits*    addBitgroup(const bhbkey_t& key, unsigned int size, T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonsBits* result, bool applysets);
  
  template <class T>
  QSpinBox*       addSpinBoxIntegral(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets, const T& range_min, const T& range_max);
  template <class T>
  QDoubleSpinBox* addSpinBoxFloating(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets, const T& range_min, const T& range_max, int precision, int singlesteporder);
  
  QLineEdit* addEditText(const bhbkey_t& key, QString value, QString* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result);
  QLineEdit* addEditTextIP(const bhbkey_t& key, QString value, QString* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result);
  QLineEdit* addEditTextHex(const bhbkey_t& key, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QLineEdit* result, bool applysets);
  QLineEdit* addEditText(const bhbkey_t& key, const char* value, char* pvalue, int maxlen, int flags, IBSFeedback* feedback, QLineEdit* result);
  
  template <class T>
  QLineEdit* addEditFloating(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets, bool POSITIVE);
  template <class T>
  QLineEdit* addEditIntegral(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets);
  
  template <class T>
  QAbstractSlider* addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets);
  template <class T>
  QAbstractSlider* addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int precision, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets);
  
  
  template <class T>
  QComboBox* addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, T value, T *pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets);
  template <class T>
  QComboBox* addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets);
  template <class T>
  QComboBox* addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, T value, T* pvalue, int flags, IBSFeedback* feedback);
  
  QBGset    addRadioGroup(const bhbkey_t& key, int startsfrom, int value, int* pvalue, int flags, IBSFeedback* feedback, int count, ...);
  
  template <class T>
  QBGset    addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T *pvalue, int flags, IBSFeedback* feedback);
  template <class T>
  QBGset    addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback);
  template <class T>
  QBGset    addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg);
  template <class T>
  QBGset    addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg);
  template <class T>
  QBGset    addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList &names, T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg);
  template <class T>
  QBGset    addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg);
  
  
  template <typename T>
  QxCortages*   addCortages(const bhbkey_t& key, int mincount, int maxcount, const T& mins, const T& maxs, const T& defs, const QVector<T>& value, QVector<T>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, const QxPrecision pps[]);
};


#define GENERATE_PREF(groupname)    pImpl->strSectionPrefix + groupname + "/"

BSBuilder::BSBuilder(QObject *parent) : QObject(parent)
{
  pImpl = new BSBuilderPrivate;
  pImpl->pbsb = this;
  pImpl->fileSets = nullptr;
  pImpl->counterConseq = 0;
  pImpl->sectionIndexCurrent = 0;
  pImpl->userActivations = 0;
  {
    QLocale locale(QLocale::C);
    locale.setNumberOptions(QLocale::RejectGroupSeparator);
    pImpl->validatorDouble.setLocale(locale);
    pImpl->validatorUDouble.setLocale(locale);
    
    pImpl->validatorUDouble.setBottom(0.0);
    pImpl->validatorUInt.setBottom(0);
  }
  pImpl->setsModeWrite = WRITE_OFF;
}

BSBuilder::~BSBuilder()
{
  {
    BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswHash.keys());
    for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
    {
      if (*iter == bhbkey_emptyvalue<bhbkey_t>())
        continue;
      bhbelem_t& elem = pImpl->srswHash[*iter];
      if (elem.fnp_assign_dealloc)
      {
        if (elem.data){               elem.fnp_assign_dealloc(elem.data);   elem.data = nullptr;    }
        if (elem.default_data_copy){  elem.fnp_assign_dealloc(elem.default_data_copy);   elem.default_data_copy = nullptr;    }
      }
    }
  }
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
  pImpl->setsModeWrite = writemode;
  pImpl->setsDirectWrite = directwrite;
  pImpl->strSectionPrefix = prefix;
  pImpl->strInitialSection = firstGroup.isEmpty() ? "initial/" : firstGroup;  
  pImpl->userActivations = 0;
  
  pImpl->sectionIndexCurrent = -1;  /// FOR PASS REVIEW ONLY!
  settingsSectionsReview();
  if (pImpl->strCachedSectionPrefs.isEmpty())
    pImpl->strCachedSectionPrefs.append(GENERATE_PREF(pImpl->strInitialSection));
  pImpl->sectionIndexCurrent = 0;
  return true;
}

bool BSBuilder::setSettings(QSettings *psets, QString prefix, QString firstGroup, BS_WRITEMODE writemode, int section_to_read, bool directwrite)
{
  if (setSettingsNoLoad(psets, prefix, firstGroup, writemode, directwrite) == false)
    return false;
  if (section_to_read == READ_LAST)
    return settingsLoadLast();
  if (section_to_read == READ_INITIAL)
    return settingsLoad(settingsSectionInitial());
  if (section_to_read >= 0 && section_to_read < pImpl->strCachedSectionPrefs.count())
    return settingsLoad(section_to_read);
  return false;
}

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
  pImpl->strCachedSectionPrefs.append(GENERATE_PREF(groupname));
  pImpl->sectionIndexCurrent = pImpl->strCachedSectionPrefs.count()-1;
  pImpl->reserializeCurrentSection();
  return true;
}

int BSBuilder::settingsRemove(QString groupname, int ifthis_nextload, bool ifthis_restorewdgs)
{
  return settingsRemove(settingsSectionIndex(groupname), ifthis_nextload, ifthis_restorewdgs);
}

int BSBuilder::settingsRemove(int section_index, int ifthis_nextload, bool ifthis_restorewdgs)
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
    if (ifthis_nextload == -1)
      pImpl->sectionIndexCurrent -= 1;
    else
      pImpl->sectionIndexCurrent = ifthis_nextload;
    if (pImpl->sectionIndexCurrent < 0)
      pImpl->sectionIndexCurrent = 0;
    settingsLoad(pImpl->sectionIndexCurrent, ifthis_restorewdgs);
  }
  return pImpl->sectionIndexCurrent;
}

bool BSBuilder::settingsSectionRename(QString new_groupname)
{
  if (pImpl->fileSets == NULL)
    return -1;
  int scount = settingsSectionsCount();
  if (scount <= 1)
    return false;
  QString new_prefname = GENERATE_PREF(new_groupname);
  if (pImpl->strCachedSectionPrefs.contains(new_prefname))
    return false;
  
  pImpl->fileSets->sync();
  {
    pImpl->fileSets->beginGroup(pImpl->strCachedSectionPrefs[settingsSectionCurrent()]);
    pImpl->fileSets->remove("");
    pImpl->fileSets->endGroup();
    pImpl->strCachedSectionPrefs.removeAt(settingsSectionCurrent());
    
    QStringList ownKeys = pImpl->srswHash.keys();
    int osize = ownKeys.size();
    pImpl->fileSets->beginGroup(new_prefname);
    for (int c=0; c<osize; c++)
    {
      const bhbkey_t& key = bhbkey_unpack<bhbkey_t>(ownKeys[c]);
      const bhbelem_t& elem = pImpl->srswHash[key];
      if (elem.data_contains)
        pImpl->fileSets->setValue(elem.writedesc, elem.data_origin);
    }
    pImpl->fileSets->endGroup();
    pImpl->strCachedSectionPrefs.append(new_prefname);
    pImpl->sectionIndexCurrent = pImpl->strCachedSectionPrefs.count()-1;
  }
//  settingsSectionsReview();
//  pImpl->sectionIndexCurrent = settingsSectionIndex(newname);
  
//  pImpl->fileSets->beginGroup(pImpl->strInitialSectionPref);
//  pImpl->fileSets->setValue(pImpl->strCachedSectionPrefs[section_index], newname);
//  pImpl->strCachedSectionPrefs[section_index] = newname;
//  pImpl->fileSets->endGroup();
//  QFile file(pImpl->fileSets->fileName());
//  if (file.open(QFile::ReadWrite) == false)
//    return false;
  
//  QByteArray origin = QString("[%1]").arg(pImpl->strCachedSectionPrefs[section_index]).toUtf8();
//  const int maxname = 128;
//  const int maxlen = 8192;
//  char buffer_ex[maxname + maxlen];
//  char* buffer = &buffer_ex[maxname];
//  while (true)
//  {
//    qint64 pos = file.pos();
//    int readed = file.read(buffer, maxlen);
//    if (readed <= 0)
//      break;
//    QByteArray qba(buffer_ex, maxname + readed);
//    int iof = qba.indexOf(origin);
//    if (iof != -1)
//    {
//      int ioe = iof + origin.length();
//      file.seek(pos + iof);
      
//      break;
//    }
    
//    if (readed > maxname)
//      memcpy(buffer_ex, &buffer[readed - maxname], maxname);
//  }
  
//  for (int i=0; i)
  
  return true;
}

/// CONTRACT:
/// -1 if filesets not specified
/// else result is >= 0
int BSBuilder::settingsSectionsCount() const
{
  if (pImpl->fileSets == NULL)
    return -1;
  
  return pImpl->strCachedSectionPrefs.count();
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

const QString& BSBuilder::settingsSectionInitial() const
{
  return pImpl->strInitialSection;
}

QString BSBuilder::settingsSectionName() const
{
  int split = pImpl->strSectionPrefix.length();
  int length = pImpl->strCachedSectionPrefs[pImpl->sectionIndexCurrent].length();
  return pImpl->strCachedSectionPrefs[pImpl->sectionIndexCurrent].mid(split, length - split - 1);
}

void BSBuilder::settingsSectionsReview()
{
  if (pImpl->fileSets == NULL)
    return;

  QString ownname;
  if (pImpl->sectionIndexCurrent >= 0)
    ownname = pImpl->strCachedSectionPrefs[pImpl->sectionIndexCurrent];
  
  QStringList qsl = pImpl->fileSets->childGroups();
  pImpl->strCachedSectionPrefs.clear();
  if (qsl.isEmpty())
  {
    pImpl->strCachedSectionPrefs.append(GENERATE_PREF(pImpl->strInitialSection));
  }
  else
  {
    for (QStringList::iterator iter=qsl.begin(); iter != qsl.end(); ++iter)
      if (iter->startsWith(pImpl->strSectionPrefix))
        pImpl->strCachedSectionPrefs.append(*iter + "/");
  }
  
  if (pImpl->sectionIndexCurrent >= 0)
    pImpl->sectionIndexCurrent = pImpl->strCachedSectionPrefs.indexOf(ownname);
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
    return pImpl->strCachedSectionPrefs.indexOf(GENERATE_PREF(groupname));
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

enum  { UF_ };

struct bpack_t
{
  bhbkey_t    key;
  bhbelem_t*  pelem;
  bool        upflag;
};

bool BSBuilder::settingsLoad(int section_index, bool restorewdgs)
{
  if (pImpl->fileSets == NULL)
    return false;
  int scount = settingsSectionsCount();
  if (section_index < 0 || scount == 0 || section_index >= scount)
    return false;
  
  pImpl->fileSets->sync();
  
  pImpl->sectionIndexCurrent = section_index;
  
  QVector<bpack_t> bhbelemlist;
  {
    QStringList ownKeys = pImpl->srswHash.keys();
    int osize = ownKeys.size();
    bhbelemlist.reserve(osize);
    bpack_t bp;
    for (int i=0; i<osize; i++)
    {
      bp.key = bhbkey_unpack<bhbkey_t>(ownKeys[i]);
      bp.pelem = &pImpl->srswHash[bp.key];
      bp.pelem->data_contains = false;
      bp.upflag = false;
      bhbelemlist.push_back(bp);
    }
  }
  
  QStringList childKeys;
  pImpl->fileSets->beginGroup(pImpl->strCachedSectionPrefs[section_index]);
  childKeys = pImpl->fileSets->childKeys();
  for (int i=0; i<childKeys.size(); i++)
  {
    bhbkey_t  key = bhbkey_unpack<bhbkey_t>(childKeys[i]);
    bool      found = false;
    QString   data_value = pImpl->fileSets->value(childKeys[i]).toString();
    for (int j=0; j<bhbelemlist.size() && !found; j++)
    {
      if (bhbelemlist[j].key == key)
      {
        bhbelemlist[j].pelem->data_contains = true;
        bhbelemlist[j].pelem->data_origin = data_value;
        if (bhbelemlist[j].pelem->data == nullptr)
          bhbelemlist[j].pelem->data_prer = !data_value.isEmpty();
        else
        {
          bhbelemlist[j].pelem->dataops.fnp_fromstring(data_value, bhbelemlist[j].pelem->data);
          bhbelemlist[j].pelem->data_prer = false;
        }
        bhbelemlist[j].upflag = true;
        found = true;
      }
    } // for
    
    if (!found)
    {
      bhbelem_t elem;
      elem.feedback = nullptr;
      elem.serialize_banned = bhbelem_t::BANNED_BY_NOWIDGET;
      
      memset(&elem.dataex, 0, sizeof(elem.dataex));
      memset(&elem.dataops, 0, sizeof(elem.dataops));
      elem.dataops._sd_debug = SD_READED_BUT_UNKNOWN;
      
      elem.fnp_assign_in2out = nullptr;
      elem.fnp_assign_out2in = nullptr;
      elem.param_assign_in2out_outaddress = nullptr;
      
      elem.fnp_towidget = nullptr;
      elem.param_towidget_widget = nullptr;
      elem.param_towidget_ntbelocked = true;
      
      elem.data = nullptr;
      elem.default_data_copy = nullptr;
      elem.data_contains = true;
      elem.data_origin = data_value;
      elem.data_prer = !data_value.isEmpty();
      pImpl->srswHash.insert(key, elem);
    }
  }
  pImpl->fileSets->endGroup();
  
  for (int j=0; j<bhbelemlist.size(); j++)
  {
    if (bhbelemlist[j].pelem->data == nullptr)
      continue;
    
    if (bhbelemlist[j].upflag == false)
    {
      bhbelemlist[j].pelem->dataops.fnp_ttmove(bhbelemlist[j].pelem->default_data_copy, bhbelemlist[j].pelem->data);
//      bhbelemlist[j].pelem->data = bhbelemlist[j].pelem->default_data_copy; ??? kakogo!
      bhbelemlist[j].upflag = true;
    }
    
    if (restorewdgs)
      do_updateView(bhbelemlist[j].pelem);
    do_updatePointer(bhbelemlist[j].pelem);
  }
  
  for (int i=0; i<pImpl->srswLoadback.count(); i++)
    pImpl->srswLoadback[i]->onValueLoad();
  
//    do_updateFeedback(key, &elem);
  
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
    pImpl->strCachedSectionPrefs.append(GENERATE_PREF(pImpl->strInitialSection));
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
  return pImpl->srswHash.contains(key);
}

//QString BSBuilder::getValue(const bhbkey_t &key) const
//{
//  Q_ASSERT(pImpl->srswHash.contains(key));
//  return pImpl->srswHash.value(key).data_prer;
//}

const QObject* BSBuilder::getValueLinkedObject(const bhbkey_t &key) const
{
  Q_ASSERT(pImpl->srswHash.contains(key));
  return pImpl->srswHash.value(key).param_towidget_widget;
}

QObject*  BSBuilder::getValueLinkedObject(const bhbkey_t& key)
{
  Q_ASSERT(pImpl->srswHash.contains(key));
  return pImpl->srswHash.value(key).param_towidget_widget;
}

bool BSBuilder::isIgnoredOnWrite(const bhbkey_t &key) const
{
  Q_ASSERT(pImpl->srswHash.contains(key));
  return pImpl->srswHash[key].serialize_banned != 0;
}

void BSBuilder::setIgnoredOnWrite(const bhbkey_t &key, bool ignored)
{
  Q_ASSERT(pImpl->srswHash.contains(key));
  if (ignored)
    pImpl->srswHash[key].serialize_banned |= bhbelem_t::BANNED_MANUAL;
  else
    pImpl->srswHash[key].serialize_banned &= ~bhbelem_t::BANNED_MANUAL;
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



QAbstractButton* BSBuilder::addButton(const bhbkey_t& key, const QString &text, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addButton(key, text, flags, feedback, result, applysets); }

QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerBool<QPushButton>(key, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned int, QPushButton>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, int value, int *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<int, QPushButton>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned short, QPushButton>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckButton(const bhbkey_t& key, int startsfrom, const QString &text, short value, short* pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<short, QPushButton>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }

QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerBool<QCheckBox>(key, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned int, QCheckBox>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, int value, int *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<int, QCheckBox>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<unsigned short, QCheckBox>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }
QAbstractButton* BSBuilder::addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, short value, short* pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{   return pImpl->addCheckerIntegral<short, QCheckBox>(key, startsfrom, text, value, pvalue, flags, feedback, result, applysets); }

QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, (unsigned int)0, (unsigned int)(value < 100? 100 : value)); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, int value, int *pvalue, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, value < 0? value : 0, value < 100? 100 : value); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, (unsigned short)0, value < 100? (unsigned short)100 : value); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, short value, short* pvalue, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, value < 0? value : (short)0, value < 100? (short)100 : value); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int *pvalue, unsigned int range_min, unsigned int range_max, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, int value, int *pvalue, int range_min, int range_max, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short *pvalue, unsigned short range_min, unsigned short range_max, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max); }
QSpinBox *BSBuilder::addSpinBox(const bhbkey_t& key, short value, short* pvalue, short range_min, short range_max, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets)
{   return pImpl->addSpinBoxIntegral(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max); }

QDoubleSpinBox* BSBuilder::addSpinBox(const bhbkey_t& key, float value, float* pvalue, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, value < 0? value : 0.0f, value < 100.0f? 100.0f : value, precision, singlesteporder); }
QDoubleSpinBox* BSBuilder::addSpinBox(const bhbkey_t& key, double value, double* pvalue, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, value < 0? value : 0.0, value < 100? 100 : value, precision, singlesteporder); }
QDoubleSpinBox*BSBuilder::addSpinBox(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, precision, singlesteporder); }
QDoubleSpinBox*BSBuilder::addSpinBox(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets, int precision, int singlesteporder)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, precision, singlesteporder); }

QDoubleSpinBox*BSBuilder::addSpinBoxPA(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 0, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 0, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 0, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 0, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 0, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxPA2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 0, 2); }

QDoubleSpinBox*BSBuilder::addSpinBoxP1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 1, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 1, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP11(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 1, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP11(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 1, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP12(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 1, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP12(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 1, 2); }

QDoubleSpinBox*BSBuilder::addSpinBoxP2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 2, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 2, 0); }
QDoubleSpinBox*BSBuilder::addSpinBoxP21(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 2, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP21(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 2, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP22(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 2, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP22(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 2, 2); }

QDoubleSpinBox*BSBuilder::addSpinBoxP3(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 3, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP3(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 3, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP32(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 3, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP32(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 3, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP33(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 3, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP33(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 3, 3); }

QDoubleSpinBox*BSBuilder::addSpinBoxP4(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 4, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP4(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 4, 1); }
QDoubleSpinBox*BSBuilder::addSpinBoxP42(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 4, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP42(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 4, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP43(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 4, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP43(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 4, 3); }

QDoubleSpinBox*BSBuilder::addSpinBoxP5(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 5, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP5(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 5, 2); }
QDoubleSpinBox*BSBuilder::addSpinBoxP53(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 5, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP53(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 5, 3); }
QDoubleSpinBox*BSBuilder::addSpinBoxP54(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 5, 4); }
QDoubleSpinBox*BSBuilder::addSpinBoxP54(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets)
{   return pImpl->addSpinBoxFloating(key, value, pvalue, flags, feedback, result, applysets, range_min, range_max, 5, 4); }



QLineEdit* BSBuilder::addEdit(const bhbkey_t& key, QString value, QString* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result)
{   return pImpl->addEditText(key, value, pvalue, flags, feedback, result); }
QLineEdit* BSBuilder::addEditIP(const bhbkey_t& key, QString value, QString* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result)
{   return pImpl->addEditTextIP(key, value, pvalue, flags, feedback, result); }
QLineEdit* BSBuilder::addEditHex(const bhbkey_t& key, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QLineEdit* result, bool applysets)
{   return pImpl->addEditTextHex(key, value, pvalue, flags, feedback, result, applysets); }
QLineEdit* BSBuilder::addEdit(const bhbkey_t& key, const char* value, char* pvalue, int maxlen, int flags, IBSFeedback* feedback, QLineEdit* result)
{   return pImpl->addEditText(key, value, pvalue, maxlen, flags, feedback, result); }

QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, float value, float* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{   return pImpl->addEditFloating(key, value, pvalue, flags, feedback, result, applysets, false); }
QLineEdit*BSBuilder::addEditUFloat(const bhbkey_t& key, float value, float* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result, bool applysets)
{  return pImpl->addEditFloating(key, value, pvalue, flags, feedback, result, applysets, true); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, double value, double *pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{   return pImpl->addEditFloating(key, value, pvalue, flags, feedback, result, applysets, false); }
QLineEdit*BSBuilder::addEditUDouble(const bhbkey_t& key, double value, double* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result, bool applysets)
{  return pImpl->addEditFloating(key, value, pvalue, flags, feedback, result, applysets, true); }

QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, flags, feedback, result, applysets); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, int value, int* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, flags, feedback, result, applysets); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, flags, feedback, result, applysets); }
QLineEdit *BSBuilder::addEdit(const bhbkey_t& key, short value, short *pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{   return pImpl->addEditIntegral(key, value, pvalue, flags, feedback, result, applysets); }

QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, unsigned int value, unsigned int *pvalue, unsigned int minvalue, unsigned int maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, flags, feedback, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, int value, int *pvalue, int minvalue, int maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, flags, feedback, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, unsigned short value, unsigned short* pvalue, unsigned short minvalue, unsigned short maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, flags, feedback, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, short value, short* pvalue, short minvalue, short maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, flags, feedback, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, float value, float* pvalue, float minvalue, float maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets, int precision)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, precision, flags, feedback, result, applysets); }
QAbstractSlider *BSBuilder::addSlider(const bhbkey_t& key, bool horizontal, double value, double* pvalue, double minvalue, double maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets, int precision)
{   return pImpl->addSlider(key, horizontal, value, pvalue, minvalue, maxvalue, precision, flags, feedback, result, applysets); }



QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, flags, feedback, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, int value, int* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, flags, feedback, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, flags, feedback, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, short value, short *pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, items, value, pvalue, flags, feedback, result, applysets); }


QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, result, applysets); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{   return pImpl->addComboBox(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, result, applysets); }


QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, flags, feedback); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, int value, int* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, flags, feedback); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, flags, feedback); }
QComboBox* BSBuilder::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, short value, short* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addComboBox(key, startsfrom, result, value, pvalue, flags, feedback); }


//QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int value, int* pvalue, int flags, IBSFeedback* feedback, int count, ...)

QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, flags, feedback); }
QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, int value, int *pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, flags, feedback); }
QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, flags, feedback); }
QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, short value, short *pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, names, value, pvalue, flags, feedback); }


QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback); }  
QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback); }  
QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback); }  
QBGset   BSBuilder::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue, int flags, IBSFeedback* feedback)
{   return pImpl->addRadioGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback); }  

QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, flags, feedback, qbgexisting); }
QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, int value, int *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, flags, feedback, qbgexisting); }
QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, flags, feedback, qbgexisting); }
QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, short value, short *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, names, value, pvalue, flags, feedback, qbgexisting); }

QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }
QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }
QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }
QBGset   BSBuilder::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroup(key, startsfrom, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }


QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList &names, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, names, value, pvalue, flags, feedback, qbgexisting); }
QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList &names, int value, int *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, names, value, pvalue, flags, feedback, qbgexisting); }
QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList &names, unsigned short value, unsigned short *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, names, value, pvalue, flags, feedback, qbgexisting); }
QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList &names, short value, short *pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, names, value, pvalue, flags, feedback, qbgexisting); }

QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }
QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], int value, int* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }
QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }
QBGset   BSBuilder::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], short value, short* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbgexisting)
{   return pImpl->addButtonGroupWithOffstate(key, startsfrom, offstate, itemscount, items, value, pvalue, flags, feedback, qbgexisting);  }

QButtonsBits*    BSBuilder::addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QButtonsBits* result, bool applysets)
{   return pImpl->addBitgroup<unsigned int, QPushButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, int value, int *pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<int, QPushButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<unsigned short, QPushButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, short value, short* pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<short, QPushButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits*    BSBuilder::addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QButtonsBits* result, bool applysets)
{   return pImpl->addBitgroup<unsigned int, QCheckBox>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, int value, int *pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<int, QCheckBox>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<unsigned short, QCheckBox>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, short value, short* pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<short, QCheckBox>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits*    BSBuilder::addBitgroupRadio(const bhbkey_t& key, unsigned int size, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QButtonsBits* result, bool applysets)
{   return pImpl->addBitgroup<unsigned int, QRadioButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupRadio(const bhbkey_t& key, unsigned int size, int value, int *pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<int, QRadioButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupRadio(const bhbkey_t& key, unsigned int size, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<unsigned short, QRadioButton>(key, size, value, pvalue, flags, feedback, result, applysets); }
QButtonsBits* BSBuilder::addBitgroupRadio(const bhbkey_t& key, unsigned int size, short value, short* pvalue, int flags, IBSFeedback* feedback, QButtonsBits *result, bool applysets)
{   return pImpl->addBitgroup<short, QRadioButton>(key, size, value, pvalue, flags, feedback, result, applysets); }


QTabBar*  BSBuilder::addTabBar(const bhbkey_t& key, int startsfrom, const QStringList &names, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QTabBar *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QTabBar();
  
  hash_iterator_t pelem = pImpl->connectHash(key, value, (unsigned int)startsfrom, (unsigned int)(startsfrom + names.count()), 
          flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  
  if (applysets)
    for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
      result->addTab(*iter);
//  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
//    result->setCurrentIndex(int(*pdata) - startsfrom);
  pImpl->connectWidget(pelem, flags, result);
  return result;
}

QTabBar*  BSBuilder::addTabBar(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback, QTabBar *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QTabBar();
  
  hash_iterator_t pelem = pImpl->connectHash(key, value, (unsigned int)startsfrom, (unsigned int)(startsfrom + itemscount), 
          flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  
  if (applysets)
    for (unsigned int i=0; i<itemscount; i++)
      result->addTab(items[i]);
//  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
//    result->setCurrentIndex(int(*pdata) - startsfrom);
  pImpl->connectWidget(pelem, flags, result);
  return result;
}

QTabWidget* BSBuilder::connectTabWidget(QTabWidget* result, const bhbkey_t& key, unsigned int value, unsigned int *pvalue, int flags, IBSFeedback* feedback)
{
  if (result == NULL)
    return result;
  hash_iterator_t pelem = pImpl->connectHash(key, value, (unsigned int)0, (unsigned int)result->count(), 
          flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
//  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
//    result->setCurrentIndex(*pdata);
  pImpl->connectWidget(pelem, flags, result);
  return result;
}

QSplitter* BSBuilder::connectSplitter(QSplitter* result, const bhbkey_t& key, IBSFeedback* feedback)
{
  if (result == NULL)
    return result;
  QVector<vstpack_i_t>  value;
  {
    QList<int> lst(result->sizes());
    value.reserve(lst.size());
    for (int i=0; i<lst.size(); i++)
    {
      vstpack_i_t v = { lst[i] };
      value.push_back(v);
    }
  }
  hash_iterator_t pelem = pImpl->connectHash(key, value, false, (QVector<vstpack_i_t>*)nullptr, true, feedback);
  pImpl->connectWidget(pelem, BSB_NOFLAGS, result, result->count());
  return result;
}


QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min, int max, int def, QVector<int>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  int mincount = 0;
  int vpmin = min, vpmax = max, vpdef = def;
  QxPrecision vppres[] = { QxPrecision(0,0) };
  QVector<int> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, float min, float max, float def, QVector<float>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  int mincount = 0;
  float vpmin = min, vpmax = max, vpdef = def;
  QxPrecision vppres[] = { QxPrecision(precision, singlesteporder) };
  QVector<float> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min, int max, int def, QVector<vstpack_i_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  int mincount = 0;
  vstpack_i_t vpmin = { min }, vpmax = { max }, vpdef = { def };
  QxPrecision vppres[] = { QxPrecision(0,0) };
  QVector<vstpack_i_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, float min, float max, float def, QVector<vstpack_f_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  int mincount = 0;
  vstpack_f_t vpmin = { min }, vpmax = { max }, vpdef = { def };
  QxPrecision vppres[] = { QxPrecision(precision, singlesteporder) };
  QVector<vstpack_f_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min, int max, int def, const QVector<int>& value, QVector<int>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  int vpmin = min, vpmax = max, vpdef = def;
  QxPrecision vppres[] = { QxPrecision(0,0) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, float min, float max, float def, const QVector<float>& value, QVector<float>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  float vpmin = min, vpmax = max, vpdef = def;
  QxPrecision vppres[] = { QxPrecision(precision, singlesteporder) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min, int max, int def, const QVector<vstpack_i_t>& value, QVector<vstpack_i_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  vstpack_i_t vpmin = { min }, vpmax = { max }, vpdef = { def };
  QxPrecision vppres[] = { QxPrecision(0,0) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, float min, float max, float def, const QVector<vstpack_f_t>& value, QVector<vstpack_f_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  vstpack_f_t vpmin = { min }, vpmax = { max }, vpdef = { def };
  QxPrecision vppres[] = { QxPrecision(precision, singlesteporder) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, QVector<vstpack_ii_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  int mincount = 0;
  vstpack_ii_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(0,0) };
  QVector<vstpack_ii_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, QVector<vstpack_if_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  int mincount = 0;
  vstpack_if_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(precision,singlesteporder) };
  QVector<vstpack_if_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, int min1, int max1, int def1, QVector<vstpack_fi_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  int mincount = 0;
  vstpack_fi_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(precision,singlesteporder), QxPrecision(0,0) };
  QVector<vstpack_fi_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, QVector<vstpack_ff_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision1, int singlesteporder1, int precision2, int singlesteporder2)
{
  int mincount = 0;
  vstpack_ff_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(precision1,singlesteporder1), QxPrecision(precision2,singlesteporder2) };
  QVector<vstpack_ff_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, const QVector<vstpack_ii_t>& value, QVector<vstpack_ii_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  vstpack_ii_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(0,0) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, const QVector<vstpack_if_t>& value, QVector<vstpack_if_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  vstpack_if_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(precision,singlesteporder) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, int min1, int max1, int def1, const QVector<vstpack_fi_t>& value, QVector<vstpack_fi_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  vstpack_fi_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(precision,singlesteporder), QxPrecision(0,0) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, const QVector<vstpack_ff_t>& value, QVector<vstpack_ff_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision1, int singlesteporder1, int precision2, int singlesteporder2)
{
  vstpack_ff_t  vpmin = { min0, min1 }, vpmax = { max0, max1 }, vpdef = { def0, def1 };
  QxPrecision vppres[] = { QxPrecision(precision1,singlesteporder1), QxPrecision(precision2,singlesteporder2) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, int min2, int max2, int def2, QVector<vstpack_iii_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  int mincount = 0;
  vstpack_iii_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(0,0), QxPrecision(0,0) };
  QVector<vstpack_iii_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, float min2, float max2, float def2, QVector<vstpack_iif_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  int mincount = 0;
  vstpack_iif_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(0,0), QxPrecision(precision,singlesteporder) };
  QVector<vstpack_iif_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, int min2, int max2, int def2, QVector<vstpack_ifi_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  int mincount = 0;
  vstpack_ifi_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(precision,singlesteporder), QxPrecision(0,0) };
  QVector<vstpack_ifi_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, float min2, float max2, float def2, QVector<vstpack_iff_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder, int precision2, int singlesteporder2)
{
  int mincount = 0;
  vstpack_iff_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(precision,singlesteporder), QxPrecision(precision2,singlesteporder2) };
  QVector<vstpack_iff_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, float min2, float max2, float def2, QVector<vstpack_fff_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision1, int singlesteporder1, int precision2, int singlesteporder2, int precision3, int singlesteporder3)
{
  int mincount = 0;
  vstpack_fff_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(precision1,singlesteporder1), QxPrecision(precision2,singlesteporder2), QxPrecision(precision3,singlesteporder3) };
  QVector<vstpack_fff_t> value;
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, int min2, int max2, int def2, const QVector<vstpack_iii_t>& value, QVector<vstpack_iii_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result)
{
  vstpack_iii_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(0,0), QxPrecision(0,0) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, float min2, float max2, float def2, const QVector<vstpack_iif_t>& value, QVector<vstpack_iif_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  vstpack_iif_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(0,0), QxPrecision(precision,singlesteporder) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, int min2, int max2, int def2, const QVector<vstpack_ifi_t>& value, QVector<vstpack_ifi_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder)
{
  vstpack_ifi_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(precision,singlesteporder), QxPrecision(0,0) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, float min2, float max2, float def2, const QVector<vstpack_iff_t>& value, QVector<vstpack_iff_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision, int singlesteporder, int precision2, int singlesteporder2)
{
  vstpack_iff_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(0,0), QxPrecision(precision,singlesteporder), QxPrecision(precision2,singlesteporder2) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}

QxCortages* BSBuilder::addCortages(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, float min2, float max2, float def2, const QVector<vstpack_fff_t>& value, QVector<vstpack_fff_t>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, int precision1, int singlesteporder1, int precision2, int singlesteporder2, int precision3, int singlesteporder3)
{
  vstpack_fff_t  vpmin = { min0, min1, min2 }, vpmax = { max0, max1, max2 }, vpdef = { def0, def1, def2 };
  QxPrecision vppres[] = { QxPrecision(precision1,singlesteporder1), QxPrecision(precision2,singlesteporder2), QxPrecision(precision3,singlesteporder3) };
  return pImpl->addCortages(key, mincount, maxcount, vpmin, vpmax, vpdef, value, pvalue, flags, feedback, result, vppres);
}


//////////////////////////////////////////////////////////////

#define BSMWATCH_ELEMENTARY(func, func2) \
                                          if (pImpl->srswHash.contains(key) == false) \
                                            return value; \
                                          bhbelem_t& be = pImpl->srswHash[key]; \
                                          if (be.dataops.func) return be.dataops.func(be.data); \
                                          if (allownativecast && be.data_prer)   return be.data_origin.func2(); \
                                          return value;

bool BSBuilder::watch(const bhbkey_t& key, bool value, bool allownativecast) const 
{ 
  if (pImpl->srswHash.contains(key) == false)
    return value;
  bhbelem_t& be = pImpl->srswHash[key];
  if (be.dataops.fnp_tobool) return be.dataops.fnp_tobool(be.data);
  if (allownativecast && be.data_prer)
  {
    if (be.data_origin == "true")   return true;
    if (be.data_origin == "false")   return false;
  }
  return value;
}
int BSBuilder::watch(const bhbkey_t& key, int value, bool allownativecast) const{ BSMWATCH_ELEMENTARY(fnp_toint, toInt) }
unsigned int BSBuilder::watch(const bhbkey_t& key, unsigned int value, bool allownativecast) const{ BSMWATCH_ELEMENTARY(fnp_touint, toUInt) }
short BSBuilder::watch(const bhbkey_t& key, short value, bool allownativecast) const{ BSMWATCH_ELEMENTARY(fnp_toshort, toShort) }
unsigned short BSBuilder::watch(const bhbkey_t& key, unsigned short value, bool allownativecast) const{ BSMWATCH_ELEMENTARY(fnp_toushort, toUShort) }
float BSBuilder::watch(const bhbkey_t& key, float value, bool allownativecast) const{ BSMWATCH_ELEMENTARY(fnp_tofloat, toFloat) }
double BSBuilder::watch(const bhbkey_t& key, double value, bool allownativecast) const{ BSMWATCH_ELEMENTARY(fnp_todouble, toDouble) }
QString BSBuilder::watch(const bhbkey_t& key, const QString& value, bool allownativecast) const
{
  if (pImpl->srswHash.contains(key) == false)
    return value;
  bhbelem_t& be = pImpl->srswHash[key]; 
  if (be.dataops.fnp_tostring)
  {
    QString result;
    be.dataops.fnp_tostring(be.data, &result);
    return result;
  }
  if (allownativecast)
    return be.data_origin;
  return value;
}
QStringList BSBuilder::watch(const bhbkey_t& key, const QStringList& value) const
{
  if (pImpl->srswHash.contains(key) == false)
    return value;
  bhbelem_t& be = pImpl->srswHash[key]; 
  if (be.dataops._sd_debug == SD_STRINGLIST)
    return *(QStringList*)be.data; 
  return value;
}
QByteArray BSBuilder::watch(const bhbkey_t& key, const QByteArray& value) const
{
  if (pImpl->srswHash.contains(key) == false)
    return value;
  bhbelem_t& be = pImpl->srswHash[key]; 
  if (be.dataops._sd_debug == SD_BYTEARRAY)
    return *(QByteArray*)be.data; 
  return value;
}

bool              BSBuilder::watchBool(const bhbkey_t& key, bool value, bool allownativecast) const { return watch(key, value, allownativecast); }
int               BSBuilder::watchInt(const bhbkey_t& key, int value, bool allownativecast) const { return watch(key, value, allownativecast); }
unsigned int      BSBuilder::watchUInt(const bhbkey_t& key, unsigned int value, bool allownativecast) const { return watch(key, value, allownativecast); }
short             BSBuilder::watchShort(const bhbkey_t& key, short value, bool allownativecast) const { return watch(key, value, allownativecast); }
unsigned short    BSBuilder::watchUShort(const bhbkey_t& key, unsigned short value, bool allownativecast) const { return watch(key, value, allownativecast); }
float             BSBuilder::watchFloat(const bhbkey_t& key, float value, bool allownativecast) const { return watch(key, value, allownativecast); }
double            BSBuilder::watchDouble(const bhbkey_t& key, double value, bool allownativecast) const { return watch(key, value, allownativecast); }
QString           BSBuilder::watchString(const bhbkey_t& key, const QString& value, bool allownativecast) const { return watch(key, value, allownativecast); }
QStringList       BSBuilder::watchStrings(const bhbkey_t& key, const QStringList& value) const { return watch(key, value); }
QByteArray        BSBuilder::watchBytes(const bhbkey_t& key, const QByteArray& value) const { return watch(key, value); }


#define BSMWATCH_SD(SD, Type) \
                                        if (pImpl->srswHash.contains(key) == false) \
                                          return value; \
                                        bhbelem_t& be = pImpl->srswHash[key]; \
                                        if (be.dataops._sd_debug != SD) return value; \
                                        return *(Type*)be.data;

vstpack_i_t     BSBuilder::watch(const bhbkey_t& key, const vstpack_i_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_i_t) }
vstpack_f_t     BSBuilder::watch(const bhbkey_t& key, const vstpack_f_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_f_t) }
vstpack_ii_t    BSBuilder::watch(const bhbkey_t& key, const vstpack_ii_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_ii_t) }
vstpack_if_t    BSBuilder::watch(const bhbkey_t& key, const vstpack_if_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_if_t) }
vstpack_fi_t    BSBuilder::watch(const bhbkey_t& key, const vstpack_fi_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_fi_t) }
vstpack_ff_t    BSBuilder::watch(const bhbkey_t& key, const vstpack_ff_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_ff_t) }
vstpack_iii_t   BSBuilder::watch(const bhbkey_t& key, const vstpack_iii_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_iii_t) }
vstpack_iif_t   BSBuilder::watch(const bhbkey_t& key, const vstpack_iif_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_iif_t) }
vstpack_ifi_t   BSBuilder::watch(const bhbkey_t& key, const vstpack_ifi_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_ifi_t) }
vstpack_iff_t   BSBuilder::watch(const bhbkey_t& key, const vstpack_iff_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_iff_t) }
vstpack_fff_t   BSBuilder::watch(const bhbkey_t& key, const vstpack_fff_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_fff_t) }
vstpack_iiii_t  BSBuilder::watch(const bhbkey_t& key, const vstpack_iiii_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_iiii_t) }
vstpack_iiif_t  BSBuilder::watch(const bhbkey_t& key, const vstpack_iiif_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_iiif_t) }
vstpack_iiff_t  BSBuilder::watch(const bhbkey_t& key, const vstpack_iiff_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_iiff_t) }
vstpack_ifff_t  BSBuilder::watch(const bhbkey_t& key, const vstpack_ifff_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_ifff_t) }
vstpack_ffii_t  BSBuilder::watch(const bhbkey_t& key, const vstpack_ffii_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_ffii_t) }
vstpack_ffff_t  BSBuilder::watch(const bhbkey_t& key, const vstpack_ffff_t& value) const {  BSMWATCH_SD(SD_VST, vstpack_ffff_t) }


//Q_ASSERT(pImpl->srswHash.contains(key));    !!

#define BSMUP_OPEN  \
  bhbelem_t& be = pImpl->srswHash[key];
#define BSMUP_CLOSE \
  if (upWdg && be.fnp_towidget != nullptr) \
  { \
    Q_ASSERT(be.param_towidget_widget != nullptr); \
    if (be.param_towidget_ntbelocked)  be.param_towidget_widget->blockSignals(true); \
    else if (be.dataex.esup_check)  be.dataex.esup_register_next_action = false; \
    be.fnp_towidget(be.data, be.dataops, be.dataex, &be.dataex.esup_register_next_action, be.param_towidget_widget); \
    if (be.param_towidget_ntbelocked)  be.param_towidget_widget->blockSignals(false); \
  } \
  if (pImpl->setsModeWrite == BSBuilder::WRITE_IMMEDIATE) \
    pImpl->serialize(be); \
  if (update_pointer && be.fnp_assign_in2out && be.param_assign_in2out_outaddress) \
    be.fnp_assign_in2out(be.data, be.param_assign_in2out_outaddress); \
  if (call_feedback && be.feedback) \
    be.feedback->onValueUpdate(key);

#define BSMUP_OPEN_SD(SD)         BSMUP_OPEN  Q_ASSERT(be.dataops._sd_debug == SD); 
//#define BSMUP_CLOSE_SD(Type)      *(Type*)be.data = value; BSMUP_CLOSE
#define BSMUP_CLOSE_SD(Type)      be.fnp_assign_out2in(&value, be.data); BSMUP_CLOSE
  

void BSBuilder::update(const bhbkey_t& key, bool value, bool call_feedback, bool update_pointer){  bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_frombool(value, be.data);  BSMUP_CLOSE }
void BSBuilder::update(const bhbkey_t& key, int value, bool call_feedback, bool update_pointer){   bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromint(value, be.data);  BSMUP_CLOSE     }
void BSBuilder::update(const bhbkey_t& key, unsigned int value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromuint(value, be.data);  BSMUP_CLOSE  }
void BSBuilder::update(const bhbkey_t& key, short value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromshort(value, be.data);  BSMUP_CLOSE }
void BSBuilder::update(const bhbkey_t& key, unsigned short value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromushort(value, be.data);  BSMUP_CLOSE }
void BSBuilder::update(const bhbkey_t& key, float value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromfloat(value, be.data);  BSMUP_CLOSE }
void BSBuilder::update(const bhbkey_t& key, double value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromdouble(value, be.data);  BSMUP_CLOSE }
void BSBuilder::update(const bhbkey_t& key, const QString& value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN  be.dataops.fnp_fromstring(value, be.data);  BSMUP_CLOSE }
void BSBuilder::update(const bhbkey_t& key, const QStringList& value, bool call_feedback, bool update_pointer){ bool upWdg=true;  BSMUP_OPEN_SD(SD_STRINGLIST)  BSMUP_CLOSE_SD(QStringList) }
void BSBuilder::update(const bhbkey_t& key, const QByteArray& value, bool call_feedback, bool update_pointer){ bool upWdg=true;   BSMUP_OPEN_SD(SD_BYTEARRAY) BSMUP_CLOSE_SD(QByteArray) }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool BSBuilder::backtrace(const bhbkey_t& key)
{
  if (pImpl->srswHash.contains(key) == false)
    return false;
  
  bhbelem_t& be = pImpl->srswHash[key];
  if (be.param_assign_in2out_outaddress != nullptr && be.fnp_assign_out2in != nullptr)
  {
    be.fnp_assign_out2in(be.param_assign_in2out_outaddress, be.data);
    if (be.fnp_towidget != nullptr)
    {
      Q_ASSERT(be.param_towidget_widget != nullptr);
      if (be.param_towidget_ntbelocked)  be.param_towidget_widget->blockSignals(true);
      else if (be.dataex.esup_check) be.dataex.esup_register_next_action = false;
      be.fnp_towidget(be.data, be.dataops, be.dataex, &be.dataex.esup_register_next_action, be.param_towidget_widget);
      if (be.param_towidget_ntbelocked)  be.param_towidget_widget->blockSignals(false);
    }
    if (pImpl->setsModeWrite == BSBuilder::WRITE_IMMEDIATE)
      pImpl->serialize(be);
    return true;
  }
  return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#define BSB_RETEMPLATE_CBMU \
                  pImpl->connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback); \
                  BSBuilderManualUpdater* result = new BSBuilderManualUpdater(pImpl, key, false, false, parent); \
                  return result;

BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, bool value, bool* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, int value, int* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, short value, short* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, float value, float* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, double value, double* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QString& value, QString* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const char* value, QString* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ return addManualUpdater(key, QString(value), pvalue, flags, feedback, parent); }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QStringList& value, QStringList* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QByteArray& value, QByteArray* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }

BSBuilderManualUpdater*  BSBuilder::addManualUpdaterBool(const bhbkey_t& key, bool value, bool* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdaterInt(const bhbkey_t& key, int value, int* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdaterUInt(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdaterShort(const bhbkey_t& key, short value, short* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdaterUShort(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdaterFloat(const bhbkey_t& key, float value, float* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdaterDouble(const bhbkey_t& key, double value, double* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }

BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_i_t& value, vstpack_i_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_f_t& value, vstpack_f_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_ii_t& value, vstpack_ii_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_if_t& value, vstpack_if_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_fi_t& value, vstpack_fi_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_ff_t& value, vstpack_ff_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_iii_t& value, vstpack_iii_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_iif_t& value, vstpack_iif_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_ifi_t& value, vstpack_ifi_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_iff_t& value, vstpack_iff_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_fff_t& value, vstpack_fff_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_iiii_t& value, vstpack_iiii_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_iiif_t& value, vstpack_iiif_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_iiff_t& value, vstpack_iiff_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_ifff_t& value, vstpack_ifff_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_ffii_t& value, vstpack_ffii_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const vstpack_ffff_t& value, vstpack_ffff_t* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }

BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_i_t>& value, QVector<vstpack_i_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_f_t>& value, QVector<vstpack_f_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ii_t>& value, QVector<vstpack_ii_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_if_t>& value, QVector<vstpack_if_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_fi_t>& value, QVector<vstpack_fi_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ff_t>& value, QVector<vstpack_ff_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iii_t>& value, QVector<vstpack_iii_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iif_t>& value, QVector<vstpack_iif_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ifi_t>& value, QVector<vstpack_ifi_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iff_t>& value, QVector<vstpack_iff_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_fff_t>& value, QVector<vstpack_fff_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iiii_t>& value, QVector<vstpack_iiii_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iiif_t>& value, QVector<vstpack_iiif_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iiff_t>& value, QVector<vstpack_iiff_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ifff_t>& value, QVector<vstpack_ifff_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ffii_t>& value, QVector<vstpack_ffii_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }
BSBuilderManualUpdater*  BSBuilder::addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ffff_t>& value, QVector<vstpack_ffff_t>* pvalue, int flags, IBSFeedback* feedback, QObject* parent){ BSB_RETEMPLATE_CBMU }

unsigned int BSBuilder::userActivations() const
{
  return pImpl->userActivations;
}

void BSBuilder::dropUserActivations()
{
  pImpl->userActivations = 0;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void BSBuilder::detachWidgets()
{
  BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswHash.keys());
  for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
  {
    bhbelem_t& elem = pImpl->srswHash[*iter];
    elem.fnp_towidget = nullptr;
    elem.param_towidget_widget = nullptr;
    elem.param_towidget_ntbelocked = true;
  }
}

void BSBuilder::detachNotifications()
{
  BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswHash.keys());
  for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
  {
    bhbelem_t& elem = pImpl->srswHash[*iter];
    elem.param_assign_in2out_outaddress = nullptr;
  }
}

void BSBuilder::detachAll()
{
  BSBuilderPrivate::bhblist_t   bhblist(pImpl->srswHash.keys());
  for (BSBuilderPrivate::bhblist_t::const_iterator iter = bhblist.begin(); iter != bhblist.end(); iter++)
  {
    bhbelem_t& elem = pImpl->srswHash[*iter];
    elem.feedback = nullptr;
    elem.fnp_towidget = nullptr;
    elem.param_towidget_widget = nullptr;
    elem.param_towidget_ntbelocked = true;
    elem.fnp_assign_in2out = nullptr;
    elem.param_assign_in2out_outaddress = nullptr;
  }
}


////////////////////////////////////////

void BSBuilder::slt_changedtext(const QString& text)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  be.dataops.fnp_fromstring(text, be.data);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  
  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changededit()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  be.dataops.fnp_fromstring(((QLineEdit*)sender())->text(), be.data);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  
  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changedbool(bool checked)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  be.dataops.fnp_frombool(checked, be.data);
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  
  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changedidx(int idx)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  if (be.dataex.esup_check && be.dataex.esup_register_next_action == false)
  {
    be.dataex.esup_register_next_action = true;
    return;
  }
  be.dataops.fnp_fromint(idx + be.dataex.additiv, be.data);
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changedidxucx(int idx)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  if (be.dataex.esup_check && be.dataex.esup_register_next_action == false)
  {
    be.dataex.esup_register_next_action = true;
    return;
  }
  int current = be.dataops.fnp_toint(be.data);
//  qDebug()<<"SPECIAL is "<<be.dataex.special<<"   "<<be.writedesc;
  if (current == be.dataex.additiv + idx)
    be.dataops.fnp_fromint(be.dataex.special, be.data);
  else if (current == be.dataex.special)
    be.dataops.fnp_fromint(be.dataex.additiv + idx, be.data);
  else
  {
    int previdx = current - be.dataex.additiv;
    QAbstractButton* pbtn = ((QButtonGroup*)sender())->button(previdx);
    if (pbtn)
      pbtn->setChecked(false);
    be.dataops.fnp_fromint(be.dataex.additiv + idx, be.data);
  }
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changedreslider(int idx)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  be.dataops.fnp_fromfloat(idx/float(be.dataex.additiv), be.data);
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changeddouble(double value)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  be.dataops.fnp_fromdouble(value, be.data);
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);

  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_changedsplitter(int /*pos*/, int /*index*/)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  Q_ASSERT(be.dataops._sd_debug == SD_CORTAGE);
//  QList<int> sizes(((QSplitter*)sender())->sizes());
//  QVector<int>  result;
//  result.reserve(sizes.size());
//  for (int i=0; i<sizes.count(); i++)
//    result.push_back(sizes[i]);
//  be.dataops.fnp_ttmove(&result, be.data);
  QList<int> sizes(((QSplitter*)sender())->sizes());
  BSCortages  result(1, 0);
  result.reserve(sizes.size());
  for (int i=0; i<sizes.count(); i++)
  {
    result.addRow();
    result.set(i, 0, sizes[i]);
  }
  be.dataops.fnp_ttmove(&result, be.data);
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateFeedback(key, &be);    /// ???
}

void BSBuilder::slt_updatedcortages_local(int row)
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  QxCortages* ctg = (QxCortages*)sender();
  be.dataops.fnp_ttmove(&ctg->cortages(), be.data);
  
//  QString tt;
//  be.dataops.fnp_tostring(be.data, &tt);
//  qDebug()<<tt;
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}

void BSBuilder::slt_updatedcortages_global()
{
  const bhbkey_t key(bhbkey_fromproperty<bhbkey_t>(sender()->property("bhbkey")));
  Q_ASSERT(pImpl->srswHash.contains(key));
  bhbelem_t& be = pImpl->srswHash[key];
  QxCortages* ctg = (QxCortages*)sender();
  be.dataops.fnp_ttmove(&ctg->cortages(), be.data);
  
//  QString tt;
//  be.dataops.fnp_tostring(be.data, &tt);
//  qDebug()<<tt;
  
  if (pImpl->setsModeWrite == WRITE_IMMEDIATE)
    pImpl->serialize(be);
  do_updatePointer(&be);
  do_updateFeedback(key, &be);
}


void BSBuilder::do_updateView(bhbelem_t* be)
{
  if (be->fnp_towidget)
  {
    Q_ASSERT(be->param_towidget_widget != nullptr);
    if (be->param_towidget_ntbelocked)  be->param_towidget_widget->blockSignals(true);
    else if (be->dataex.esup_check) be->dataex.esup_register_next_action = false;
    be->fnp_towidget(be->data, be->dataops, be->dataex, &be->dataex.esup_register_next_action, be->param_towidget_widget);
    if (be->param_towidget_ntbelocked)  be->param_towidget_widget->blockSignals(false);
  }
}

void BSBuilder::do_updatePointer(bhbelem_t *be)
{
  pImpl->userActivations += 1;
  if (be->fnp_assign_in2out && be->param_assign_in2out_outaddress)
    be->fnp_assign_in2out(be->data, be->param_assign_in2out_outaddress);
}

void BSBuilder::do_updateFeedback(const bhbkey_t &key, bhbelem_t *be)
{
  if (be->feedback)
    be->feedback->onValueUpdate(key);
}

//////////////////////////////////////////////////////


class BSBP_connect_finalize
{
public:
  virtual ~BSBP_connect_finalize(){}
  virtual void    finalize(QHash<bhbkey_t, bhbelem_t>::iterator&){}
};


template <typename T>
hash_iterator_t   BSBuilderPrivate::connectHashBase(const bhbkey_t& key, ConnectAllocator<T> A,  
                                                    bool dropToDefault, bool ptrIsLocal, BSBP_connect_finalize* bpaf, IBSFeedback* feedback)
{
  hash_iterator_t    pelem;
  if (key != bhbkey_emptyvalue<bhbkey_t>())
  {
    bool  doSerialize = false;
    bool  lateCheckPrer = true;
    
    pelem = srswHash.find(key);
    if (pelem == srswHash.end())
    {
      bhbelem_t elem;
      elem.writedesc = bhbkey_pack(key);
      elem.default_data_copy = nullptr;
      elem.data = nullptr;
      dropToDefault = true;
      memset(&elem.dataex, 0, sizeof(bhbdataex_t));
      elem.fnp_towidget = nullptr;
      elem.param_towidget_widget = nullptr;
      elem.param_towidget_ntbelocked = true;
      pelem = srswHash.insert(key, elem);
      
      doSerialize = setsDirectWrite;
      lateCheckPrer = false;
    }
    else
    {
      if (pelem->writedesc.isEmpty())
        pelem->writedesc = bhbkey_pack(key);
    }
    pelem->feedback = feedback;
    pelem->serialize_banned = 0;
    
    {
      pelem->dataops._sd_debug = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::SD;
      pelem->dataops.fnp_ttmove = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_ttmove;
      pelem->dataops.fnp_fromstring = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromstring;
      pelem->dataops.fnp_tostring = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_tostring;
      pelem->dataops.fnp_tostring_preallocated = nullptr;
//      pelem->dataops.fnp_tofilerepr = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_tofilerepr;
        
      pelem->dataops.fnp_toint = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_toint;
      pelem->dataops.fnp_fromint = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromint;
      pelem->dataops.fnp_tobool = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_tobool;
      pelem->dataops.fnp_frombool = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_frombool;
      pelem->dataops.fnp_tofloat = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_tofloat;
      pelem->dataops.fnp_fromfloat = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromfloat;
      pelem->dataops.fnp_todouble = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_todouble;
      pelem->dataops.fnp_fromdouble = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromdouble;
      pelem->dataops.fnp_toshort = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_toshort;
      pelem->dataops.fnp_fromshort = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromshort;
      pelem->dataops.fnp_touint = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_touint;
      pelem->dataops.fnp_fromuint = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromuint;
      pelem->dataops.fnp_toushort = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_toushort;
      pelem->dataops.fnp_fromushort = BSInTraits<typename ConnectAllocator<T>::inner_type_t>::fn_fromushort;
    }
    
    {
      pelem->fnp_assign_dealloc = A.fn_assign_deallocate;
      pelem->fnp_assign_in2out = A.fn_assign_in2out;
      pelem->fnp_assign_out2in = A.fn_assign_out2in;
    }
    
    if (pelem->default_data_copy == nullptr)
    {
      pelem->default_data_copy = A.allocate();
      pelem->fnp_assign_out2in(A.valueDefault(), pelem->default_data_copy);
    }
    
    if (pelem->data == nullptr)
    {
      pelem->data = A.allocate();
      if (dropToDefault)
        pelem->dataops.fnp_ttmove(pelem->default_data_copy, pelem->data);
      else
      {
//        Q_ASSERT(pelem->data_prer.isEmpty() == false);
        pelem->dataops.fnp_fromstring(pelem->data_origin, pelem->data);
      }
      pelem->data_prer = false;
    }
    else
    {
      if (dropToDefault)
        pelem->dataops.fnp_ttmove(pelem->default_data_copy, pelem->data);
    }
    
    pelem->param_assign_in2out_outaddress = ptrIsLocal ? nullptr : A.valueRemote();
      
    bpaf->finalize(pelem);
    
    if (doSerialize && fileSets)
      serialize(*pelem);
    
    if (feedback && !srswLoadback.contains(feedback))
      srswLoadback.push_back(feedback);
    
    if (A.valueRemote())
      pelem->fnp_assign_in2out(pelem->data, A.valueRemote());
  }
  else
  {
    A.transferDefaultRemote();
//    if (valueRemote != nullptr)
//      *valueRemote = valueDefault;
  }
  return pelem;
}

template <typename T>
hash_iterator_t   BSBuilderPrivate::connectHash(const bhbkey_t& key, const T& valueDefault, bool dropToDefault, T* valueRemote, bool ptrIsLocal, IBSFeedback* feedback)
{
  BSBP_connect_finalize bpafEmpty;
  return connectHashBase(key, ConnectAllocator<T>(valueDefault, valueRemote), dropToDefault, ptrIsLocal, &bpafEmpty, feedback);
}

template <typename T>
class BSBP_connect_finalize_diap: public BSBP_connect_finalize
{
  T vdmin, vdmax;
  T vdexcept;
  bool  excepted;
public:
  BSBP_connect_finalize_diap(const T& vdiapMin, const T& vdiapMax): vdmin(vdiapMin), vdmax(vdiapMax), excepted(false){}
  BSBP_connect_finalize_diap(const T& vdiapMin, const T& vdiapMax, const T& vdiapException): vdmin(vdiapMin), vdmax(vdiapMax), vdexcept(vdiapException), excepted(true){}
  virtual void    finalize(QHash<bhbkey_t, bhbelem_t>::iterator& iter)
  {
    Q_ASSERT(iter->data != nullptr);
    T* id = (T*)iter->data;
    if (excepted && *id == vdexcept) ;
    else if (*id < vdmin){  *id = vdmin;  }
    else if (*id > vdmax){  *id = vdmax;  }     // waw, hes programmist
  }
};

template <class T>
hash_iterator_t   BSBuilderPrivate::connectHash(const bhbkey_t& key, const T& valueDefault, const T& vdiapMin, const T& vdiapMax, bool dropToDefault, T* valueRemote, bool ptrIsLocal, IBSFeedback* feedback)
{
  BSBP_connect_finalize_diap<T> bpafDiap(vdiapMin, vdiapMax);
  return connectHashBase(key, ConnectAllocator<T>(valueDefault, valueRemote), dropToDefault, ptrIsLocal, &bpafDiap, feedback);
}

template <class T>
hash_iterator_t   BSBuilderPrivate::connectHash(const bhbkey_t& key, const T& valueDefault, const T& vdiapMin, const T& vdiapMax, const T& vdiapException, bool dropToDefault, T* valueRemote, bool ptrIsLocal, IBSFeedback* feedback)
{
  BSBP_connect_finalize_diap<T> bpafDiap(vdiapMin, vdiapMax, vdiapException);
  return connectHashBase(key, ConnectAllocator<T>(valueDefault, valueRemote), dropToDefault, ptrIsLocal, &bpafDiap, feedback);
}

template <typename T>
hash_iterator_t   BSBuilderPrivate::connectHash(const bhbkey_t& key, const QVector<T>& valueDefault, bool dropToDefault, QVector<T>* valueRemote, bool ptrIsLocal, IBSFeedback* feedback)
{
  BSBP_connect_finalize bpafEmpty;
  return connectHashBase(key, ConnectAllocator<QVector<T>>(valueDefault, valueRemote), dropToDefault, ptrIsLocal, &bpafEmpty, feedback);
}


template <typename T>
class BSBP_connect_finalize_vdiap: public BSBP_connect_finalize
{
  T vdmin, vdmax;
public:
  BSBP_connect_finalize_vdiap(const T& vdiapMin, const T& vdiapMax): vdmin(vdiapMin), vdmax(vdiapMax){}
  virtual void    finalize(QHash<bhbkey_t, bhbelem_t>::iterator& iter)
  {
//    Q_ASSERT(iter->data != nullptr);
//    T* id = (T*)iter->data;
//    if      (*id < vdmin){  *id = vdmin;  }
//    else if (*id>= vdmax){  *id = vdmax;  }     // waw, hes programmist
  }
};

template <typename T>
hash_iterator_t   BSBuilderPrivate::connectHash(const bhbkey_t& key, const QVector<T>& valueDefault, const T& vdiapMin, const T& vdiapMax, bool dropToDefault, QVector<T>* valueRemote, bool ptrIsLocal, IBSFeedback* feedback)
{
  BSBP_connect_finalize_vdiap<T> bpafDiap(vdiapMin, vdiapMax);
  return connectHashBase(key, ConnectAllocator<QVector<T>>(valueDefault, valueRemote), dropToDefault, ptrIsLocal, &bpafDiap, feedback);
}



hash_iterator_t   BSBuilderPrivate::connectHash(const bhbkey_t &key, const char* value, int maxlen, bool dropToDefault, char* valueRemote, bool ptrIsLocal, IBSFeedback* feedback)
{
  ConnectAllocator<char*> A(value, valueRemote, maxlen);
  BSBP_connect_finalize bpafEmpty;
  return connectHashBase<char*>(key, A, dropToDefault, ptrIsLocal, &bpafEmpty, feedback);
}


void BSBuilderPrivate::connectWidgetZero(hash_iterator_t pelem)
{
  pelem->feedback = nullptr;
  pelem->serialize_banned |= bhbelem_t::BANNED_BY_NOWIDGET;
  pelem->fnp_towidget = nullptr;
  pelem->param_towidget_widget = nullptr;
  pelem->param_towidget_ntbelocked = true;
}

template <class T>
void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QLineEdit* result)
{
  pelem->fnp_towidget = updatewdg_edit<T>;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
  
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QLineEdit::editingFinished, pbsb, &BSBuilder::slt_changededit);
#else
  QObject::connect(result, SIGNAL(editingFinished()), pbsb, SLOT(slt_changededit()));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QAbstractSlider* result, bool slider_int, int additiv)
{
  pelem->fnp_towidget = slider_int? updatewdg_slider_int : updatewdg_slider_float;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  pelem->dataex.additiv = additiv;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
  
  if (slider_int)
  {
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractSlider::sliderMoved, pbsb, &BSBuilder::slt_changedidx);
#else
    QObject::connect(result, SIGNAL(sliderMoved(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
  }
  else
  {
//    result->setUserData(12, new BSUOD_BHB(key, result->minimum(), result->maximum(), additiv));
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractSlider::sliderMoved, pbsb, &BSBuilder::slt_changedreslider);
#else
    QObject::connect(result, SIGNAL(sliderMoved(int)), pbsb, SLOT(slt_changedreslider(int)));
#endif
  }
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QAbstractButton* result, int btnspecs, int additiv)
{
  if (btnspecs == CA_CLICK)
    pelem->serialize_banned =  bhbelem_t::BANNED_MANUAL;
  pelem->dataex.additiv = additiv;
  
  pelem->fnp_towidget = btnspecs == CA_CLICK? nullptr : updatewdg_abchecked_bool;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
  if (btnspecs != CA_CLICK)
  {
#if QT_VERSION >= 0x050000
    QObject::connect(result, &QAbstractButton::clicked, pbsb, &BSBuilder::slt_changedbool);
#else
    QObject::connect(result, SIGNAL(clicked(bool)), pbsb, SLOT(slt_changedint(bool)));
#endif
  }
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QSpinBox *result)
{
  pelem->fnp_towidget = updatewdg_spinbox;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged), pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(valueChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QDoubleSpinBox* result)
{
  pelem->fnp_towidget = updatewdg_doublespinbox;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), pbsb, &BSBuilder::slt_changeddouble);
#else
  QObject::connect(result, SIGNAL(valueChanged(double)), pbsb, SLOT(slt_changeddouble(double)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QButtonGroup *result, int additiv, bool uncheckable, int uncheckedidx)
{
  pelem->dataex.additiv = additiv;
  pelem->dataex.special = uncheckedidx;
  if (uncheckable == false)
    pelem->fnp_towidget = updatewdg_btngroup;
  else
    pelem->fnp_towidget = updatewdg_btngroupucx;
  
  if (flags & BSB_FORCEEMITSUPPRESS)
    pelem->param_towidget_ntbelocked = true;
  else
  {
    pelem->dataex.esup_check = true;
    pelem->dataex.esup_register_next_action = true;
    pelem->param_towidget_ntbelocked = false;
  }
  pelem->param_towidget_widget = result;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
  
  if (uncheckable == false)
  {
#if QT_VERSION >= 0x060000
    QObject::connect(result, &QButtonGroup::idClicked, pbsb, &BSBuilder::slt_changedidx);
#elif QT_VERSION >= 0x050000
    QObject::connect(result, static_cast<void (QButtonGroup::*)(int)>(&QButtonGroup::buttonClicked), pbsb, &BSBuilder::slt_changedidx);
#else
    QObject::connect(result, SIGNAL(buttonClicked(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
  }
  else
  {
#if QT_VERSION >= 0x060000
    QObject::connect(result, &QButtonGroup::idClicked, pbsb, &BSBuilder::slt_changedidxucx);
#elif QT_VERSION >= 0x050000
    QObject::connect(result, static_cast<void (QButtonGroup::*)(int)>(&QButtonGroup::buttonClicked), pbsb, &BSBuilder::slt_changedidxucx);
#else
    QObject::connect(result, SIGNAL(buttonClicked(int)), pbsb, SLOT(slt_changedidxucx(int)));
#endif
  }
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QButtonsBits* result, int additiv)
{
  pelem->dataex.additiv = additiv;
  pelem->fnp_towidget = updatewdg_buttonsbits;
  
  if (flags & BSB_FORCEEMITSUPPRESS)
    pelem->param_towidget_ntbelocked = true;
  else
  {
    pelem->dataex.esup_check = true;
    pelem->dataex.esup_register_next_action = true;
    pelem->param_towidget_ntbelocked = false;
  }
  pelem->param_towidget_widget = result;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QButtonsBits::valueChanged, pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(valueChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QComboBox *result, int additiv)
{
  pelem->fnp_towidget = updatewdg_combobox;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  pelem->dataex.additiv = additiv;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(currentIndexChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QTabBar *result, int additiv)
{
  pelem->fnp_towidget = updatewdg_tabbar;
  pelem->param_towidget_widget = result;
  if (flags & BSB_FORCEEMITSUPPRESS)
    pelem->param_towidget_ntbelocked = true;
  else
  {
    pelem->dataex.esup_check = true;
    pelem->dataex.esup_register_next_action = true;
    pelem->param_towidget_ntbelocked = false;
  }
  pelem->dataex.additiv = additiv;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QTabBar::currentChanged, pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(currentChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QTabWidget *result, int additiv)
{
  pelem->fnp_towidget = updatewdg_tabwidget;
  pelem->param_towidget_widget = result;
  if (flags & BSB_FORCEEMITSUPPRESS)
    pelem->param_towidget_ntbelocked = true;
  else
  {
    pelem->dataex.esup_check = true;
    pelem->dataex.esup_register_next_action = true;
    pelem->param_towidget_ntbelocked = false;
  }
  pelem->dataex.additiv = additiv;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QTabWidget::currentChanged, pbsb, &BSBuilder::slt_changedidx);
#else
  QObject::connect(result, SIGNAL(currentChanged(int)), pbsb, SLOT(slt_changedidx(int)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QSplitter* result, int splitcount)
{
  pelem->fnp_towidget = updatewdg_splitter;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
//  pelem->dataex.limit = splitcount;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QSplitter::splitterMoved, pbsb, &BSBuilder::slt_changedsplitter);
#else
  QObject::connect(result, SIGNAL(splitterMoved(int, int)), pbsb, SLOT(slt_changedsplitter(int, int)));
#endif
}

void BSBuilderPrivate::connectWidget(hash_iterator_t pelem, int flags, QxCortages* result)
{
  pelem->fnp_towidget = updatewdg_cortages;
  pelem->param_towidget_widget = result;
  pelem->param_towidget_ntbelocked = true;
  result->setProperty("bhbkey", pelem.key());
  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
  {
    pelem->fnp_towidget(pelem->data, pelem->dataops, pelem->dataex, &pelem->dataex.esup_register_next_action, pelem->param_towidget_widget);
  }
#if QT_VERSION >= 0x050000
  QObject::connect(result, &QxCortages::localChanged, pbsb, &BSBuilder::slt_updatedcortages_local);
  QObject::connect(result, &QxCortages::globalChanged, pbsb, &BSBuilder::slt_updatedcortages_global);
#else
  QObject::connect(result, SIGNAL(localChanged(int)), pbsb, SLOT(slt_changedsingles_lv_local(int)));
  QObject::connect(result, SIGNAL(globalChanged()), pbsb, SLOT(slt_changedsingles_lv_global()));
#endif
}

////////////////////////////////////////////////////////////////////

QAbstractButton* BSBuilderPrivate::addButton(const bhbkey_t& key, const QString &text, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{
//  applysets = applysets | (result == NULL);
//  if (result == NULL)
//    result = new QPushButton();
  
//  hash_iterator_t pelem = 
//  connectWidget(key, flags, result, BSBuilderPrivate::CA_CLICK);
//  /// SIGUP whre??
  
//  if (applysets)
//    result->setText(text);
  Q_ASSERT(false);
  
  return result;
}

template <class BTN>
QAbstractButton* BSBuilderPrivate::addCheckerBool(const bhbkey_t& key, const QString &text, bool value, bool *pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new BTN();

  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setText(text);
    result->setCheckable(true);
  }
  connectWidget(pelem, flags, result, BSBuilderPrivate::CA_CHECK);
  return result;
}

template <class T, class BTN>
QAbstractButton* BSBuilderPrivate::addCheckerIntegral(const bhbkey_t& key, int startsfrom, const QString &text, T value, T* pvalue, int flags, IBSFeedback* feedback, QAbstractButton *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new BTN;
  
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setText(text);
    result->setCheckable(true);
  }
  connectWidget(pelem, flags, result, BSBuilderPrivate::CA_CHECK, startsfrom);
  return result;
}

template <class T, class BTN>
QButtonsBits* BSBuilderPrivate::addBitgroup(const bhbkey_t& key, unsigned int size, T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonsBits* result, bool applysets)
{
  if (result == NULL)
    result = new QButtonsBits;
  else if (applysets)
    result->clear();
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  for (unsigned int i=0; i<size; i++)
  {
    QAbstractButton* qab = new BTN;
    qab->setAutoExclusive(false);
    result->addButton(qab);
  }
  connectWidget(pelem, flags, result, 0);
  return result;
}

template <class T>
QSpinBox* BSBuilderPrivate::addSpinBoxIntegral(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QSpinBox *result, bool applysets, const T& range_min, const T& range_max)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QSpinBox();
  
  hash_iterator_t pelem = connectHash(key, value, range_min, range_max, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
  }
  result->setRange(range_min, range_max); // /!@#?
  connectWidget(pelem, flags, result);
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
QDoubleSpinBox* BSBuilderPrivate::addSpinBoxFloating(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QDoubleSpinBox* result, bool applysets, const T& range_min, const T& range_max, int precision, int singlesteporder)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QDoubleSpinBox();
  
  hash_iterator_t pelem = connectHash(key, value, range_min, range_max, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  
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
  }
  result->setRange(range_min, range_max);
  connectWidget(pelem, flags, result);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditText(const bhbkey_t& key, QString value, QString* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result)
{
  if (result == NULL)
    result = new QLineEdit();
  
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget<QString>(pelem, flags, result);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditTextIP(const bhbkey_t& key, QString value, QString* pvalue, int flags, IBSFeedback* feedback, QLineEdit* result)
{
  if (result == NULL)
    result = new QLineEdit();
  {
//    QString ipRange = "(?:[0-1]?[0-9]?[0-9]|2[0-4][0-9]|25[0-5])";
//    QRegExp ipRegex("^" + ipRange + "\\." + ipRange + "\\." + ipRange + "$");
//    result->setValidator(new QRegExpValidator(ipRegex));
    result->setInputMask("000.000.000.000;_");
  }
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget<QString>(pelem, flags, result);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditTextHex(const bhbkey_t& key, unsigned int ivalue, unsigned int* pivalue, int flags, IBSFeedback* feedback, QLineEdit* result, bool applysets)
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
  hexfake_t   value = { ivalue };
  hexfake_t*  pvalue = reinterpret_cast<hexfake_t*>(pivalue);
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget<hexfake_t>(pelem, flags, result);
  return result;
}

QLineEdit* BSBuilderPrivate::addEditText(const bhbkey_t& key, const char* value, char* pvalue, int maxlen, int flags, IBSFeedback* feedback, QLineEdit* result)
{
  if (result == NULL)
  {
    result = new QLineEdit();
    if (maxlen > 20)
      result->setMinimumWidth((maxlen < 40? maxlen : 40)*6);
  }
  result->setMaxLength(maxlen);
  hash_iterator_t pelem = connectHash(key, value, maxlen, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget<bsszmem_t>(pelem, flags, result);
  return result;
}


template <class T>
QLineEdit* BSBuilderPrivate::addEditFloating(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets, bool POSITIVE)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QLineEdit();
  
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
    result->setValidator(POSITIVE? &validatorUDouble : &validatorDouble);
  }
  connectWidget<double>(pelem, flags, result);
  return result;
}

template <class T>
QLineEdit *BSBuilderPrivate::addEditIntegral(const bhbkey_t& key, T value, T* pvalue, int flags, IBSFeedback* feedback, QLineEdit *result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QLineEdit();
  
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setAlignment(Qt::AlignRight);
    result->setValidator(&castValidator(value));
  }
  connectWidget<T>(pelem, flags, result);
  return result;
}



template <class T>
QAbstractSlider* BSBuilderPrivate::addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QSlider(horizontal? Qt::Horizontal : Qt::Vertical);
  
  hash_iterator_t pelem = connectHash(key, value, minvalue, maxvalue, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setPageStep(0);
    result->setSingleStep(0);
  }
  result->setRange(minvalue, maxvalue);
  connectWidget(pelem, flags, result, true, 0);    // version with additiv connects to int_ slot
  return result;
}

template <class T>
QAbstractSlider* BSBuilderPrivate::addSlider(const bhbkey_t& key, bool horizontal, T value, T* pvalue, T minvalue, T maxvalue, int precision, int flags, IBSFeedback* feedback, QAbstractSlider* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
    result = new QSlider(horizontal? Qt::Horizontal : Qt::Vertical);
  
  hash_iterator_t pelem = connectHash(key, value, minvalue, maxvalue, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  
  long    pps[] = { 1, 10, 100, 1000, 10000 };
  if (precision < 1)  precision = 1;
  if (precision > 4)  precision = 4;
  long    ranger = pps[precision];
  T   cminvalue = minvalue*ranger;
  T   cmaxvalue = maxvalue*ranger;
//  hash_iterator_t pelem = connectHash(key, value*ranger, cminvalue, cmaxvalue, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  if (applysets)
  {
    result->setPageStep(0);
    result->setSingleStep(0);
  }
  result->setRange(int(cminvalue), int(cmaxvalue));
  connectWidget(pelem, flags, result, false, ranger);   // version without additiv connects to float_ slot
  return result;
}

template <class T>
QComboBox* BSBuilderPrivate::addComboBox(const bhbkey_t& key, int startsfrom, const QStringList &items, T value, T *pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
  {
    result = new QComboBox();
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + items.count() - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  
  if (applysets)
  {
    for (QStringList::const_iterator iter = items.begin(); iter != items.end(); ++iter)
      result->addItem(*iter);
  }
//  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
//    result->setCurrentIndex(*pdata - startsfrom);
  connectWidget(pelem, flags, result, startsfrom);
  return result;
}

template <class T>
QComboBox* BSBuilderPrivate::addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback, QComboBox* result, bool applysets)
{
  applysets = applysets | (result == NULL);
  if (result == NULL)
  {
    result = new QComboBox();
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + itemscount - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  
  if (applysets)
    for (unsigned int i=0; i<itemscount; i++)
      result->addItem(items[i]);
  connectWidget(pelem, flags, result, startsfrom);
  return result;
}

template <class T>
QComboBox* BSBuilderPrivate::addComboBox(const bhbkey_t& key, int startsfrom, QComboBox* result, T value, T* pvalue, int flags, IBSFeedback* feedback)
{
  Q_ASSERT(result->count() > 0);
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + result->count() - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result, startsfrom);
  return result;
}

QBGset   BSBuilderPrivate::addRadioGroup(const bhbkey_t& key, int startsfrom, int value, int* pvalue, int flags, IBSFeedback* feedback, int count, ...)
{
  QBGset result = { new QButtonGroup(), 0, {} };
  {
    va_list vl;
    va_start( vl, count );
    for (int i=0; i<count; i++)
    {
      QAbstractButton* qab = reinterpret_cast<QAbstractButton*>(va_arg(vl, void*));
      Q_ASSERT(qab != nullptr);
      result.group->addButton(qab, i);
      result.btn[result.count++] = qab;
    }
    va_end(vl);
  }
  
  hash_iterator_t pelem = connectHash(key, value, startsfrom, startsfrom + count - 1, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result.group, 0, false, 0);
  return result;
}

template <class T>
QBGset  BSBuilderPrivate::addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T *pvalue, int flags, IBSFeedback* feedback)
{
  QBGset result = { new QButtonGroup(), 0, {} };
  int count = names.count();
  for (int i=0; i<count; i++)
  {
    QAbstractButton* qab = new QRadioButton(names[i]);
    result.group->addButton(qab, i);
    result.btn[result.count++] = qab;
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + names.count() - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result.group, startsfrom, false, 0);
  return result;
}

template <class T>
QBGset  BSBuilderPrivate::addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback)
{
  QBGset result = { new QButtonGroup(), 0, {} };
  for (int i=0; i<int(itemscount); i++)
  {
    QAbstractButton* qab = new QRadioButton(items[i]);
    if (qab == nullptr)
      continue;
    result.group->addButton(qab, i);
    result.btn[result.count++] = qab;
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + itemscount - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result.group, startsfrom, false, 0);
  return result;
}

template <class T>
QBGset   BSBuilderPrivate::addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList &names, T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg)
{
  QBGset result = { qbg == NULL ? new QButtonGroup() : qbg, 0, {} };
  int idxctr=0;
  for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
  {
    QPushButton* pb = new QPushButton(*iter);
    pb->setCheckable(true);
    result.group->addButton(pb, idxctr++);
    result.btn[result.count++] = pb;
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + names.count() - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result.group, startsfrom, false, 0);
  return result;
}

template <class T>
QBGset   BSBuilderPrivate::addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg)
{
  QBGset result = { qbg == NULL ? new QButtonGroup() : qbg, 0, {} };
  for (unsigned int i=0; i<itemscount; i++)
  {
    QPushButton* pb = new QPushButton(items[i]);
    pb->setCheckable(true);
    result.group->addButton(pb, i);
    result.btn[result.count++] = pb;
  }
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + itemscount - 1), flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result.group, startsfrom, false, 0);
  return result;
}

/////

template <class T>
QBGset   BSBuilderPrivate::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList &names, T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg)
{
  QBGset result = { qbg == NULL ? new QButtonGroup() : qbg, 0, {} };
  result.group->setExclusive(false);
  int idxctr=0;
  for (QStringList::const_iterator iter = names.begin(); iter != names.end(); ++iter)
  {
    QPushButton* pb = new QPushButton(*iter);
    pb->setCheckable(true);
    result.group->addButton(pb, idxctr++);
    result.btn[result.count++] = pb;
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + names.count() - 1), (T)offstate, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
//  if (FLAGFALSE(flags & BSB_DONTPRESELECT))
//    if ((int)value != offstate)
//      result->button((int)*pdata - startsfrom)->setChecked(true);
  connectWidget(pelem, flags, result.group, startsfrom, true, offstate);
  return result;
}

template <class T>
QBGset   BSBuilderPrivate::addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], T value, T* pvalue, int flags, IBSFeedback* feedback, QButtonGroup* qbg)
{
  QBGset result = { qbg == NULL ? new QButtonGroup() : qbg, 0, {} };
  result.group->setExclusive(false);
  for (unsigned int i=0; i<itemscount; i++)
  {
    QPushButton* pb = new QPushButton(items[i]);
    pb->setCheckable(true);
    result.group->addButton(pb, i);
    result.btn[result.count++] = pb;
  }
  
  hash_iterator_t pelem = connectHash(key, value, (T)startsfrom, (T)(startsfrom + itemscount - 1), (T)offstate, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result.group, startsfrom, true, offstate);
  return result;
}

template<typename T>
QxCortages* BSBuilderPrivate::addCortages(const bhbkey_t& key, int mincount, int maxcount, const T& mins, const T& maxs, const T& defs, const QVector<T>& value, QVector<T>* pvalue, int flags, IBSFeedback* feedback, QxCortages* result, const QxPrecision pps[])
{
  if (result == NULL)
    result = new QxCortages(VSTraits<T>::FIELDS, VSTraits<T>::MODE, mincount, maxcount);
  result->setRange((const void*)&mins, (const void*)&maxs, (const void*)&defs);
  for (int i=0; i<VSTraits<T>::FIELDS; i++)
    result->setPrecision(i, pps[i]);
  
  hash_iterator_t pelem = connectHash(key, value, flags & BSB_GOTODEFAULT, pvalue, flags & BSB_PTRLOCAL, feedback);
  connectWidget(pelem, flags, result);
  return result;
}



////////////////////////////////////////////////////////////////////

BSBuilderManualUpdater::BSBuilderManualUpdater(BSBuilderPrivate* bsbp, const bhbkey_t& _key, bool updateWidget, bool doRemit, QObject* parent):
  QObject(parent), pImpl(bsbp), key(_key), upWdg(updateWidget), upRemit(doRemit)
{
}


bool            BSBuilderManualUpdater::watchBool() const { Q_ASSERT(pImpl->srswHash.contains(key));  const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_tobool(be.data); }
int             BSBuilderManualUpdater::watchInt() const { Q_ASSERT(pImpl->srswHash.contains(key));   const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_toint(be.data);  }
unsigned int    BSBuilderManualUpdater::watchUInt() const { Q_ASSERT(pImpl->srswHash.contains(key));  const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_touint(be.data);  }
short           BSBuilderManualUpdater::watchShort() const { Q_ASSERT(pImpl->srswHash.contains(key)); const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_toshort(be.data);  }
unsigned short  BSBuilderManualUpdater::watchUShort() const { Q_ASSERT(pImpl->srswHash.contains(key));const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_toushort(be.data); }
float           BSBuilderManualUpdater::watchFloat() const { Q_ASSERT(pImpl->srswHash.contains(key)); const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_tofloat(be.data);  }
double          BSBuilderManualUpdater::watchDouble() const { Q_ASSERT(pImpl->srswHash.contains(key));const bhbelem_t& be = pImpl->srswHash[key]; return be.dataops.fnp_todouble(be.data); }
QString         BSBuilderManualUpdater::watchString() const { Q_ASSERT(pImpl->srswHash.contains(key));  QString result; const bhbelem_t& be = pImpl->srswHash[key]; be.dataops.fnp_tostring(be.data, &result); return result; }

#define BSMUP_FAST_SD(SD, Type) { Q_ASSERT(pImpl->srswHash.contains(key)); \
                                  const bhbelem_t& be = pImpl->srswHash[key]; \
                                  Q_ASSERT(be.dataops._sd_debug == SD); \
                                  return *(Type*)be.data; }

QStringList     BSBuilderManualUpdater::watchStrings() const { BSMUP_FAST_SD(SD_STRINGLIST, QStringList) }
QByteArray      BSBuilderManualUpdater::watchBytes() const { BSMUP_FAST_SD(SD_BYTEARRAY, QByteArray) }
vstpack_i_t     BSBuilderManualUpdater::watchVst_i() const {  BSMUP_FAST_SD(SD_VST, vstpack_i_t) }
vstpack_f_t     BSBuilderManualUpdater::watchVst_f() const {  BSMUP_FAST_SD(SD_VST, vstpack_f_t) }
vstpack_ii_t    BSBuilderManualUpdater::watchVst_ii() const {  BSMUP_FAST_SD(SD_VST, vstpack_ii_t) }
vstpack_if_t    BSBuilderManualUpdater::watchVst_if() const {  BSMUP_FAST_SD(SD_VST, vstpack_if_t) }
vstpack_fi_t    BSBuilderManualUpdater::watchVst_fi() const {  BSMUP_FAST_SD(SD_VST, vstpack_fi_t) }
vstpack_ff_t    BSBuilderManualUpdater::watchVst_ff() const {  BSMUP_FAST_SD(SD_VST, vstpack_ff_t) }
vstpack_iii_t   BSBuilderManualUpdater::watchVst_iii() const {  BSMUP_FAST_SD(SD_VST, vstpack_iii_t) }
vstpack_iif_t   BSBuilderManualUpdater::watchVst_iif() const {  BSMUP_FAST_SD(SD_VST, vstpack_iif_t) }
vstpack_ifi_t   BSBuilderManualUpdater::watchVst_ifi() const {  BSMUP_FAST_SD(SD_VST, vstpack_ifi_t) }
vstpack_iff_t   BSBuilderManualUpdater::watchVst_iff() const {  BSMUP_FAST_SD(SD_VST, vstpack_iff_t) }
vstpack_fff_t   BSBuilderManualUpdater::watchVst_fff() const {  BSMUP_FAST_SD(SD_VST, vstpack_fff_t) }
vstpack_iiii_t  BSBuilderManualUpdater::watchVst_iiii() const {  BSMUP_FAST_SD(SD_VST, vstpack_iiii_t) }
vstpack_iiif_t  BSBuilderManualUpdater::watchVst_iiif() const {  BSMUP_FAST_SD(SD_VST, vstpack_iiif_t) }
vstpack_iiff_t  BSBuilderManualUpdater::watchVst_iiff() const {  BSMUP_FAST_SD(SD_VST, vstpack_iiff_t) }
vstpack_ifff_t  BSBuilderManualUpdater::watchVst_ifff() const {  BSMUP_FAST_SD(SD_VST, vstpack_ifff_t) }
vstpack_ffii_t  BSBuilderManualUpdater::watchVst_ffii() const {  BSMUP_FAST_SD(SD_VST, vstpack_ffii_t) }
vstpack_ffff_t  BSBuilderManualUpdater::watchVst_ffff() const {  BSMUP_FAST_SD(SD_VST, vstpack_ffff_t) }

void BSBuilderManualUpdater::update(bool value, bool call_feedback, bool update_pointer){  BSMUP_OPEN  be.dataops.fnp_frombool(value, be.data);  BSMUP_CLOSE }
void BSBuilderManualUpdater::update(int value, bool call_feedback, bool update_pointer){   BSMUP_OPEN  be.dataops.fnp_fromint(value, be.data);  BSMUP_CLOSE     }
void BSBuilderManualUpdater::update(unsigned int value, bool call_feedback, bool update_pointer){ BSMUP_OPEN  be.dataops.fnp_fromuint(value, be.data);  BSMUP_CLOSE  }
void BSBuilderManualUpdater::update(short value, bool call_feedback, bool update_pointer){ BSMUP_OPEN  be.dataops.fnp_fromshort(value, be.data);  BSMUP_CLOSE }
void BSBuilderManualUpdater::update(unsigned short value, bool call_feedback, bool update_pointer){ BSMUP_OPEN  be.dataops.fnp_fromushort(value, be.data);  BSMUP_CLOSE }
void BSBuilderManualUpdater::update(float value, bool call_feedback, bool update_pointer){ BSMUP_OPEN  be.dataops.fnp_fromfloat(value, be.data);  BSMUP_CLOSE }
void BSBuilderManualUpdater::update(double value, bool call_feedback, bool update_pointer){ BSMUP_OPEN  be.dataops.fnp_fromdouble(value, be.data);  BSMUP_CLOSE }
void BSBuilderManualUpdater::update(const QString& value, bool call_feedback, bool update_pointer){ BSMUP_OPEN  be.dataops.fnp_fromstring(value, be.data);  BSMUP_CLOSE }
void BSBuilderManualUpdater::update(const QStringList& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_STRINGLIST) BSMUP_CLOSE_SD(QStringList) }
void BSBuilderManualUpdater::update(const QByteArray& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_BYTEARRAY) BSMUP_CLOSE_SD(QByteArray) }
void BSBuilderManualUpdater::update(const vstpack_i_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_i_t) }
void BSBuilderManualUpdater::update(const vstpack_f_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_f_t) }
void BSBuilderManualUpdater::update(const vstpack_ii_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_ii_t) }
void BSBuilderManualUpdater::update(const vstpack_if_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_if_t) }
void BSBuilderManualUpdater::update(const vstpack_fi_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_fi_t) }
void BSBuilderManualUpdater::update(const vstpack_ff_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_ff_t) }
void BSBuilderManualUpdater::update(const vstpack_iii_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_iii_t) }
void BSBuilderManualUpdater::update(const vstpack_iif_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_iif_t) }
void BSBuilderManualUpdater::update(const vstpack_ifi_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_ifi_t) }
void BSBuilderManualUpdater::update(const vstpack_iff_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_iff_t) }
void BSBuilderManualUpdater::update(const vstpack_fff_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_fff_t) }
void BSBuilderManualUpdater::update(const vstpack_iiii_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_iiii_t) }
void BSBuilderManualUpdater::update(const vstpack_iiif_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_iiif_t) }
void BSBuilderManualUpdater::update(const vstpack_iiff_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_iiff_t) }
void BSBuilderManualUpdater::update(const vstpack_ifff_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_ifff_t) }
void BSBuilderManualUpdater::update(const vstpack_ffii_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_ffii_t) }
void BSBuilderManualUpdater::update(const vstpack_ffff_t& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_VST) BSMUP_CLOSE_SD(vstpack_ffff_t) }
void BSBuilderManualUpdater::update(const QVector<vstpack_i_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_i_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_f_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_f_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_ii_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_ii_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_if_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_if_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_fi_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_fi_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_ff_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_ff_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_iii_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_iii_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_iif_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_iif_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_ifi_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_ifi_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_iff_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_iff_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_fff_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_fff_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_iiii_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_iiii_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_iiif_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_iiif_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_iiff_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_iiff_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_ifff_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_ifff_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_ffii_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_ffii_t>) }
void BSBuilderManualUpdater::update(const QVector<vstpack_ffff_t>& value, bool call_feedback, bool update_pointer){  BSMUP_OPEN_SD(SD_CORTAGE) BSMUP_CLOSE_SD(QVector<vstpack_ffff_t>) }


QButtonsBits::QButtonsBits(QObject* parent): QObject(parent), c_bits(0)
{
  btns.reserve(32);
}

void QButtonsBits::addButton(QAbstractButton* btn)
{
  int id = btns.size();
  btns.push_back(btn);
  if (btn->isChecked())
    c_bits |= 1<<id;
#if QT_VERSION >= 0x050000
  QObject::connect(btn, &QAbstractButton::clicked, this, &QButtonsBits::someClicked);
#else
  QObject::connect(btn, SIGNAL(clicked(bool)), this, SLOT(someClicked(bool)));
#endif
}

void QButtonsBits::clear(bool tryDelete)
{
  for (int i=0; i<btns.size(); i++)
  {
#if QT_VERSION >= 0x050000
    QObject::disconnect(btns[i], &QAbstractButton::clicked, this, &QButtonsBits::someClicked);
#else
    QObject::disconnect(btns[i], SIGNAL(clicked(bool)), this, SLOT(someClicked(bool)));
#endif
    if (tryDelete && btns[i]->parent() == nullptr)
      delete btns[i];
  } // for
  btns.clear();
}

void QButtonsBits::setBitset(int bs)
{
  c_bits = 0;
  for (int i=0; i<btns.size(); i++)
  {
    int b = bs & (1 << i);
    c_bits |= b;
    btns[i]->setChecked(b != 0);
  }
}

void QButtonsBits::setValue(int bs)
{
  setBitset(bs);
}

void QButtonsBits::someClicked(bool v)
{
  for (int i=0; i<btns.size(); i++)
    if (btns[i] == sender())
    {
      if (v)
        c_bits |= 1<<i;
      else
        c_bits &= ~(1<<i);
      emit valueChanged(c_bits);
      break;
    }
}


