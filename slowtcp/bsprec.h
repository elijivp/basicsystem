#ifndef BSPREC_H
#define BSPREC_H

#include <stdint.h>
#include "xchg/BSMemory.h"

struct PRec
{
  enum { MAXKEYS = 10, MAXSIZES = 3, MAXLIST = 10 };
  
  unsigned int    sizeof_base;
  BSMemory*       pmem;
  
  enum    PREC_MODE{  PM_NONE, PM_KEY, PM_SIZE, PM_FOR, PM_LIST };
  PREC_MODE   mode;
  
  enum    PREC_TYPE{  PT_uint8_t=1, PT_uint16_t=2, PT_uint32_t=4, PT_uint64_t=8 };  // !! type and size
  PREC_TYPE   unitype;
  
  enum    STOP_ROLE{  SR_NONE, SR_STOPALL, SR_STOPLINE  };
  STOP_ROLE   stoprole;

  union
  {
    struct
    {
      unsigned int    keyscount;
      struct
      {
        char        keysignature[64];
        PRec*       prec;
      } keymap[MAXKEYS];
      PRec*       elseprec;
      
    } modekey;
    
    struct 
    {
      unsigned int    mulsizes[MAXSIZES];
    } modesize;
    
    struct
    {
      PRec*           forrec;
    } moderec;
    
    struct
    {
      unsigned int    count;
      PRec*           preclist[MAXLIST];
    } modelist;
  }   deep;
  
  // argX*size + argXX*size*size + argXXX*size*size*size
  static PRec* createPRec_size(unsigned int sbase, BSMemory* mem, PREC_TYPE sizetype, unsigned int argX, unsigned int argXX, unsigned int argXXX, STOP_ROLE stop=SR_NONE);
  // for (i=0; i<size; i++) do  parse(forrec)
  static PRec* createPRec_for(unsigned int sbase, BSMemory* mem, PREC_TYPE fortype, PRec* forrec, STOP_ROLE stop=SR_NONE);
  // parse(rec1) .. parse(recN)
  static PRec* createPRec_list(unsigned int sbase, BSMemory* mem, PRec* rec1, PRec* rec2, PRec* rec3=NULL, PRec* rec4=NULL, PRec* rec5=NULL, PRec* rec6=NULL, PRec* rec7=NULL, PRec* rec8=NULL, PRec* rec9=NULL, PRec* rec10=NULL);
  // fixed size
  static PRec* createPRec_const(unsigned int sbase, BSMemory* mem);
  // fixed size eq (sbase + constCount*sizeofElement)
  static PRec* createPRec_const(unsigned int sbase, unsigned int constCount, unsigned int sizeofElement, BSMemory* mem);
  
#define PREC_DEFS_KEY(keytype) \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, PRec *elsekeyrec, STOP_ROLE stop=SR_NONE); \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, keytype key2, PRec* key2rec, PRec *elsekeyrec, STOP_ROLE stop=SR_NONE); \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, keytype key2, PRec* key2rec, keytype key3, PRec* key3rec, PRec* elsekeyrec, STOP_ROLE stop=SR_NONE); \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, keytype key2, PRec* key2rec, keytype key3, PRec* key3rec, \
                    keytype key4, PRec* key4rec, PRec* elsekeyrec, STOP_ROLE stop=SR_NONE); \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, keytype key2, PRec* key2rec, keytype key3, PRec* key3rec, \
                    keytype key4, PRec* key4rec, keytype key5, PRec* key5rec, PRec* elsekeyrec, STOP_ROLE stop=SR_NONE); \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, keytype key2, PRec* key2rec, keytype key3, PRec* key3rec, \
                    keytype key4, PRec* key4rec, keytype key5, PRec* key5rec, keytype key6, PRec* key6rec, PRec* elsekeyrec, STOP_ROLE stop=SR_NONE); \
                    static PRec* createPRec_key(unsigned int sbase, BSMemory *mem, keytype key, PRec* keyrec, keytype key2, PRec* key2rec, keytype key3, PRec* key3rec, \
                    keytype key4, PRec* key4rec, keytype key5, PRec* key5rec, keytype key6, PRec* key6rec, keytype key7, PRec* key7rec, PRec* elsekeyrec, STOP_ROLE stop=SR_NONE);
  PREC_DEFS_KEY(uint8_t)
  PREC_DEFS_KEY(uint16_t)
  PREC_DEFS_KEY(uint32_t)
  PREC_DEFS_KEY(uint64_t)
};


#endif // BSPREC_H
