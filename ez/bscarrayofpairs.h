#ifndef BSCARRAYOFPAIRS_H
#define BSCARRAYOFPAIRS_H

#include "bscarray.h"
#include "bspairs.h"

template <class T, class V, int maxSize>
class BSCArrayOfPairs: public BSCArray<bspair_key_t<T, V>, maxSize>
{
  typedef BSCArray<bspair_key_t<T, V>, maxSize> baseclass_t;
public:
  bool            multiadd(const T& t1, const V& v1){ if (this->leftsize() < 1) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2){ if (this->leftsize() < 2) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3){ if (this->leftsize() < 3) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4){ if (this->leftsize() < 4) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5){ if (this->leftsize() < 5) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5,
                           const T& t6, const V& v6){ if (this->leftsize() < 6) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5)); baseclass_t::add(bspair_key_t<T,V>(t6,v6));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5,
                           const T& t6, const V& v6, const T& t7, const V& v7){ if (this->leftsize() < 7) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5)); baseclass_t::add(bspair_key_t<T,V>(t6,v6)); baseclass_t::add(bspair_key_t<T,V>(t7,v7));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5,
                           const T& t6, const V& v6, const T& t7, const V& v7, const T& t8, const V& v8){ if (this->leftsize() < 8) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5)); baseclass_t::add(bspair_key_t<T,V>(t6,v6)); baseclass_t::add(bspair_key_t<T,V>(t7,v7)); baseclass_t::add(bspair_key_t<T,V>(t8,v8));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5, 
                           const T& t6, const V& v6, const T& t7, const V& v7, const T& t8, const V& v8, const T& t9, const V& v9){ if (this->leftsize() < 9) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5));
    baseclass_t::add(bspair_key_t<T,V>(t6,v6)); baseclass_t::add(bspair_key_t<T,V>(t7,v7)); baseclass_t::add(bspair_key_t<T,V>(t8,v8)); baseclass_t::add(bspair_key_t<T,V>(t9,v9));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5, 
                           const T& t6, const V& v6, const T& t7, const V& v7, const T& t8, const V& v8, const T& t9, const V& v9, const T& t10, const V& v10){ if (this->leftsize() < 10) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5));
    baseclass_t::add(bspair_key_t<T,V>(t6,v6)); baseclass_t::add(bspair_key_t<T,V>(t7,v7)); baseclass_t::add(bspair_key_t<T,V>(t8,v8)); baseclass_t::add(bspair_key_t<T,V>(t9,v9)); baseclass_t::add(bspair_key_t<T,V>(t10,v10));
    return true; }
  bool            multiadd(const T& t1, const V& v1, const T& t2, const V& v2, const T& t3, const V& v3, const T& t4, const V& v4, const T& t5, const V& v5, 
                           const T& t6, const V& v6, const T& t7, const V& v7, const T& t8, const V& v8, const T& t9, const V& v9, const T& t10, const V& v10, 
                           const T& t11, const V& v11){ if (this->leftsize() < 11) return false; 
    baseclass_t::add(bspair_key_t<T,V>(t1,v1)); baseclass_t::add(bspair_key_t<T,V>(t2,v2)); baseclass_t::add(bspair_key_t<T,V>(t3,v3)); baseclass_t::add(bspair_key_t<T,V>(t4,v4)); baseclass_t::add(bspair_key_t<T,V>(t5,v5));
    baseclass_t::add(bspair_key_t<T,V>(t6,v6)); baseclass_t::add(bspair_key_t<T,V>(t7,v7)); baseclass_t::add(bspair_key_t<T,V>(t8,v8)); baseclass_t::add(bspair_key_t<T,V>(t9,v9)); baseclass_t::add(bspair_key_t<T,V>(t10,v10));
    baseclass_t::add(bspair_key_t<T,V>(t11,v11));
    return true; }
};

#endif // BSCARRAYOFPAIRS_H
