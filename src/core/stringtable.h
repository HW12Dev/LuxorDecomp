#pragma once

#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

class Parser;

class StringTable;
extern PLATFORM_API StringTable* g_stringTblPtr;

class PLATFORM_API StringTable {
public:
  StringTable();

  bool setLanguage(const char* language);

protected:
  void _parseStringTableEntry(Parser* parser);
  void _insertString(const char*, const unsigned char*);

  void _exportStringTable();
  const char* _stringTableFilename();
private:
  static char s_localePath[260]; // MAX_PATH
  static const char* sc_StringFileName;

  void* vftable;
  bool unknown;
  char unknownbuffer[128];
  char language[128];
};