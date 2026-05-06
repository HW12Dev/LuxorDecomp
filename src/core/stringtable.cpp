#define PLATFORM_INTERNAL
#include "stringtable.h"

#include "memorymanager.h"
#include "parser.h"

#include "logger.h"

#include "file.h"

#include <new>

#include <stdio.h>
#include <memory.h>

// GLOBAL: CORE 0x1000D6F8
char StringTable::s_localePath[260];
// GLOBAL: CORE 0x1000BBEC
const char* StringTable::sc_StringFileName = "strings.utf8";
// GLOBAL: CORE 0x1000D6F0
StringTable* g_stringTblPtr;

// FUNCTION: CORE 0x10003C50
StringTable::StringTable()
{

}

// FUNCTION: CORE 0x10003FE0
bool StringTable::setLanguage(const char* language)
{
  _snprintf(this->language, sizeof(this->language), language);
  this->language[sizeof(this->language) - 1] = 0;

  const char* stringTableName = _stringTableFilename();
  _MjzFileType_s* languageST = File::open(stringTableName, "rb");

  if(languageST)
  {
    unknown = true;
    size_t length = File::getLength(languageST) + 1;
    char* fileContents = (char*)g_MemoryPtr->alloc(0, length, "stringtable.cpp", 145);
    if(fileContents)
    {
      memset(fileContents, 0, length);
      if(File::read(fileContents, length - 1, 1, languageST) == 1)
      {
        fileContents[length - 1] = '\x00';
        File::close(languageST);

        Parser* parser = new (g_MemoryPtr->alloc(0, sizeof(parser), "stringtable.cpp", 162)) Parser(fileContents);
        if(parser)
        {
          while(parser->ParseLine())
            _parseStringTableEntry(parser);
          parser->~Parser();
          g_MemoryPtr->free(0, parser);
        }
      }
      else {
        udLogger::log(LOGGER_ERROR, "^CFF0000StringTable::setLanguage:^c ^CFF0000File I/O Error:^c %s\n", stringTableName);
      }
      g_MemoryPtr->free(0, fileContents);
    }
    else {
      udLogger::log(LOGGER_ERROR, "^CFF0000StringTable::setLanguage:^c ^CFF0000Memory Allocation Error^c %s\n", stringTableName);
    }
    return true;
  }
  else {
    udLogger::log(LOGGER_INFO, "^CFF0000StringTable::setLanguage: ^c File Not Found: \"^CFFFF00%s^c\"\n", stringTableName);
    return false;
  }
}

// FUNCTION: CORE 0x10004190
void StringTable::_parseStringTableEntry(Parser* parser)
{
  char* key = parser->GetString();
  if(key && parser->GetEqualsToken())
  {
    unsigned char* value = (unsigned char*)parser->GetString();
    if(value)
      _insertString(key, value);
  }
}

// FUNCTION: CORE 0x100041D0
void StringTable::_insertString(const char*, const unsigned char*)
{}

// FUNCTION: CORE 0x100044A0
void StringTable::_exportStringTable()
{
  
}

// GLOBAL: CORE 0x1000D670
char g_StringTableFilenameBuffer[128];
// GLOBAL: CORE 0x1000D6EF
bool g_StringTableFilenameSetZeroWhenCalled;

// FUNCTION: CORE 0x10003F70
const char* StringTable::_stringTableFilename()
{
  if(s_localePath[0])
  {
    _snprintf(g_StringTableFilenameBuffer, sizeof(g_StringTableFilenameBuffer), "%s/%s", s_localePath, sc_StringFileName);
  }
  else {
    _snprintf(g_StringTableFilenameBuffer, sizeof(g_StringTableFilenameBuffer), "%s", sc_StringFileName);
  }
  g_StringTableFilenameSetZeroWhenCalled = 0;
  return g_StringTableFilenameBuffer;
}