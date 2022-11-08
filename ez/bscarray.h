#ifndef BSCARRAY_H
#define BSCARRAY_H

#include <stddef.h>

template <typename T, size_t maxSize>
class BSCArray 
{
  size_t num;         // Current number of list objects
  T list[maxSize];    // Storage
public:
  /// Constructor, clear, size and array-operator
  BSCArray(): num(0) {}
  BSCArray(const BSCArray<T, maxSize>& cpy): num(cpy.num) { for (int i=0; i<num; i++) list[i] = cpy.list[i]; }
  void            clear() { num = 0; }
  size_t          size() const { return num; }
  size_t          leftsize() const { return maxSize - num; }
  bool            full() const { return num == maxSize; }
  bool            empty() const { return num == 0; }
  /// Add new list entry
  bool            add(T const &elem) 
  {
    if ( num < maxSize ) 
    { 
      list[num++] = elem; 
      return true; 
    }
    return false;
  }
  bool            resize(size_t  newnum)
  {
    if (newnum > maxSize)
      return false;
    num = newnum;
    return true;
  }
  
public:
  // type definitions
  typedef T              value_type;
  typedef T*             iterator;
  typedef const T*       const_iterator;
  typedef T&             reference;
  typedef const T&       const_reference;
  typedef size_t         size_type;
  //    typedef std::ptrdiff_t difference_type;
  
  // iterator support
  iterator        begin()       { return list; }
  const_iterator  begin() const { return list; }
  //    const_iterator cbegin() const { return list; }
  
  iterator        end()       { return list + num; }
  const_iterator  end() const { return list + num; }
  //    const_iterator cend() const { return list + num; }
public:
  // operator[]
  T&        operator[](size_type i)               { return list[i]; }
  const T&  operator[](size_type i) const   { return list[i]; }
  
  // at() with range check
  T&        at(size_type i) { return list[i]; }
  const T&  at(size_type i) const { return list[i]; }
  
  // front() and back()
  T&        front() {     return list[0];    }
  const T&  front() const { return list[0]; }
  T&        back() {  return list[num-1];  }
  const T&  back() const  {  return list[num-1];  }
  
  T*        asarr() { return list; }
  const T*  asarr() const { return list; }  
};

#endif // BSCARRAY_H
