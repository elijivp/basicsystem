#ifndef BSMWPAIR_H
#define BSMWPAIR_H

#include "BSMemory.h"
#include "waker/BSWaker.h"

struct BSMWpair
{
  BSMemory*   pMemory;
  BSWaker*    pWaker;
  BSMWpair(BSMemory* pmem, BSWaker* pwk): pMemory(pmem), pWaker(pwk){}
  BSMWpair(const BSMWpair& mwp): pMemory(mwp.pMemory), pWaker(mwp.pWaker){}
};

#endif // BSMWPAIR_H
