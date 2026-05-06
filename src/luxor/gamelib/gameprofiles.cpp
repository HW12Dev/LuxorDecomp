#include "gameprofiles.h"

#include "platform.h"
#include "file.h"

#include <string.h>

static const uint32 RequiredMagic = 0xFEDCBA09;

// FUNCTION: LUXOR 0x00417AB0
gameProfiles::gameProfiles()
{
  profilecount = 0;
  profilelist = nullptr;
  profilelist_last = nullptr;
  currentprofile = nullptr;
  profilelistpath[0] = '\x00';
}

// FUNCTION: LUXOR 0x00418560
_ProfileData_s *gameProfiles::_createProfileData()
{
  return MEMORYMGR_NEW(MEMORY_BANK_GAME, _ProfileData_s, "gameprofiles.cpp", 532)();
}

// FUNCTION: LUXOR 0x00418580
size_t gameProfiles::_getProfileDataSize()
{
  return sizeof(_ProfileData_s);
}

// FUNCTION: LUXOR 0x00418590
void gameProfiles::_initializeProfile(_ProfileData_s* profile)
{
  memset(profile, 0, sizeof(_ProfileData_s));
}

// FUNCTION: LUXOR 0x00417BF0
bool gameProfiles::_testMagicNumber(_MjzFileType_s* file)
{
  uint32 readMagic = 0;
  if(File::read(&readMagic, sizeof(RequiredMagic), 1, file) != 1)
    return false;
  if(readMagic == RequiredMagic)
    return true;
  File::seek(file, 0, FILE_BEGIN);
  return false;
}

// FUNCTION: LUXOR 0x00417C80
void gameProfiles::_readProfileList(_MjzFileType_s* file)
{
  profilecount = 0;
  while(true)
  {
    _Profile_s* container = MEMORYMGR_NEW(MEMORY_BANK_GAME, _Profile_s, "gameprofiles.cpp", 155);
    if(!container)
      return;
    container->profile = nullptr;
    container->next = nullptr;
    container->previous = nullptr;
    _ProfileData_s* newprofile = _createProfileData();
    container->profile = newprofile;
    if(!newprofile)
    {
      g_MemoryPtr->free(MEMORY_BANK_GAME, container);
      return;
    }
    if(File::read(newprofile, _getProfileDataSize(), 1, file) != 1)
    {
      g_MemoryPtr->free(MEMORY_BANK_GAME, container->profile);
      g_MemoryPtr->free(MEMORY_BANK_GAME, container);
      return;
    }

    container->previous = profilelist_last;
    if(profilelist_last)
    {
      profilelist_last->next = container;
    }
    profilelist_last = container;

    if(!profilelist)
      profilelist = container;
    profilecount++;
  }
}

// FUNCTION: LUXOR 0x00417F20
void gameProfiles::_writeProfileList(_MjzFileType_s *file)
{
  // TODO: implement
}

// FUNCTION: LUXOR 0x00417C40
void gameProfiles::_saveProfileList()
{
  Platform::CreateDir("data/profiles");
  return; // TODO: remove once writing profile list is implemented
  _MjzFileType_s* file = File::open(profilelistpath, "wb");

  if(file)
  {
    _writeProfileList(file);
    File::close(file);
  }
}

// FUNCTION: LUXOR 0x00417B70
int gameProfiles::initialize(const char* profileListPath)
{
  strncpy(profilelistpath, profileListPath, sizeof(profilelistpath)-1);

  _MjzFileType_s* file = File::open(profilelistpath, "rb");

  if(file)
  {
    if(_testMagicNumber(file))
    {
      _readProfileList(file);
      File::close(file);
    } else
    {
      // _readProfileListOld
      File::close(file);
      //_saveProfileList();
    }
    return profilecount;
  } else
  {
    return 0;
  }
}

// FUNCTION: LUXOR 0x00418420
bool gameProfiles::profileNameExists(const UTF32_t* name)
{
  _Profile_s* container;
  for(container = profilelist; container; container = container->next)
  {
    if(!str::nicmp(container->profile->profilename, name, 32*sizeof(UTF32_t)))
      break;
  }
  return container != nullptr;
}

// FUNCTION: LUXOR 0x00418290
int gameProfiles::createProfile(const UTF32_t *name)
{
  if(profileNameExists(name))
    return -1;

  return 0;
}

// FUNCTION: LUXOR 0x00417FA0
int gameProfiles::getCurrentProfile()
{
  if(currentprofile)
    return currentprofile->profile->profileid;
  if(profilelist)
    return profilelist->profile->profileid;
  return -1;
}

// FUNCTION: LUXOR 0x00418240
int gameProfiles::setCurrentProfile(int profileid)
{
  for(_Profile_s* profile = profilelist; profile; profile = profile->next)
  {
    if(profile->profile->profileid == profileid)
    {
      currentprofile = profile;
      return profilelist->profile->profileid;
    }
  }
  return -1;
}

// FUNCTION: LUXOR 0x00417FD0
const char* gameProfiles::getCurrentProfileName()
{
  // GLOBAL: LUXOR 0x00428AA0
  static UTF8_t name[32];

  if(currentprofile)
  {
    str::ncpy(name, currentprofile->profile->profilename, sizeof(name));
    return (const char*)&name;
  }
  return nullptr;
}

// TODO: annotate function address
const UTF32_t* gameProfiles::getCurrentProfileNameUTF32()
{
  if(currentprofile)
    return currentprofile->profile->profilename;
  return nullptr;
}


bool str::nicmp(const UTF32_t* str1, const UTF32_t* str2, size_t len)
{
  return false;
}

void str::ncpy(UTF32_t* outUTF32, const UTF8_t* inUTF8, size_t utf32len)
{
  size_t utf32pos = 0;

  size_t utf8pos = 0;

  while(utf32pos < utf32len)
  {
    if(inUTF8[utf8pos] == 0)
    {
      outUTF32[utf8pos] = 0;
      break;
    }
    if((inUTF8[utf8pos] & 0x80) == 0) // ASCII
    {
      outUTF32[utf32pos] = inUTF8[utf8pos];
      utf32pos++;
      utf8pos++;
    }
  }
}

void str::ncpy(UTF8_t* outUTF8, const UTF32_t* inUTF32, size_t utf8len)
{
  size_t utf32pos = 0;

  size_t utf8pos = 0;

  while(utf8pos < utf8len)
  {
    if(inUTF32[utf32pos] == 0)
    {
      outUTF8[utf8pos] = '\x00';
      break;
    }
    if((inUTF32[utf32pos] & ~0x7F) == 0) // ASCII
    {
      outUTF8[utf8pos] = inUTF32[utf32pos] & 0x7F;
      utf32pos++;
      utf8pos++;
    }
  }
}
