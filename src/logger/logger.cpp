#define LOGGER_INTERNAL
#include "logger.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <stdio.h>
#ifndef _MT // fix for intellisense
#define _MT
#endif
#include <process.h>


#pragma comment(lib, "User32.lib")

// GLOBAL: LOGGER 0x10044940
RTL_CRITICAL_SECTION g_CriticalSection;

// GLOBAL: LOGGER 0x10044938
HANDLE g_ThreadHandle;

// GLOBAL: LOGGER 0x10044998
int dword_10044998;

// GLOBAL: LOGGER 0x10044934
unsigned int dword_10044934;

// GLOBAL: LOGGER 0x1004499C
HINSTANCE g_hInstance;

// GLOBAL: LOGGER 0x10004020
DWORD g_TlsIndex;

// FUNCTION: LOGGER 0x10001970
void udLogger_createWindow()
{
  HMODULE riched32 = LoadLibraryA("RICHED32.DLL");

}

// FUNCTION: LOGGER 0x10001730
unsigned int __stdcall udLogger_thread(void* ud)
{
  EnterCriticalSection(&g_CriticalSection);

  if(!dword_10044998) {
    dword_10044998 = 1; // not correct

  }

  LeaveCriticalSection(&g_CriticalSection);

  return 1;
}

// FUNCTION: LOGGER 0x10001800
void udLogger::start(const char *appName)
{
  EnterCriticalSection(&g_CriticalSection);

  if(!dword_10044998)
    g_ThreadHandle = (HANDLE)_beginthreadex(0, 0, udLogger_thread, 0, 0, &dword_10044934);

  LeaveCriticalSection(&g_CriticalSection);
}

// FUNCTION: LOGGER 0x10001880
void udLogger::terminate()
{
  EnterCriticalSection(&g_CriticalSection);
  if(dword_10044998)
  {
    // sub_1001B90(dword_10044998);
    LeaveCriticalSection(&g_CriticalSection);
    if(g_ThreadHandle && WaitForSingleObject(g_ThreadHandle, INFINITE) != WAIT_TIMEOUT)
    {
      dword_10044934 = 0;
      CloseHandle(g_ThreadHandle);
      g_ThreadHandle = 0;
    }
    EnterCriticalSection(&g_CriticalSection);
    //if(dword_10044998)
    //  sub_10001A50(dword_10044998);
    dword_10044998 = 0;
  }
  LeaveCriticalSection(&g_CriticalSection);
}

int udLogger::registerClient(const char *)
{
  return 0;
}

// FUNCTION: LOGGER 0x100016F0
bool udLogger::isVisible()
{
  EnterCriticalSection(&g_CriticalSection);

  LeaveCriticalSection(&g_CriticalSection);
  return false;
}

void udLogger::showWindow(bool) {}

// FUNCTION: LOGGER 0x100012D0
HINSTANCE udLogger::getInstance()
{
  return g_hInstance;
}

// FUNCTION: LOGGER 0x100013A0
void udLogger::log(int logLevel, const char *str, ...)
{
  va_list argList;
  va_start(argList, str);
  vprintf(str, argList);
  va_end(argList);
  /*va_list argList;
  va_start(argList, str);

  udLogger* logger = (udLogger*)TlsGetValue(g_TlsIndex);
  if(logger) {
    char buffer[4096];
    int len = _vsnprintf(buffer, sizeof(buffer) - 1, str, argList);
    if(len == -1) {
      buffer[sizeof(buffer) - 1] = 0;
    } else {
      buffer[len + 1] = 0;
    }
    logger->_processBuffer(logLevel, buffer);
  }

  va_end(argList);*/
}

// FUNCTION: LOGGER 0x10001410
void udLogger::_processBuffer(int logLevel, const char *str)
{
}

// FUNCTION: LOGGER 0x100012E0
BOOL __stdcall DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
  switch(fdwReason) {
    case DLL_PROCESS_ATTACH:
      g_hInstance = hinstDLL;
    break;
  }
  return TRUE;
}

// FUNCTION: LOGGER 0x10001280
void LogLastError()
{
  DWORD lastError = GetLastError();
  LPSTR message = NULL;
  FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER, NULL, lastError, LANG_USER_DEFAULT, (LPSTR)&message, 0, NULL);
  udLogger::log(LOGGER_WARNING, "%s\n", message);
  LocalFree(message);
}

// FUNCTION: LOGGER 0x10001230
void ReportLastError()
{
  DWORD lastError = GetLastError();
  LPSTR message = NULL;
  FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER, NULL, lastError, LANG_USER_DEFAULT, (LPSTR)&message, 0, NULL);
  MessageBoxA(0, message, "Error", MB_ICONASTERISK);
  LocalFree(message);
}
