#ifndef BSMULTINAMEDLOCKER_H
#define BSMULTINAMEDLOCKER_H

#ifndef BSMULTINAMEDKEY
#define BSMULTINAMEDKEY 64
#endif

#include <string.h>

template <class T, class LOCK, int maplimit=10>
class BSLockHolder
{
public:
  typedef struct
  {
    const char* pcszName;
    LOCK  mtx;
    unsigned int  ctrmax;
    T value;
  } reference_type;

protected:
  reference_type  arrT[maplimit];
  char            arrN[maplimit][BSMULTINAMEDKEY];
  LOCK            globalLock; 
public:
  BSLockHolder() { for (int i=0; i<maplimit; i++){ arrN[i][0] = 0; }  }
  reference_type* aquire(const char* name)
  {
    globalLock.lock();
    int i=0, free=-1;
    for (; i<maplimit; i++)
    {
      if (strcmp(name, arrN[i]) == 0)
        break;
      else if (free == -1 && arrN[i][0] == 0)
        free = i;
    }
    
    reference_type* result = NULL;
    if (i == maplimit)
    {
      if (free != -1)
      {
        strcpy(arrN[free], name);
        // no local lock, not need
        arrT[free].ctrmax = 0;
        arrT[free].pcszName = arrN[free];
        result = &arrT[free];
      }
    }
    else
    {
      arrT[i].mtx.lock();
      arrT[i].ctrmax++;
      arrT[i].mtx.unlock();
      result = &arrT[i];
    }
    globalLock.unlock();
    
    return result;
  }
};

#endif // BSMULTINAMEDLOCKER_H
