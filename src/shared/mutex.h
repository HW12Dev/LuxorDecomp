#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

class Mutex {
public:
  Mutex() {InitializeCriticalSection(&criticalSection);}
  ~Mutex() {DeleteCriticalSection(&criticalSection);}

  __forceinline void Lock() {EnterCriticalSection(&criticalSection);}
  __forceinline void Unlock() {LeaveCriticalSection(&criticalSection);}
  
private:
  RTL_CRITICAL_SECTION criticalSection;
};