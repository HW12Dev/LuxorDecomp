#pragma once

#include "gfxsubsystem.h"
#include "uisubsystem.h"
#include "snd3dsubsystem.h"

#include "object.h"

#include "preferences.h"

class gameSubsystem;

extern unsigned int g_iDeltaTime;
extern float g_fDeltaTime;
extern bool g_debugMode;
// 64bit int
extern unsigned long g_frameNumber;
extern gameSubsystem* g_game;
extern bool g_fullscreen;
extern int g_graphicsDetail;

enum e_gameSubsystemState {
  e_gameSubsystemState_Initialize = 0,
  e_gameSubsystemState_Unknown = 1,
  e_gameSubsystemState_Running = 2,
  e_gameSubsystemState_Unknown2 = 3,
};

// 12 bytes large
class gamePreferences : public Allocator<gamePreferences, MEMORY_BANK_MAIN> {
public:
  gamePreferences(Preferences* preferences, const char* name) {this->preferences = preferences; this->categoryName = name;}
  
  int read(const char *key, int defaultValue)
  {
    return preferences->read(categoryName, key, defaultValue);
  }
  const char* read(const char *key, const char* defaultValue)
  {
    return preferences->read(categoryName, key, defaultValue);
  }

  void write(const char* key, int value)
  {
    preferences->write(categoryName, key, value);
  }
  void write(const char* key, const char* value)
  {
    preferences->write(categoryName, key, value);
  }
private:
  Preferences* preferences;
  const char* categoryName; // "Game"
};

class gameMainState : public Allocator<gameMainState, MEMORY_BANK_GAME> {
public:
  virtual bool initialize() = 0;
  virtual bool update() = 0;
  virtual void pause(bool) = 0;
  virtual bool getPause() = 0;
  virtual void saveGameState() = 0;
  virtual const char* getDataDirectory() = 0;
};

class gameSubsystem : public Allocator<gameSubsystem, MEMORY_BANK_MAIN> {
public:
  gameSubsystem(const char* gameVersionString, const char* gameConfigFile, int iconResourceIndex);

  void mainLoop();

  int getProfileCurrent();
  void setProfileCurrent(int profile);

  // function does not really exists in Luxor, added to have an accessor
  void setState(e_gameSubsystemState newState) {state = newState;}
private:
  bool _initialize();
  bool _running();
  bool _shutdown();

  bool _initGfx();
  bool _initWindowAndGfx();
  bool _init3dSnd();
  bool _initGame();

  virtual void _initDepths(const char*);

  virtual gameMainState* _initGameMainState() = 0;
  virtual const char* _getDepthFileName() = 0;

  e_gameSubsystemState state;

  Preferences* preferences;
  gamePreferences* gamepreferences;

  gfxSubsystem* gfx;
  snd3dSubsystem* snd3d;
  uiSubsystem* ui;

  gameMainState* current_game_state;

  // .rc file index for window icon
  int iconresourceindex;
  
  char gameversionstring[MAX_PATH];
  char gameconfigfile[MAX_PATH];
};