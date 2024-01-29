#ifndef BSWPRECISION_H
#define BSWPRECISION_H

#include <QString>

enum  MODES { MODE_VARIANT, MODE_STRING };

struct QxPrecision
{
  int       prec, sso;
  QxPrecision(int p=0, int s=0): prec(p), sso(s) {}
};

template <typename T> T  bswxcast_sub(const QString& v);


//template <typename T, typename B>
//B         bswxcast_forward(const T&);
//template <typename T, typename B>
//void      bswxcast_backward(const B&, T*);

//#include <QVariant>
//#include <QString>

//template <typename T>
//QVariant  bswxcast_forward_lv(const T& v);
//template <typename T>
//void      bswxcast_backward_lv(const QVariant& v, T* presult);

//template <typename T>
//QString   bswxcast_forward_s(const T& v);
//template <typename T>
//void      bswxcast_backward_s(const QString& v, T* presult);



//template <> int     bswxcast_sub(const QString& v){ return v.toInt(); }
//template <> float   bswxcast_sub(const QString& v){ return v.toFloat(); }

#endif // BSWPRECISION_H
