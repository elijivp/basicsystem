#ifndef BSVST_H
#define BSVST_H


#pragma pack(push, 1)

struct vstpack_i_t{   int     v;    };
struct vstpack_f_t{   float   v;    };

struct vstpack_ii_t{   int     v0;  int     v1;    };
struct vstpack_if_t{   int     v0;  float   v1;    };
struct vstpack_fi_t{   float   v0;  int     v1;    };
struct vstpack_ff_t{   float   v0;  float   v1;    };

struct vstpack_iii_t{   int    v0;  int    v1;  int    v2;    };
struct vstpack_iif_t{   int    v0;  int    v1;  float  v2;    };
struct vstpack_ifi_t{   int    v0;  float  v1;  int    v2;    };
struct vstpack_iff_t{   int    v0;  float  v1;  float  v2;    };
struct vstpack_fff_t{   float  v0;  float  v1;  float  v2;    };

struct vstpack_iiii_t{  int    v0;  int    v1;  int    v2;  int   v3;  };
struct vstpack_iiif_t{  int    v0;  int    v1;  int    v2;  float v3;  };
struct vstpack_iiff_t{  int    v0;  int    v1;  float  v2;  float v3;  };
struct vstpack_ifff_t{  int    v0;  float  v1;  float  v2;  float v3;  };
struct vstpack_ffii_t{  float  v0;  float  v1;  int    v2;  int   v3;  };
struct vstpack_ffff_t{  float  v0;  float  v1;  float  v2;  float v3;  };

#pragma pack(pop)

#include <QString>


inline void   qmb_read(const QString& s, int* result)
{
  int lf=0, rf=0;
  for (int i=0; i<s.count(); i++, lf++)  if (s.at(i).isDigit()) break;
  if (lf > 0)  if (s.at(lf-1) == '-') lf--;
  for (int j=0; j<s.count(); j++, rf++)  if (s.at(s.count() - 1 - j).isDigit()) break;
  *result = s.mid(lf, s.count() - lf - rf).toInt();
}
inline void   qmb_read(const QString& s, float* result)
{
  int lf=0, rf=0;
  for (int i=0; i<s.count(); i++, lf++)  if (s.at(i).isDigit()) break;
  if (lf > 0)  if (s.at(lf-1) == '-') lf--;
  for (int j=0; j<s.count(); j++, rf++)  if (s.at(s.count() - 1 - j).isDigit()) break;
  *result = s.mid(lf, s.count() - lf - rf).toFloat();
}


template <int N, typename T, int M>
class VSConverter;
template <typename T, int M>
class VSConverter<1, T, M>{ public: enum { FIELDS=1, MODE=M };
                                    static void  convert(const T& vpack, QString* dst){ *dst = QString(" %1 ").arg(vpack.v); }
                                    static void  convert(const QString& src, T* vpack){ qmb_read(src, &vpack->v); }
};

#define VSC_READ_VPACKFIELD(field)      lzap = src.indexOf(',', lzap+1); \
                                        if (lzap == -1){  qmb_read(src.mid(pzap+1), &vpack->field);  return; } \
                                        qmb_read(src.mid(pzap+1, lzap-(pzap+1)), &vpack->field);   pzap = lzap;
template <typename T, int M>
class VSConverter<2, T, M>{ public: enum { FIELDS=2, MODE=M };
                                    static void  convert(const T& vpack, QString* dst){ *dst = QString(" %1, %2 ").arg(vpack.v0).arg(vpack.v1); }
                                    static void  convert(const QString& src, T* vpack)
                                    { int lzap=-1, pzap=-1;
                                      VSC_READ_VPACKFIELD(v0);
                                      VSC_READ_VPACKFIELD(v1);
                                    }
};
template <typename T, int M>
class VSConverter<3, T, M>{ public: enum { FIELDS=3, MODE=M };
                                    static void  convert(const T& vpack, QString* dst){ *dst = QString(" %1, %2, %3").arg(vpack.v0).arg(vpack.v1).arg(vpack.v2); }
                                    static void  convert(const QString& src, T* vpack)
                                    { int lzap=-1, pzap=-1;
                                      VSC_READ_VPACKFIELD(v0);
                                      VSC_READ_VPACKFIELD(v1);
                                      VSC_READ_VPACKFIELD(v2);
                                    }
};

template <typename T, int M>
class VSConverter<4, T, M>{ public: enum { FIELDS=4, MODE=M };
                                    static void  convert(const T& vpack, QString* dst){ *dst = QString(" %1, %2, %3, %4").arg(vpack.v0).arg(vpack.v1).arg(vpack.v2).arg(vpack.v3); }
                                    static void  convert(const QString& src, T* vpack)
                                    { int lzap=-1, pzap=-1;
                                      VSC_READ_VPACKFIELD(v0);
                                      VSC_READ_VPACKFIELD(v1);
                                      VSC_READ_VPACKFIELD(v2);
                                      VSC_READ_VPACKFIELD(v3);
                                    }
};

template <typename T>
class VSTraits{};
template <> class VSTraits<int>{ public: enum { FIELDS=1, MODE=0 };
      static void  convert(const int& v, QString* dst){ *dst = QString(" %1 ").arg(v); }
      static void  convert(const QString& src, int* v){ qmb_read(src, v); }
    };
template <> class VSTraits<float>{ public: enum { FIELDS=1, MODE=1 };
      static void  convert(const float& v, QString* dst){ *dst = QString(" %1 ").arg(v); }
      static void  convert(const QString& src, float* v){ qmb_read(src, v); }
    };
template <> class VSTraits<vstpack_i_t>: public VSConverter<1, vstpack_i_t, 0>{};
template <> class VSTraits<vstpack_f_t>: public VSConverter<1, vstpack_f_t, 1>{};
template <> class VSTraits<vstpack_ii_t>: public VSConverter<2, vstpack_ii_t, 0>{};
template <> class VSTraits<vstpack_if_t>: public VSConverter<2, vstpack_if_t, 2>{};
template <> class VSTraits<vstpack_fi_t>: public VSConverter<2, vstpack_fi_t, 1>{};
template <> class VSTraits<vstpack_ff_t>: public VSConverter<2, vstpack_ff_t, 3>{};
template <> class VSTraits<vstpack_iii_t>: public VSConverter<3, vstpack_iii_t, 0>{};
template <> class VSTraits<vstpack_iif_t>: public VSConverter<3, vstpack_iif_t, 4>{};
template <> class VSTraits<vstpack_ifi_t>: public VSConverter<3, vstpack_ifi_t, 2>{};
template <> class VSTraits<vstpack_iff_t>: public VSConverter<3, vstpack_iff_t, 6>{};
template <> class VSTraits<vstpack_fff_t>: public VSConverter<3, vstpack_fff_t, 7>{};
template <> class VSTraits<vstpack_iiii_t>: public VSConverter<4, vstpack_iiii_t, 0>{};
template <> class VSTraits<vstpack_iiif_t>: public VSConverter<4, vstpack_iiif_t, 8>{};
template <> class VSTraits<vstpack_iiff_t>: public VSConverter<4, vstpack_iiff_t, 12>{};
template <> class VSTraits<vstpack_ifff_t>: public VSConverter<4, vstpack_ifff_t, 14>{};
template <> class VSTraits<vstpack_ffii_t>: public VSConverter<4, vstpack_ffii_t, 3>{};
template <> class VSTraits<vstpack_ffff_t>: public VSConverter<4, vstpack_ffff_t, 15>{};


#include <QVector>

template <typename T, typename C>
inline float interpolateV1(const QVector<T>& arr, C v0_x)
{
  const int count = arr.count();
  if (count == 0)    return 0.0f;
  if (count == 1)    return arr[0].v1;
  
  int idx;
  for (idx=0; idx<count; idx++)
    if (v0_x < arr[idx].v0)
      break;
  if (idx == 0)     return arr[0].v0;
  if (idx == count) return arr[count-1].v0;
  float v0_0 = arr[idx-1].v0, v0_1 = arr[idx].v0;
  float v1_0 = arr[idx-1].v1, v1_1 = arr[idx].v1;
  return v1_0 + (v1_1-v1_0)*(v0_x - v0_0)/(v0_1 - v0_0);
}

#endif // BSVST_H
