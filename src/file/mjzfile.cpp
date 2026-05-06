#define FILE_INTERNAL
#include "mjzfile.h"

#include "logger.h"

#include <string.h>

#include <stddef.h>

#define STATIC_ASSERT(COND,MSG) typedef char static_assertion_##MSG[(COND)?1:-1]

//STATIC_ASSERT(offsetof(mjzFile, header) == 4, mjzheaderoffset);
//STATIC_ASSERT(offsetof(mjzFile, file) == 24, mjzfileoffset);
//STATIC_ASSERT(offsetof(mjzFile, filename) == 28, mjzfilenameoffset);

struct _MjzFileType_s {
  FILE* file;
  int offset;
  int fileEntriesOffset;
  mjzFile* sourceMjzFile;
};

// FUNCTION: FILE 0x10001B00
mjzFile::mjzFile()
{
  this->fileEntries = NULL;
  this->file = NULL;
  this->header.magic = '0ZJM';

  this->header.unknown1 = 0;
  this->header.entryCount = 0;
  this->header.checksum = 0;

  this->filename[0] = 0;
}

mjzFile::~mjzFile()
{
  if(file)
    fclose(file);
  
  if(fileEntries)
    delete fileEntries;
}

// FUNCTION: FILE 0x10002160
bool mjzFile::openArchive(const char *filename)
{
  if(!_openArchiveFile(filename, "rb"))
    return false;
  if(!_readHeader())
    return false;
  if(!_readEntries())
    return false;
  if(!_verifyChecksum())
    return false;
  if(!_createHashTable())
    return false;
  return true;
}

// FUNCTION: FILE 0x100020E0
bool mjzFile::_openArchiveFile(const char *filename, const char *mode)
{
  strncpy(this->filename, filename, sizeof(this->filename));
  this->filename[sizeof(this->filename)-1] = 0;
  FILE* file = fopen(this->filename, mode);
  this->file = file;
  if(file)
    return true;
  fprintf(stderr, "Failed to open archive file: %s\n", this->filename);
  return false;
}

// FUNCTION: FILE 0x100021C0
bool mjzFile::_readHeader()
{
  if(fread(&header, sizeof(mjzHeader), 1, this->file))
  {
    if(header.magic == '0ZJM')
    {
      return true;
    }
    else {
      fprintf(stderr, "File is not an *.mjz, archive: %s\n", this->filename);
      return 0;
    }
  }
  else {
    fprintf(stderr, "Failed to read header from archive: %s\n", this->filename);
  }
  return false;
}

// FUNCTION: FILE 0x10002230
bool mjzFile::_readEntries()
{
  fseek(file, 16, 0);

  mjzEntry_s* entries = new mjzEntry_s[header.entryCount];
  fileEntries = entries;
  memset(entries, 0, sizeof(mjzEntry_s) * header.entryCount);

  if(fread(fileEntries, sizeof(mjzEntry_s), header.entryCount, file) == header.entryCount)
    return true;
  fprintf(stdout, "Failed to read entry table from archive: %s\n", this->filename);
  return false;
}

// STUB: FILE 0x100025D0
int mjzFile::getFileId(const char *filename)
{
  char fileToFind[128];
  strncpy(fileToFind, filename, sizeof(fileToFind));
  fileToFind[sizeof(fileToFind)-1] = '\x00';

  for(int j = 0; j < sizeof(fileToFind); j++)
  {
    if(fileToFind[j] == '\\')
      fileToFind[j] = '/';
  }
  size_t findOffset = 0;
  if(fileToFind[0] == '/')
    findOffset++;

  for(int i = 0; i < header.entryCount; i++)
  {
    const mjzEntry_s& entry = fileEntries[i];

    if(stricmp(fileToFind + findOffset, entry.filename) == 0) {
      return i;
    }
  }
  return -1;
}


#define CHECKSUM_CONSTANT 0x174C5

// FUNCTION: FILE 0x100022C0
bool mjzFile::_verifyChecksum()
{
  int toCheck = 0;
  if(header.entryCount == 0)
    return toCheck % CHECKSUM_CONSTANT == header.checksum;

  for(int i = 0; i < header.entryCount; i++)
  {
    toCheck += this->fileEntries[i].fileSize;
  }
  return toCheck % CHECKSUM_CONSTANT == header.checksum;
}

// FUNCTION: FILE 0x10002300
bool mjzFile::_createHashTable()
{
  return true;
}

mjzFile::mjzFileTlsStorage::mjzFileTlsStorage()
{
  tlsIndex = -1;
  tlsIndex = TlsAlloc();
}

// 0x10001B50
mjzFile::mjzFileTlsStorage::~mjzFileTlsStorage() 
{
  if(tlsIndex != -1)
  {
    TlsFree(tlsIndex);
  }
}

struct mjzFileThreadInstance {
  FILE* file;
  int registerCount;
  int openFiles;
};

// FUNCTION: FILE 0x10001A20
mjzFileThreadInstance* mjzFile::registerThread()
{
  mjzFileThreadInstance* result;
  if(tlsStorage.tlsIndex == -1 || (result = (mjzFileThreadInstance*)TlsGetValue(tlsStorage.tlsIndex)) == 0)
  {
    result = new mjzFileThreadInstance();
    if(result)
    {
      result->file = fopen(filename, "rb");
      result->openFiles = 0;
      result->registerCount = 1;
      if(tlsStorage.tlsIndex != -1)
        return (mjzFileThreadInstance*)TlsSetValue(tlsStorage.tlsIndex, result);
    }
  }
  else {
    result->registerCount++;
  }
  return result;
}
// FUNCTION: FILE 0x10001A90
mjzFileThreadInstance* mjzFile::unregisterThread()
{
  if(tlsStorage.tlsIndex == -1)
    return nullptr;
  
  mjzFileThreadInstance* result = (mjzFileThreadInstance*)TlsGetValue(tlsStorage.tlsIndex);
  if(!result)
    return nullptr;

  result->registerCount--;
  return result;
}

// FUNCTION: FILE 0x10002730
_MjzFileType_s *mjzFile::open(const char *filename)
{
  _MjzFileType_s* file = new _MjzFileType_s();
  file->fileEntriesOffset = -1;
  file->offset = 0;
  if(tlsStorage.tlsIndex != -1)
  {
    mjzFileThreadInstance* threadInstance = (mjzFileThreadInstance*)TlsGetValue(tlsStorage.tlsIndex);

    if(!threadInstance)
    {
      delete file;
      return nullptr;
    }

    threadInstance->openFiles++;

    file->fileEntriesOffset = getFileId(filename);
    file->file = threadInstance->file;
    
    if(file->fileEntriesOffset == -1)
    {
      delete file;
      return nullptr;
    }

    fseek(file->file, fileEntries[file->fileEntriesOffset].fileOffset, FILE_BEGIN);
    file->offset = ftell(file->file);

    return file;
  }
  delete file;
  return nullptr;
}

// FUNCTION: FILE 0x10002830
size_t mjzFile::readBytes(void *buffer, size_t elementSize, size_t elementCount, _MjzFileType_s *file)
{
  if(file->fileEntriesOffset == -1)
    return 0;
  const mjzEntry_s& entry = fileEntries[file->fileEntriesOffset];
  if(entry.properties & 2 != 0)
    return 0;
  
  size_t fileEnd = entry.fileOffset + entry.fileSize;

  fseek(file->file, file->offset, FILE_BEGIN);

  size_t size = elementCount;
  if(elementSize == 1)
  {
    if(file->offset + elementCount >= fileEnd)
      size = fileEnd - file->offset;
  }
  size_t read = fread(buffer, elementSize, size, file->file);
  file->offset = ftell(file->file);
  return read;
}

// FUNCTION: FILE 0x10002930
int mjzFile::seek(_MjzFileType_s* file, int offset, int origin)
{
  if(file->fileEntriesOffset == -1)
    return -1;

  int newOffset = 0;

  const mjzEntry_s& entry = fileEntries[file->fileEntriesOffset];
  if(entry.properties & 2 == 0)
  {
    switch(origin)
    {
    case FILE_BEGIN:
      newOffset = fseek(file->file, offset + entry.fileOffset, FILE_BEGIN);
      break;
    case FILE_CURRENT:
      newOffset = fseek(file->file, offset, FILE_CURRENT);
      break;
    case FILE_END:
      newOffset = fseek(file->file, offset + entry.fileOffset + entry.fileSize, FILE_BEGIN);
      break;
    }
    file->offset = ftell(file->file);
    return newOffset;
  }

  return -1;
}

// FUNCTION: FILE 0x100028D0
int mjzFile::tell(_MjzFileType_s *file)
{
  if(file->fileEntriesOffset == -1 || (fileEntries[file->fileEntriesOffset].properties & 2) != 0)
    return -1;
  fseek(file->file, file->offset, 0);
  return ftell(file->file) - fileEntries[file->fileEntriesOffset].fileOffset;
}
