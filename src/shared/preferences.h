#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include "logger.h"
#include "object.h"

#include <string.h>
#include <stdio.h>


// 0x2004 bytes large
class Preferences : public Allocator<Preferences, MEMORY_BANK_MAIN> {
public:
  void init(const char* filename)
  {
    strncpy(file, filename, sizeof(file));
    file[sizeof(file)-1] = '\x00';

    FILE* f = fopen(file, "r");
    if(f) {
      fclose(f);
    } else {
      udLogger::log(LOGGER_WARNING, "Preferences File Missing: %s\n", file);
    }
  }
  int read(const char* category, const char* name, int defaultValue)
  {
    return (signed)GetPrivateProfileIntA(category, name, defaultValue, file);
  }
  const char* read(const char* category, const char* name, const char* defaultValue)
  {
    if(!GetPrivateProfileStringA(category, name, defaultValue, stringTemp, sizeof(stringTemp), file));
      return defaultValue;
    return stringTemp;
  }

  void write(const char* category, const char* name, int value)
  {
    sprintf(stringTemp, "%d", value);
    write(category, name, stringTemp);
  }
  void write(const char* category, const char* name, const char* value)
  {
    WritePrivateProfileStringA(category, name, value, file);
  }
private:
  char file[4096];
  char stringTemp[4096];
};