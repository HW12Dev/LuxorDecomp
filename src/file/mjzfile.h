#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <stdio.h>

#ifdef FILE_INTERNAL
#define FILE_API __declspec(dllexport)
#else
#define FILE_API __declspec(dllimport)
#endif

struct _MjzFileType_s;

struct mjzFileThreadInstance;

//should be size of 168 bytes

class mjzFile {
public:
  struct mjzHeader {
    int magic;
    int unknown1;
    int entryCount;
    int checksum; // sum of all file sizes % 0x174C5
  };
  struct mjzEntry_s {
    char filename[0x80];
    int properties; // 1 if folder
    int fileOffset;
    int fileSize;
    int fileSizeAgain;
  };
private:
  struct mjzFileTlsStorage {
    mjzFileTlsStorage();
    virtual ~mjzFileTlsStorage();
    DWORD tlsIndex;
  };
public:
  FILE_API mjzFile();
  FILE_API virtual ~mjzFile();

  bool openArchive(const char* filename);

  int getFileId(const char* filename);
  _MjzFileType_s* open(const char* filename);

  size_t readBytes(void* buffer, size_t elementSize, size_t elementCount, _MjzFileType_s* file);

  int getLength(_MjzFileType_s* file);
  int seek(_MjzFileType_s* file, int offset, int origin);
  int tell(_MjzFileType_s* file);

  // doesn't export
  mjzFileThreadInstance* registerThread();
  mjzFileThreadInstance* unregisterThread();

  //Returns true on success

  bool _openArchiveFile(const char* filename, const char* mode);
  bool _readHeader();
  bool _readEntries();
  bool _verifyChecksum();
  bool _createHashTable();

  mjzHeader header;
  mjzEntry_s* fileEntries;
  FILE* file;
  char filename[128];
  char unknown2[4];
  mjzFileTlsStorage tlsStorage;
};

#ifdef FILE_INTERNAL
struct LoadedArchiveEntry {
  mjzFile* file;
  LoadedArchiveEntry* next;
};
#endif
