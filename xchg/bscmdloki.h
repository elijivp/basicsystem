#ifndef BSCMDLOKI_H
#define BSCMDLOKI_H

#include "loki/typelist.h"

// Type these macroses into your class declaration
// it creates a method, which compare command'code with code in type
// if equals then generates overloaded method call or overloaded signal emit with command content
// return value is bool(codes equals or not)
#define BSDECL_TFIND_INCLASSH_COMPARE_OFUNC_N(methodname, overloadfuncname) \
                                          template <typename T> \
                                          bool methodname(unsigned int ncode, char* pcontent) \
                                          { \
                                            if (T::code == ncode) \
                                            { \
                                              T* content = (T*)pcontent; \
                                              overloadfuncname(*content); \
                                              return true; \
                                            } \
                                          return false; \
                                          }

#define BSDECL_TFIND_INCLASSH_COMPARE_OEMIT_N(methodname, overloademitname) \
                                          template <typename T> \
                                          bool methodname(unsigned int ncode, char* pcontent) \
                                          { \
                                            if (T::code == ncode) \
                                            { \
                                              T* content = (T*)pcontent; \
                                              emit overloademitname(*content); \
                                              return true; \
                                            } \
                                            return false; \
                                          }

#define BSDECL_TFIND_INCLASSH_COMPARE_OFUNC(overloadfuncname) BSDECL_TFIND_INCLASSH_COMPARE_OFUNC_N(BSCODEFIND, overloadfuncname) 
#define BSDECL_TFIND_INCLASSH_COMPARE_OEMIT(overloademitname) BSDECL_TFIND_INCLASSH_COMPARE_OEMIT_N(BSCODEFIND, overloademitname) 


// Type these macroses into your class source file
// it creates two global functions, who call comparsion method (up) for each type in typelist
#define BSDECL_TFIND_INGLOBCPP_LISTFIND_NN(classname, globfuncname, classmethodname) \
                                          template <typename TList> \
                                          bool globfuncname(classname* ptr, unsigned int ncode, char* pcontent) \
                                          {  \
                                            if (ptr->classmethodname<typename TList::Head>(ncode, pcontent) == false)   \
                                              return globfuncname<typename TList::Tail>(ptr, ncode, pcontent); \
                                            return true; \
                                          } \
                                          template <> \
                                          bool globfuncname< ::Loki::NullType>(classname*, unsigned int, char*){ return false; }

#define BSDECL_TFIND_INGLOBCPP_LISTFIND_N(classname, globfuncname) BSDECL_TFIND_INGLOBCPP_LISTFIND_NN(classname, globfuncname, BSCODEFIND)
#define BSDECL_TFIND_INGLOBCPP_LISTFIND(classname) BSDECL_TFIND_INGLOBCPP_LISTFIND_NN(classname, BSCODEFINDLIST, BSCODEFIND)


// Type these macroses into your class declaration for not use public access for comparsion method
#define BSDECL_TFIND_INCLASSH_NOPUBLIC_N(classname, globfuncname) \
                                          template <typename TList> \
                                          friend bool globfuncname(classname* ptr, unsigned int ncode, char* pcontent);

#define BSDECL_TFIND_INCLASSH_NOPUBLIC(classname) BSDECL_TFIND_INCLASSH_NOPUBLIC_N(classname, BSCODEFINDLIST)


#endif // BSCMDLOKI_H
