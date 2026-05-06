#pragma once

#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

#include <new.h>

class MemoryMgr;

// GLOBAL: CORE 0x1000CCAC
extern PLATFORM_API MemoryMgr* g_MemoryPtr;

enum e_MemoryLocation {
  e_MemoryLocation_Heap = 0,
  e_MemoryLocation_Hunk = 1,

  e_MemoryLocation_FORCE_INT = 0xFFFFFFFF
};
enum e_MemoryBankType {
  e_MemoryBankType_Unknown = 0,
  e_MemoryBankType_Unknown1 = 1,

  e_MemoryBankType_FORCE_INT = 0xFFFFFFFF
};

struct MemoryBank_s {
  e_MemoryLocation banklocation;
  e_MemoryBankType banktype;
  char name[32];
  int unknown1;
  int unknown2;
  int unknown3;
  int unknown4;
  int unknown5;
  int unknown6;
  int unknown7;
  int unknown8;
  int unknown9;
  int unknown10;
  int unknown11;
  int unknown12;
  int unknown13;
};

struct UnknownMemoryMgrStruct {
  void *allocfunc;
  void *reallocfunc;
  void *freefunc;
  int unknown;
  int memsize;
  void *mem;
};

class PLATFORM_API MemoryMgr {
public:
  MemoryMgr();

  int initialize();

  int defineBank(e_MemoryLocation location, e_MemoryBankType type, const char* name, unsigned int);

  void* alloc(int bank, size_t size, const char* file, unsigned int line);
  int free(int bank, void* data);

private:
  int _heapFree(MemoryBank_s*, void*, unsigned int*);

public:
  int unknown1;
  int unknown2;
  int numberofbanks;
  MemoryBank_s banks[32]; // max number of banks is 32
  char unknown3[92];
  UnknownMemoryMgrStruct unknown4[2];
  char banksizespath[260];


  int pad[1000]; // just in case i don't have class size right
};

#ifdef INTELLISENSE
void* operator new(unsigned long long, void*) {}
#endif

#define MEMORYMGR_NEW(bank, type, file, line) new (g_MemoryPtr->alloc(bank, sizeof(type), file, line)) type
#define MEMORYMGR_NEW_ARR(bank, type, size, file, line) new (g_MemoryPtr->alloc(bank, sizeof(type) * (size), file, line)) type[size]

// see s_memoryBankData in luxor main.cpp
#define MEMORY_BANK_MAIN 0
#define MEMORY_BANK_IMAGE 1
#define MEMORY_BANK_GRAPHICS 2
#define MEMORY_BANK_SCENEGRAPH 3
#define MEMORY_BANK_GRAPHICSEVENTS 4
#define MEMORY_BANK_DX8COMMANDSTREAM 5
#define MEMORY_BANK_PARTICLESYSTEM 6
#define MEMORY_BANK_SOUND 7
#define MEMORY_BANK_MUSIC 8
#define MEMORY_BANK_UI 9
#define MEMORY_BANK_3DSOUND 10
#define MEMORY_BANK_GAME 11
#define MEMORY_BANK_PHYSICSENTITIES 12
#define MEMORY_BANK_PHYSICSCOLLISIONS 13
