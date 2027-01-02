#include "gamemenustate.h"

#include "platform.h"
#include "file.h"
#include "logger.h"

#include "snd3dsubsystem.h"

#include "uiwidget.h"
#include "uigamepiece.h"
#include "uigamepiece_collapse.h"
#include "uiplayerbase.h"
#include "uibullet.h"
#include "uipowerup.h"
#include "uistagemap.h"

#include <cassert>

// FUNCTION: LUXOR 0x0040D780
bool gameMenuState::_update_init()
{
  static unsigned int timeStart = 0;
  if(timeStart == 0)
    timeStart = Platform::GetTime();
  
  if(!workermainthread)
  {
    workermainthread = MEMORYMGR_NEW(MEMORY_BANK_MAIN, Thread, "gamemenustate_load.cpp", 855)();

    workermainthread->start(_startWorkerMainThread, this);
  }
  if(!workerhsthread)
  {
    // worker highscore thread
    workerhsthread = MEMORYMGR_NEW(MEMORY_BANK_MAIN, Thread, "gamemenustate_load.cpp", 861)();

    workerhsthread->start(_startWorkerHSThread, this);
  }

  switch(this->substate)
  {
  case e_gameMenuState_SubState_Initialize_Unknown0:
    if(g_ui->topDialog() != this->splashui)
      return true;
    if(!this->splashframelogo)
    {
      _setSubState(e_gameMenuState_SubState_Initialize_Unknown1);
      return true;
    }

    // TODO: commandline logoX, logoY, logoSprite, etc. stuff

    if(false)
    {

    }
    else
    {
      this->splashframelogo->setWidgetStates(false, false, false, true);
    }

    _setSubState(e_gameMenuState_SubState_Initialize_Unknown1);
    return true;
  case e_gameMenuState_SubState_Initialize_Unknown1:
    if(this->toplevelui)
    {
      if(this->splashplaybuttonpressed)
      {
        _setSubState(e_gameMenuState_SubState_Initialize_Unknown2);
        this->splashframebuttonplay->setInputFocus(false, true);
      } else
      {
        this->splashframebuttonplay->x_pos = 264;
        this->splashframebuttonplay->y_pos = 161;
        this->splashframebuttonplay->setInputFocus(true, true);
      }
    }
    else
    {
      if(g_ui->topDialogIsIdle(splashui))
        Platform::Sleep(33);
      this->splashframebuttonplay->setInputFocus(false, true);
    }
    return true;
    break;
  case e_gameMenuState_SubState_Initialize_Unknown2:
    if(!workermainthread)
      return true;
    if(!workermainthread->getThreadHandle())
      return true;
    if(!workermainthread->isThreadCompleted())
      return true;
    workermainthread->cleanup();
    if(!workerhsthread)
      return true;
    if(!workerhsthread->getThreadHandle())
      return true;
    if(!workerhsthread->isThreadCompleted())
      return true;
    workerhsthread->cleanup();

    if(!toplevelui)
      return false;
    g_ui->popDialog(splashui, true);

    _setSubState(e_gameMenuState_SubState_Initialize_Unknown3);
    break;
  case e_gameMenuState_SubState_Initialize_Unknown3:
    if(g_ui->topDialog())
      return true;

    toplevelui->setWidgetStates(true, true, true, false);
    g_ui->setTopLevelWidget(toplevelui);

    if(workermainthread)
    {
      OBJECT_DESTROY(workermainthread, true);
      workermainthread = nullptr;
    }
    if(workerhsthread)
    {
      OBJECT_DESTROY(workerhsthread, true);
      workerhsthread = nullptr;
    }
    if(splashui)
    {
      splashui->destroy(true);
      splashui = nullptr;
    }
    _setState(e_gameMenuState_State_MainMenu, false);
    // dword_4289BC
    udLogger::log(LOGGER_INFO, "Total Load Time: %d\n", Platform::GetTime() - timeStart);
    return true;
    break;
  }
  return true;
}


// FUNCTION: LUXOR 0x0040DCE0
unsigned int __stdcall gameMenuState::_startWorkerMainThread(void *data)
{
  udLogger::registerClient("^C0000FFWorkerMain^c");
  g_gfx->registerThread("^C0000FFWorkerMain^c");
  File::registerThread();
  uiWidget::registerProgCb(s_loadProgressCb, data);
  ((gameMenuState*)data)->_initMain();
  uiWidget::registerProgCb(0, 0);
  File::unregisterThread();
  g_gfx->unregisterThread("^C0000FFWorkerMain^c");
  return 0;
}


// FUNCTION: LUXOR 0x0040DD50
void gameMenuState::_initMain()
{
  TEMPLOG("gameMenuState::_initMain\n");
  g_snd3d->loadSoundLibrary("data/music/music.sl3");
  g_snd3d->loadSoundLibrary("data/sound/sounds.sl3");
  g_snd3d->startPlaylist("music_menu", nullptr, true);

  if (!uiGamePiece::s_init())
    return;
  if (!uiPlayerBase::s_init())
    return;
  if (!uiBullet::s_init())
    return;
  if (!uiGamePiece_Collapse::s_init())
    return;
  if (!uiPowerup::s_init())
    return;

  uiWidget::registerProgCb(s_loadProgressCb, this);
  this->toplevelui = g_ui->loadUI("data/uiscript/toplevel.ui");

  if(!toplevelui)
    return;

  int i;

#define DECOMP_CHECK_NULL_GAME_ELEMENT(name, var) if(!var && strcmp(name, "") != 0) TEMPLOG("[gameMenuState::_initMain] Couldn't resolve UI element %s\n", name);

  #define POPULATE_GAME_ELEMENTS_ARRAY(widgetmap, destinationvariable, size, desttype) \
  \
  for(i = 0; i < size; i++) \
  { \
    uiWidget* widget = toplevelui->getWidget(widgetmap[i].widgetname, 0); \
    destinationvariable[i] = (desttype*)widget; \
    DECOMP_CHECK_NULL_GAME_ELEMENT(widgetmap[i].widgetname, widget); \
    if(widget) \
      widget->assignCallbacks(&widgetmap[i], this); \
  }

  POPULATE_GAME_ELEMENTS_ARRAY(_s_miscWidgetMap, miscwidgets, TOP_LEVEL_MISC_WIDGETS_LENGTH, uiWidget);

  ingameprogressbar = (uiProgressBar*)toplevelui->getWidget("TopLevel.Game.Hud.Frame.Progress", 0);

  POPULATE_GAME_ELEMENTS_ARRAY(_s_buttonWidgetMap, toplevelbuttonwidgets, TOP_LEVEL_BUTTON_WIDGETS_LENGTH, uiButton);
  POPULATE_GAME_ELEMENTS_ARRAY(_s_dialogWidgetMap, topleveluidialogs, TOP_LEVEL_DIALOGS_LENGTH, uiDialog);
  POPULATE_GAME_ELEMENTS_ARRAY(_s_toggleButtonWidgetMap, optionstogglebuttons, TOP_LEVEL_OPTIONS_TOGGLE_BUTTONS_LENGTH, uiToggleButton);
  POPULATE_GAME_ELEMENTS_ARRAY(_s_textWidgetMap, textwidgets, TOP_LEVEL_TEXT_WIDGETS_LENGTH, uiTextWidget);
  POPULATE_GAME_ELEMENTS_ARRAY(_s_sliderWidgetMap, sliderwidgets, TOP_LEVEL_SLIDER_WIDGETS_LENGTH, uiSliderButton);
  POPULATE_GAME_ELEMENTS_ARRAY(_s_textEntryWidgetMap, textentrywidgets, TOP_LEVEL_TEXT_ENTRY_WIDGETS_LENGTH, uiTextWidget);

  menustageselectstagemap = (uiStageMap*)toplevelui->getWidget("TopLevel.Menu_StageSelect.Frame.StageMap", 0);
  hudstageselectstagemapbanner = (uiStageMap*)toplevelui->getWidget("TopLevel.Game.Hud.Frame.Banner_StageMap.Frame.StageMap", 0);

  _setupGameElements();

  if(textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_Version])
  {
    textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_Version]->print(0, "Version %s", Platform::GetAppVersion());
  }

  gameprofiles.initialize("data/profiles/list.dat");

  _setupOptions();

  // _loadHighScoreWidgets

  // 3P link

}

// FUNCTION: LUXOR 0x0040E740
bool gameMenuState::_setupGameElements()
{

  TEMPLOG("gameMenuState::_setupGameElements()\n");


  uiWidget* gamepieces = MEMORYMGR_NEW(MEMORY_BANK_UI, uiNonVisualWidget, "gamemenustate_load.cpp", 1338)();

  uiWidget_setName(gamepieces, "GamePieces");

  miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Playfield]->addChild(gamepieces, true);

  int i;

  // not from game, setName call gets magic optimised to one snprintf
  char objname[128];


  TEMPLOG("gameMenuState::_setupGameElements() game pieces\n");

  for(i = 0; i < GamePiecesPoolSize; i++)
  {
    uiGamePiece* piece = MEMORYMGR_NEW(MEMORY_BANK_UI, uiGamePiece, "gamemenustate_load.cpp", 1345)();
    this->gamepiecespool[i] = piece;
    if(!piece)
    {
      udLogger::log(LOGGER_ERROR, "_setupGameElements(): Out of memory allocating game pieces\n");
      return false;
    }


    _snprintf(objname, sizeof(objname)-1, "piece_%d", i);
    uiWidget_setName(piece, objname);
    uiWidget_setDepth(piece, "GamePieceNormal");

    gamepieces->addChild(piece, true);
  }

  uiNonVisualWidget* gamescores = MEMORYMGR_NEW(MEMORY_BANK_UI, uiNonVisualWidget, "gamemenustate_load.cpp", 1357)();

  uiWidget_setName(gamescores, "GameScores");
  miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Playfield]->addChild(gamescores, true);


  TEMPLOG("gameMenuState::_setupGameElements() game scores\n");

  for(i = 0; i < ScoreWidgetsPoolSize; i++)
  {
    uiTextWidget* score = MEMORYMGR_NEW(MEMORY_BANK_UI, uiTextWidget, "gamemenustate_load.cpp", 1364)();
    this->scorewidgetspool[i] = score;
    if(!score)
    {
      udLogger::log(LOGGER_ERROR, "Out of memory allocating score widgets\n");
      return false;
    }

    // call vtable function on uiTextWidget

    _snprintf(objname, sizeof(objname)-1, "score_%d", i);
    uiWidget_setName(score, objname);
    uiWidget_setDepth(score, "GameScores");

    gamescores->addChild(score, true);
  }

  uiNonVisualWidget* gamecollapsepieces = MEMORYMGR_NEW(MEMORY_BANK_UI, uiNonVisualWidget, "gamemenustate_load.cpp", 1377)();
  
  uiWidget_setName(gamecollapsepieces, "GamePieceCollapses");
  miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Playfield]->addChild(gamecollapsepieces, true);

  TEMPLOG("gameMenuState::_setupGameElements() game collapse pieces\n");

  for(i = 0; i < GamePieceCollapsePoolSize; i++)
  {
    uiGamePiece_Collapse* collapse = MEMORYMGR_NEW(MEMORY_BANK_UI, uiGamePiece_Collapse, "gamemenustate_load.cpp", 1384)();
    gamepiececollapsespool[i] = collapse;
    if(!collapse)
    {
      udLogger::log(LOGGER_ERROR, "_setupGameElements(): Out of memory allocating game piece collapses.\n");
      return false;
    }

    _snprintf(objname, sizeof(objname)-1, "collapse_%d", i);
    uiWidget_setName(collapse, objname);
    uiWidget_setDepth(collapse, "GameCollapses");
    gamecollapsepieces->addChild(collapse, true);
  }

  uiNonVisualWidget* powerups = MEMORYMGR_NEW(MEMORY_BANK_UI, uiNonVisualWidget, "gamemenustate_load.cpp", 1396)();

  uiWidget_setName(powerups, "GamePowerups");
  miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Playfield]->addChild(powerups, true);

  TEMPLOG("gameMenuState::_setupGameElements() game powerups\n");

  for(i = 0; i < PowerupsPoolSize; i++)
  {
    uiPowerup* powerup = MEMORYMGR_NEW(MEMORY_BANK_UI, uiPowerup, "gamemenustate_load.cpp", 1403)();
    powerupspool[i] = powerup;
    if(!powerup)
    {
      udLogger::log(LOGGER_ERROR, "_setupGameElements(): Out of memory allocating powerups.\n");
      return false;
    }

    _snprintf(objname, sizeof(objname)-1, "powerup_%d", i);
    uiWidget_setName(powerup, objname);
    uiWidget_setDepth(powerup, "GamePowerups");
    powerups->addChild(powerup, true);
  }

  TEMPLOG("gameMenuState::_setupGameElements() demo game pieces\n");

  uiNonVisualWidget* demogamepieces = MEMORYMGR_NEW(MEMORY_BANK_UI, uiNonVisualWidget, "gamemenustate_load.cpp", 1415)();

  uiWidget_setName(demogamepieces, "GamePiecesDemo");
  miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Main_Menu]->addChild(demogamepieces, true);

  for(i = 0; i < DemoGamePiecesPoolSize; i++)
  {
    uiGamePiece* demopiece = MEMORYMGR_NEW(MEMORY_BANK_UI, uiGamePiece, "", 0)();
    demogamepiecespool[i] = demopiece;
    if(!demopiece)
    {
      udLogger::log(LOGGER_ERROR, "_setupGameElements(): Out of memory allocating game pieces\n");
      return false;
    }

    _snprintf(objname, sizeof(objname)-1, "dPiece_%d", i);
    uiWidget_setName(demopiece, objname);
    uiWidget_setDepth(demopiece, "GamePieceNormal");
    demogamepieces->addChild(demopiece, true);
  }

  TEMPLOG("gameMenuState::_setupGameElements() completed\n");
  

  return true;
}

// FUNCTION: LUXOR 0x0040EDB0
void gameMenuState::_setupOptions()
{
  assert(this->sliderwidgets[e_gameMenuStateSliderWidgetIndices_TopLevel_Menu_Options_Frame_Slot_sfx_Slider_Effects] != nullptr);
  assert(this->sliderwidgets[e_gameMenuStateSliderWidgetIndices_TopLevel_Menu_Options_Frame_Slot_music_Slider_Music] != nullptr);

  this->sliderwidgets[e_gameMenuStateSliderWidgetIndices_TopLevel_Menu_Options_Frame_Slot_sfx_Slider_Effects]->setValue(g_snd3d->getMasterVolume(e_snd3dSoundTypes_SFX));
  this->sliderwidgets[e_gameMenuStateSliderWidgetIndices_TopLevel_Menu_Options_Frame_Slot_music_Slider_Music]->setValue(g_snd3d->getMasterVolume(e_snd3dSoundTypes_Music));
}

// FUNCTION: LUXOR 0x0040DC10
unsigned int __stdcall gameMenuState::_startWorkerHSThread(void *data)
{
  udLogger::registerClient("^CFF00FFWorkerHS^c");
  // _loadHighScoreInfo

  return 0;
}
