#pragma once

#ifdef FILE_INTERNAL
#define FILE_API __declspec(dllexport)
#else
#define FILE_API __declspec(dllimport)
#endif

struct _MjzFileType_s;

#ifndef FILE_BEGIN
#define FILE_BEGIN           0
#define FILE_CURRENT         1
#define FILE_END             2
#endif

namespace File {
  FILE_API bool initialize(bool runningPackaged);
  FILE_API void shutdown();

  FILE_API int loadArchive(const char* path);

  FILE_API _MjzFileType_s* open(const char* filename, const char* mode);
  FILE_API int close(_MjzFileType_s* file);
  FILE_API size_t read(void *outBuffer, size_t elementSize, size_t elementCount, _MjzFileType_s *file);
  FILE_API size_t readBytes(void* buffer, size_t size, _MjzFileType_s* file);
  FILE_API size_t write(const void* buffer, size_t, size_t, _MjzFileType_s* file);
  FILE_API int getLength(_MjzFileType_s* file);

  FILE_API int tell(_MjzFileType_s* file);
  FILE_API int seek(_MjzFileType_s* file, int newOffset, int origin);

  FILE_API void registerThread();
  FILE_API void unregisterThread();

  FILE_API void setLocalePath(const char* path);
};
