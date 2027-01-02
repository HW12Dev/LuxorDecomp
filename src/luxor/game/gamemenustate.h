#pragma once

#include "gamelib/gamesubsystem.h"

#include "uigamepiece.h"
#include "uigamepiece_collapse.h"
#include "uipowerup.h"

#include "gameprofiles_giza.h"

#include "gameconstants.h"

#include "uiwidget.h"

#include "thread.h"

enum e_gameMenuState_State {
  e_gameMenuState_State_Initialize = 1,
  e_gameMenuState_State_QuitGame = 2,
  e_gameMenuState_State_MainMenu = 3,
  e_gameMenuState_State_PlayGame = 4,
  e_gameMenuState_State_GameMenu = 5,
};

enum e_gameMenuState_SubState {
  e_gameMenuState_SubState_Initialize_Unknown0 = 0,
  e_gameMenuState_SubState_Initialize_Unknown1 = 1,
  e_gameMenuState_SubState_Initialize_Unknown2 = 2,
  e_gameMenuState_SubState_Initialize_Unknown3 = 3,
  
  e_gameMenuState_SubState_MainMenu_Unknown4 = 4, // main menu music started, profile set
  e_gameMenuState_SubState_MainMenu_Unknown5 = 5, // toplevel dialog pushed
  e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCheck = 6,
  e_gameMenuState_SubState_MainMenu_Quit = 7, // entered when state is e_gameMenuState_State_QuitGame
  e_gameMenuState_SubState_MainMenu_InitialLaunchProfileCreation = 8, // set when opening for the first time and no profiles exist
  e_gameMenuState_SubState_MainMenu_ProfileCreation_AppearTransition = 9,
  e_gameMenuState_SubState_MainMenu_ProfileCreation_NameEntry = 10,
  
  e_gameMenuState_SubState_MainMenu_StartButtonPressed = 25,
  e_gameMenuState_SubState_MainMenu_ContinuePrompt = 26,
  e_gameMenuState_SubState_MainMenu_ContinuePrompt_Wait = 27,
  e_gameMenuState_SubState_MainMenu_ContinuePrompt_ContinueGame = 29,
  e_gameMenuState_SubState_MainMenu_ContinuePrompt_StartNewGame = 30,
  e_gameMenuState_SubState_MainMenu_Unknown31 = 31,
  e_gameMenuState_SubState_MainMenu_MainMenuToStageSelect = 32, // transition from main menu to stage select
  e_gameMenuState_SubState_MainMenu_MainMenuToStageSelectTransition = 33,

  e_gameMenuState_SubState_StageSelect_Unknown34 = 34,

  e_gameMenuState_SubState_StageSelect_ReturnToMainMenu = 35, // s_buttonSSCancelCb
  e_gameMenuState_SubState_StageSelect_StartStage = 36, // s_buttonSSStartCb
  e_gameMenuState_SubState_StageSelect_LaunchStage = 37, // entered from e_gameMenuState_SubState_StageSelect_StartStage

  e_gameMenuState_SubState_MainMenu_Unknown40 = 40,
  e_gameMenuState_SubState_MainMenu_Unknown41 = 41, // entered from instructions OK button if substate is 40
  
  e_gameMenuState_SubState_MainMenu_ShowHelpScreen_BeforeGameStart = 42,
  e_gameMenuState_SubState_MainMenu_HelpScreenAppearingTransition_FromGameStart = 43,
  e_gameMenuState_SubState_MainMenu_HelpScreen_FromGameStart = 44,

  e_gameMenuState_SubState_MainMenu_HelpScreen_FromGameStart_Exit = 45, // entered from instructions OK button if substate is 44
  e_gameMenuState_SubState_MainMenu_HelpScreen_EnterPlayGame = 46
};

#define TOP_LEVEL_BUTTON_WIDGETS_LENGTH 44
#define TOP_LEVEL_DIALOGS_LENGTH 28
#define TOP_LEVEL_OPTIONS_TOGGLE_BUTTONS_LENGTH 3
#define TOP_LEVEL_TEXT_WIDGETS_LENGTH 23
#define TOP_LEVEL_SLIDER_WIDGETS_LENGTH 2
#define TOP_LEVEL_TEXT_ENTRY_WIDGETS_LENGTH 1
#define TOP_LEVEL_MISC_WIDGETS_LENGTH 14


extern _WidgetMap_s _s_buttonWidgetMap[TOP_LEVEL_BUTTON_WIDGETS_LENGTH];
extern _WidgetMap_s _s_dialogWidgetMap[TOP_LEVEL_DIALOGS_LENGTH];
extern _WidgetMap_s _s_toggleButtonWidgetMap[TOP_LEVEL_OPTIONS_TOGGLE_BUTTONS_LENGTH];
extern _WidgetMap_s _s_textWidgetMap[TOP_LEVEL_TEXT_WIDGETS_LENGTH];
extern _WidgetMap_s _s_sliderWidgetMap[TOP_LEVEL_SLIDER_WIDGETS_LENGTH];
extern _WidgetMap_s _s_textEntryWidgetMap[TOP_LEVEL_TEXT_ENTRY_WIDGETS_LENGTH];
extern _WidgetMap_s _s_miscWidgetMap[TOP_LEVEL_MISC_WIDGETS_LENGTH];

// enums added so i can keep my sanity when indexing these arrays

enum e_gameMenuStateButtonWidgetIndices {
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_MoreGames = 0, // "TopLevel.Main.Menu.Button_MoreGames"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_Start, // "TopLevel.Main.Menu.Button_Start"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_Player, // "TopLevel.Main.Menu.Button_Player"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_Options, // "TopLevel.Main.Menu.Button_Options"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_Scores, // "TopLevel.Main.Menu.Button_Scores"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_Help, // "TopLevel.Main.Menu.Button_Help"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Menu_Button_quit, // "TopLevel.Main.Menu.Button_quit"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Create_Frame_Button_Ok, // "TopLevel.Main.Profile_Create.Frame.Button_Ok"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Create_Frame_Button_Cancel, // "TopLevel.Main.Profile_Create.Frame.Button_Cancel"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Manage_Frame_Button_Create, // "TopLevel.Main.Profile_Manage.Frame.Button_Create"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Manage_Frame_Button_Select, // "TopLevel.Main.Profile_Manage.Frame.Button_Select"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Manage_Frame_Button_Delete, // "TopLevel.Main.Profile_Manage.Frame.Button_Delete"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Manage_Frame_Button_Cancel, // "TopLevel.Main.Profile_Manage.Frame.Button_Cancel"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Delete_Frame_Button_Delete, // "TopLevel.Main.Profile_Delete.Frame.Button_Delete"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Delete_Frame_Button_Cancel, // "TopLevel.Main.Profile_Delete.Frame.Button_Cancel"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Main_Profile_Duplicate_Frame_Button_Ok, // "TopLevel.Main.Profile_Duplicate.Frame.Button_Ok"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Options_Frame_Button_Close, // "TopLevel.Menu_Options.Frame.Button_Close"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Options_Frame_Button_Credits, // "TopLevel.Menu_Options.Frame.Button_Credits"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_Menu, // "TopLevel.Game.Hud.Frame.Button_Menu"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_Pause, // "TopLevel.Game.Hud.Frame.Button_Pause"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Button_AdvanceFrame, // "TopLevel.Game.Hud.Frame.Button_AdvanceFrame"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Game_Frame_Button_Options, // "TopLevel.Menu_Game.Frame.Button_Options"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Game_Frame_Button_Instructions, // "TopLevel.Menu_Game.Frame.Button_Instructions"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Game_Frame_Button_QuitGame, // "TopLevel.Menu_Game.Frame.Button_QuitGame"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Game_Frame_Button_ContinuePlaying, // "TopLevel.Menu_Game.Frame.Button_ContinuePlaying"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_QuitGame_Frame_Button_ExitGame, // "TopLevel.Menu_QuitGame.Frame.Button_ExitGame"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_QuitGame_Frame_Button_QuitToMain, // "TopLevel.Menu_QuitGame.Frame.Button_QuitToMain"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_QuitGame_Frame_Button_ContinuePlaying, // "TopLevel.Menu_QuitGame.Frame.Button_ContinuePlaying"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Button_Ok, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Button_Ok"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Continue_Frame_Button_ContinueGame, // "TopLevel.Menu_Continue.Frame.Button_ContinueGame"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Continue_Frame_Button_StartNewGame, // "TopLevel.Menu_Continue.Frame.Button_StartNewGame"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Continue_Frame_Button_Cancel, // "TopLevel.Menu_Continue.Frame.Button_Cancel"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_StageSelect_Frame_StageMap_Button_Start, // "TopLevel.Menu_StageSelect.Frame.StageMap.Button_Start"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_StageSelect_Frame_StageMap_Button_Cancel, // "TopLevel.Menu_StageSelect.Frame.StageMap.Button_Cancel"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Banner_StageMap_Button_Continue, // "TopLevel.Game.Hud.Frame.Banner_StageMap.Button_Continue"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Banner_StageMap_Button_Menu, // "TopLevel.Game.Hud.Frame.Banner_StageMap.Button_Menu"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Instructions_Frame_Button_Ok, // "TopLevel.Menu_Instructions.Frame.Button_Ok"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_HighScores_Frame_Button_Clear, // "TopLevel.Menu_HighScores.Frame.Button_Clear"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_HighScores_Frame_Button_Done, // "TopLevel.Menu_HighScores.Frame.Button_Done"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Banner_HighScore_Panel_Button_OK, // "TopLevel.Game.Hud.Frame.Banner_HighScore.Panel.Button_OK"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_ClearScores_Frame_Button_Clear, // "TopLevel.Menu_ClearScores.Frame.Button_Clear"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_ClearScores_Frame_Button_Cancel, // "TopLevel.Menu_ClearScores.Frame.Button_Cancel"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Menu_Credits_Frame_Button_Done, // "TopLevel.Menu_Credits.Frame.Button_Done"
  e_gameMenuStateButtonWidgetIndices_TopLevel_Game_Hud_Frame_Banner_GameWin_Frame_Banner_Button_Ok, // "TopLevel.Game.Hud.Frame.Banner_GameWin.Frame.Banner.Button_Ok"
};
enum e_gameMenuStateDialogWidgetIndices {
  e_gameMenuStateDialogWidgetIndices_TopLevel_Main = 0, // "TopLevel.Main"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Options, // "TopLevel.Menu_Options"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Game, // "TopLevel.Menu_Game"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_QuitGame, // "TopLevel.Menu_QuitGame"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Continue, // "TopLevel.Menu_Continue"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_StageSelect, // "TopLevel.Menu_StageSelect"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions, // "TopLevel.Menu_Instructions"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_HighScores, // "TopLevel.Menu_HighScores"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_ClearScores, // "TopLevel.Menu_ClearScores"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Banner_StageMapTrans, // "TopLevel.Banner_StageMapTrans"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Credits, // "TopLevel.Menu_Credits"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Menu_Instructions_Mask, // "TopLevel.Menu_Instructions_Mask"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Create, // "TopLevel.Main.Profile_Create"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Manage, // "TopLevel.Main.Profile_Manage"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Delete, // "TopLevel.Main.Profile_Delete"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Main_Profile_Duplicate, // "TopLevel.Main.Profile_Duplicate"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game, // "TopLevel.Game"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Background, // "TopLevel.Game.Hud.Frame.Banner_Background"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro, // "TopLevel.Game.Hud.Frame.Banner_Intro"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelLose, // "TopLevel.Game.Hud.Frame.Banner_LevelLose"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Paused, // "TopLevel.Game.Hud.Frame.Banner_Paused"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_QuitBackground, // "TopLevel.Game.Hud.Frame.Banner_QuitBackground"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_StageMap, // "TopLevel.Game.Hud.Frame.Banner_StageMap"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Highscore, // "TopLevel.Game.Hud.Frame.Banner_Highscore"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_GameOver, // "TopLevel.Game.Hud.Frame.Banner_GameOver"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_StageMapTrans, // "TopLevel.Game.Hud.Frame.Banner_StageMapTrans"
  e_gameMenuStateDialogWidgetIndices_TopLevel_Game_Hud_Frame_Banner_GameWin, // "TopLevel.Game.Hud.Frame.Banner_GameWin"
};
enum e_gameMenuStateOptionsToggleButtonsIndices {
  e_gameMenuStateOptionsToggleButtonsIndices_TopLevel_Menu_Options_Frame_Toggle_Fullscreen = 0, // "TopLevel.Menu_Options.Frame.Toggle_Fullscreen"
  e_gameMenuStateOptionsToggleButtonsIndices_TopLevel_Menu_Options_Frame_Toggle_Mute, // "TopLevel.Menu_Options.Frame.Toggle_Mute"
  e_gameMenuStateOptionsToggleButtonsIndices_TopLevel_Menu_Instructions_Frame_Toggle_DontShow, // "TopLevel.Menu_Instructions.Frame.Toggle_DontShow"
};
enum e_gameMenuStateTextWidgetIndices {
  e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_PlayerE = 0, // "TopLevel.Main.Menu.Text_PlayerE"
  e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_PlayerH, // "TopLevel.Main.Menu.Text_PlayerH"
  e_gameMenuStateTextWidgetIndices_TopLevel_Main_Menu_Text_Version, // "TopLevel.Main.Menu.Text_Version"
  e_gameMenuStateTextWidgetIndices_TopLevel_Main_Profile_Delete_Frame_Text_Name, // "TopLevel.Main.Profile_Delete.Frame.Text_Name"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Stage, // "TopLevel.Game.Hud.Frame.Text_Stage"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Score, // "TopLevel.Game.Hud.Frame.Text_Score"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Coins, // "TopLevel.Game.Hud.Frame.Text_Coins"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Text_Lives, // "TopLevel.Game.Hud.Frame.Text_Lives"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro_Panel_Text_Stage, // "TopLevel.Game.Hud.Frame.Banner_Intro.Panel.Text_Stage"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Intro_Panel_Text_Map, // "TopLevel.Game.Hud.Frame.Banner_Intro.Panel.Text_Map"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Text_Stage, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Text_Stage"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Text_MapName, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Text_MapName"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_LevelScore, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_LevelScore"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_ShotsFired, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_ShotsFired"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_MaxCombo, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxCombo"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_MaxChain, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxChain"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_Segments, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Segments"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_Coins, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Coins"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_Gems, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Gems"
  e_gameMenuStateTextWidgetIndices_TopLevel_Menu_Continue_Frame_Text_Stage, // "TopLevel.Menu_Continue.Frame.Text_Stage"
  e_gameMenuStateTextWidgetIndices_TopLevel_Menu_Continue_Frame_Text_Score, // "TopLevel.Menu_Continue.Frame.Text_Score"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Highscore_Panel_Text_Congrats, // "TopLevel.Game.Hud.Frame.Banner_Highscore.Panel.Text_Congrats"
  e_gameMenuStateTextWidgetIndices_TopLevel_Game_Hud_Frame_Banner_Highscore_Panel_Text_Score, // "TopLevel.Game.Hud.Frame.Banner_Highscore.Panel.Text_Score"
};
enum e_gameMenuStateSliderWidgetIndices {
  e_gameMenuStateSliderWidgetIndices_TopLevel_Menu_Options_Frame_Slot_sfx_Slider_Effects = 0, // "TopLevel.Menu_Options.Frame.Slot_sfx.Slider_Effects"
  e_gameMenuStateSliderWidgetIndices_TopLevel_Menu_Options_Frame_Slot_music_Slider_Music, // "TopLevel.Menu_Options.Frame.Slot_music.Slider_Music"
};
enum e_gameMenuStateTextEntryWidgetIndices {
  e_gameMenuStateTextEntryWidgetIndices_TopLevel_Main_Profile_Create_Frame_Entry_Name = 0, // "TopLevel.Main.Profile_Create.Frame.Entry_Name"
};
enum e_gameMenuStateMiscWidgetIndices {
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Playfield = 0, // "TopLevel.Game.Playfield"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Main_Profile_Manage_Frame_Listbox, // "TopLevel.Main.Profile_Manage.Frame.Listbox"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_VW_LevelScoreRecord, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.VW_LevelScoreRecord"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_LevelScore_Psys_LevelScore, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_LevelScore.Psys_LevelScore"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_ShotsFired_Psys_ShotsFired, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_ShotsFired.Psys_ShotsFired"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_MaxCombo_Psys_MaxCombo, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxCombo.Psys_MaxCombo"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_MaxChain_Psys_MaxChain, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_MaxChain.Psys_MaxChain"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_Segments_Psys_Segments, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Segments.Psys_Segments"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_Coins_Psys_Coins, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Coins.Psys_Coins"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Banner_LevelComplete_Frame_Container_Text_Gems_Psys_Gems, // "TopLevel.Game.Hud.Frame.Banner_LevelComplete.Frame.Container.Text_Gems.Psys_Gems"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Game_Hud_Frame_Psys_NewLife, // "TopLevel.Game.Hud.Frame.Psys_NewLife"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Menu_HighScores_Frame_Psys_Highlight, // "TopLevel.Menu_HighScores.Frame.Psys_Highlight"
  e_gameMenuStateMiscWidgetIndices_TopLevel_Main_Menu, // "TopLevel.Main.Menu"
};

class uiStageMap;
class gameEngine;
class gameEngine_Demo;

class gameMenuState : public gameMainState {
public:
  gameMenuState();

  virtual bool initialize();
  virtual bool update();
  virtual void pause(bool);
  virtual bool getPause();
  virtual void saveGameState();
  virtual const char* getDataDirectory();

private:
  bool _update_init();
  bool _update_main_menu();
  bool _update_play_game();
  bool _update_game_menu();

  bool _loadSplash();

  void _setState(e_gameMenuState_State state, bool a3);
  void _setSubState(e_gameMenuState_SubState newSubstate);

  static unsigned int __stdcall _startWorkerMainThread(void* data);
  void _initMain();
  bool _setupGameElements();
  void _setupOptions();
  static unsigned int __stdcall _startWorkerHSThread(void* data);

  void _setupGameEngineDemo();

  void _update_game_state();

  void _startGame();
  void _setupGameEngine(bool);

  void _update_Hud();
  void _setScore();
  void _setLivesAndCoins();

  void _update_paused();
  void _update_gameInit();
  void _update_gameOverLose();
  void _update_gameOverWin();
  void _update_levelIntro();
  void _update_gamePlay();
  void _update_levelLose();
  void _update_levelComplete();
  void _update_levelMap();

  void _setCurrentProfile(int profileid);
public:
  static void s_loadProgressCb(uiWidget*, void* data, e_uiProgressEvent);
  static void s_buttonSplashPlayCb(uiWidget*, void*, int, int);

  // "MoreGames"
  static void s_buttonMainLinkCb(uiWidget*, void* data, int, int);

  static void s_buttonMainStartCb(uiWidget*, void* data, int, int);
  static void s_buttonMainPlayerChangeCb(uiWidget*, void* data, int, int);
  static void s_buttonMainOptionsCb(uiWidget*, void* data, int, int);
  static void s_buttonMainScoresCb(uiWidget*, void* data, int, int);
  static void s_buttonMainHelpCb(uiWidget*, void* data, int, int);
  static void s_buttonMainQuitCb(uiWidget*, void* data, int, int);
  
  
  // Menu_Instructions Button_OK
  static void s_buttonIOkCb(uiWidget*, void* data, int, int);

  // stage select
  static void s_buttonSSStartCb(uiWidget*, void* data, int, int);
  static void s_buttonSSCancelCb(uiWidget*, void* data, int, int);


private:
  bool splashplaybuttonpressed; // alignas 4

  e_gameMenuState_State state;

  e_gameMenuState_SubState substate;
  e_gameMenuState_SubState previoussubstate;


  bool init_related;

  int64 score;

  int currentstage;
  int currentlevel;

  int coins;
  int lives;

  bool init_related2;

  gameEngine* gameengine;
  gameEngine_Demo* gameenginedemo;

  Thread* workermainthread;
  Thread* workerhsthread;

  uiDialog* splashui; // "data/uiscript/splash.ui"
  uiWidget* toplevelui; // "data/uiscript/toplevel.ui"

  uiDialog* topleveluidialogs[TOP_LEVEL_DIALOGS_LENGTH];

  uiProgressBar* splashframeprogress; // splashui->"Splash.Frame.Progress"

  uiProgressBar* ingameprogressbar; // toplevel->"TopLevel.Game.Hud.Frame.Progress"

  uiWidget* splashframelogo; // splashui->"Splash.Frame.logo"

  uiWidget* miscwidgets[TOP_LEVEL_MISC_WIDGETS_LENGTH];

  uiButton* splashframebuttonplay; // splashui->"Splash.Frame.Button_Play"

  uiButton* toplevelbuttonwidgets[TOP_LEVEL_BUTTON_WIDGETS_LENGTH];

  uiToggleButton* optionstogglebuttons[TOP_LEVEL_OPTIONS_TOGGLE_BUTTONS_LENGTH];

  uiTextWidget* textwidgets[TOP_LEVEL_TEXT_WIDGETS_LENGTH];

  uiTextWidget* textentrywidgets[TOP_LEVEL_TEXT_ENTRY_WIDGETS_LENGTH]; // only player name entry

  uiSliderButton* sliderwidgets[TOP_LEVEL_SLIDER_WIDGETS_LENGTH];

  uiStageMap* menustageselectstagemap;
  uiStageMap* hudstageselectstagemapbanner;

  uiGamePiece* gamepiecespool[GamePiecesPoolSize];
  uiTextWidget* scorewidgetspool[ScoreWidgetsPoolSize];
  uiGamePiece_Collapse* gamepiececollapsespool[GamePieceCollapsePoolSize];
  uiPowerup* powerupspool[PowerupsPoolSize];
  uiGamePiece* demogamepiecespool[DemoGamePiecesPoolSize];

  gameProfiles_Giza gameprofiles;
};
