#pragma once

#include "decomphelpers.h"

#include "memorymanager.h"

// engine has strange behaviours where vtable[0] of most objects leads to a destructor that also frees memory
template<typename T, int bank>
class Allocator {
public:
  virtual void destroy(bool freeMem)
  {
    ((T*)this)->~T();
    if(freeMem)
      g_MemoryPtr->free(bank, this);
  }

  static void s_destroy(void* ptr, bool freeMem)
  {
    ((T*)ptr)->~T();
    if(freeMem)
      g_MemoryPtr->free(bank, ptr);
  }
};

#define ALLOCATOR_CHILD(type, bank) \
public:\
  virtual void destroy(bool freeMem) OVERRIDE \
  { \
    ((type*)this)->~type(); \
    if(freeMem) \
      g_MemoryPtr->free(bank, this); \
  }