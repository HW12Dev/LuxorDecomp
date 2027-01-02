#include "gamemenustate.h"

#include "gfxsubsystem.h"
#include "file.h"
#include "platform.h"
#include "commandline.h"
#include "uiwidget.h"

#include "gameengine.h"

#include "uigamelevel.h"
#include "uiplayerbase.h"
#include "uibullet.h"
#include "uiprogressbar_giza.h"
#include "uiprofilelistbox.h"
#include "uistagemap.h"
#include "uigamepiece_collapse.h"

_WidgetMap_s splashButtonPlayWidget = _WidgetMap_s("Splash.Frame.Button_Play", gameMenuState::s_buttonSplashPlayCb);
_WidgetMap_s _s_buttonWidgetMap[TOP_LEVEL_BUTTON_WIDGETS_LENGTH] = {
  _WidgetMap_s("TopLevel.Main.Menu.Button_MoreGames", gameMenuState::s_buttonMainLinkCb),
  _WidgetMap_s("TopLevel.Main.Menu.Button_Start", gameMenuState::s_buttonMainStartCb),
  _WidgetMap_s("TopLevel.Main.Menu.Button_Player", gameMenuState::s_buttonMainPlayerChangeCb),
  _WidgetMap_s("TopLevel.Main.Menu.Button_Options", gameMenuState::s_buttonMainOptionsCb),
  _WidgetMap_s("TopLevel.Main.Menu.Button_Scores", gameMenuState::s_buttonMainScoresCb),
  _WidgetMap_s("TopLevel.Main.Menu.Button_Help", gameMenuState::s_buttonMainHelpCb),
  _WidgetMap_s("TopLevel.Main.Menu.Button_quit", gameMenuState::s_buttonMainQuitCb),
  _WidgetMap_s("TopLevel.Main.Profile_Create.Frame.Button_Ok", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Create.Frame.Button_Cancel", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Manage.Frame.Button_Create", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Manage.Frame.Button_Select", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Manage.Frame.Button_Delete", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Manage.Frame.Button_Cancel", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Delete.Frame.Button_Delete", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Delete.Frame.Button_Cancel", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Duplicate.Frame.Button_Ok", nullptr),
  _WidgetMap_s("TopLevel.Menu_Options.Frame.Button_Close", nullptr),
  _WidgetMap_s("TopLevel.Menu_Options.Frame.Button_Credits", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Button_Menu", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Button_Pause", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Button_AdvanceFrame", nullptr),
  _WidgetMap_s("TopLevel.Menu_Game.Frame.Button_Options", nullptr),
  _WidgetMap_s("TopLevel.Menu_Game.Frame.Button_Instructions", nullptr),
  _WidgetMap_s("TopLevel.Menu_Game.Frame.Button_QuitGame", nullptr),
  _WidgetMap_s("TopLevel.Menu_Game.Frame.Button_ContinuePlaying", nullptr),
  _WidgetMap_s("TopLevel.Menu_QuitGame.Frame.Button_ExitGame", nullptr),
  _WidgetMap_s("TopLevel.Menu_QuitGame.Frame.Button_QuitToMain", nullptr),
  _WidgetMap_s("TopLevel.Menu_QuitGame.Frame.Button_ContinuePlaying", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Button_Ok", nullptr),
  _WidgetMap_s("TopLevel.Menu_Continue.Frame.Button_ContinueGame", nullptr),
  _WidgetMap_s("TopLevel.Menu_Continue.Frame.Button_StartNewGame", nullptr),
  _WidgetMap_s("TopLevel.Menu_Continue.Frame.Button_Cancel", nullptr),
  _WidgetMap_s("TopLevel.Menu_StageSelect.Frame.StageMap.Button_Start", gameMenuState::s_buttonSSStartCb),
  _WidgetMap_s("TopLevel.Menu_StageSelect.Frame.StageMap.Button_Cancel", gameMenuState::s_buttonSSCancelCb),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_StageMap.Button_Continue", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_StageMap.Button_Menu", nullptr),
  _WidgetMap_s("TopLevel.Menu_Instructions.Frame.Button_Ok", gameMenuState::s_buttonIOkCb),
  _WidgetMap_s("TopLevel.Menu_HighScores.Frame.Button_Clear", nullptr),
  _WidgetMap_s("TopLevel.Menu_HighScores.Frame.Button_Done", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_HighScore.Panel.Button_OK", nullptr),
  _WidgetMap_s("TopLevel.Menu_ClearScores.Frame.Button_Clear", nullptr),
  _WidgetMap_s("TopLevel.Menu_ClearScores.Frame.Button_Cancel", nullptr),
  _WidgetMap_s("TopLevel.Menu_Credits.Frame.Button_Done", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_GameWin.Frame.Banner.Button_Ok", nullptr),
};

_WidgetMap_s _s_dialogWidgetMap[TOP_LEVEL_DIALOGS_LENGTH] = {
  _WidgetMap_s("TopLevel.Main", nullptr),
  _WidgetMap_s("TopLevel.Menu_Options", nullptr),
  _WidgetMap_s("TopLevel.Menu_Game", nullptr),
  _WidgetMap_s("TopLevel.Menu_QuitGame", nullptr),
  _WidgetMap_s("TopLevel.Menu_Continue", nullptr),
  _WidgetMap_s("TopLevel.Menu_StageSelect", nullptr),
  _WidgetMap_s("TopLevel.Menu_Instructions", nullptr),
  _WidgetMap_s("TopLevel.Menu_HighScores", nullptr),
  _WidgetMap_s("TopLevel.Menu_ClearScores", nullptr),
  _WidgetMap_s("TopLevel.Banner_StageMapTrans", nullptr),
  _WidgetMap_s("TopLevel.Menu_Credits", nullptr),
  _WidgetMap_s("TopLevel.Menu_Instructions_Mask", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Create", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Manage", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Delete", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Duplicate", nullptr),
  _WidgetMap_s("TopLevel.Game", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Background", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Intro", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelLose", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Paused", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_QuitBackground", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_StageMap", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Highscore", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_GameOver", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_StageMapTrans", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_GameWin", nullptr),
};

_WidgetMap_s _s_toggleButtonWidgetMap[TOP_LEVEL_OPTIONS_TOGGLE_BUTTONS_LENGTH] = {
  _WidgetMap_s("TopLevel.Menu_Options.Frame.Toggle_Fullscreen", 0),
  _WidgetMap_s("TopLevel.Menu_Options.Frame.Toggle_Mute", 0),
  _WidgetMap_s("TopLevel.Menu_Instructions.Frame.Toggle_DontShow", 0),
};

_WidgetMap_s _s_textWidgetMap[TOP_LEVEL_TEXT_WIDGETS_LENGTH] = {
  _WidgetMap_s("TopLevel.Main.Menu.Text_PlayerE", nullptr),
  _WidgetMap_s("TopLevel.Main.Menu.Text_PlayerH", nullptr),
  _WidgetMap_s("TopLevel.Main.Menu.Text_Version", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Delete.Frame.Text_Name", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Text_Stage", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Text_Score", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Text_Coins", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Text_Lives", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Intro.Panel.Text_Stage", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Intro.Panel.Text_Map", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Text_Stage", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Text_MapName", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_LevelScore", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_ShotsFired", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxCombo", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxChain", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Segments", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Coins", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Gems", nullptr),
  _WidgetMap_s("TopLevel.Menu_Continue.Frame.Text_Stage", nullptr),
  _WidgetMap_s("TopLevel.Menu_Continue.Frame.Text_Score", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Highscore.Panel.Text_Congrats", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_Highscore.Panel.Text_Score", nullptr),

};

_WidgetMap_s _s_sliderWidgetMap[TOP_LEVEL_SLIDER_WIDGETS_LENGTH] = {
  _WidgetMap_s("TopLevel.Menu_Options.Frame.Slot_sfx.Slider_Effects", nullptr),
  _WidgetMap_s("TopLevel.Menu_Options.Frame.Slot_music.Slider_Music", nullptr),
};

_WidgetMap_s _s_textEntryWidgetMap[TOP_LEVEL_TEXT_ENTRY_WIDGETS_LENGTH] = {
  _WidgetMap_s("TopLevel.Main.Profile_Create.Frame.Entry_Name", nullptr),
};

_WidgetMap_s _s_miscWidgetMap[TOP_LEVEL_MISC_WIDGETS_LENGTH] = {
  _WidgetMap_s("TopLevel.Game.Playfield", nullptr),
  _WidgetMap_s("TopLevel.Main.Profile_Manage.Frame.Listbox", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.VW_LevelScoreRecord", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_LevelScore.Psys_LevelScore", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_ShotsFired.Psys_ShotsFired", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxCombo.Psys_MaxCombo", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxChain.Psys_MaxChain", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Segments.Psys_Segments", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Coins.Psys_Coins", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Gems.Psys_Gems", nullptr),
  _WidgetMap_s("TopLevel.Game.Hud.Frame.Psys_NewLife", nullptr),
  _WidgetMap_s("TopLevel.Menu_HighScores.Frame.Psys_Highlight", nullptr),
  _WidgetMap_s("TopLevel.Main.Menu", nullptr),
};

gameMenuState::gameMenuState()
{
  splashplaybuttonpressed = false;
  state = (e_gameMenuState_State)0;
  substate = (e_gameMenuState_SubState)0;
  previoussubstate = (e_gameMenuState_SubState)0;

  init_related = false;

  score = 0;
  currentstage = 1;
  currentlevel = 1;

  init_related2 = false;

  gameengine = nullptr;
  gameenginedemo = nullptr;

  workermainthread = nullptr;
  workerhsthread = nullptr;

  splashui = nullptr;
  splashframeprogress = nullptr;
  splashframelogo = nullptr;
  splashframebuttonplay = nullptr;

  uiWidget::s_dynamicLoading = true;

  uiSubsystem::s_registerWidget("uiGameLevel", uiGameLevel::s_allocator);
  uiSubsystem::s_registerWidget("uiPlayerBase", uiPlayerBase::s_allocator);
  uiSubsystem::s_registerWidget("uiBullet", uiBullet::s_allocator);
  uiSubsystem::s_registerWidget("uiProgressBar_Giza", uiProgressBar_Giza::s_allocator);
  uiSubsystem::s_registerWidget("uiProfileListbox", uiProfileListbox::s_allocator);
  uiSubsystem::s_registerWidget("uiStageMap", uiStageMap::s_allocator);
  uiSubsystem::s_registerWidget("uiGamePiece_Collapse", uiGamePiece_Collapse::s_allocator);
}

// FUNCTION: LUXOR 0x004096B0
bool gameMenuState::initialize()
{
  if(!_loadSplash())
    return false;
  _setState(e_gameMenuState_State_Initialize, 0);
  return true;
}

// FUNCTION: LUXOR 0x004096D0
bool gameMenuState::update()
{
  //TEMPLOG("gameMenuState::update(): state: %u\n", state);
  switch(this->state)
  {
  case e_gameMenuState_State_Initialize:
    return _update_init();
  case e_gameMenuState_State_QuitGame:
    return false;
  case e_gameMenuState_State_MainMenu:
    return _update_main_menu();
  case e_gameMenuState_State_PlayGame:
    return _update_play_game();
  case e_gameMenuState_State_GameMenu:
    return _update_game_menu();
  }
  return true;
}

// FUNCTION: LUXOR 0x00409710
void gameMenuState::pause(bool) {}

// FUNCTION: LUXOR 0x004097A0
bool gameMenuState::getPause()
{
  return false;
}

// FUNCTION: LUXOR 0x004097B0
void gameMenuState::saveGameState() {}

// FUNCTION: LUXOR 0x00409310
const char *gameMenuState::getDataDirectory()
{
  return "data";
}

// FUNCTION: LUXOR 0x004098D0
bool gameMenuState::_update_main_menu()
{
  if(gameenginedemo)
    gameenginedemo->update(false);
  else
    _setupGameEngineDemo();

  toplevelui->setActive(true, true);

  switch(substate)
  {
  case e_gameMenuState_SubState_MainMenu_Unknown4:
  {
    uiDialog* toplevel = topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main];
    if(g_ui->topDialog() == toplevel || g_ui->isDialogPushed(toplevel))
    {
      _setSubState(e_gameMenuState_SubState_MainMenu_Unknown5);
      return true;
    }
    g_ui->pushDialog(toplevel, true);
    _setSubState(e_gameMenuState_SubState_MainMenu_Unknown5);
    return true;
  }
  case e_gameMenuState_SubState_MainMenu_Unknown5:
    topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main]->setInputFocus(false, true);
    if(!g_ui->topDialogIsIdle(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main]))
      return true;
    _setSubState(e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCheck);
    return true;

  case e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCheck:
    if(gameprofiles.getCurrentProfile() == -1) // user has no profile
    {
      TEMPLOG("No profile on startup, prompting user to make one\n");
      topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main]->setInputFocus(false, true);
      _setSubState(e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCreation);
    } else
    {
      topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main]->setInputFocus(true, true);
    }
    return true;
  case e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCreation:
  {
    uiDialog* profilecreatedialog = topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Create];
    if(g_ui->topDialog() != profilecreatedialog)
    {
      profilecreatedialog->setUserValue(previoussubstate);
      g_ui->pushDialog(profilecreatedialog, true);
      textentrywidgets[e_gameMenuStateTextEntryWidgetIndices_TopLevel_Main_Profile_Create_Frame_Entry_Name]->print(0, "");
    }
    _setSubState(e_gameMenuState_SubState_MainMenu_ProfileCreation_AppearTransition);
    
    return true;
  }
  case e_gameMenuState_SubState_MainMenu_ProfileCreation_AppearTransition:
    if(!g_ui->topDialogIsIdle(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Create]))
      return true;
    _setSubState(e_gameMenuState_SubState_MainMenu_ProfileCreation_NameEntry);
    return true;
  case e_gameMenuState_SubState_MainMenu_ProfileCreation_NameEntry:
    if(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Create]->getUserValue() == e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCheck) // is user has no profile
    {
      toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Create_Frame_Button_Cancel]->disable();
    }
    if(textentrywidgets[e_gameMenuStateTextEntryWidgetIndices_TopLevel_Main_Profile_Create_Frame_Entry_Name]->getText()[0] != 0)
    {
      toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Create_Frame_Button_Ok]->enable();
    } else
    {
      toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Create_Frame_Button_Ok]->disable();
    }
    return true;

  case e_gameMenuState_SubState_MainMenu_StartButtonPressed:
    if(gameEngine::s_saveGameExists(
      this->gameprofiles.getCurrentProfile(),
      0,
      &this->currentstage,
      &this->currentlevel,
      &this->score,
      &this->lives,
      &this->coins
    )) // if profile has existing level progress
    {
      textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Menu_Continue_Frame_Text_Stage]->print(0, "STAGE %d-%d", currentstage, currentlevel);
      textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Menu_Continue_Frame_Text_Score]->print(0, "%s", convertToString(score));
      _setSubState(e_gameMenuState_SubState_MainMenu_ContinuePrompt);
    } else
    {
      // TODO: init_related2
      _setSubState(previoussubstate);
      _setSubState(e_gameMenuState_SubState_MainMenu_MainMenuToStageSelect);
    }
    return true;
  case e_gameMenuState_SubState_MainMenu_ContinuePrompt:
    if(g_ui->topDialog() != topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Continue])
      g_ui->pushDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Continue], true);
    if(!g_ui->topDialogIsIdle(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Continue]))
      return true;
    _setSubState(e_gameMenuState_SubState_MainMenu_ContinuePrompt_Wait);
    return true;

  case e_gameMenuState_SubState_MainMenu_ContinuePrompt_ContinueGame:
    // TODO: init_related2
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Continue], true);
    _setSubState(e_gameMenuState_SubState_MainMenu_Unknown31);
    return true;
  case e_gameMenuState_SubState_MainMenu_ContinuePrompt_StartNewGame:
    // TODO: init_related2
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Continue], true);
    _setSubState(e_gameMenuState_SubState_MainMenu_MainMenuToStageSelect);
    return true;
  case e_gameMenuState_SubState_MainMenu_Unknown31:
    if(g_ui->topDialogIsIdle(g_ui->topDialog()))
      _setState(e_gameMenuState_State_PlayGame, false);
    return true;

  case e_gameMenuState_SubState_MainMenu_MainMenuToStageSelect:
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main], true);
    g_ui->pushDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_StageSelect], true);
    _setSubState(e_gameMenuState_SubState_MainMenu_MainMenuToStageSelectTransition);
    return true;
  case e_gameMenuState_SubState_MainMenu_MainMenuToStageSelectTransition:
    if(!g_ui->topDialogIsIdle(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_StageSelect]))
      return true;
    _setSubState(e_gameMenuState_SubState_StageSelect_Unknown34);
    return true;

  case e_gameMenuState_SubState_StageSelect_ReturnToMainMenu:
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_StageSelect], true);
    _setSubState(e_gameMenuState_SubState_MainMenu_Unknown4);
    return true;
  case e_gameMenuState_SubState_StageSelect_StartStage:
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_StageSelect], true);
    _setSubState(e_gameMenuState_SubState_StageSelect_LaunchStage);
    return true;

  case e_gameMenuState_SubState_StageSelect_LaunchStage:
    if(g_ui->topDialog())
      return true;
    currentstage = menustageselectstagemap->getStage();
    currentlevel = menustageselectstagemap->getLevel();

    if (gameprofiles.getCurrentShowHelp() && false) // TODO: crash in uiGameLevel::_addWorkingPath if help menu appears
    {
      _setSubState(e_gameMenuState_SubState_MainMenu_ShowHelpScreen_BeforeGameStart);
    } else
    {
      _setState(e_gameMenuState_State_PlayGame, false);
    }
    return true;
  case e_gameMenuState_SubState_MainMenu_ShowHelpScreen_BeforeGameStart:
    g_ui->pushDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions], true);
    optionstogglebuttons[e_gameMenuStateOptionsToggleButtonsIndices_TopLevel_Menu_Instructions_Frame_Toggle_DontShow]->setToggle(gameprofiles.getCurrentShowHelp());
    _setSubState(e_gameMenuState_SubState_MainMenu_HelpScreenAppearingTransition_FromGameStart);
    return true;
  case e_gameMenuState_SubState_MainMenu_HelpScreenAppearingTransition_FromGameStart:
    if(!g_ui->topDialogIsIdle(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions]))
      return true;
    _setSubState(e_gameMenuState_SubState_MainMenu_HelpScreen_FromGameStart);
    return true;
  case e_gameMenuState_SubState_MainMenu_HelpScreen_FromGameStart_Exit:
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions], true);
    _setSubState(e_gameMenuState_SubState_MainMenu_HelpScreen_EnterPlayGame);
    return true;
  case e_gameMenuState_SubState_MainMenu_HelpScreen_EnterPlayGame:
    if(g_ui->topDialog())
      return true;
    
    _setState(e_gameMenuState_State_PlayGame, false);
    return true;
  }

  return true;
}

bool gameMenuState::_update_play_game()
{
  if(!init_related)
  {
    if(!init_related2)
    {
      score = 0;
      lives = StartingLives;
      coins = StartingCoins;
    }
    _startGame();
    init_related = true;
  }
  
  _update_game_state();
  return true;
}

bool gameMenuState::_update_game_menu()
{
  return true;
}

// FUNCTION: LUXOR 0x0040D6B0
bool gameMenuState::_loadSplash()
{
  g_ui->gfxStatistics(g_debugMode, "data/fonts/debug.font");
  this->splashui = (uiDialog*)g_ui->loadUI("data/uiscript/splash.ui");
  if(!splashui)
    return false;

  g_ui->pushDialog(splashui, true);

  if(!splashui)
    return false;

  g_ui->setTopLevelWidget(splashui);
  splashui->setWidgetStates(0, 0, 0, 1);


  this->splashframelogo = splashui->getWidget("Splash.Frame.logo", 0);
  this->splashframeprogress = (uiProgressBar*)splashui->getWidget("Splash.Frame.Progress", 0);
  this->splashframebuttonplay = (uiButton*)splashui->getWidget("Splash.Frame.Button_Play", 0);

  if(splashframebuttonplay)
  {
    splashframebuttonplay->assignCallbacks(&splashButtonPlayWidget, this);
  }

  _setSubState(e_gameMenuState_SubState_Initialize_Unknown0);
  return true;
}

// FUNCTION: LUXOR 0x004097F0
void gameMenuState::_setState(e_gameMenuState_State state, bool a3)
{
  if(state == this->state)
    return;
  
  TEMPLOG("gameMenuState::_setState(%u, %u)\n", state, (int)a3);

  this->state = state;
  g_ui->reportDialogStack();
  switch(this->state)
  {
  case e_gameMenuState_State_QuitGame:
    _setSubState(e_gameMenuState_SubState_MainMenu_Quit);
    break;
  case e_gameMenuState_State_MainMenu:
    g_snd3d->startPlaylist("music_menu", nullptr, true);
    
    init_related = false;

    _setCurrentProfile(g_game->getProfileCurrent());

    _setSubState(e_gameMenuState_SubState_MainMenu_Unknown4);
    break;
  case e_gameMenuState_State_PlayGame:
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Main], true);
    break;
  }
}

// FUNCTION: LUXOR 0x004098B0
void gameMenuState::_setSubState(e_gameMenuState_SubState newSubstate)
{
  if(this->substate == newSubstate)
    return;

  TEMPLOG("gameMenuState::_setSubState(%u)\n", newSubstate);
  this->previoussubstate = this->substate;
  this->substate = newSubstate;
}

// FUNCTION: LUXOR 0x0040ADC0
void gameMenuState::_setupGameEngineDemo()
{
  TEMPLOG("gameMenuState::_setupGameEngineDemo\n");
  if(gameenginedemo)
  {
    OBJECT_DESTROY(gameenginedemo, true);
    gameenginedemo = nullptr;
  }
  gameenginedemo = MEMORYMGR_NEW(MEMORY_BANK_GAME, gameEngine_Demo, "gamemenustate.cpp", 1258)();

  gameenginedemo->attachWidgets(demogamepiecespool, nullptr, nullptr, nullptr, miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Main_Menu]);

  gameenginedemo->initialize(0, 0, 0, 0, 0);

  gameenginedemo->loadLevel(0, 0);
  gameenginedemo->showMap(true);
}

// FUNCTION: LUXOR 0x0040AC60
void gameMenuState::_update_game_state()
{
  _update_Hud();
  gameengine->update(init_related2); // TODO: boolean argument
}

// FUNCTION: LUXOR 0x0040AD50
void gameMenuState::_startGame()
{
  _setupGameEngine(false);

  gameengine->initialize(currentstage, currentlevel, score, lives, coins);

  hudstageselectstagemapbanner->setCurrentStage(gameengine->getStage());
  hudstageselectstagemapbanner->setStageAndLevel(gameengine->getStage(), gameengine->getLevel());
  ((uiParticleSystem*)miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Psys_NewLife])->stop();
}

// FUNCTION: LUXOR 0x0040AC80
void gameMenuState::_setupGameEngine(bool a1)
{
  if(gameengine)
  {
    OBJECT_DESTROY(gameengine, true);
    gameengine = nullptr;
  }

  if(!a1)
  {
    gameengine = MEMORYMGR_NEW(MEMORY_BANK_GAME, gameEngine, "gamemenustate.cpp", 1209)();
  }

  gameengine->attachWidgets(gamepiecespool, scorewidgetspool, gamepiececollapsespool, powerupspool, miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Playfield]);
  // unknown7
  // unknown15
}

// FUNCTION: LUXOR 0x0040AF20
void gameMenuState::_update_Hud()
{
  _setScore();
  _setLivesAndCoins();

  switch(gameengine->getState())
  {
  case e_gameEngine_State_GameInit:
    _update_gameInit();
    break;
  case e_gameEngine_State_LevelIntro:
    _update_levelIntro();
    break;
  }
}

// FUNCTION: LUXOR 0x0040CB50
void gameMenuState::_setScore()
{
  if(!gameengine)
    return;

  if(this->score >= gameengine->getScore())
  {
    this->score = gameengine->getScore();
  }
  // TODO: set score function body
}

// FUNCTION: LUXOR 0x0040CCE0
void gameMenuState::_setLivesAndCoins()
{
  int gameengine_lives = gameengine->getLives();
  int gameengine_coins = gameengine->getCoins();
  if(gameengine_lives > this->lives)
    ((uiParticleSystem*)miscwidgets[e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Psys_NewLife])->reset();
  
  this->coins = gameengine_coins;
  this->lives = gameengine_lives;

  textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Coins]->print(0, "%d", this->coins);
  textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Lives]->print(0, "%d", this->lives);
  textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Stage]->print(0, "%d-%d", gameengine->getStage(), gameengine->getLevel());
}

// FUNCTION: LUXOR 0x0040AFF0
void gameMenuState::_update_gameInit()
{
  if(gameengine->getSubState() == e_gameEngine_SubState_Unknown1)
  {
    /*if(unknown16_2)
    {
    } else
    {}*/
    g_ui->pushDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Game], true);

    gameengine->setSubState(e_gameEngine_SubState_Unknown2);
    ingameprogressbar->setRange(0, 100);
    ingameprogressbar->setValue(0, true);

    toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_Menu]->disable();
    toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_Pause]->disable();
    return;
  }
  if(gameengine->getSubState() == e_gameEngine_SubState_Unknown2)
  {
    if(!g_ui->topDialogIsIdle(g_ui->topDialog()))
      return;
    toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_Menu]->enable();
    toplevelbuttonwidgets[e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_Pause]->enable();

    gameengine->setSubState(e_gameEngine_SubState_Unknown7);

    // TODO: unknown16_2

    // TODO: rest of logic


    if(gameengine->getPreviousStateBeforePause() != e_gameEngine_State_LevelMap)
    {
      g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_StageMapTrans], false);
      g_ui->pushDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions_Mask], false);
      g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions_Mask], false);
      gameengine->showMap(true);
    }
    return;
  }
}

// FUNCTION: LUXOR 0x0040B190
void gameMenuState::_update_levelIntro()
{
  switch(gameengine->getSubState())
  {
  case e_gameEngine_SubState_Unknown1:
    g_ui->pushDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro], true);

    this->currentstage = gameengine->getStage();
    this->currentlevel = gameengine->getLevel();

    textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro_Panel_Text_Stage]->print(0, "STAGE %d-%d", currentstage, currentlevel);
    textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro_Panel_Text_Map]->print(0, gameengine->getMapName());

    gameengine->setSubState(e_gameEngine_SubState_Unknown2);
    gameengine->showMap(true);

    ingameprogressbar->setValue(0, false);

    // saveGameState
    // setPause
    break;
  case e_gameEngine_SubState_Unknown2:
    if(g_ui->topDialogIsIdle(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro]))
      gameengine->setSubState(e_gameEngine_SubState_Unknown5);
    break;
  case e_gameEngine_SubState_Unknown3:
    g_ui->popDialog(topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro], true);
    gameengine->setSubState(e_gameEngine_SubState_Unknown4);
    break;
  case e_gameEngine_SubState_Unknown4:
    if(g_ui->topDialog() != topleveluidialogs[e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro])
      gameengine->setSubState(e_gameEngine_SubState_Unknown7);
    break;
  }
}

// FUNCTION: LUXOR 0x0040CD60
void gameMenuState::_setCurrentProfile(int profileid)
{
  g_game->setProfileCurrent(gameprofiles.setCurrentProfile(profileid));

  // TODO: miscwidgets[1]

  textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_PlayerE]->print(0, "%s", gameprofiles.getCurrentProfileName());
  textwidgets[e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_PlayerH]->print(0, "%s", gameprofiles.getCurrentProfileName());

  if(Platform::GetCommandLineA()->cmdExists("-unlockstages"))
  {
    menustageselectstagemap->setCurrentStage(MaxStages);
  } else
  {
    menustageselectstagemap->setCurrentStage(gameprofiles.getMaxStage());
  }

  // TODO: unlock levels

  menustageselectstagemap->setStageAndLevel(gameprofiles.getMaxStage(), 1);
}

///// button callbacks


// GLOBAL: LUXOR 0x00428960
int s_splashProgCount;

// FUNCTION: LUXOR 0x0040CEF0
void gameMenuState::s_loadProgressCb(uiWidget* widget, void *data, e_uiProgressEvent e)
{
  if(((gameMenuState*)data)->splashframeprogress)
    ((gameMenuState*)data)->splashframeprogress->step();
  s_splashProgCount++;
  //TEMPLOG("gameMenuState::s_loadProgressCb(%u, %u, %u): %u\n", widget, data, e, s_splashProgCount);
}

// FUNCTION: LUXOR 0x0040CF10
void gameMenuState::s_buttonSplashPlayCb(uiWidget *widget, void *data, int, int)
{
  TEMPLOG("gameMenuState::s_buttonSplashPlayCb()\n");
  ((gameMenuState*)data)->splashplaybuttonpressed = true;
}

void gameMenuState::s_buttonMainLinkCb(uiWidget*, void* data, int, int) {}
void gameMenuState::s_buttonMainStartCb(uiWidget*, void* data, int, int)
{
  if(((gameMenuState*)data)->substate != e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCheck)
    return;
  // gameProfiles::getCurrentProfile
  ((gameMenuState*)data)->_setSubState(e_gameMenuState_SubState_MainMenu_StartButtonPressed);
}
void gameMenuState::s_buttonMainPlayerChangeCb(uiWidget*, void* data, int, int) {}
void gameMenuState::s_buttonMainOptionsCb(uiWidget*, void* data, int, int) {}
void gameMenuState::s_buttonMainScoresCb(uiWidget*, void* data, int, int) {}
void gameMenuState::s_buttonMainHelpCb(uiWidget*, void* data, int, int) {}

// FUNCTION: LUXOR 0x0040D0D0
void gameMenuState::s_buttonMainQuitCb(uiWidget*, void* data, int, int)
{
  if(((gameMenuState*)data)->substate != e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCheck)
    return;
  ((gameMenuState*)data)->_setState(e_gameMenuState_State_QuitGame, false);
}

// FUNCTION: LUXOR 0x0040D5B0
void gameMenuState::s_buttonIOkCb(uiWidget *, void *data, int, int)
{
  if(((gameMenuState*)data)->substate == e_gameMenuState_SubState_MainMenu_Unknown40)
  {
    ((gameMenuState*)data)->_setSubState(e_gameMenuState_SubState_MainMenu_Unknown41);
  } else if (((gameMenuState*)data)->substate == e_gameMenuState_SubState_MainMenu_HelpScreen_FromGameStart)
  {
    ((gameMenuState*)data)->_setSubState(e_gameMenuState_SubState_MainMenu_HelpScreen_FromGameStart_Exit);
  }
}

// FUNCTION: LUXOR 0x0040D580
void gameMenuState::s_buttonSSStartCb(uiWidget*, void* data, int, int)
{
  ((gameMenuState*)data)->_setSubState(e_gameMenuState_SubState_StageSelect_StartStage);
}

// FUNCTION: LUXOR 0x0040D590
void gameMenuState::s_buttonSSCancelCb(uiWidget*, void* data, int, int)
{
  ((gameMenuState*)data)->_setSubState(e_gameMenuState_SubState_StageSelect_ReturnToMainMenu);
}
