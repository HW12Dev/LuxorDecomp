#pragma once

#include "decomphelpers.h"

#include "memorymanager.h"

namespace object_utils {

  template<typename T>
  FORCEINLINE static void s_destroy(T* ptr, bool freeMem)
  {
    ((T*)ptr)->~T();
    if(freeMem)
      g_MemoryPtr->free(T::ALLOCATION_SOURCE, ptr);
  }

  template<typename T>
  FORCEINLINE static void s_destroy(T* ptr, bool freeMem, int bank)
  {
    ((T*)ptr)->~T();
    if(freeMem)
      g_MemoryPtr->free(bank, ptr);
  }
}

#define OBJECT_DESTROY(obj, freemem) object_utils::s_destroy(obj, freemem)
//#define OBJECT_DESTROY(obj, freemem) delete obj

template<typename T, int bank>
class Allocator {
public:
  enum {ALLOCATION_SOURCE = bank};

  virtual ~Allocator() DEFAULT;

  /*
  void operator delete(void* p)
  {
    g_MemoryPtr->free(ALLOCATION_SOURCE, p);
  }
  */
};

#define ALLOCATOR_CHILD(type, bank)
/*
#define ALLOCATOR_CHILD(type, bank) \
public:\
  virtual void destroy(bool freeMem) OVERRIDE \
  { \
    ((type*)this)->~type(); \
    if(freeMem) \
      g_MemoryPtr->free(bank, this); \
  }
*/
