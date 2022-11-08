#include "BSPrec.h"

// after removing safter

PRec* PRec::createPRec_size(unsigned int sbase, BSMemory* mem, PREC_TYPE sizetype, unsigned int argX, unsigned int argXX, unsigned int argXXX, STOP_ROLE stop)
{
  PRec*   result = new PRec;
  result->sizeof_base = sbase;
  result->mode = PRec::PM_SIZE;
  result->unitype = sizetype;
  result->stoprole = stop;
  result->deep.modesize.mulsizes[0] = argX;
  result->deep.modesize.mulsizes[1] = argXX;
  result->deep.modesize.mulsizes[2] = argXXX;
  result->pmem = mem;
  return result;
}

PRec* PRec::createPRec_for(unsigned int sbase, BSMemory* mem, PREC_TYPE fortype, PRec* forrec, STOP_ROLE stop)
{
  PRec*   result = new PRec;
  result->sizeof_base = sbase;
  result->mode = PRec::PM_FOR;
  result->unitype = fortype;
  result->stoprole = stop;
  result->deep.moderec.forrec = forrec;
  result->pmem = mem;
  return result;
}

PRec* PRec::createPRec_list(unsigned int sbase, BSMemory* mem, PRec* rec1, PRec* rec2, PRec* rec3, PRec* rec4, PRec* rec5, PRec* rec6, PRec* rec7, PRec* rec8, PRec* rec9, PRec* rec10)
{
  PRec*   result = new PRec;
  result->sizeof_base = sbase;
  result->mode = PRec::PM_LIST;
  result->stoprole = SR_NONE;
  PRec *tmparr[] = { rec1, rec2, rec3, rec4, rec5, rec6, rec7, rec8, rec9, rec10, NULL };
  for (result->deep.modelist.count = 0; tmparr[result->deep.modelist.count] != NULL && result->deep.modelist.count < MAXLIST; result->deep.modelist.count++)
    result->deep.modelist.preclist[result->deep.modelist.count] = tmparr[result->deep.modelist.count];
  result->pmem = mem;
  return result;
}

PRec* PRec::createPRec_const(unsigned int sbase, BSMemory* mem)
{
  PRec*   result = new PRec;
  result->sizeof_base = sbase;
  result->mode = PRec::PM_NONE;
  result->stoprole = SR_NONE;
  result->pmem = mem;
  return result;
}

PRec* PRec::createPRec_const(unsigned int sbase, unsigned int constCount, unsigned int sizeofElement, BSMemory* mem)
{
  return createPRec_const(sbase + constCount*sizeofElement, mem);
}

#define PREC_CREATE_KEY_IMPL(keytype) \
                                        PRec* createPRec_key_impl(unsigned int sbase, BSMemory* mem, unsigned int count, keytype keys[], PRec*    keyrecs[], PRec* elsekeyrec, PRec::STOP_ROLE stop) \
                                        { \
                                          PRec*   result = new PRec; \
                                          result->sizeof_base = sbase; \
                                          result->mode = PRec::PM_KEY; \
                                          result->unitype = PRec::PT_##keytype; \
                                          result->stoprole = stop; \
                                          result->deep.modekey.keyscount = count; \
                                          for (unsigned int i=0; i<count; i++) \
                                          { \
                                            memcpy(result->deep.modekey.keymap[i].keysignature, &keys[i], sizeof(keytype)); \
                                            result->deep.modekey.keymap[i].prec = keyrecs[i]; \
                                          } \
                                          result->deep.modekey.elseprec = elsekeyrec; \
                                          result->pmem = mem; \
                                          return result; \
                                        }
PREC_CREATE_KEY_IMPL(uint8_t)
PREC_CREATE_KEY_IMPL(uint16_t)
PREC_CREATE_KEY_IMPL(uint32_t)
PREC_CREATE_KEY_IMPL(uint64_t)


#define PREC_IMPLS_KEY(keytype) \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key }; \
    PRec*   precs[] = { keyrec }; \
    return createPRec_key_impl(sbase, mem, 1, keys, precs, elsekeyrec, stop); \
  } \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, keytype key2, PRec*    key2rec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key, key2 }; \
    PRec*   precs[] = { keyrec, key2rec }; \
    return createPRec_key_impl(sbase, mem, 2, keys, precs, elsekeyrec, stop); \
  } \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, keytype key2, PRec*    key2rec, keytype key3, PRec*    key3rec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key, key2, key3 }; \
    PRec*   precs[] = { keyrec, key2rec, key3rec }; \
    return createPRec_key_impl(sbase, mem, 3, keys, precs, elsekeyrec, stop); \
  } \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, keytype key2, PRec*    key2rec, keytype key3, PRec*    key3rec, keytype key4, PRec*    key4rec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key, key2, key3, key4 }; \
    PRec*   precs[] = { keyrec, key2rec, key3rec, key4rec }; \
    return createPRec_key_impl(sbase, mem, 4, keys, precs, elsekeyrec, stop); \
  } \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, keytype key2, PRec*    key2rec, keytype key3, PRec*    key3rec, keytype key4, PRec*    key4rec, keytype key5, PRec*    key5rec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key, key2, key3, key4, key5 }; \
    PRec*   precs[] = { keyrec, key2rec, key3rec, key4rec, key5rec }; \
    return createPRec_key_impl(sbase, mem, 5, keys, precs, elsekeyrec, stop); \
  } \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, keytype key2, PRec*    key2rec, keytype key3, PRec*    key3rec, keytype key4, PRec*    key4rec, keytype key5, PRec*    key5rec, keytype key6, PRec*    key6rec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key, key2, key3, key4, key5, key6 }; \
    PRec*   precs[] = { keyrec, key2rec, key3rec, key4rec, key5rec, key6rec }; \
    return createPRec_key_impl(sbase, mem, 6, keys, precs, elsekeyrec, stop); \
  } \
  PRec* PRec::createPRec_key(unsigned int sbase, BSMemory* mem, keytype key, PRec*    keyrec, keytype key2, PRec*    key2rec, keytype key3, PRec*    key3rec, keytype key4, PRec*    key4rec, keytype key5, PRec*    key5rec, keytype key6, PRec*    key6rec, keytype key7, PRec*    key7rec, PRec* elsekeyrec, STOP_ROLE stop) \
  { \
    keytype keys[] = { key, key2, key3, key4, key5, key6, key7 }; \
    PRec*   precs[] = { keyrec, key2rec, key3rec, key4rec, key5rec, key6rec, key7rec }; \
    return createPRec_key_impl(sbase, mem, 7, keys, precs, elsekeyrec, stop); \
  }


PREC_IMPLS_KEY(uint8_t)
PREC_IMPLS_KEY(uint16_t)
PREC_IMPLS_KEY(uint32_t)
PREC_IMPLS_KEY(uint64_t)
