#include "uistagemap.h"

#include "gfxsubsystem.h"
#include "logger.h"
#include "platform.h"
#include "commandline.h"

#include <string.h>

// FUNCTION: LUXOR 0x00414C20
uiStageMap::uiStageMap()
{
  depthbutton = 0;
  stagecount = 0;
  stagedata = nullptr;
  rgstages = nullptr;
  tstagename = nullptr;
  tstagenum = nullptr;
  tmapname = nullptr;

  mapcount = 0;
  mapnames = nullptr;
  ingame_bool = false;
  currentstage = 1;

  levelpsys = -1;
  levelpsysinstance = -1;
  stagepsys = -1;
  stagepsysinstance = -1;
  stagecompletepsys = -1;
  stagecompletepsysinstance = -1;
}

// FUNCTION: LUXOR 0x00416150
void uiStageMap::_render(int a1, int a2)
{
  uiVisualWidget::_render(a1, a2);

  if(levelpsysinstance != -1)
    g_gfx->psemit(depthbutton + 1, levelpsysinstance, 1.f);
  if(stagepsysinstance != -1)
    g_gfx->psemit(depthbutton + 1, stagepsysinstance, 1.f);
  if(stagecompletepsysinstance != -1)
    g_gfx->psemit(depthbutton + 2, stagecompletepsysinstance, 1.f);
}

// FUNCTION: LUXOR 0x00415BE0
void uiStageMap::_update(int a1, int a2)
{
  uiVisualWidget::_update(a1, a2);

  int i;

  for(i = 0; i < stagecount; i++)
  {
    if(i >= currentstage)
    {
      stagedata[i].stagebutton->disable();
    } else
    {
      stagedata[i].stagebutton->enable();
    }
  }

  int rgstage = rgstages->getValue();
  rgstage = min(1, max(rgstage, currentstage));
  rgstages->setValue(rgstage);

  int selectedstageindex = rgstage - 1;
  selectedstage = selectedstageindex + 1;

  selectedlevel = stagedata[selectedstageindex].levelradiogroup->getValue();
  if(selectedlevel < 1)
    selectedlevel = 1;
  stagedata[selectedstageindex].levelradiogroup->setValue(selectedlevel);

  for(i = 0; i < stagecount; i++)
  {
    if(i != selectedstageindex)
      stagedata[i].levelradiogroup->setValue(-1);
    
    if(i <= selectedstageindex)
    {
      stagedata[i].levelradiogroup->setWidgetStates(true, true, true, true);
    } else
    {
      stagedata[i].levelradiogroup->setWidgetStates(false, false, false, true);
    }

    for(int j = 0; j < stagedata[i].levelcount; j++)
    {
      if(i < selectedstageindex)
      {
        if(i != selectedstageindex || j < selectedlevel)
        {
          stagedata[i].levelbuttons[j]->setWidgetStates(true, true, true, true);
        } else
        {
          stagedata[i].levelbuttons[j]->setWidgetStates(true, true, false, true);
        }
      }
    }
  }

  tstagename->print(0, stagedata[selectedstage-1].stagename);
  tstagenum->print(0, "STAGE %d-%d", selectedstage, selectedlevel);
  //tmapname->print(0, mapnames[stagedata[selectedstage-1].leveldata[selectedlevel-1]])
}

// FUNCTION: LUXOR 0x00414E80
void uiStageMap::_parseParams(Parser* parser, char* token)
{
  if(parser->ParamEqualsBoolean(token, "ingame", &ingame_bool))
  {
    // stagecount is usually always zero here.
    // really strange for the game to do this, this allocation will get leaked once the stagecount value is read from params.
    stagedata = MEMORYMGR_NEW_ARR(MEMORY_BANK_UI, uiStageMap_StageData, stagecount, "uistagemap.cpp", 105);
    return;
  }
  if(!stricmp(token, "levelpsys"))
  {
    if(parser->GetEqualsToken())
    {
      const char* psys = parser->GetToken(" ");
      levelpsys = g_gfx->createParticleSystem(psys);
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^CFFFF00levelpsys = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "stagecompletepsys"))
  {
    if(parser->GetEqualsToken())
    {
      const char* psys = parser->GetToken(" ");
      stagecompletepsys = g_gfx->createParticleSystem(psys);
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^CFFFF00stagecompletepsys = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "stagepsys"))
  {
    if(parser->GetEqualsToken())
    {
      const char* psys = parser->GetToken(" ");
      stagepsys = g_gfx->createParticleSystem(psys);
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^CFFFF00stagepsys = \"string\"^c\"\n");
    }
    return;
  }
  if(parser->ParamEqualsInt32(token, "stagecount", &stagecount))
  {
    stagedata = MEMORYMGR_NEW_ARR(MEMORY_BANK_UI, uiStageMap_StageData, stagecount, "uistagemap.cpp", 158);
    return;
  }
  if(parser->ParamEqualsInt32(token, "mapcount", &mapcount))
  {
    mapnames = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, char*, mapcount, "uistagemap.cpp", 163);
    memset(mapnames, 0, sizeof(char*) * mapcount);
    return;
  }
  if(!stricmp(token, "depthbutton"))
  {
    if (parser->GetEqualsToken())
    {
      const char* depth = parser->GetToken(" ");
      depthbutton = uiWidget::s_getDepthValue(depth);
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00depthbutton = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "rgstages"))
  {
    if(parser->GetEqualsToken())
    {
      const char* widgetpath = parser->GetToken(" ");
      rgstages = (uiRadioGroup*)this->getWidget(widgetpath, 0);
      if(rgstages)
      {
        rgstages->setValue(1);
      } else
      {
        udLogger::log(LOGGER_ERROR, "...rgstages: \"^C00FF00%s^c does not exist.\n", widgetpath);
      }
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00rgstages = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "tstagename"))
  {
    if(parser->GetEqualsToken())
    {
      const char* widgetpath = parser->GetToken(" ");
      tstagename = (uiTextWidget*)this->getWidget(widgetpath, 0);
      if(!tstagename)
      {
        udLogger::log(LOGGER_ERROR, "...tstagename: \"^C00FF00%s^c does not exist.\n", widgetpath);
      }
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00tstagename = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "tstagenum"))
  {
    if(parser->GetEqualsToken())
    {
      const char* widgetpath = parser->GetToken(" ");
      tstagenum = (uiTextWidget*)this->getWidget(widgetpath, 0);
      if(!tstagenum)
      {
        udLogger::log(LOGGER_ERROR, "...tstagenum: \"^C00FF00%s^c does not exist.\n", widgetpath);
      }
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00tstagenum = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "tmapname"))
  {
    if(parser->GetEqualsToken())
    {
      const char* widgetpath = parser->GetToken(" ");
      tmapname = (uiTextWidget*)this->getWidget(widgetpath, 0);
      if(!tmapname)
      {
        udLogger::log(LOGGER_ERROR, "...tmapname: \"^C00FF00%s^c does not exist.\n", widgetpath);
      }
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00tmapname = \"string\"^c\"\n");
    }
    return;
  }
  if(!stricmp(token, "stage"))
  {
    int stageindex;
    if(sscanf(parser->GetToken(" "), "%d", &stageindex) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00stage id = x y sprite \"string\" (extra x y)^c\"\n"); return; }
    stageindex -= 1;
    if(!parser->GetEqualsToken()) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00stage id = x y sprite \"string\" (extra x y)^c\"\n"); return; }
    int stage_x;
    int stage_y;
    if(sscanf(parser->GetToken(" "), "%d", &stage_x) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00stage id = x y sprite \"string\" (extra x y)^c\"\n"); return; }
    if(sscanf(parser->GetToken(" "), "%d", &stage_y) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00stage id = x y sprite \"string\" (extra x y)^c\"\n"); return; }
    if(sscanf(parser->GetToken(" "), "%d", &stagedata[stageindex].levelcount) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00stage id = x y sprite \"string\" (extra x y)^c\"\n"); return; }

    int* leveldata = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, int, stagedata[stageindex].levelcount, "uistagemap.cpp", 288);
    stagedata[stageindex].leveldata = leveldata;

    if(!leveldata)
    {
      udLogger::log(LOGGER_ERROR, "...uiStageMap::_parseParams(): Out of memory\n");
      return;
    }
    memset(leveldata, 0, sizeof(int) * stagedata[stageindex].levelcount);

    uiGameButton_Level** levelbuttons = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, uiGameButton_Level*, stagedata[stageindex].levelcount, "uistagemap.cpp", 297);
    stagedata[stageindex].levelbuttons = levelbuttons;

    if(!levelbuttons)
    {
      udLogger::log(LOGGER_ERROR, "...uiStageMap::_parseParams(): Out of memory\n");
      return;
    }
    memset(levelbuttons, 0, sizeof(uiGameButton_Level*) * stagedata[stageindex].levelcount);

    uiRadioGroup* radiogroup = MEMORYMGR_NEW(MEMORY_BANK_UI, uiRadioGroup, "uistagemap.cpp", 304)();

    stagedata[stageindex].levelradiogroup = radiogroup;

    if(!radiogroup)
    {
      udLogger::log(LOGGER_ERROR, "...uiStageMap::_parseParams(): Out of memory\n");
      return;
    }

    rgstages->addChild(radiogroup, true);

    uiGameButton_Level* stagebutton = MEMORYMGR_NEW(MEMORY_BANK_UI, uiGameButton_Level, "uistagemap.cpp", 316)();

    stagedata[stageindex].stagebutton = stagebutton;

    if(!stagebutton)
    {
      udLogger::log(LOGGER_ERROR, "...uiStageMap::_parseParams(): Out of memory\n");
      return;
    }

    char buttonname[128];
    _snprintf(buttonname, sizeof(buttonname)-1, "%s_stage%d", this->name, stageindex+1);
    uiWidget_setName(stagebutton, buttonname);

    stagebutton->x_pos = stage_x;
    stagebutton->y_pos = stage_y;
    stagebutton->setSprite(parser->GetToken(" "), 0, 0, false);
    WIDGET_SET_FLAG(stagebutton, UIB_PRESSED | UIB_HOVER);
    stagebutton->setValue(stageindex + 1);

    if(ingame_bool)
      stagebutton->setCanInteract(true);

    rgstages->addChild(stagebutton, true);

    _snprintf(stagedata[stageindex].stagename, sizeof(stagedata[stageindex].stagename)-1, parser->GetString());


    // TODO: parse extra data

    return;
  }
  if(!stricmp(token, "level"))
  {
    int stageindex;
    if(sscanf(parser->GetToken(" "), "%d", &stageindex) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00level stage id = x y\n"); return; }
    stageindex -= 1;
    int levelindex;
    if(sscanf(parser->GetToken(" "), "%d", &levelindex) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00level stage id = x y\n"); return; }
    levelindex -= 1;
    if(!parser->GetEqualsToken()) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00level stage id = x y\n"); return; }
    int level_x;
    int level_y;
    if(sscanf(parser->GetToken(" "), "%d", &level_x) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00level stage id = x y\n"); return; }
    if(sscanf(parser->GetToken(" "), "%d", &level_y) != 1) { udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00level stage id = x y\n"); return; }

    _loadMapName(stageindex + 1, levelindex + 1);

    uiGameButton_Level* button = MEMORYMGR_NEW(MEMORY_BANK_UI, uiGameButton_Level, "uistagemap.cpp", 420)();

    stagedata[stageindex].levelbuttons[levelindex] = button;

    button->x_pos = level_x;
    button->y_pos = level_y;

    button->setSprite("data/sprites/dialogs/button_level.spr", 0, 0, false);
    button->depth = depthbutton;
    WIDGET_SET_FLAG(button, UIB_PRESSED | UIB_HOVER);
    button->setValue(levelindex + 1);

    stagedata[stageindex].levelradiogroup->addChild(button, true);

    // TODO: "-unlocklevels"

    return;
  }
  
  uiVisualWidget::_parseParams(parser, token);
}

// FUNCTION: LUXOR 0x004161E0
void uiStageMap::_loadMapName(int stage, int level)
{
  const char* mapname = _getMapName(stage, level);

  int i;
  for(i = 0; i < mapcount; i++)
  {
    if(!mapnames[i])
      break;
    if(!stricmp(mapnames[i], mapname))
      break;
  }
  if(i < mapcount)
  {
    if(!mapnames[i])
    {
      size_t len = strlen(mapname) + 1;
      mapnames[i] = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, char, len, "uistagemap.cpp", 652);
      strncpy(mapnames[i], mapname, len);
    }
    stagedata[stage - 1].leveldata[level - 1] = i;
  } else
  {
    udLogger::log(LOGGER_ERROR, "..._loadMapName( %d, %d ): Not enough maps allocated.\n", stage, level);
  }
}

// FUNCTION: LUXOR 0x004162D0
const char* uiStageMap::_getMapName(int stage, int level)
{
  static char mapName[0x80];

  // TODO: implement
  mapName[0] = '\x00';

  return mapName;
}

// FUNCTION: LUXOR 0x00416550
int uiStageMap::getStage()
{
  return rgstages->getValue();
}

// FUNCTION: LUXOR 0x00416560
int uiStageMap::getLevel()
{
  int stage = getStage();
  DECOMP_ASSERT(stage != -1);
  return stagedata[stage - 1].levelradiogroup->getValue();
}

// FUNCTION: LUXOR 0x00416580
int uiStageMap::getStageValue()
{
  return stagevalue;
}

// FUNCTION: LUXOR 0x00416590
int uiStageMap::getLevelValue()
{
  return levelvalue;
}

// FUNCTION: LUXOR 0x004164C0
void uiStageMap::setStageAndLevel(int stage, int level)
{
  rgstages->setValue(stage);
  stagedata[stage - 1].levelradiogroup->setValue(level);

  int stage_ = getStage();
  stagevalue = stage_;
  selectedstage = stage_;

  int level_ = getLevel();
  levelvalue = level_;
  selectedlevel = level_;

  // TODO: _killStageCompletePsys();
  // TODO: _killStagePsys();
}
