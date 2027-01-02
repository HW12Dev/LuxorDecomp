#include "gameengine.h"

#include <file.h>
#include <rand.h>

#include <stdio.h>

#include "uigamepiece.h"
#include "gamelib/gamesubsystem.h"
// TODO: remove when str namespace is moved
#include "gamelib/gameprofiles.h"

gameEngine::gameEngine() 
{
  score_data_last = nullptr;
  mainuidisplaywidget = nullptr;
  loaded_level = nullptr;

  last_free_piece_data = nullptr;

  memset(this->score_data, 0, sizeof(this->score_data));
  //memset(this->piece_data, 0, sizeof(this->piece_data));
  //memset(this->collapse_pool, 0, sizeof(this->collapse_pool));
  memset(this->path_data, 0, sizeof(this->path_data));
}

// FUNCTION: LUXOR 0x00401250
gameEngine::~gameEngine()
{
  //_updateLoopingSounds();
  _cleanupPaths();
  _freeAllScores();
  _killAllCollapses();
  _cleanupPowerups();
  _unloadLevel();
}

// GLOBAL: 004299A0
char convertToStringStorage[0x40];

char* convertToString(int64 score)
{
  int billions = score / 1000000000;
  int millions = score / 1000000 - 1000 * billions;
  int thousands = score / 1000 - 1000 & (score / 1000000);
  int ones = score % 1000;

  if (billions <= 0)
  {
    if(millions <= 0)
    {
      if (thousands <= 0)
      {
        _snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d", ones);
      }
      else
      {
        _snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d,%03d", thousands, ones);
      }
    }
    else
    {
      _snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d,%03d,%03d", millions, thousands, ones);
    }

  }
  else
  {
    _snprintf(convertToStringStorage, sizeof(convertToStringStorage), "%d,%03d,%03d,%03d", billions, millions, thousands, ones);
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
  _snprintf(s_saveGameFilenameStorage, sizeof(s_saveGameFilenameStorage) - 1, "%s_%d%s", "data/profiles/sv_arcade", profile, ".dat");
  return s_saveGameFilenameStorage;
}

// FUNCTION: LUXOR 0x00405250
void gameEngine::showMap(bool show)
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
}

// FUNCTION: LUXOR 0x00405020
const char* gameEngine::getMapName()
{
  if(loaded_level)
  {
    return loaded_level->map_name;
  }
  return "";
}

// FUNCTION: LUXOR 0x004012B0
void gameEngine::setSubState(e_gameEngine_SubState newSubstate)
{
  TEMPLOG("[gameEngine::setSubState] new state: %i\n", newSubstate);
  state.substate = newSubstate;
}

// FUNCTION: LUXOR 0x00403330
void gameEngine::_createGamePiecePool(uiGamePiece** pool)
{
  game_piece_pool = pool;
  if(!pool)
    return;
  uiGamePiece::s_setGameEngine(this);
  for (int i = 0; i < GamePiecesPoolSize; i++)
  {
    _PieceData_s* cur_piece = &this->piece_data[i];
    game_piece_pool[i]->setData(cur_piece);
    cur_piece->flags = static_cast<e_PieceData_Flags>(cur_piece->flags & ~e_PieceData_Flags_Allocated);
    cur_piece->pool_index = i;
    cur_piece->next = this->last_free_piece_data;
    this->last_free_piece_data = cur_piece;
  }
}

_PieceData_s* gameEngine::_allocGamePiece(_PathData_s* path)
{
  _PieceData_s* last_free = last_free_piece_data;
  if(!last_free)
    return nullptr;
  last_free_piece_data = last_free->next;
  int pool_index = last_free->pool_index;
  memset(last_free, 0, sizeof(_PieceData_s) - sizeof(_PieceData_s*) * 2);

  last_free->pool_index = pool_index;
  if(path)
  {
    last_free->next = path->first_piece;
    _PieceData_s* first_piece = path->first_piece;
    if(first_piece)
      first_piece->previous = last_free;
    if(!path->last_piece)
      path->last_piece = last_free;
    path->first_piece = last_free;
  }
  last_free->piece_type = static_cast<e_PieceData_PieceType>(-1);
  last_free->flags = static_cast<e_PieceData_Flags>(last_free->flags | e_PieceData_Flags_Allocated);
  return last_free;
}

// FUNCTION: LUXOR 0x00403420
void gameEngine::_freeGamePiece(_PathData_s* path, _PieceData_s* piece)
{
  if(path)
  {
    if(piece->previous)
      piece->previous->next = piece->next;
    if(piece->next)
      piece->next->previous = piece->previous;
    
    if(path->first_piece == piece)
      path->first_piece = piece->next;
    if(path->last_piece == piece)
      path->last_piece = piece->previous;
  }
  if(loaded_level)
  {
    // TODO: removeCollider
  }

  piece->flags = static_cast<e_PieceData_Flags>(piece->flags & ~e_PieceData_Flags_Allocated);
  piece->next = last_free_piece_data;
  last_free_piece_data = piece;
}

// STUB: LUXOR 0x00403560
void gameEngine::_auditGamePieces()
{

}

// FUNCTION: LUXOR 0x00408010
void gameEngine::_createScorePool(uiTextWidget** pool)
{
  if(pool)
  {
    for(int i = 0; i < ScoreWidgetsPoolSize; i++)
    {
      score_data[i].scorewidget = pool[i];
      score_data[i].previous = score_data_last;
      score_data_last = &score_data[i];

      score_data[i].scorewidget->setWidgetStates(false, false, false, true);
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
  sprintf(debugtext, "State: %d Substate: %d", state.state, state.substate);
  DEBUG_GFX_PRINT(0, 0, 0, debugtext);
  char debugtext2[0x80];
  sprintf(debugtext2, "Stage: %d Level: %d Map: \"%s\"", getStage(), getLevel(), getMapName());
  DEBUG_GFX_PRINT(0, 0, 1, debugtext2);
#endif

#if !DECOMP_ACCURACY_TESTING
{
  for(int i = 0; i < MaxPaths; i++)
  {
    _PieceData_s* piece = path_data[i].first_piece;

    int j = 2;
    while(piece)
    {
      char piece_details[256];
      memset(piece_details, 0, sizeof(piece_details));
      sprintf(piece_details, "Piece %d, NS: %d, N: %d, D: %f, TD: %f, Pos: %f, %f", piece->pool_index, piece->current_node_set, piece->current_node, piece->distance_in_current_node, piece->distance_travelled, piece->screen_position.x, piece->screen_position.y);
      DEBUG_GFX_PRINT(0, 0, j, piece_details);

      j++;
      piece = piece->next;
    }
  }
}
#endif


  _playLevelMusic();
  // TODO: uncomment, causes some crashs in testing
  mainuidisplaywidget->setActive(true, true);

  // _updateLoopingSounds
  // _setPlayerBase
  // _updateScores

  switch(state.state)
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
  this->state.level = level;
  this->state.stage = stage;
  this->state.score = score;
  this->state.lives = lives;
  this->state.coins = coins;

  _setState(e_gameEngine_State_GameInit);
}

// FUNCTION: LUXOR 0x00401340
bool gameEngine::isPaused()
{
  return false;
}

// FUNCTION: LUXOR 0x00401290
void gameEngine::_setState(e_gameEngine_State state)
{
  TEMPLOG("[gameEngine::_setState] new state: %i\n", state);
  this->state.state = state;

  this->state.time_spent_in_state = 0;

  if(state != e_gameEngine_State_LevelIntro)
    this->state.substate = e_gameEngine_SubState_Unknown1;
  else
    this->state.substate = e_gameEngine_SubState_Unknown0;
  // other substate stuff??
}

// FUNCTION: LUXOR 0x00405FB0
void gameEngine::_spawnPaths()
{
  // anying using path_data looks really funky when decompiled, this has been cleaned up

  for(int i = 0; i < num_paths; i++)
  {
    _PathData_s* current_path = &path_data[i];
    current_path->node_set = i;
    // TODO: more path init
    _spawnViseGroup(i);
  }
}

// FUNCTION: LUXOR 0x00403AF0
_PieceData_s* gameEngine::_spawnPiece(_PathData_s* path, float& distance, e_PieceData_State state)
{
  _PieceData_s* allocated_piece = _allocGamePiece(path);
  if(!allocated_piece)
    return nullptr;

  uiGamePiece* ui_piece = game_piece_pool[allocated_piece->pool_index];

  // TODO: loadedlevel->addCollider

  if (state == e_PieceData_State_Vise)
  {
    allocated_piece->piece_type = e_PieceData_PieceType_Vise;
    _setPieceEffect(allocated_piece, e_PieceEffect_Unknown0);
  }
  else if (state == e_PieceData_State_Unknown8_W)
  {
    allocated_piece->piece_type = e_PieceData_PieceType_Vise;
    _setPieceEffect(allocated_piece, e_PieceEffect_Unknown2);
  }
  else
  {
    allocated_piece->piece_type = _generatePieceType();
  }
  _setPieceState(allocated_piece, state);
  _setPieceFrame(allocated_piece);

  allocated_piece->current_node_set = path->node_set;
  allocated_piece->current_node = 0;
  allocated_piece->distance_in_current_node = distance;

  // TODO: more data assigned to distance here

  if(distance != 0.f)
    allocated_piece->distance_in_current_node -= uiGamePiece::s_getRadius(allocated_piece->piece_type);
  distance = allocated_piece->distance_in_current_node - uiGamePiece::s_getRadius(allocated_piece->piece_type);

  loaded_level->fixDValue(allocated_piece->current_node_set, allocated_piece->current_node, allocated_piece->distance_in_current_node);

  float d = _evalDValue(allocated_piece, 0.f);

  loaded_level->evalPath(allocated_piece->screen_position, allocated_piece->current_direction, allocated_piece->current_node_set, allocated_piece->current_node, d);

  // TODO: data55

  return allocated_piece;
}

// STUB: LUXOR 0x00403C30
void gameEngine::_spawnViseFlare(_PathData_s* path, float distance)
{
  TEMPLOG("gameEngine::_spawnViseFlare\n");
}

// FUNCTION: LUXOR 0x00403960
void gameEngine::_spawnViseGroup(int path)
{
  TEMPLOG("[gameEngine::_spawnViseGroup] path: %d\n", path);
  float distance;
  _PieceData_s* piece = nullptr;
  for (int i = 0; i < levelrule_viseGroupCount; i++)
  {
    _PieceData_s* new_piece = _spawnPiece(&path_data[path], distance, e_PieceData_State_Idle);
    if(!piece)
      piece = new_piece;
  }
  _spawnPiece(&path_data[path], distance, e_PieceData_State_Vise);
  _setGapFlags(piece);
  _playSpawnGroupSound();
}

// FUNCTION: LUXOR 0x00406000
void gameEngine::_cleanupPaths()
{
  for (int i = 0; i < MaxPaths; i++)
  {
    _PathData_s& path = path_data[i];
    for(_PieceData_s* piece = path.first_piece; piece; piece = piece->previous)
      _freeGamePiece(&path, piece);
  }
}

// FUNCTION: LUXOR 0x00406090
void gameEngine::_updatePaths()
{
  // since this uses _PathData_s this function looks like garbage. this is my best attempt at remaking what it does

  for (int i = 0; i < MaxPaths; i++)
  {
    _PieceData_s* piece = path_data[i].first_piece;

    while(piece)
    {

      if(piece->piece_type == e_PieceData_PieceType_Vise)
      {
        _updateViseGroup(&path_data[i], piece);
      }

      piece = piece->previous;
    }

    
    piece = path_data[i].first_piece;

    while(piece)
    {

      loaded_level->fixDValue(piece->current_node_set, piece->current_node, piece->distance_in_current_node);

      loaded_level->evalPath(piece->screen_position, piece->current_direction, piece->current_node_set, piece->current_node, _evalDValue(piece, 0.f));

      piece = piece->next;
    }
  }
}

// STUB: LUXOR 0x00406640
void gameEngine::_updateViseGroup(_PathData_s* path, _PieceData_s* piece)
{
  // _delayedExplosion
  if(!piece)
  {
    return;
  }

  while(piece)
  {
    switch(piece->piece_state)
    {
    case e_PieceData_State_Idle:
      _updateIdlePiece(piece);
      break;
    case e_PieceData_State_Vise:
      _updateVisePiece(piece);
      break;
    }

    if(piece->next && piece->next->piece_type == e_PieceData_PieceType_Vise)
      break;

    piece = piece->next;
  }

}

// STUB: LUXOR 0x00404540
void gameEngine::_updateIdlePiece(_PieceData_s* piece) {}
// STUB: LUXOR 0x004045E0
void gameEngine::_updateInsertingPiece(_PieceData_s* piece) {}
// STUB: LUXOR 0x00404760
void gameEngine::_updateCollapsingPiece(_PathData_s* path, _PieceData_s* piece) {}
// STUB: LUXOR 0x00404900
void gameEngine::_updateChainReactionPiece(_PieceData_s* piece, bool) {}
// STUB: LUXOR 0x004047C0
void gameEngine::_updateMomentumPiece(_PieceData_s* piece) {}

// FUNCTION: LUXOR 0x00403E80
void gameEngine::_updateVisePiece(_PieceData_s* piece)
{
  float speed_multiplier = 1.f;

  float effect_velocity_delta_mult = piece->effect_velocity_delta_mult;
  float vise_velocity = piece->effect_velocity_mult;


  if (piece->velocity >= 0.f)
  {
    switch (piece->piece_effect)
    {
    case e_PieceEffect_Slow:
      // TODO:
      break;
    case e_PieceEffect_Stop:
      // TODO:
      break;
    case e_PieceEffect_Unknown0:
      vise_velocity = _calculateViseVelocity(piece);
      break;
    }
  }
  else
  {
    effect_velocity_delta_mult = 300.f;
  }

  if (state.state == e_gameEngine_State_LevelWarmup)
  {
    speed_multiplier = 1.5f;
    piece->velocity = vise_velocity;
  }

  float travelled_distance = g_fDeltaTime * piece->velocity * speed_multiplier;
  if (piece->piece_state == e_PieceData_State_Unknown8_W)
  {
    float current_distance = loaded_level->getCurrentDistance(piece->current_node_set, piece->current_node, piece->distance_in_current_node);
    _spawnViseFlare(&path_data[piece->current_node_set], current_distance);
  }

  if (piece->velocity != vise_velocity)
  {
    piece->velocity = g_fDeltaTime * effect_velocity_delta_mult + piece->velocity;

    bool unknown;
    if (effect_velocity_delta_mult < 0.f)
    {
      unknown = piece->velocity <= vise_velocity;
    }
    else
    {
      unknown = vise_velocity <= piece->velocity;
    }
    if (!unknown)
      piece->velocity = vise_velocity;
  }

  if (piece->velocity == vise_velocity)
  {
    piece->time_under_effect += g_iDeltaTime;
    if (piece->time_under_effect > piece->effect_total_time)
      _setPieceEffect(piece, piece->next_effect);
  }
  if (piece->piece_state != e_PieceData_State_Unknown8_W)
  {
    if (piece->piece_effect == e_PieceEffect_Reverse || piece->piece_effect == e_PieceEffect_Unknown4)
    {
      _updateVisePiece_Reverse(piece, travelled_distance);
    }
    else if (travelled_distance < 0.f)
    {
      _updateChainReactionPiece(piece, true);
    }
    else
    {
      _updateVisePiece_Forward(piece, travelled_distance);
    }
  }
}

// FUNCTION: LUXOR 0x00404120
void gameEngine::_updateVisePiece_Forward(_PieceData_s* previous_piece, float distance_travelled)
{
  _PieceData_s* current_piece = previous_piece->next;
  previous_piece->distance_in_current_node += distance_travelled;
  if(current_piece)
  {
    while(!_testGap(previous_piece, current_piece) || !_manualTestGap(previous_piece, current_piece))
    {
      // not in gap

      current_piece->current_node = previous_piece->current_node;
      float distance = uiGamePiece::s_getRadius(previous_piece->piece_type) + uiGamePiece::s_getRadius(current_piece->piece_type) + previous_piece->distance_in_current_node;
      // TODO: Debug(?) flags
      current_piece->distance_in_current_node = distance;
      if(current_piece->piece_state != e_PieceData_State_Collapsing)
      {
        _playCollidePathSound(previous_piece, current_piece);
        // TODO: gap flags
      }

      previous_piece = current_piece;
      current_piece = current_piece->next;
      if(!current_piece)
        return;
    }
    // TODO: gap flags
  }
}
// STUB: LUXOR 0x00404210
void gameEngine::_updateVisePiece_Reverse(_PieceData_s* piece, float distance_travelled)
{

}

// FUNCTION: LUXOR 0x00404D60
void gameEngine::_updatePiece_General(_PieceData_s* piece)
{
  if(piece->distance_travelled != 0.f)
  {
    float unknown_piece_distance_related_times_delta = g_fDeltaTime * 200.f;
    if(piece->distance_travelled >= 0.f)
    {
      fv2_t next_position;
      fv2_t next_dir;
      loaded_level->evalPath(next_position, next_dir, piece->next->current_node_set, piece->next->current_node, piece->next->distance_travelled + piece->next->distance_in_current_node);

      next_position.x += piece->next->position_offset.x;
      next_position.y += piece->next->position_offset.y;

      fv2_t current_position;
      loaded_level->evalPath(current_position, next_dir, piece->current_node_set, piece->current_node, piece->distance_travelled + piece->distance_in_current_node);

      current_position.x += piece->position_offset.x;
      current_position.y += piece->position_offset.y;

      float dist = fv2::distance(next_position, current_position);

      // original has fnstsw & 0x4100 == 0 here
      if(uiGamePiece::s_getRadius(piece->piece_type) + uiGamePiece::s_getRadius(piece->next->piece_type) > dist)
      {
        piece->distance_travelled -= unknown_piece_distance_related_times_delta;
        if(piece->distance_travelled > 0.f)
          piece->distance_travelled = 0.f;
      }
    }
    else
    {
      fv2_t previous_position;
      fv2_t previous_dir;
      loaded_level->evalPath(previous_position, previous_dir, piece->previous->current_node_set, piece->previous->current_node, piece->previous->distance_travelled + piece->previous->distance_in_current_node);

      previous_position.x += piece->previous->position_offset.x;
      previous_position.y += piece->previous->position_offset.y;

      fv2_t current_position;
      loaded_level->evalPath(current_position, previous_dir, piece->current_node_set, piece->current_node, piece->distance_travelled + piece->distance_in_current_node);

      current_position.x += piece->position_offset.x;
      current_position.y += piece->position_offset.y;

      float dist = fv2::distance(previous_position, current_position);

      if(uiGamePiece::s_getRadius(piece->piece_type) + uiGamePiece::s_getRadius(piece->previous->piece_type) > dist)
      {
        piece->distance_travelled += unknown_piece_distance_related_times_delta;
        if(piece->distance_travelled > 0.f)
          piece->distance_travelled = 0.f;
      }
    }
  }
}

// STUB: LUXOR 0x00403D20
void gameEngine::_setPieceEffect(_PieceData_s* piece, e_PieceEffect effect)
{
  piece->piece_effect = effect;
  piece->time_under_effect = 0;
  if(piece->piece_type == e_PieceData_PieceType_Vise)
  {
    switch(effect)
    {
    case e_PieceEffect_Unknown0:
      piece->effect_velocity_delta_mult = 200.f;
      piece->next_effect = e_PieceEffect_Unknown0;
      piece->effect_velocity_mult = 0.f;
      piece->effect_total_time = 0;
      break;
    case e_PieceEffect_Unknown1:
      piece->effect_velocity_mult = 1000.f;
      piece->effect_velocity_delta_mult = 200.f;
      piece->next_effect = e_PieceEffect_Unknown1;
      piece->effect_total_time = 0;
      break;
    case e_PieceEffect_Unknown2:
      piece->effect_velocity_mult = -1000.f;
      piece->effect_velocity_delta_mult = -200.f;
      piece->next_effect = e_PieceEffect_Unknown2;
      piece->effect_total_time = 0;
      break;
    case e_PieceEffect_Reverse:
      piece->effect_total_time = 3000;
      piece->effect_velocity_mult = -100.0f;
      piece->effect_velocity_delta_mult = -200.f;
      piece->next_effect = e_PieceEffect_Unknown4;
      piece->velocity = 0.0;
      break;
    case e_PieceEffect_Unknown4:
      piece->effect_velocity_delta_mult = -200.f;
      piece->next_effect = e_PieceEffect_Unknown0;
      piece->velocity = 0.f;
      piece->effect_velocity_mult = 0.f;
      piece->effect_total_time = 0;
      break;
    case e_PieceEffect_Slow:
    case e_PieceEffect_Stop:
      piece->effect_total_time = 3000;
      piece->effect_velocity_mult = 0.f;
      piece->effect_velocity_delta_mult = 200.f;
      piece->next_effect = e_PieceEffect_Unknown0;
      break;
    case e_PieceEffect_Unknown8:
      piece->effect_velocity_delta_mult = 0.f;
      piece->next_effect = e_PieceEffect_Unknown8;
      piece->effect_velocity_mult = 0.f;
      piece->effect_total_time = 0;
      break;
    }
  }
}

// FUNCTION: LUXOR 0x004035D0
void gameEngine::_setPieceState(_PieceData_s* piece, e_PieceData_State state)
{
  piece->piece_state = state;
  if(state == e_PieceData_State_Inserting)
  {
    piece->flags = static_cast<e_PieceData_Flags>(piece->flags | e_PieceData_Flags_Inserting);
  }
  else
  {
    piece->position_offset.x = 0.f;
    piece->position_offset.y = 0.f;
  }
}
// FUNCTION: LUXOR 0x00403600
void gameEngine::_setPieceFrame(_PieceData_s* piece)
{
  int frame_count = uiGamePiece::s_getFrameCount(piece->piece_type);
  unsigned int frame = mt_rand() % frame_count;
  piece->current_animation_frame = 0;
  piece->frame = (float)frame;
}

// STUB: LUXOR 0x00404CD0
bool gameEngine::_testGap(_PieceData_s* a, _PieceData_s* b)
{
  return false;
}

// FUNCTION: LUXOR 0x00404C50
bool gameEngine::_manualTestGap(_PieceData_s* a, _PieceData_s* b)
{
  if(a->piece_state != e_PieceData_State_Collapsing && b->piece_state != e_PieceData_State_Collapsing)
  {
    float radii = uiGamePiece::s_getRadius(a->piece_type) + uiGamePiece::s_getRadius(b->piece_type);

    float distance = loaded_level->evalDist(a->current_node_set, a->current_node, a->distance_in_current_node, b->current_node_set, b->current_animation_frame, b->distance_in_current_node);

    // pretty sure this is right, decompiled from the original uses fnstsw & 0x4100 to get the result of <=. Mac builds just do normal floating point comparisons without fnstsw (MSVC compiler setting probably)
    // e.g.
    /*
    unsigned short fp_state; // ax 
    __asm {
      fld distance // distance is already in st0 in original
      fcomp radii
      fnstsw fp_state
    }
    if((fp_state & 0x4100) != 0)
      return false;
    */

    if(radii <= distance)
      return false;
  }
  return true;
}

// FUNCTION: LUXOR 0x00404360
float gameEngine::_calculateViseVelocity(_PieceData_s* piece)
{
  _PieceData_s* current_piece = piece;
  for(current_piece = piece->next; current_piece; current_piece = current_piece->next)
  {
    if(current_piece->piece_state == e_PieceData_State_Collapsing)
      break;
    if(_testGap(piece, current_piece))
      break;
  }
  return _getLocalVelocity(current_piece);
}

// STUB: LUXOR 0x004043A0
float gameEngine::_getLocalVelocity(_PieceData_s* piece)
{
  return 200.f;
}

// FUNCTION: LUXOR 0x00403D00
float gameEngine::_evalDValue(_PieceData_s* piece, float distance)
{
  return piece->distance_travelled + piece->distance_in_current_node + distance;
}

// FUNCTION: LUXOR 0x00401740
void gameEngine::_update_game_init() 
{
  if(state.substate == e_gameEngine_SubState_Unknown7)
    _setState(e_gameEngine_State_LevelIntro);
}

// FUNCTION: LUXOR 0x00401750
void gameEngine::_update_level_intro()
{
  switch(state.substate)
  {
  case e_gameEngine_SubState_Unknown0:
    loadLevel(state.stage, state.level);
    setSubState(e_gameEngine_SubState_Unknown1);
    break;
  case e_gameEngine_SubState_Unknown5:
    state.time_spent_in_state += g_iDeltaTime;
    if(state.time_spent_in_state >= 2000) // level intro wait?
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
  switch(state.substate)
  {
  case e_gameEngine_SubState_Unknown1:
    setSubState(e_gameEngine_SubState_Unknown5);
    _spawnPaths();
    // TODO: set player state
    break;
  case e_gameEngine_SubState_Unknown5:
    _playLoopSpheresRoll();
    state.time_spent_in_state += g_iDeltaTime;

    if (state.time_spent_in_state >= 2000)
    {
      setSubState(e_gameEngine_SubState_Unknown7);
    }

    break;
  case e_gameEngine_SubState_Unknown7:
    _setState(e_gameEngine_State_Play);
    // TODO: another player thing
    break;
  }
  _updatePaths();
}

// STUB: LUXOR 0x00401840
void gameEngine::_update_play()
{
  _updatePaths();

  //dumpWidgetTree(this->game_piece_pool[0]->parent->parent->parent->parent, 0);
  //__debugbreak();
}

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
  switch(state.state)
  {
  
  case e_gameEngine_State_Paused:
    return;
  case e_gameEngine_State_LevelComplete:
    if(state.substate != e_gameEngine_SubState_Unknown14)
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

// FUNCTION: LUXOR 0x00403280
void gameEngine_Demo::_update_level_warmup()
{
  switch(state.substate)
  {
  case e_gameEngine_SubState_Unknown1:
    _spawnPaths();
    setSubState(e_gameEngine_SubState_Unknown5);
    break;
  case e_gameEngine_SubState_Unknown5:
    this->state.time_spent_in_state += g_iDeltaTime;
    if (this->state.time_spent_in_state >= 2000)
    {
      setSubState(e_gameEngine_SubState_Unknown7);
    }
    break;
  case e_gameEngine_SubState_Unknown7:
    _setState(e_gameEngine_State_Play);
    break;
  }
  _updatePaths();
}

// FUNCTION: LUXOR 0x004032F0
void gameEngine_Demo::_update_play()
{
  _updatePaths();
}
