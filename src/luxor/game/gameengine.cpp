#include "gameengine.h"

#include <file.h>

#include "gamelib/gamesubsystem.h"

// TODO: remove when str namespace is moved
#include "gamelib/gameprofiles.h"

gameEngine::gameEngine() 
{
  scoredata_last = nullptr;
  mainuidisplaywidget = nullptr;
  loadedlevel = nullptr;
}

// GLOBAL: 004299A0
char convertToStringStorage[0x40];

char* convertToString(int64 score)
{
  int64 billions = score / 1000000000;
  int64 millions = score / 1000000 - 1000 * billions;
  int64 thousands = score / 1000 - 1000 & (score / 1000000);
  int64 ones = score % 1000;

  if (billions <= 0)
  {
    if(millions <= 0)
    {
      if (thousands <= 0)
      {
        snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d", ones);
      }
      else
      {
        snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d,%03d", thousands, ones);
      }
    }
    else
    {
      snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d,%03d,%03d", millions, thousands, ones);
    }

  }
  else
  {
    snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d,%03d,%03d,%03d", billions, millions, thousands, ones);
  }
  convertToStringStorage[sizeof(convertToStringStorage)-1] = '\x00';

  return convertToStringStorage;
}

bool gameEngine::s_saveGameExists(int profile, int magic, int* out_stage, int* out_level, int64* out_score, int* out_lives, int* out_coins)
{
  gameEngineState state;
  state.save_marker2 = -1;
  const char* filename = s_saveGameFilename(profile);
  state.save_marker3 = -1;
  _MjzFileType_s* file = File::open(filename, "rb");
  if(!file)
    return false;
  if(File::read(&state, 1, sizeof(state), file) != sizeof(state))
  {
    udLogger::log(LOGGER_ERROR, "s_saveGameExists: Failed to read savegame\f");
    state.save_marker2 = -1;
  }
  File::close(file);

  *out_score = state.score;
  *out_level = state.level;
  *out_stage = state.stage;
  *out_lives = state.lives;
  *out_coins = state.coins;
  if(state.save_marker1 != 4)
    return false;
  return state.save_marker2 == magic && state.save_marker3 == 4;
}

// GLOBAL: LUXOR 0x004288E0
char s_saveGameFilenameStorage[128];
const char* gameEngine::s_saveGameFilename(int profile)
{
  s_saveGameFilenameStorage[0] = '\x00';
  snprintf(s_saveGameFilenameStorage, sizeof(s_saveGameFilenameStorage) - 1, "%s_%d%s", "data/profiles/sv_arcade", profile, ".dat");
  return s_saveGameFilenameStorage;
}

// FUNCTION: LUXOR 0x00405250
bool gameEngine::showMap(bool show)
{
  if(show)
  {
    mainuidisplaywidget->x_pos = 0;
    mainuidisplaywidget->y_pos = 0;
  }
  else
  {
    mainuidisplaywidget->x_pos = -1600;
    mainuidisplaywidget->y_pos = -1200;
    _freeAllGamePieces();
    _killAllCollapses();
    _cleanupPowerups();
  }
  return false;
}

// FUNCTION: LUXOR 0x00405020
const char* gameEngine::getMapName()
{
  if(loadedlevel)
  {
    return loadedlevel->map_name;
  }
  return "";
}

// FUNCTION: LUXOR 0x004012B0
void gameEngine::setSubState(e_gameEngine_SubState newSubstate)
{
  TEMPLOG("[gameEngine::setSubState] new state: %i\n", newSubstate);
  substate = newSubstate;
}

// FUNCTION: LUXOR 0x00403330
void gameEngine::_createGamePiecePool(uiGamePiece** pool)
{

  if(!pool)
    return;
}

// FUNCTION: LUXOR 0x00408010
void gameEngine::_createScorePool(uiTextWidget** pool)
{
  if(pool)
  {
    for(int i = 0; i < ScoreWidgetsPoolSize; i++)
    {
      scoredata[i].scorewidget = pool[i];
      scoredata[i].previous = scoredata_last;
      scoredata_last = &scoredata[i];

      scoredata[i].scorewidget->setWidgetStates(false, false, false, true);
    }
  }
}

// FUNCTION: LUXOR 0x00401000
bool gameEngine::attachWidgets(uiGamePiece** gamePiecePool, uiTextWidget** scorePool, uiGamePiece_Collapse** collapsePool, uiPowerup** powerupPool, uiWidget* mainUiDisplayWidget)
{
  _createGamePiecePool(gamePiecePool);
  _createScorePool(scorePool);
  //_createCollapsePool(collapsePool);
  //_createPowerupPool(powerupPool);

  this->mainuidisplaywidget = mainUiDisplayWidget;
  mainUiDisplayWidget->unknown19 = (int)this;

  if(scorePool && collapsePool && powerupPool)
  {
    this->playerfield_playerbase = static_cast<uiPlayerBase*>(this->mainuidisplaywidget->getWidget("Playfield.PlayerBase", 0));
    if(this->playerfield_playerbase)
    {
      this->playerfield_playerbase->unknown19 = (int)this;
      // TODO: set fire/swap bullet callbacks, setData
    }
    this->playerfield_bullet = static_cast<uiBullet*>(this->mainuidisplaywidget->getWidget("Playfield.Bullet", 0));
    //if(this->playerfield_bullet)
    //  this->playerfield_bullet->setData
  }
  return true;
}

// FUNCTION: LUXOR 0x00401610
bool gameEngine::update(bool)
{
#if !DECOMP_ACCURACY_TESTING
  char debugtext[0x80];
  sprintf(debugtext, "State: %d Substate: %d", state, substate);
  DEBUG_GFX_PRINT(0, 0, 0, debugtext);
  char debugtext2[0x80];
  sprintf(debugtext2, "Stage: %d Level: %d Map: \"%s\"", getStage(), getLevel(), getMapName());
  DEBUG_GFX_PRINT(0, 0, 1, debugtext2);
#endif


  _playLevelMusic();
  // TODO: uncomment, causes some crashs in testing
  //mainuidisplaywidget->setActive(true, true);

  switch(state)
  {
  case e_gameEngine_State_Paused:
    _update_paused();
    break;
  case e_gameEngine_State_GameInit:
    _update_game_init();
    break;
  case e_gameEngine_State_GameOverLose:
    _update_game_over_lose();
    break;
  case e_gameEngine_State_LevelIntro:
    _update_level_intro();
    break;
  case e_gameEngine_State_LevelWarmup:
    _update_level_warmup();
    break;
  case e_gameEngine_State_Play:
    _update_play();
    break;
  case e_gameEngine_State_LevelLose:
    _update_level_lose();
    break;
  case e_gameEngine_State_LevelWin:
    _update_level_win();
    break;
  case e_gameEngine_State_LevelComplete:
    _update_level_complete();
    break;
  case e_gameEngine_State_LevelMap:
    _update_level_map();
    break;
  }

  return false;
}

// FUNCTION: LUXOR 0x00401460
void gameEngine::initialize(int stage, int level, int64 score, int lives, int coins)
{
  this->level = level;
  this->stage = stage;
  this->score = score;
  this->lives = lives;
  this->coins = coins;

  _setState(e_gameEngine_State_GameInit);
}

// FUNCTION: LUXOR 0x00401340
bool gameEngine::isPaused()
{
  return false;
}

void gameEngine::_setState(e_gameEngine_State state)
{
  TEMPLOG("[gameEngine::_setState] new state: %i\n", state);
  this->state = state;

  timespentinstate = 0;

  if(state != e_gameEngine_State_LevelIntro)
    substate = e_gameEngine_SubState_Unknown1;
  else
    substate = e_gameEngine_SubState_Unknown0;
  // other substate stuff??
}

// FUNCTION: LUXOR 0x00401740
void gameEngine::_update_game_init() 
{
  if(substate == e_gameEngine_SubState_Unknown7)
    _setState(e_gameEngine_State_LevelIntro);
}

// FUNCTION: LUXOR 0x00401750
void gameEngine::_update_level_intro()
{
  switch(substate)
  {
  case e_gameEngine_SubState_Unknown0:
    loadLevel(stage, level);
    setSubState(e_gameEngine_SubState_Unknown1);
    break;
  case e_gameEngine_SubState_Unknown5:
    timespentinstate += g_iDeltaTime;
    if(timespentinstate >= 2000) // level intro wait?
      setSubState(e_gameEngine_SubState_Unknown3);
    break;
  case e_gameEngine_SubState_Unknown7:
    _setState(e_gameEngine_State_LevelWarmup);
    break;
  }
}

// FUNCTION: LUXOR 0x004017B0
void gameEngine::_update_level_warmup()
{
  switch(substate)
  {
  case e_gameEngine_SubState_Unknown1:
    setSubState(e_gameEngine_SubState_Unknown5);
    // TODO: _spawnPaths
    // TODO: set player state
    break;
  case e_gameEngine_SubState_Unknown5:
    _playLoopSpheresRoll();
    timespentinstate += g_iDeltaTime;

    if (timespentinstate >= 2000)
    {
      setSubState(e_gameEngine_SubState_Unknown7);
    }

    break;
  case e_gameEngine_SubState_Unknown7:
    _setState(e_gameEngine_State_Play);
    // TODO: another player thing
    break;
  }
  // TODO: _updatePaths
}

// STUB: LUXOR 0x00401840
void gameEngine::_update_play() {}

// STUB: LUXOR 0x004018A0
void gameEngine::_update_paused() {}

// STUB: LUXOR 0x00401910
void gameEngine::_update_level_lose() {}

// STUB: LUXOR 0x00401A60
void gameEngine::_update_level_win() {}

// STUB: LUXOR 0x00401BC0
void gameEngine::_update_level_complete() {}

// STUB: LUXOR 0x00401C70
void gameEngine::_update_level_map() {}

// STUB: LUXOR 0x00401D00
void gameEngine::_update_game_over_lose() {}

// STUB: LUXOR 0x00404FC0
void gameEngine::_reclaimTerminatingPiece(_PieceData_s *) {}

// FUNCTION: LUXOR 0x00401510
void gameEngine::_playLevelMusic()
{
  switch(state)
  {
  
  case e_gameEngine_State_Paused:
    return;
  case e_gameEngine_State_LevelComplete:
    if(substate != e_gameEngine_SubState_Unknown14)
      g_snd3d->stopPlaylist(true);
    break;
  case e_gameEngine_State_Play:
    // TODO: unknown1 comparisons
    g_snd3d->startPlaylist("music_level", nullptr, true);

    //g_snd3d->startPlaylist("music_danger", nullptr, true);
    break;
  case e_gameEngine_State_LevelMap:
    break;

  default:
    g_snd3d->startPlaylist("music_level", nullptr, true);
    break;
  }
}

// FUNCTION: LUXOR 0x004018D0
void gameEngine::_playLoopSpheresRoll()
{
  if(!spheresrollsound)
  {
    spheresrollsound = g_snd3d->playSound(e_snd3dSoundTypes_SFX, "spheres_roll", false, false);
    if(spheresrollsound)
      spheresrollsound->setLoop(true);
  }
}

// FUNCTION: LUXOR 0x00401F60
void gameEngine::_playWarningSound()
{
  if(!warningsound)
  {
    warningsound = g_snd3d->playSound(e_snd3dSoundTypes_SFX, "warning", false, false);
  }
}

// FUNCTION: LUXOR 0x00403A00
void gameEngine::_playSpawnGroupSound()
{
  g_snd3d->playSound(e_snd3dSoundTypes_SFX, "spawn_new_group", false, false);
}

// STUB: LUXOR 0x004040E0
void gameEngine::_playCollidePathSound(_PieceData_s *, _PieceData_s *) {}

// FUNCTION: LUXOR 0x00406760
void gameEngine::_playCollapseScarab()
{
  g_snd3d->playSound(e_snd3dSoundTypes_SFX, "collapse_scarab", false, false);
}

// FUNCTION: LUXOR 0x00403250
void gameEngine_Demo::_setState(e_gameEngine_State newState)
{
  if(newState != e_gameEngine_State_LevelLose)
    gameEngine::_setState(newState);
}

// FUNCTION: LUXOR 0x00403270
void gameEngine_Demo::_update_game_init() 
{
  _setState(e_gameEngine_State_LevelWarmup);
}

void gameEngine_Demo::_update_level_warmup()
{
  switch(substate)
  {
  case e_gameEngine_SubState_Unknown1:
    //_spawnPaths();
    setSubState(e_gameEngine_SubState_Unknown5);
    break;
  case e_gameEngine_SubState_Unknown5:
    break;
  }
  // _updatePaths
}