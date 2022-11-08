#include "somemaths.h"

#include "xchg/BSMemory.h"
#include "ez/BSBufler.h"

static float array_maarray[1000];
static BSMemory1BufNoSync buf_mabuf((char*)array_maarray);

SomeMaths::SomeMaths(QObject *parent) : QObject(parent)
{
  this->setUserData(1, new BSUOD_MEM(&buf_mabuf));
}

void SomeMaths::dataReady()
{
  BSUOD_MEM* bsuod = (BSUOD_MEM*)sender()->userData(1);
  char* buffer;
  bsuod->pmem->outerGetMemory(buffer);
  BSBufler  bl(buffer);
  for (int i=0; i<1000; i++)
    array_maarray[i] = bl.get_float32()/2.0f;
  bsuod->pmem->outerReleaseMemory();
  emit st_calculated();
}
