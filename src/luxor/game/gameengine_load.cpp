#include "gameengine.h"

#include "file.h"
#include "logger.h"
#include "platform.h"
#include "core_parser.h"
#include "rand.h"

#include <stdio.h>




// FUNCTION: LUXOR 0x00405040
void gameEngine::_unloadLevel()
{
  _freeAllGamePieces();
  _killAllCollapses();
  _cleanupPowerups();
  if(loaded_level)
  {
    // phys stuff

    loaded_level->detachFromParent();
    loaded_level->destroy(true);
    loaded_level = nullptr;
  }
}

// GLOBAL: LUXOR 0x00422290
static const char s_defaultRules[] = "data/maps/thewrathofset/map.ui";

// FUNCTION: LUXOR 0x004050D0
bool gameEngine::_loadLevelScript(const char *file)
{
  _unloadLevel();
  _resetData();
  memcpy(leveluifilepath, s_defaultRules, sizeof(leveluifilepath));
  _loadLevelRulesFile(file);
  _loadPowerupsFile("powerups.txt");

  TEMPLOG("[gameEngine::_loadLevelScript] loading level ui: %s\n", leveluifilepath);

  uiWidget* levelui = g_ui->loadUI(leveluifilepath);
  this->loaded_level = (uiGameLevel*)levelui;

  if(levelui)
  {
    mainuidisplaywidget->addChild(levelui, true);

    loaded_level->setGameEngine(this);
    num_paths = loaded_level->pathCount();

    for (int i = 0; i < num_paths; i++)
    {
      loaded_level->setViseTrigger(i, levelrule_viseSpawnDistance[i]);
      loaded_level->setMidTrigger(i, levelrule_midStartDistance[i], levelrule_midEndDistance[i]);
      loaded_level->node_sets[i].path_win_dist = 0.f;
    }

    // TODO: player related

    loaded_level->buildCollisionDatabase();

    return true;
  } else
  {
    udLogger::log(LOGGER_ERROR, "_loadLevelScript(): script not found: %s\n", file);
    return false;
  }

}

// FUNCTION: LUXOR 0x004052B0
bool gameEngine::loadLevel(int stage, int level)
{
  char path[127];
  
  _snprintf(path, sizeof(path), "level_%d_%d.lvl", stage, level);

  return _loadLevelScript(path);
}


// FUNCTION: LUXOR 0x00405300
bool gameEngine::_loadLevelRulesFile(const char *file)
{
  TEMPLOG("[gameEngine::_loadLevelRulesFile] %s\n", file);

  char levelfilepath[128];

  _snprintf(levelfilepath, sizeof(levelfilepath)-1, "%s/%s", "data/levels", file);

  _MjzFileType_s* levelfilehandle = File::open(levelfilepath, "rb");

  if(!levelfilehandle)
  {
    udLogger::log(LOGGER_INFO, "^CFF0000_loadLevelRulesFile:^c File Not Found: \"^CFFFF00%s^c\"\n", file);
    return false;
  }

  int length = File::getLength(levelfilehandle) + 1;

  char* filebuffer = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, char, length, "gameengine_load.cpp", 336);

  if(!filebuffer)
  {
    udLogger::log(LOGGER_ERROR, "^CFF0000_loadLevelRulesFile:^c ^CFF0000Memory Allocation Error^c %s\n", levelfilepath);
    return true;
  }

  memset(filebuffer, 0, length);

  if(File::read(filebuffer, length - 1, 1, levelfilehandle) == 1)
  {
    filebuffer[length - 1] = '\x00';
    File::close(levelfilehandle);

    Parser* parser = MEMORYMGR_NEW(MEMORY_BANK_MAIN, Parser, "gameengine_load.cpp", 353)(filebuffer);

    if(parser)
    {
      while(parser->ParseLine())
        _parseRulesEntry(parser);
      OBJECT_DESTROY(parser, true);
    }

  } else
  {
    udLogger::log(LOGGER_ERROR, "^CFF0000_loadLevelRulesFile:^c ^CFF0000File I/O Error:^c %s\n", levelfilepath);
  }

  g_MemoryPtr->free(MEMORY_BANK_MAIN, filebuffer);
  // TODO: LUXOR AR _applyDifficulty here
  return true;
}

bool gameEngine::_parseRulesEntry(Parser* parser)
{
  char* token = parser->GetToken(" ");
  if(!token)
    return false;

  char mapfilefromparser[128];
  char mapfile[128];

  if(parser->ParamEqualsString(token, "mapFile", mapfilefromparser, sizeof(mapfilefromparser)))
  {
    size_t len = strlen(mapfilefromparser) + 1;
    size_t curr = 0;

    if(len - 1 > 0)
    {
      for(int i = 0; i < len - 1; i++)
      {
        char c = mapfilefromparser[i];
        if(c != ' ' && c != '\'')
        {
          mapfile[curr] = c;
          curr++;
        }
      }
    }

    mapfile[curr] = '\x00';

    _snprintf(leveluifilepath, sizeof(leveluifilepath) - 1, "%s/%s/%s", "data/maps", mapfile, "map.ui");
    return true;
  }
  parser->ParamEqualsInt32(token, "winCondition", &this->levelrule_winCondition);
  parser->ParamEqualsInt32(token, "viseGroupCount", &this->levelrule_viseGroupCount);
  parser->ParamEqualsFloat32(token, "viseMinSpeed", &this->levelrule_viseMinSpeed);
  parser->ParamEqualsFloat32(token, "viseMaxSpeed", &this->levelrule_viseMaxSpeed);
  parser->ParamEqualsFloat32(token, "viseMidMaxSpeed", &this->levelrule_viseMidMaxSpeed);
  parser->ParamEqualsFloat32(token, "viseMidMinSpeed", &this->levelrule_viseMidMinSpeed);
  parser->ParamEqualsFloat32_2(token, "viseSpeedMaxBzLerp", &this->levelrule_viseSpeedBzLerp_0, &this->levelrule_viseSpeedBzLerp_1);
  parser->ParamEqualsFloat32_2(token, "viseSpeedMidBzLerp", &this->levelrule_viseSpeedBzLerp_0, &this->levelrule_viseSpeedBzLerp_1);
  parser->ParamEqualsFloat32_2(token, "viseSpeedMinBzLerp", &this->levelrule_viseSpeedBzLerp_0, &this->levelrule_viseSpeedBzLerp_1);
  parser->ParamEqualsFloat32(token, "viseSpawnDistance_1", &this->levelrule_viseSpawnDistance[0]);
  parser->ParamEqualsFloat32(token, "midStartDistance_1", &this->levelrule_midStartDistance[0]);
  parser->ParamEqualsFloat32(token, "midEndDistance_1", &this->levelrule_midEndDistance[0]);
  parser->ParamEqualsFloat32(token, "viseSpawnDistance_2", &this->levelrule_viseSpawnDistance[1]);
  parser->ParamEqualsFloat32(token, "midStartDistance_2", &this->levelrule_midStartDistance[1]);
  parser->ParamEqualsFloat32(token, "midEndDistance_2", &this->levelrule_midEndDistance[1]);
  parser->ParamEqualsBoolean(token, "spawnColor_1", &this->levelrule_spawnColor_1);
  parser->ParamEqualsBoolean(token, "spawnColor_2", &this->levelrule_spawnColor_2);
  parser->ParamEqualsBoolean(token, "spawnColor_3", &this->levelrule_spawnColor_3);
  parser->ParamEqualsBoolean(token, "spawnColor_4", &this->levelrule_spawnColor_4);
  parser->ParamEqualsBoolean(token, "spawnColor_5", &this->levelrule_spawnColor_5);
  parser->ParamEqualsBoolean(token, "spawnColor_6", &this->levelrule_spawnColor_6);
  parser->ParamEqualsBoolean(token, "spawnColor_7", &this->levelrule_spawnColor_7);
  parser->ParamEqualsBoolean(token, "powerup_reverse", &this->levelrule_powerup_reverse);
  parser->ParamEqualsBoolean(token, "powerup_slow", &this->levelrule_powerup_slow);
  parser->ParamEqualsBoolean(token, "powerup_stop", &this->levelrule_powerup_stop);
  parser->ParamEqualsBoolean(token, "powerup_shotspeed", &this->levelrule_powerup_shotspeed);
  parser->ParamEqualsBoolean(token, "powerup_lightning", &this->levelrule_powerup_lightning);
  parser->ParamEqualsBoolean(token, "powerup_bomb", &this->levelrule_powerup_bomb);

  if(parser->ParamEqualsBoolean(token, "powerup_colorbomb", &this->levelrule_powerup_colorbomb))
  {
    this->levelrule_powerup_colorbomb_1 = this->levelrule_powerup_colorbomb_2 =
      this->levelrule_powerup_colorbomb_3 = this->levelrule_powerup_colorbomb_4 =
      this->levelrule_powerup_colorbomb_5 = this->levelrule_powerup_colorbomb_6 =
      this->levelrule_powerup_colorbomb;
  }

  parser->ParamEqualsBoolean(token, "powerup_wild", &this->levelrule_powerup_wild);
  parser->ParamEqualsBoolean(token, "reward_gem_1", &this->levelrule_reward_gem_1);
  parser->ParamEqualsBoolean(token, "reward_gem_2", &this->levelrule_reward_gem_2);
  parser->ParamEqualsBoolean(token, "reward_gem_3", &this->levelrule_reward_gem_3);
  parser->ParamEqualsBoolean(token, "reward_gem_4", &this->levelrule_reward_gem_4);
  parser->ParamEqualsBoolean(token, "reward_gem_5", &this->levelrule_reward_gem_5);
  parser->ParamEqualsBoolean(token, "reward_gem_6", &this->levelrule_reward_gem_6);
  parser->ParamEqualsBoolean(token, "reward_gem_7", &this->levelrule_reward_gem_7);
  parser->ParamEqualsBoolean(token, "reward_gem_8", &this->levelrule_reward_gem_8);
  parser->ParamEqualsBoolean(token, "reward_gem_9", &this->levelrule_reward_gem_9);
  parser->ParamEqualsBoolean(token, "reward_gem_10", &this->levelrule_reward_gem_10);
  parser->ParamEqualsBoolean(token, "reward_gem_11", &this->levelrule_reward_gem_11);
  parser->ParamEqualsBoolean(token, "reward_gem_12", &this->levelrule_reward_gem_12);
  parser->ParamEqualsBoolean(token, "reward_gem_13", &this->levelrule_reward_gem_13);
  parser->ParamEqualsBoolean(token, "reward_gem_14", &this->levelrule_reward_gem_14);
  parser->ParamEqualsBoolean(token, "reward_gem_15", &this->levelrule_reward_gem_15);

  return false;
}

// FUNCTION: LUXOR 0x00405B00
bool gameEngine::_loadPowerupsFile(const char *file)
{
  TEMPLOG("[gameEngine::_loadPowerupsFile] %s\n", file);

  char levelpath[0x80];
  _snprintf(levelpath, sizeof(levelpath) - 1, "%s/%s", "data/levels", file);

  _MjzFileType_s* f = File::open(levelpath, "rb");

  if(f)
  {
    size_t buffersize = File::getLength(f) + 1;
    char* buffer = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, char, buffersize, "gameengine_load.cpp", 544);

    if(buffer)
    {
      memset(buffer, 0, buffersize);
      if(File::read(buffer, buffersize - 1, 1, f) == 1)
      {
        buffer[buffersize - 1] = '\x00';
        File::close(f);

        Parser* parser = MEMORYMGR_NEW(MEMORY_BANK_MAIN, Parser, "gameengine_load.cpp", 561)(buffer);

        if(parser)
        {
          while (parser->ParseLine())
            _parsePowerupsEntry(parser);
          OBJECT_DESTROY(parser, true);
        }
      } else
      {
        udLogger::log(LOGGER_ERROR, "^CFF0000_loadPowerupsFile:^c ^CFF0000File I/O Error:^c %s\n", levelpath);
      }
      g_MemoryPtr->free(MEMORY_BANK_MAIN, buffer);
    } else
    {
      udLogger::log(LOGGER_ERROR, "^CFF0000_loadPowerupsFile:^c ^CFF0000Memory Allocation Error^c %s\n", levelpath);
    }
    return true;
  } else
  {
    udLogger::log(LOGGER_INFO, "^CFF0000_loadPowerupsFile:^c File Not Found: \"^CFFFF00%s^c\"\n", levelpath);
    return false;
  }
}

// FUNCTION: LUXOR 0x00405CC0
bool gameEngine::_parsePowerupsEntry(Parser *parser)
{
  char* token = parser->GetToken(" ");
  if(!token)
    return false;
  
  if(parser->ParamEqualsInt32(token, "spawn_reverse", &powerups_spawn_reverse)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_slow", &powerups_spawn_slow)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_stop", &powerups_spawn_stop)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_speed_shot", &powerups_spawn_speed_shot)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_lightning", &powerups_spawn_lightning)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_bomb", &powerups_spawn_bomb)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_color_bomb", &powerups_spawn_color_bomb)) return true;
  if(parser->ParamEqualsInt32(token, "spawn_wild", &powerups_spawn_wild)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_coin", &powerups_scoring_coin)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_1", &powerups_scoring_gem_1)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_2", &powerups_scoring_gem_2)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_3", &powerups_scoring_gem_3)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_4", &powerups_scoring_gem_4)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_5", &powerups_scoring_gem_5)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_6", &powerups_scoring_gem_6)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_7", &powerups_scoring_gem_7)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_8", &powerups_scoring_gem_8)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_9", &powerups_scoring_gem_9)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_10", &powerups_scoring_gem_10)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_11", &powerups_scoring_gem_11)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_12", &powerups_scoring_gem_12)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_13", &powerups_scoring_gem_13)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_14", &powerups_scoring_gem_14)) return true;
  if(parser->ParamEqualsInt32(token, "scoring_gem_15", &powerups_scoring_gem_15)) return true;
  
  return false;
}

// FUNCTION: LUXOR 0x004034D0
void gameEngine::_freeAllGamePieces()
{
  _auditGamePieces();
  for(int i = 0; i < num_paths; i++)
  {
    _PieceData_s* piece = path_data[i].first_piece;
    while(piece)
    {
      _PieceData_s* next = piece->next;
      _freeGamePiece(&path_data[i], piece);
      piece = next;
    }
  }

  int num_free = 0;
  _PieceData_s* last_free = last_free_piece_data;
  while(last_free)
  {
    last_free = last_free->next;
    num_free++;
  }
  if(num_free != GamePiecesPoolSize)
    udLogger::log(LOGGER_INFO, "_freeAllGamePieces(): %d game pieces unlinked from dead pool.\f", GamePiecesPoolSize - num_free);
}

// STUB: LUXOR 0x00402D10
void gameEngine::_killAllCollapses() {}

// STUB: LUXOR 0x00407020
void gameEngine::_cleanupPowerups() {}

// FUNCTION: LUXOR 0x004012D0
void gameEngine::_resetData()
{
  mt_srand(Platform::GetTime());
  _freeAllScores();

  // buffer1_2

  showMap(false);
}

void gameEngine::_freeAllScores() {}

