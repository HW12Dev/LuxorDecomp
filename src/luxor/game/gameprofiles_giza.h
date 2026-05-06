#pragma once

#include "gamelib/gameprofiles.h"

#include "gameconstants.h"

// name is assumed to be correct
struct _ProfileData_Giza_s : public _ProfileData_s {
  bool showhelp;
  int64 levelscore[MaxStages][MaxLevels];
};

class gameProfiles_Giza : public gameProfiles {
  ALLOCATOR_CHILD(gameProfiles_Giza, MEMORY_BANK_GAME);

public:
  bool getCurrentShowHelp();

  int64 getCurrentLevelScore(int stage, int level);
  void setCurrentLevelScore(int stage, int level, int64 score);

  int getMaxStage();

protected:
  virtual _ProfileData_s* _createProfileData() OVERRIDE;
  virtual size_t _getProfileDataSize() OVERRIDE;
  virtual void _initializeProfile(_ProfileData_s* profile) OVERRIDE;
};