#pragma once

#include "object.h"
#include "strtypes.h"

namespace str {
  void ncpy(UTF32_t* outUTF32, const UTF8_t* inUTF8, size_t utf32len);
  void ncpy(UTF8_t* outUTF8, const UTF32_t* inUTF32, size_t utf8len);
  bool nicmp(const UTF32_t* str1, const UTF32_t* str2, size_t len);
  void UTF32ToUTF8(UTF32_t, UTF8_t*);
}

struct _MjzFileType_s;

struct _ProfileData_s {
  int profileid;
  UTF32_t profilename[32]; // utf32
};

struct _Profile_s {
  _ProfileData_s* profile;
  _Profile_s* next;
  _Profile_s* previous;
};

class gameProfiles : public Allocator<gameProfiles, MEMORY_BANK_GAME> {
public:
  gameProfiles();
protected:
  virtual _ProfileData_s* _createProfileData();
  virtual size_t _getProfileDataSize();
  virtual void _initializeProfile(_ProfileData_s* profile);

  static bool _testMagicNumber(_MjzFileType_s* file);

  void _readProfileList(_MjzFileType_s* file);
  void _writeProfileList(_MjzFileType_s* file);

  void _saveProfileList();

public:
  int initialize(const char* profileListPath);

  bool profileNameExists(const UTF32_t* name);

  int createProfile(const UTF32_t* name);

  int getCurrentProfile();
  int setCurrentProfile(int profileid);

  const char* getCurrentProfileName();
  const UTF32_t* getCurrentProfileNameUTF32();

protected:

  char profilelistpath[128];
  int profilecount;
  _Profile_s* profilelist;
  _Profile_s* profilelist_last;
  _Profile_s* currentprofile;
};