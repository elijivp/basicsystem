#ifndef BSPAIRS_H_
#define BSPAIRS_H_

template <class K, class V>
struct bspair_key_t
{
  K     key;
  V     value;
  typedef K         key_type_t;
  typedef V         value_type_t;
  bspair_key_t(){}
  bspair_key_t(const K& _key, const V& _value): key(_key), value(_value){}
};
template <class K, class V>
bool  operator==(const bspair_key_t<K, V>& pair1, const bspair_key_t<K, V>& pair2){  return pair1.key == pair2.key; }
template <class K, class V>
bool  operator!=(const bspair_key_t<K, V>& pair1, const bspair_key_t<K, V>& pair2){  return pair1.key != pair2.key; }
template <class K, class V>
bool  operator==(const bspair_key_t<K, V>& pair, const K& key){  return pair.key == key;  }
template <class K, class V>
bool  operator!=(const bspair_key_t<K, V>& pair, const K& key){  return pair.key != key;  }


template <class FST, class SND>
struct bspair_std_t
{
  FST   first;
  SND   second;
  typedef FST         first_type_t;
  typedef SND         second_type_t;
  bspair_std_t(){}
  bspair_std_t(const FST& _first, const SND& _second): first(_first), second(_second){}
};
template <class FST, class SND>
bool  operator==(const bspair_std_t<FST, SND>& pair1, const bspair_std_t<FST, SND>& pair2){  return pair1.first == pair2.first && pair1.second == pair2.second; }
template <class FST, class SND>
bool  operator!=(const bspair_std_t<FST, SND>& pair1, const bspair_std_t<FST, SND>& pair2){  return pair1.first != pair2.first || pair1.second != pair2.second; }

template <class X, class Y>
struct bspair_xy_t
{
  X     x;
  Y     y;
  bspair_xy_t(){}
  bspair_xy_t(const X& _x, const Y& _y): x(_x), y(_y){}
};
template <class X, class Y>
bool  operator==(const bspair_xy_t<X, Y>& pair1, const bspair_xy_t<X, Y>& pair2){  return pair1.x == pair2.x && pair1.y == pair2.y; }
template <class X, class Y>
bool  operator!=(const bspair_xy_t<X, Y>& pair1, const bspair_xy_t<X, Y>& pair2){  return pair1.x != pair2.x || pair1.y != pair2.y; }


template <class PR, class SN>
struct bspair_ord_t
{
  PR    primary;
  SN    secondary;
  typedef PR    primary_type_t;
  typedef SN    secondary_type_t;
  bspair_ord_t(){}
  bspair_ord_t(const PR& _primary, const SN& _secondary): primary(_primary), secondary(_secondary){}
};
template <class PR, class SN>
bool  operator==(const bspair_ord_t<PR, SN>& pair1, const bspair_ord_t<PR, SN>& pair2){  return pair1.primary == pair2.primary; }
template <class PR, class SN>
bool  operator!=(const bspair_ord_t<PR, SN>& pair1, const bspair_ord_t<PR, SN>& pair2){  return pair1.primary != pair2.primary; }
template <class PR, class SN>
bool  operator==(const bspair_ord_t<PR, SN>& pair, const PR& primary){  return pair.primary == primary;  }
template <class PR, class SN>
bool  operator!=(const bspair_ord_t<PR, SN>& pair, const PR& primary){  return pair.primary != primary;  }

#endif
