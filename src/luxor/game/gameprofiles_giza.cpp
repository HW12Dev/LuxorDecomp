#include "gameprofiles_giza.h"

#include <memory.h>

STATIC_ASSERT(sizeof(_ProfileData_Giza_s) == 0x498);

// FUNCTION: LUXOR 0x0040EE80
_ProfileData_s* gameProfiles_Giza::_createProfileData()
{
  return MEMORYMGR_NEW(MEMORY_BANK_GAME, _ProfileData_Giza_s, "gameprofiles_giza.cpp", 45);
}

// FUNCTION: LUXOR 0x0040EEA0
size_t gameProfiles_Giza::_getProfileDataSize()
{
  return sizeof(_ProfileData_Giza_s);
}

// FUNCTION: LUXOR 0x0040EEB0
void gameProfiles_Giza::_initializeProfile(_ProfileData_s* profile)
{
  memset(profile, 0, sizeof(_ProfileData_Giza_s));
  gameProfiles::_initializeProfile(profile);

  _ProfileData_Giza_s* gizaprofile = (_ProfileData_Giza_s*)profile;

  gizaprofile->showhelp = true;

  for(int i = 0; i < MaxStages; i++)
  {
    for(int j = 0; j < MaxLevels; j++)
    {
      gizaprofile->levelscore[i][j] = -1;
    }
  }
  gizaprofile->levelscore[0][0] = 0;
  
}

// FUNCTION: LUXOR 0x0040EF50
bool gameProfiles_Giza::getCurrentShowHelp()
{
  return !currentprofile || ((_ProfileData_Giza_s*)currentprofile->profile)->showhelp;
}

// FUNCTION: LUXOR 0x0040EFB0
int64 gameProfiles_Giza::getCurrentLevelScore(int stage, int level)
{
  if(currentprofile)
  {
    return ((_ProfileData_Giza_s*)currentprofile->profile)->levelscore[stage][level];
  }
  return -1;
}

// FUNCTION: LUXOR 0x0040EF70
void gameProfiles_Giza::setCurrentLevelScore(int stage, int level, int64 score)
{
  if(currentprofile)
  {
    ((_ProfileData_Giza_s*)currentprofile->profile)->levelscore[stage][level] = score;
    _saveProfileList();
  }
}

// FUNCTION: LUXOR 0x0040EFE0
int gameProfiles_Giza::getMaxStage()
{
  if(!currentprofile)
    return 1;
  
  int stage = 1;
  for(int i = 1; i <= MaxStages; i++)
  {
    if(((_ProfileData_Giza_s*)currentprofile->profile)->levelscore[i - 1][0] >= 0)
    {
      stage = i;
    }
  }
  return stage;
}
