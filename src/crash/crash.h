#pragma once


#ifdef CRASH_INTERNAL
#define CRASH_API __declspec(dllexport)
#else
#define CRASH_API __declspec(dllimport)
#endif

CRASH_API bool InitCrashHandler(const char* a1, const char* a2);
