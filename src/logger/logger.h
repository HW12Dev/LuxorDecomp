#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#ifdef LOGGER_INTERNAL
#define LOGGER_API __declspec(dllexport)
#else
#define LOGGER_API __declspec(dllimport)
#endif

LOGGER_API void LogLastError();
LOGGER_API void ReportLastError();

#define LOGGER_INFO 0
#define LOGGER_WARNING 1
#define LOGGER_ERROR 2

class LOGGER_API udLogger {
public:
  static void start(const char* appName);
  static void terminate();

  static int registerClient(const char*);

  static bool isVisible();
  static void showWindow(bool);

  static HINSTANCE getInstance();

  static void log(int logLevel, const char* str, ...);

private:
  void _processBuffer(int logLevel, const char* str);
};


#ifdef DECOMP_REMOVE_LOG_FOR_COMPARISON
#define LOG_NO_COMPARE if(0)udLogger::log
#else
#define LOG_NO_COMPARE udLogger::log
#endif
