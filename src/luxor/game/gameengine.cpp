#include "gameengine.h"

#include "gamelib/gamesubsystem.h"

// TODO: remove when str namespace is moved
#include "gamelib/gameprofiles.h"

gameEngine::gameEngine() 
{
  scoredata_last = nullptr;
  mainuidisplaywidget = nullptr;
  loadedlevel = nullptr;
}

// FUNCTION: LUXOR 0x00405250
bool gameEngine::showMap(bool show)
{
  if(show)
  {
    mainuidisplaywidget->xpos = 0;
    mainuidisplaywidget->ypos = 0;
  } else
  {
    mainuidisplaywidget->xpos = -1600;
    mainuidisplaywidget->ypos = -1200;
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
    return loadedlevel->mapname;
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

  if(!scorePool || !collapsePool || !powerupPool)
    return true;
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

void gameEngine::_update_level_lose() {}

void gameEngine::_update_level_win() {}

void gameEngine::_update_level_complete() {}

void gameEngine::_update_play() {}

void gameEngine::_update_paused() {}

void gameEngine::_update_level_map() {}

void gameEngine::_update_game_over_lose() {}

void gameEngine::_reclaimTerminatingPiece(_PieceData_s *) {}

void gameEngine::_playCollidePathSound(_PieceData_s *, _PieceData_s *) {}

// FUNCTION: LUXOR 0x004018D0
void gameEngine::_playLoopSpheresRoll()
{
  if(!spheresrollsound)
  {
    spheresrollsound = g_snd3d->playSound(e_snd3dSoundTypes_SFX, "spheres_roll", 0, 0);
    if(spheresrollsound)
      spheresrollsound->setLoop(true);
  }
}

void gameEngine::_playWarningSound() {}

void gameEngine::_playSpawnGroupSound() {}

void gameEngine::_playCollapseScarab() {}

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