#define FILE_INTERNAL
#include "file.h"
#include "mjzfile.h"

#include "logger.h"
#include "mutex.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct _MjzFileType_s {
  FILE* file;
  int offset;
  int fileEntriesOffset;
  mjzFile* sourceMjzFile;
};

namespace File {
// GLOBAL: FILE 0x100051D4
Mutex* s_fileMutex;

// reccmp causes issues if matching this
//// GLOBAL: FILE 0x100051E0
char s_localePath[260];

// GLOBAL: FILE 0x100051D8
bool s_excludeLocal;

// GLOBAL: FILE 0x100051D0
LoadedArchiveEntry* s_archives;
}

// FUNCTION: FILE 0x10001000
bool File::initialize(bool runningPackaged)
{
  shutdown();
  s_fileMutex = new Mutex();
  if(!s_fileMutex)
    return false;
  s_excludeLocal = runningPackaged;
  return true;
}

// FUNCTION: FILE 0x10001080
void File::shutdown()
{
  if(s_fileMutex)
  {
    s_fileMutex->Lock();
    // stuff here
    LoadedArchiveEntry* archive = s_archives;
    while(archive)
    {
      delete archive->file;
      LoadedArchiveEntry* next = archive->next;
      delete archive;
      archive = next;
    }
    s_archives = nullptr;
    s_fileMutex->Unlock();

    delete s_fileMutex;

    s_fileMutex = nullptr;
  }
}

// FUNCTION: FILE 0x10001100
int File::loadArchive(const char *path)
{
  s_fileMutex->Lock();

  LoadedArchiveEntry* entry = new LoadedArchiveEntry();
  mjzFile* file = new mjzFile();
  entry->file = file;
  if(file->openArchive(path))
  {
    entry->next = s_archives;
    s_archives = entry;
  }
  else {
    delete entry->file;
    delete entry;

    s_fileMutex->Unlock();
    return false;
  }

  s_fileMutex->Unlock();
  return true;
}

// FUNCTION: FILE 0x10001310
_MjzFileType_s *File::open(const char *filename, const char* mode)
{
  LOG_NO_COMPARE(0, "[File::open] filename: \"%s\" mode: %s\n", filename, mode);

  _MjzFileType_s* file = nullptr;
  char finalpath[MAX_PATH];

  _snprintf(finalpath, sizeof(finalpath), "%s/%s", &s_localePath, filename);
  

  if(*mode == 'w')
  {
    file = new _MjzFileType_s();
    file->fileEntriesOffset = -1;
    file->offset = 0;
    file->sourceMjzFile = nullptr;
    file->file = fopen(filename, mode);
    if(file->file) {
      LOG_NO_COMPARE(0, "[File::open] opened %s from disk (fallback)\n", filename);
      return file;
    }
    delete file;
    file = nullptr;
  }

  s_fileMutex->Lock();
  for(LoadedArchiveEntry* i = s_archives; i; i = i->next)
  {
    file = i->file->open(finalpath);
    if(file)
    {
      LOG_NO_COMPARE(0, "[File::open] opened %s from %s\n", finalpath, i->file->filename);
      file->sourceMjzFile = i->file;
      break;
    }
  }
  s_fileMutex->Unlock();

  if(file) {
    return file;
  }
  
  s_fileMutex->Lock();
  for(LoadedArchiveEntry* j = s_archives; j; j = j->next)
  {
    file = j->file->open(filename);
    if(file)
    {
      file->sourceMjzFile = j->file;
      break;
    }
  }
  s_fileMutex->Unlock();

  if(file) {
    return file;
  }

  file = new _MjzFileType_s();
  file->fileEntriesOffset = -1;
  file->offset = 0;
  file->sourceMjzFile = nullptr;
  file->file = fopen(filename, mode);
  if(file->file)
    return file;
  delete file;

  
  LOG_NO_COMPARE(LOGGER_ERROR, "Couldn't open file %s\n", filename);

  return nullptr;
}

// FUNCTION: FILE 0x100014A0
int File::close(_MjzFileType_s *file)
{
  if(file->sourceMjzFile && file->fileEntriesOffset != -1)
    return 0;// sub_100027D0 call here
  if(s_excludeLocal)
  {
    delete file;
    return -1;
  }
  else {
    int result = fclose(file->file);
    delete file;
    return result;
  }
}

size_t File::read(void *outBuffer, size_t elementSize, size_t elementCount, _MjzFileType_s *file)
{
  if(file->sourceMjzFile || file->fileEntriesOffset == -1)
  {
    if(s_excludeLocal)
      return -1;
    else
      return fread(outBuffer, elementSize, elementCount, file->file);
  }
  else {
    return file->sourceMjzFile->readBytes(outBuffer, elementSize, elementCount, file);
  }
}

size_t File::readBytes(void *buffer, size_t size, _MjzFileType_s *file)
{
  if(!file->sourceMjzFile || file->fileEntriesOffset == -1)
  {
    if(s_excludeLocal)
      return -1;
    return fread(buffer, 1, size, file->file);
  }
  else {
    size_t read = file->sourceMjzFile->readBytes(buffer, 1, size, file);
    return read;
  }
}

// FUNCTION: FILE 0x10001640
size_t File::write(const void *buffer, size_t a2, size_t a3, _MjzFileType_s *file)
{
  return fwrite(buffer, a2, a3, file->file);
}

// FUNCTION: FILE 0x10002A10
int mjzFile::getLength(_MjzFileType_s *file)
{
  if(file->fileEntriesOffset == -1)
    return -1;
  return fileEntries[file->fileEntriesOffset].fileSize;
}

// FUNCTION: FILE 0x10001650
int File::getLength(_MjzFileType_s *file)
{
  if(file->sourceMjzFile)
  {
    if(file->fileEntriesOffset != -1)
    {
      int length = file->sourceMjzFile->getLength(file);
      if(length > -1)
        return length;
    }
  }
  
  if(s_excludeLocal)
    return -1;
  
  fseek(file->file, 0, FILE_END);
  int length = ftell(file->file);
  fseek(file->file, 0, FILE_BEGIN);
  return length;
}

int File::tell(_MjzFileType_s *file)
{
  if(file->sourceMjzFile)
  {
    if(file->fileEntriesOffset != -1)
    {
      return file->sourceMjzFile->tell(file);
    }
  }
  if(!s_excludeLocal)
    return ftell(file->file);
  return -1;
}

// FUNCTION: FILE 0x100015F0
int File::seek(_MjzFileType_s *file, int newOffset, int origin)
{
  if(file->sourceMjzFile)
  {
    if(file->fileEntriesOffset != -1)
    {
      int result = file->sourceMjzFile->seek(file, newOffset, origin);
      if(result != -1)
        return result;
    }
  }
  if(!s_excludeLocal)
    return fseek(file->file, newOffset, origin);
  return -1;
}

// FUNCTION: FILE 0x10001260
void File::registerThread()
{
  s_fileMutex->Lock();
  for(LoadedArchiveEntry* i = s_archives; i; i = i->next)
  {
    i->file->registerThread();
  }
  s_fileMutex->Unlock();
}

// FUNCTION: FILE 0x100012A0
void File::unregisterThread()
{
  s_fileMutex->Lock();
  for(LoadedArchiveEntry* i = s_archives; i; i = i->next)
  {
    i->file->unregisterThread();
  }
  s_fileMutex->Unlock();
}

// GLOBAL: FILE 0x100052E3
bool g_SetLocalePathBool;

// FUNCTION: FILE 0x100012E0
void File::setLocalePath(const char *path)
{
  if(*path) 
  {
    strncpy(s_localePath, path, sizeof(s_localePath));
    g_SetLocalePathBool = false;
  }
}
