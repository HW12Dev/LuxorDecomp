#define PLATFORM_INTERNAL
#include "memorymanager.h"

#include <stdlib.h>

// not reimplementing memory allocation logic

// GLOBAL: CORE 0x1000CCAC
PLATFORM_API MemoryMgr* g_MemoryPtr;

// STUB: CORE 0x100017A0
MemoryMgr::MemoryMgr()
{
  g_MemoryPtr = this;
}

int MemoryMgr::initialize()
{
  return 0;
}

int MemoryMgr::defineBank(e_MemoryLocation location, e_MemoryBankType type, const char *name, unsigned int)
{
  return 0;
}

// STUB: CORE 0x10001D40
void* MemoryMgr::alloc(int a1, size_t size, const char *file, unsigned int line)
{
  return ::malloc(size);
}

// STUB: CORE 0x10001FA0
int MemoryMgr::free(int a1, void *data)
{
  ::free(data);
  return 0;
}

int MemoryMgr::_heapFree(MemoryBank_s*, void*, unsigned int*)
{
  return 0;
}
