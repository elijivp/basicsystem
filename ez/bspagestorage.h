#ifndef BSPAGESTORAGE_H
#define BSPAGESTORAGE_H


// page-oriented memory delivery
// external locking of switch-pages mechanism

struct bspage_t
{
  unsigned long   dataused;
  unsigned long   datamax;
  char*           buffer;
};

inline bool isempty(const bspage_t& page){ return page.dataused == 0; }
inline bool hasspace(const bspage_t& page){ return page.dataused < page.datamax; }
inline bool isfull(const bspage_t& page){ return page.dataused >= page.datamax; }

// Attention: working mechanism is based on disabling page for aquire, while NEXT popPage function will not call
class BSPageStorage
{
private:
  bspage_t*     pages;
  unsigned int  pagescount;
  unsigned int  lpsize_l;
  unsigned int  autodeploy;
private:
  unsigned int* orderids;
private:
  unsigned int  orderidrelease;
  unsigned int  aquire_idx;
  int           release_idx;
  friend void   printStorage(const BSPageStorage& ps, const char*);
  bool          findPageForAquire();
public:
  BSPageStorage(unsigned long fpsize, unsigned long lpsize, unsigned int totalpages, unsigned int lpdeploy=2);
  ~BSPageStorage();
  void          releaseOverLP();
public:
  // 2 principal functions oriented for external mutex/ locking
  // pushData fills page and finds next for themself if page is full
  bool          pushData(const char* data, unsigned long dsize);
  
  // popPage returns non-aquired page and finds next for aquire if need
  bspage_t*       popPage();
  
  void          clearPages();
public:
  bool          hasQueuedPages() const;
  bool          hasAnyData() const;
};

#endif // BSPAGESTORAGE_H
