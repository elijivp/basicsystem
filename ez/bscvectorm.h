#ifndef BSCVECTORM_H
#define BSCVECTORM_H


#include <stddef.h>
#include <memory.h>

template <typename T, size_t defSize, size_t addSize>	// T memcopyable, default constructor
class BSCVectorM
{
  size_t num, reserved;         // Current number of list objects
  T *list;    // Storage
  void	realloc(size_t	newblocks)
  {
    T*	newlist = new T[reserved + newblocks*addSize];
    memcpy(newlist, list, sizeof(T) * num);
    delete []list;
    list = newlist;
    reserved += (newblocks*addSize);
  }
public:
  /// Constructor, clear, size and array-operator
  BSCVectorM() : num(0), reserved(defSize) {	list = new T[defSize];	}
  ~BSCVectorM(){	delete []list;	}
public:
  void            clear() { num = 0; }
  size_t          size() const { return num; }
  bool            empty() const { return num == 0; }
  bool            full() const {	return false; }
  
  /// Add new list entry
  void            add(T const &elem) 
  {
    if ( num+1 >= reserved ) 
      realloc(1);
    list[num++] = elem; 
  }
  
  bool            resize(size_t  newnum)
  {
    if (newnum > reserved)
      realloc(((newnum - reserved) / addSize + 1));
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
  reference operator[](size_type i)               { return list[i]; }
  const_reference operator[](size_type i) const   { return list[i]; }
  
  // at() with range check
  reference at(size_type i) { return list[i]; }
  const_reference at(size_type i) const { return list[i]; }
  
  // front() and back()
  reference front() {     return list[0];    }
  const_reference front() const { return list[0]; }
  reference back() {  return list[num-1];  }
  const_reference back() const  {  return list[num-1];  }
};

#endif // BSCVECTORM_H
