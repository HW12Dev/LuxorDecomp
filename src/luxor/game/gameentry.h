#pragma once

#include "gamelib/gamesubsystem.h"

// 828 bytes large

class gameEntry : public gameSubsystem {
public:
  gameEntry(const char* gameVersionString, const char* gameConfigFile, int iconResourceIndex) : gameSubsystem(gameVersionString, gameConfigFile, iconResourceIndex) {}

  virtual gameMainState* _initGameMainState();
  virtual const char* _getDepthFileName();

};