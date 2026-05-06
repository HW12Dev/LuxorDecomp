#pragma once

#include "decomphelpers.h"

#include "object.h"

#include "uiwidget.h"
#include "uigamepiece_collapse.h"
#include "uigamelevel.h"

#include "gameconstants.h"

class uiGamePiece;
class uiTextWidget;
class uiPowerup;

struct _PieceData_s {

};

struct _ScoreData_s {
  uiTextWidget* scorewidget;
  //int unknown[5];
  _ScoreData_s* previous;
  //int unknown2;
};

struct _CollapseData_s {
  uiGamePiece_Collapse* collapse;
  _CollapseData_s* previous;
  int unknown3;
};

struct _PowerupData_s {

};

enum e_gameEngine_State {
  e_gameEngine_State_Paused = 1,
  e_gameEngine_State_GameInit = 2,
  e_gameEngine_State_GameOverLose = 3,
  e_gameEngine_State_LevelIntro = 5,
  e_gameEngine_State_LevelWarmup = 6,
  e_gameEngine_State_Play = 7,
  e_gameEngine_State_LevelLose = 8,
  e_gameEngine_State_LevelWin = 9,
  e_gameEngine_State_LevelComplete = 10,
  e_gameEngine_State_LevelMap = 11
};

enum e_gameEngine_SubState {
  e_gameEngine_SubState_Unknown0 = 0,
  e_gameEngine_SubState_Unknown1 = 1, // in level warmup
  e_gameEngine_SubState_Unknown2 = 2, // gameMenuState::_update_gameInit
  e_gameEngine_SubState_Unknown3 = 3,
  e_gameEngine_SubState_Unknown4 = 4,
  e_gameEngine_SubState_Unknown5 = 5, // in level warmup
  e_gameEngine_SubState_Unknown7 = 7,


  e_gameEngine_SubState_Unknown14 = 14
};

#pragma pack(push, 1)
class gameEngine : public Allocator<gameEngine, MEMORY_BANK_GAME> {
public:
  gameEngine();
public:
  virtual bool attachWidgets(uiGamePiece** gamePiecePool, uiTextWidget** scorePool, uiGamePiece_Collapse** collapsePool, uiPowerup** powerupPool, uiWidget* mainUiDisplayWidget);
  virtual bool update(bool);
  virtual void initialize(int stage, int level, int64 score, int lives, int coins);
  virtual bool isPaused();
protected:
  virtual void _setState(e_gameEngine_State state);

  virtual void _update_game_init();

  virtual void _update_level_intro();
  virtual void _update_level_warmup();
  virtual void _update_level_lose();
  virtual void _update_level_win();

  virtual void _update_level_complete();

  virtual void _update_play();
  virtual void _update_paused();

  virtual void _update_level_map();
  virtual void _update_game_over_lose();

  virtual void _reclaimTerminatingPiece(_PieceData_s*);
  virtual void _playCollidePathSound(_PieceData_s*,_PieceData_s*);
  virtual void _playLoopSpheresRoll();
  virtual void _playWarningSound();
  virtual void _playSpawnGroupSound();
  virtual void _playCollapseScarab();
  virtual void _playLevelMusic();

public:
  bool loadLevel(int stage, int level);
  bool showMap(bool show);

  const char* getMapName();

  int getStage() {return stage;}
  int getLevel() {return level;}

  void setSubState(e_gameEngine_SubState newSubstate);

  e_gameEngine_State getState() {return state;}
  e_gameEngine_State getPreviousStateBeforePause() {return previousstatebeforepause;}
  e_gameEngine_SubState getSubState() {return substate;}

  int getLives() {return lives;}
  int getCoins() {return coins;}

  int64 getScore() {return score;}
protected:
  void _createGamePiecePool(uiGamePiece** pool);
  void _createScorePool(uiTextWidget** pool);

protected:

  bool _loadLevelScript(const char* file);

  void _unloadLevel();
  void _freeAllGamePieces();
  void _killAllCollapses();
  void _cleanupPowerups();

  void _resetData();
  void _freeAllScores();

  bool _loadLevelRulesFile(const char* file);
  bool _parseRulesEntry(Parser* parser);
  bool _loadPowerupsFile(const char* file);
  bool _parsePowerupsEntry(Parser* parser);


protected:

  int stage;
  int level;
  int64 score;


  int lives;
  int coins;


  e_gameEngine_State state;

  int timespentinstate;

  e_gameEngine_SubState substate;
  e_gameEngine_State previousstatebeforepause;

  char leveluifilepath[128];

  // TODO: this is actually something more like "int powerups[14];", move to that and add an enum for indexing
  int powerups_spawn_reverse;
  int powerups_spawn_slow;
  int powerups_spawn_stop;
  int powerups_spawn_speed_shot;
  int powerups_spawn_lightning;
  int powerups_spawn_bomb;
  int powerups_spawn_color_bomb;
  //int unknowndata2[6];
  int powerups_spawn_wild;
  //int unknowndata3[30];
  int powerups_scoring_coin;

  // Could also be int powerups_scoring_gem[15];
  int powerups_scoring_gem_1;
  int powerups_scoring_gem_2;
  int powerups_scoring_gem_3;
  int powerups_scoring_gem_4;
  int powerups_scoring_gem_5;
  int powerups_scoring_gem_6;
  int powerups_scoring_gem_7;
  int powerups_scoring_gem_8;
  int powerups_scoring_gem_9;
  int powerups_scoring_gem_10;
  int powerups_scoring_gem_11;
  int powerups_scoring_gem_12;
  int powerups_scoring_gem_13;
  int powerups_scoring_gem_14;
  int powerups_scoring_gem_15;

  _ScoreData_s scoredata[ScoreWidgetsPoolSize];
  _ScoreData_s* scoredata_last;


  uiWidget* mainuidisplaywidget; // off: 0x21E8
  uiGameLevel* loadedlevel; // off:0x21EC

  snd3dHandle* warningsound;
  snd3dHandle* spheresrollsound;
};
#pragma pack(pop)

class gameEngine_Demo : public gameEngine {
protected:
  virtual void _setState(e_gameEngine_State newState) OVERRIDE;

  virtual void _update_game_init() OVERRIDE;

  virtual void _update_level_warmup() OVERRIDE;
};
