#ifndef BSQCMDREG_H
#define BSQCMDREG_H

#include "loki/Typelist.h"
#include <typeinfo>
#include <QMetaType>
#include <cxxabi.h>

inline const char* demangle(const char* name)
{
  char    buf[1024];
  size_t size=1024;
  int status;
  char* res = abi::__cxa_demangle(name, buf, &size, &status);
  return res;
}

// DEFS for commands' registration. Use BSDECL_REGISTER_TYPELIST<your list>();
template <typename T>
void BSDECL_REGISTER_TYPE()
{ 
#ifndef NDEBUG
  qDebug("%s registered",(const char*)(demangle(typeid(T).name())));
#endif
  qRegisterMetaType<T>(demangle(typeid(T).name()));
}
//void BSDECL_REGISTER_TYPE(){ qDebug("%s registered",(const char*)(typeid(T).type_info name()))); qRegisterMetaType<T>(typeid(T).name()); }

template <typename TList>
void BSDECL_REGISTER_TYPELIST(){  BSDECL_REGISTER_TYPE< typename TList::Head>(); BSDECL_REGISTER_TYPELIST< typename TList::Tail>(); }

template <>
void BSDECL_REGISTER_TYPELIST< ::Loki::NullType>(){ }


#endif // BSQCMDREG_H
