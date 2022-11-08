#include "bspagestorage.h"
#include <memory.h>

BSPageStorage::BSPageStorage(unsigned long fpsize, unsigned long lpsize, unsigned int totalpages, unsigned int lpdeploy): pagescount(totalpages), lpsize_l(lpsize), autodeploy(lpdeploy)
{
  orderids = new unsigned int[pagescount];
  memset(orderids, 0, pagescount*sizeof(unsigned int));
  
  orderidrelease = 0;
  
  pages = new bspage_t[pagescount];
  memset(pages, 0, pagescount*sizeof(bspage_t));
  
  pages[0].datamax = fpsize;
  pages[0].buffer = new char[fpsize];
  
  for (unsigned int i=1; i<pagescount; i++)
  {
    pages[i].datamax = lpsize;
    if (i < lpdeploy + 1)
      pages[i].buffer = new char[lpsize_l];
  }
  
  release_idx = -1;
  
  aquire_idx = 0;
  orderids[aquire_idx] = 1;
}

BSPageStorage::~BSPageStorage()
{
  if (pages)
  {
    for (unsigned int i=0; i < pagescount; i++)
      if (pages[i].buffer)
        delete []pages[i].buffer;
    delete []pages;
  }
  if (orderids)
    delete []orderids;
}

void  BSPageStorage::releaseOverLP()
{
  int adeq = 0;
  for (unsigned int i=0; i< 1 + autodeploy; i++)
    if (orderids[i] == 0)
      adeq++;
  
  if (adeq)
  {
    for (unsigned int i=1 + autodeploy; i < pagescount; i++)
      if (orderids[i] == 0 && pages[i].buffer != NULL)
      {
        delete []pages[i].buffer;
        pages[i].buffer = 0;
      }
  }
}
bool  BSPageStorage::findPageForAquire()
{
  for (unsigned int i=0; i<pagescount; i++)
    if (orderids[i] == 0)
    {
      if (pages[i].buffer == NULL)
      {
        pages[i].dataused = 0;
        pages[i].buffer = new char[lpsize_l];
      }
      orderids[i] = orderids[aquire_idx] + 1;
      if (orderidrelease == 0)
        orderidrelease = orderids[i];
      
      aquire_idx = i;
      return true;
    }
  return false;
}

bool  BSPageStorage::pushData(const char* data, unsigned long dsize)
{ 
  //  if (orderids[aquire_idx] && orderids[aquire_idx] - orderidrelease >= pagescount)
  //  return false;
  if (orderidrelease == 0)
    orderidrelease = orderids[aquire_idx];
  
  while (true)
  {
    unsigned long freespace = pages[aquire_idx].datamax - pages[aquire_idx].dataused;
    bool  enoughtspace = freespace > dsize;
    
    memcpy(pages[aquire_idx].buffer + pages[aquire_idx].dataused, data, enoughtspace? dsize : freespace);
    pages[aquire_idx].dataused += enoughtspace? dsize : freespace;
    if (enoughtspace)
      break;
    
    dsize -= freespace;
    data += freespace;
    
    bool  gofornext = findPageForAquire();
    if (dsize == 0)
      break;
    
    if (!gofornext)
      return false;
  }
  return true;
}

bspage_t*  BSPageStorage::popPage()
{ 
  if (release_idx != -1)
  {
    orderids[release_idx] = 0;
    pages[release_idx].dataused = 0;  
    release_idx = -1;
  }
  
  if (orderidrelease == 0)
    return NULL;
  
  if (orderids[aquire_idx] - orderidrelease >= pagescount)
    findPageForAquire();
  
  bspage_t* result = NULL;
  for (unsigned int i=0; i<pagescount; i++)
  {
    if (orderids[i] == orderidrelease)
    {
      if (aquire_idx == i)
      {
        if (isempty(pages[i]))
          break;
        
        findPageForAquire();
        orderidrelease = 0;
      }
      else
        orderidrelease++;
      
      result = &pages[i];
      release_idx = i;
      break;
    }
  }
  return result;
}

void  BSPageStorage::clearPages()
{
  orderidrelease = 0;
  aquire_idx = 0;
  for (unsigned int i=0; i<pagescount; i++)
  {
    pages[i].dataused = 0;
    orderids[i] = 0;
  }
  release_idx = -1;
}
bool  BSPageStorage::hasQueuedPages() const
{
  return orderids[aquire_idx] != orderidrelease;
}
bool  BSPageStorage::hasAnyData() const
{
  if (orderids[aquire_idx] != orderidrelease)
    return true;
  return !isempty(pages[aquire_idx]);
}
