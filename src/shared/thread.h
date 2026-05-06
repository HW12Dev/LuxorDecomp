#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "object.h"

// for intellisense
#ifndef _MT
#define _MT
#endif

#include <process.h>

class Thread : public Allocator<Thread, MEMORY_BANK_MAIN> {
public:
  ~Thread()
  {
    
  }

  void start(unsigned int(__stdcall*proc)(void*), void* data)
  {
    threadhandle = _beginthreadex(nullptr, 0, proc, data, 0, &thrdaddr);
  }

  // doesn't exist in engine, added to have an accessor
  unsigned long getThreadHandle() {return threadhandle;}

  bool isThreadCompleted()
  {
    return WaitForSingleObject((HANDLE)getThreadHandle(), 0) != WAIT_TIMEOUT;
  }

  void cleanup()
  {
    thrdaddr = 0;
    CloseHandle((HANDLE)getThreadHandle());
    threadhandle = 0;
  }

private:
  unsigned int thrdaddr;
  unsigned long threadhandle;
};