#pragma once

#include "decomphelpers.h"

#include "object.h"

#include "uiwidget.h"
#include "uigamepiece.h"
#include "uigamepiece_collapse.h"
#include "uigamelevel.h"
#include "uiplayerbase.h"
#include "uibullet.h"

#include "fv2.h"

#include "gameconstants.h"

char* convertToString(int64 score);

class uiGamePiece;
class uiTextWidget;
class uiPowerup;

enum e_PieceData_State {
  e_PieceData_State_Idle = 0,
  e_PieceData_State_Inserting = 1,
  e_PieceData_State_Collapsing = 2,
  e_PieceData_State_ChainReaction_1 = 3,
  e_PieceData_State_ChainReaction_2 = 4,
  e_PieceData_State_Momentum = 5,
  e_PieceData_State_Vise = 6,
  e_PieceData_State_ToBeFreed = 7,
  e_PieceData_State_Unknown8_W = 8,
  e_PieceData_State_Unknown9_F = 9,
};

enum e_PieceData_Flags {
  e_PieceData_Flags_Allocated = 1,
  e_PieceData_Flags_Inserting = 4,
};

#pragma pack(push, 1)
struct _PieceData_s {
  int pool_index;
  e_PieceData_PieceType piece_type;
  e_PieceData_State piece_state;

  int current_node_set;
  int current_node;
  float distance_in_current_node;
  // Distance travelled excluding current node
  float distance_travelled;

  fv2_t screen_position;
  fv2_t current_direction;
  fv2_t position_offset;

  float velocity;

  float frame;
  int current_animation_frame;

  e_PieceEffect piece_effect;
  e_PieceEffect next_effect;
  int time_under_effect;
  int effect_total_time;
  float effect_velocity_delta_mult;
  float effect_velocity_mult;

  e_PieceData_Flags flags;
  _PieceData_s* next;
  _PieceData_s* previous;

};
#pragma pack(pop)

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

#if _MSC_VER >= 1700
enum e_gameEngine_SubState : uint8 {
#else
enum e_gameEngine_SubState {
#endif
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

struct _physicsData_s {float unknown[12];};

struct gameEngineState {

  int save_marker1;
  int save_marker2;
  int stage;
  int level;
  int64 score;
  int lives;
  int coins;
  e_gameEngine_State state;
  int time_spent_in_state;
  e_gameEngine_SubState substate;
  e_gameEngine_State previous_state_before_pause;
  char pad_2;
  int unknown1_1;
  char buffer1_1_1;
  int previous_stage;
  int previous_level;
  char buffer1_1[40];
  float playerbase_related_float;
  char buffer1_1_2[119];
  int unknown1_2;
  char buffer1_2[42];
  _physicsData_s physics_data;
  char buffer1_3_1[10];
  char buffer1_3_2[93];
  int save_marker3;
};

// Size: 0x44
struct _PathData_s
{
  int node_set;

  _PieceData_s* first_piece;
  _PieceData_s* last_piece;
};

// VTABLE: LUXOR 0x0041D560
class gameEngine : public Allocator<gameEngine, MEMORY_BANK_GAME> {
public:
  gameEngine();
  ~gameEngine();

  static bool s_saveGameExists(int profile, int magic, int* out_stage, int* out_level, int64* out_score, int* out_lives, int* out_coins);
  static const char* s_saveGameFilename(int profile);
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
  void showMap(bool show);

  const char* getMapName();

  int getStage() {return state.stage;}
  int getLevel() {return state.level;}

  void setSubState(e_gameEngine_SubState newSubstate);

  e_gameEngine_State getState() {return state.state;}
  e_gameEngine_State getPreviousStateBeforePause() {return state.previous_state_before_pause;}
  e_gameEngine_SubState getSubState() {return state.substate;}

  int getLives() {return state.lives;}
  int getCoins() {return state.coins;}

  int64 getScore() {return state.score;}
protected:
  void _createGamePiecePool(uiGamePiece** pool);
  void _createScorePool(uiTextWidget** pool);

  _PieceData_s* _allocGamePiece(_PathData_s* path);
  void _freeGamePiece(_PathData_s* path, _PieceData_s* piece);

  void _setGapFlags(_PieceData_s* piece) {}

  void _spawnPaths();
  // distance is cumulative
  _PieceData_s* _spawnPiece(_PathData_s* path, float& distance, e_PieceData_State state);
  void _spawnPowerup();
  void _spawnPowerupCoin();
  void _spawnPowerupGem();
  void _spawnViseFlare(_PathData_s* path, float distance);
  void _spawnViseGroup(int path);

  void _cleanupPaths();
  void _updatePaths();
  void _updateViseGroup(_PathData_s* path, _PieceData_s* piece);

  void _updateIdlePiece(_PieceData_s* piece);
  void _updateInsertingPiece(_PieceData_s* piece);
  void _updateCollapsingPiece(_PathData_s* path, _PieceData_s* piece);
  void _updateChainReactionPiece(_PieceData_s* piece, bool);
  void _updateMomentumPiece(_PieceData_s* piece);
  void _updateVisePiece(_PieceData_s* piece);

  void _updateVisePiece_Forward(_PieceData_s* piece, float distance_travelled);
  void _updateVisePiece_Reverse(_PieceData_s* piece, float distance_travelled);

  void _updatePiece_General(_PieceData_s* piece);

  e_PieceData_PieceType _generatePieceType() {return e_PieceData_PieceType_Ball1;}
  static void _setPieceEffect(_PieceData_s* piece, e_PieceEffect effect);
  static void _setPieceState(_PieceData_s* piece, e_PieceData_State state);
  static void _setPieceFrame(_PieceData_s* piece);

  static bool _testGap(_PieceData_s* a, _PieceData_s* b);
  bool _manualTestGap(_PieceData_s* a, _PieceData_s* b);
  float _calculateViseVelocity(_PieceData_s* piece);
  float _getLocalVelocity(_PieceData_s* piece);
  static float _evalDValue(_PieceData_s* piece, float distance);

protected:

  bool _loadLevelScript(const char* file);

  void _unloadLevel();
  void _freeAllGamePieces();
  void _killAllCollapses();
  void _cleanupPowerups();

  void _auditGamePieces();

  void _resetData();
  void _freeAllScores();

  bool _loadLevelRulesFile(const char* file);
  bool _parseRulesEntry(Parser* parser);
  bool _loadPowerupsFile(const char* file);
  bool _parsePowerupsEntry(Parser* parser);


protected:
  gameEngineState state;

  char leveluifilepath[128];

  bool levelrule_spawnColor_1;
  bool levelrule_spawnColor_2;
  bool levelrule_spawnColor_3;
  bool levelrule_spawnColor_4;
  bool levelrule_spawnColor_5;
  bool levelrule_spawnColor_6;
  bool levelrule_spawnColor_7;
  // unknown here
  bool levelrule_powerup_reverse;
  bool levelrule_powerup_slow;
  bool levelrule_powerup_stop;
  bool levelrule_powerup_shotspeed;
  bool levelrule_powerup_lightning;
  bool levelrule_powerup_bomb;
  bool levelrule_powerup_colorbomb;
  bool levelrule_powerup_colorbomb_1;
  bool levelrule_powerup_colorbomb_2;
  bool levelrule_powerup_colorbomb_3;
  bool levelrule_powerup_colorbomb_4;
  bool levelrule_powerup_colorbomb_5;
  bool levelrule_powerup_colorbomb_6;
  bool levelrule_powerup_wild;
  bool unknownbool;
  bool levelrule_reward_gem_1;
  bool levelrule_reward_gem_2;
  bool levelrule_reward_gem_3;
  bool levelrule_reward_gem_4;
  bool levelrule_reward_gem_5;
  bool levelrule_reward_gem_6;
  bool levelrule_reward_gem_7;
  bool levelrule_reward_gem_8;
  bool levelrule_reward_gem_9;
  bool levelrule_reward_gem_10;
  bool levelrule_reward_gem_11;
  bool levelrule_reward_gem_12;
  bool levelrule_reward_gem_13;
  bool levelrule_reward_gem_14;
  bool levelrule_reward_gem_15;
  int levelrule_winCondition;
  int levelrule_viseGroupCount;
  float levelrule_viseMaxSpeed;
  float levelrule_viseMidMaxSpeed;
  float levelrule_viseMidMinSpeed;
  float levelrule_viseMinSpeed;
  float levelrule_viseSpeedBzLerp_0;
  float levelrule_viseSpeedBzLerp_1;
  // unknown here
  float levelrule_viseSpawnDistance[MaxPaths];
  float levelrule_midStartDistance[MaxPaths];
  float levelrule_midEndDistance[MaxPaths];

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

  _PathData_s path_data[MaxPaths]; // off: 0x38B

  int num_paths; // off: 0x418

  _ScoreData_s score_data[ScoreWidgetsPoolSize];
  _ScoreData_s* score_data_last;


  uiWidget* mainuidisplaywidget; // off: 0x21E8
  uiGameLevel* loaded_level; // off:0x21EC

  uiPlayerBase* playerfield_playerbase;
  uiBullet* playerfield_bullet;
  uiGamePiece** game_piece_pool;

  _PieceData_s piece_data[GamePiecesPoolSize];
  _PieceData_s* last_free_piece_data;

  snd3dHandle* warningsound;
  snd3dHandle* spheresrollsound; // off:0x18C98
};
#pragma pack(pop)

class gameEngine_Demo : public gameEngine {
protected:
  virtual void _setState(e_gameEngine_State newState) OVERRIDE;

  virtual void _update_game_init() OVERRIDE;

  virtual void _update_level_warmup() OVERRIDE;
  virtual void _update_play() OVERRIDE;
};
