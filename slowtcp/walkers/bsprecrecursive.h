#ifndef BSPRECRECURSIVE_H
#define BSPRECRECURSIVE_H

#include "../BSPrec.h"

enum PRPPRECWHERE { PRP_SBASE, PRP_KEY, PRP_UNITYPE, PRP_CONTENT };

template <class T>
bool PRecRecursive(T& OPERATE, const PRec *prec)
{
  unsigned int  lastoffset = 0;
  int           interrupt = PRec::SR_NONE;
  return PRecRecursiveProcess(OPERATE, prec, NULL, lastoffset, interrupt);
}

template <class T>
bool PRecRecursiveProcess(T& OPERATE, const PRec *prec, char* buffer, unsigned int& lastoffset, int& interrupt)
{
  bool operate_failure = false;
  unsigned int offset = 0;
  if (prec->pmem)
    prec->pmem->innerGetMemory(buffer);
  else
    offset = lastoffset;
  
  if (prec->sizeof_base)
  {
    operate_failure = OPERATE(buffer + offset, prec->sizeof_base, prec, PRP_SBASE);
    offset += prec->sizeof_base;
  }
  if (!operate_failure)
  {
    if (prec->mode == PRec::PM_NONE)
    {
#define _PRECWALK_CHECKTYPE(type) prec->unitype == PRec::PT_##type? *(type*)(buffer + offset)
    }
    else if (prec->mode == PRec::PM_KEY)
    {
      operate_failure = OPERATE(buffer + offset, (unsigned int)prec->unitype, prec, PRP_KEY);
      const void* key = (const void*)(buffer + offset);
      offset += prec->unitype;
      if (!operate_failure)
      {
        int foundidx = -1;
        for (unsigned int i=0; i<prec->deep.modekey.keyscount; i++)
          if (memcmp(key, (const void*)prec->deep.modekey.keymap[i].keysignature, prec->unitype) == 0)
          {
            operate_failure = PRecRecursiveProcess(OPERATE, prec->deep.modekey.keymap[i].prec, buffer, offset, interrupt);
            foundidx = i;
            break;
          }
        if (!operate_failure && foundidx == -1 && prec->deep.modekey.elseprec)
          operate_failure = PRecRecursiveProcess(OPERATE, prec->deep.modekey.elseprec, buffer, offset, interrupt);
        if (!operate_failure && prec->stoprole != PRec::SR_NONE && foundidx == 0 && interrupt != PRec::SR_STOPALL)
          interrupt = prec->stoprole;
      }
    }
    else if (prec->mode == PRec::PM_SIZE || prec->mode == PRec::PM_FOR)
    {
      operate_failure = OPERATE(buffer + offset, (unsigned int)prec->unitype, prec, PRP_UNITYPE);
      if (!operate_failure)
      {
        unsigned long unicount = _PRECWALK_CHECKTYPE(uint8_t) : _PRECWALK_CHECKTYPE(uint16_t) : _PRECWALK_CHECKTYPE(uint64_t) : _PRECWALK_CHECKTYPE(uint32_t) : 0;
        offset += prec->unitype;  // type enum = size
        
        if (unicount == 0)
        {
          if (prec->stoprole != PRec::SR_NONE) interrupt = prec->stoprole;
        }
        else
        {
          if (prec->mode == PRec::PM_SIZE)
          {
            unsigned int total=0;
            unsigned int multiple = unicount;
            for (unsigned int i=0; i<PRec::MAXSIZES; i++)
            {
              total += multiple * prec->deep.modesize.mulsizes[i];
              multiple *= unicount;
            }
            operate_failure = OPERATE(buffer + offset, total, prec, PRP_CONTENT);
            offset += total;
          }
          else if (prec->mode == PRec::PM_FOR)
          {
            for (unsigned int i=0; i<unicount && !operate_failure; i++)
            {
              operate_failure = PRecRecursiveProcess(OPERATE, prec->deep.moderec.forrec, buffer, offset, interrupt);
              if (interrupt == PRec::SR_STOPALL)   break;
              if (interrupt == PRec::SR_STOPLINE){ interrupt = PRec::SR_NONE;  break; }
            }
          }
        }
      }
    }
    else if (prec->mode == PRec::PM_LIST)
    {
      for (unsigned int i=0; i<prec->deep.modelist.count && !operate_failure; i++)
      {
        operate_failure = PRecRecursiveProcess(OPERATE, prec->deep.modelist.preclist[i], buffer, offset, interrupt);
        if (interrupt == PRec::SR_STOPALL)   break;
        if (interrupt == PRec::SR_STOPLINE){ interrupt = PRec::SR_NONE;  break; }
      }
    }
  }
  
  if (operate_failure)
    offset = 0;
  if (prec->pmem)
    prec->pmem->innerToOuter(offset);
  else
    lastoffset = offset;
  return operate_failure;
}


#endif // BSPRECRECURSIVE_H
