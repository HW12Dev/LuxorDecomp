#include "gamesubsystem.h"

#include <windowsx.h>

#include "logger.h"
#include "file.h"
#include "platform.h"
#include "memorymanager.h"
#include "stringtable.h"

#include "uiwidget.h"

#include <dsetup.h>

static bool disableaudio = true;

// GLOBAL: LUXOR 0x00428A84
unsigned int g_iDeltaTime;
// GLOBAL: LUXOR 0x00428A80
float g_fDeltaTime;

// GLOBAL: LUXOR 0x00428A88
bool g_debugMode;

// 64bit int
// GLOBAL: LUXOR 0x00428A90
unsigned long g_frameNumber;

// GLOBAL: LUXOR 0x00428A98
gameSubsystem* g_game;

// GLOBAL: LUXOR 0x00428A9C
bool g_fullscreen = false;
// GLOBAL: LUXOR 0x00427E78
int g_graphicsDetail = 1;

// FUNCTION: LUXOR 0x00416A30
gameSubsystem::gameSubsystem(const char* gameVersionString, const char* gameConfigFile, int iconResourceIndex)
{
  state = e_gameSubsystemState_Initialize;

  this->preferences = nullptr;
  this->gamepreferences = nullptr;

  this->gfx = nullptr;
  this->snd3d = nullptr;
  this->ui = nullptr;
  
  this->current_game_state = nullptr;

  g_game = this;

  this->iconresourceindex = iconResourceIndex;

  strncpy(this->gameversionstring, gameVersionString, sizeof(gameversionstring));
  gameversionstring[sizeof(gameversionstring) - 1] = '\x00';
  
  strncpy(this->gameconfigfile, gameConfigFile, sizeof(gameconfigfile));
  gameconfigfile[sizeof(gameconfigfile) - 1] = '\x00';
}

// FUNCTION: LUXOR 0x00416BB0
void gameSubsystem::mainLoop()
{
  udLogger::log(LOGGER_INFO, "^CFFFFFFBeginning Main Loop...^c\n");

  bool runGame = true;

  unsigned int time1 = Platform::GetTime();
  unsigned int time2 = time1;
  while(runGame)
  {
    unsigned int v5 = time1 - time2;
    if(v5 > 100)
      v5 = 100;
    
    g_iDeltaTime = (v5 * 1.0f);
    g_frameNumber++;
    if(g_iDeltaTime < 5)
    {
      Platform::Sleep(5 - g_iDeltaTime);
      g_iDeltaTime = 5;
    }
    g_fDeltaTime = g_iDeltaTime * 0.001f;
    time2 = Platform::GetTime();
    switch(state)
    {
    case e_gameSubsystemState_Initialize:
      runGame = _initialize();
      break;
    case e_gameSubsystemState_Unknown:
    case e_gameSubsystemState_Unknown2:
      runGame = _shutdown();
      break;
    case e_gameSubsystemState_Running:
      runGame = _running();
      break;
    }
    time1 = Platform::GetTime();
  }

  udLogger::log(LOGGER_INFO, "^CFFFFFFEnding Main Loop...^c\n");
}

// FUNCTION: LUXOR 0x00417A00
int gameSubsystem::getProfileCurrent()
{
  return gamepreferences->read("CurrentProfile", -1);
}

// FUNCTION: LUXOR 0x00417A20
void gameSubsystem::setProfileCurrent(int profile)
{
  gamepreferences->write("CurrentProfile", profile);
}

// FUNCTION: LUXOR 0x00416D30
bool gameSubsystem::_initialize()
{
  TEMPLOG("made it to _initialize!\n");
  if(this->preferences)
    OBJECT_DESTROY(preferences, true);
  this->preferences = MEMORYMGR_NEW(MEMORY_BANK_MAIN, Preferences, "gamesubsystem.cpp", 296)();
  preferences->init(gameconfigfile);

  if(this->gamepreferences)
    OBJECT_DESTROY(gamepreferences, true);
  this->gamepreferences = MEMORYMGR_NEW(MEMORY_BANK_MAIN, gamePreferences, "gamesubsystem.cpp", 304)(preferences, "Game");

  if(gamepreferences->read("DebugMode", 0))
  {
    udLogger::log(LOGGER_WARNING, "Running in Debug Mode.\n");
    g_debugMode = true;
  } else
  {
    g_debugMode = false;
  }
  TEMPLOG("made it to _initGfx!\n");
  if(!_initGfx())
    return false;

  TEMPLOG("made it to ui init!\n");
  if(this->ui)
    OBJECT_DESTROY(this->ui, true);
  this->ui = MEMORYMGR_NEW(MEMORY_BANK_UI, uiSubsystem, "gamesubsystem.cpp", 330)();

  TEMPLOG("made it to init3dsnd!\n");
  if(_init3dSnd())
  {
    TEMPLOG("passed init3dsnd\n");
    if(ui->initialize(preferences))
    {
      TEMPLOG("passed ui->initialize\n");
      if(_initGame())
      {
        TEMPLOG("passed _initGame\n");
        this->state = e_gameSubsystemState_Running;
        TEMPLOG("made it to gameSubsystemState_Running!\n");
        // unknown0
        return true;
      } else
      {
        _shutdown();
        return false;
      }
    }
  }

  return false;
}

// FUNCTION: LUXOR 0x00417550
bool gameSubsystem::_running()
{
  if(current_game_state->update())
  {
    if(ui->render(g_iDeltaTime))
    {
      if(gfx->update(g_iDeltaTime))
      {
        if(!disableaudio)snd3d->update(g_fDeltaTime);
        return true;
      }
    }
    return false;
  } else
  {
    this->state = e_gameSubsystemState_Unknown2;
    return true;
  }
}

// FUNCTION: LUXOR 0x004174A0
bool gameSubsystem::_shutdown()
{
  bool keepRunning;
  if(state == e_gameSubsystemState_Unknown2)
  {
    Platform::SetAppState((e_AppState)2);
    gfx->update(g_iDeltaTime);
    if(!disableaudio)snd3d->update(g_fDeltaTime);
    keepRunning = false;
  } else {
    state = e_gameSubsystemState_Initialize;
    keepRunning = true;
  }
  ui->forceTerminate();
  
  // destroy current_game_state

  ui->shutdown();
  gfx->shutdown();
  snd3d->shutdown();
  return keepRunning;
}

// FUNCTION: LUXOR 0x00417140
bool gameSubsystem::_initGfx()
{
  DWORD dxVersionMajor;
  DWORD dxVersionMinor;

  if(DirectXSetupGetVersion(&dxVersionMajor, &dxVersionMinor) && dxVersionMajor >= 8)
  {
    if(LoadGraphicsAPI(gamepreferences->read("GraphicsAPI_1", "gfx2d_dx8.dll")))
    {
      gfx = gfxCreateGfxSubsystem();

      if(!_initWindowAndGfx()) {
        UnloadGraphicsAPI();
      }
    } else
    {
      udLogger::log(LOGGER_ERROR, "Failed to load graphics API: %CFFFF00%s^c\n", gamepreferences->read("GraphicsAPI_1", "gfx2d_dx8.dll"));
    }
  }
  if(gfx)
    return true;
  return false;
}

// GLOBAL: LUXOR 0x00429974
DWORD g_MSWHEEL_ROLLMSG_wndmsg = 0;
// GLOBAL: LUXOR 0x00429978
DWORD g_QueryCancelAutoPlay_wndmsg = 0;

// FUNCTION: LUXOR 0x00419470
LRESULT CALLBACK LuxorWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
  /*if(g_gfx)
  {
    if(g_gfx->getFullscreen() && g_QueryCancelAutoPlay_wndmsg && Msg == g_QueryCancelAutoPlay_wndmsg)
      return TRUE;
  }*/
  switch(Msg)
  {
  case WM_CREATE:
    g_MSWHEEL_ROLLMSG_wndmsg = RegisterWindowMessageA("MSWHEEL_ROLLMSG");
    g_QueryCancelAutoPlay_wndmsg = RegisterWindowMessageA("QueryCancelAutoPlay");
    return 0;
  case WM_DESTROY:
  case WM_CLOSE:
    g_game->setState(e_gameSubsystemState_Unknown2);
    return 0;
  case WM_MOVE:
    if(g_gfx)
      g_gfx->moveWindow();
    break;
  case WM_ACTIVATE:
    break;


  case WM_MOUSEMOVE:
    if(g_ui)
      g_ui->inputEvent(e_uiEvent_MouseMove, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), 0);
      break;
  case WM_LBUTTONDOWN:
    if(g_ui)
      g_ui->inputEvent(e_uiEvent_LeftMouseDown, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), 0);
    break;
  case WM_LBUTTONUP:
    if(g_ui)
      g_ui->inputEvent(e_uiEvent_LeftMouseUp, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), 0);
    break;
  }
  return DefWindowProc(hWnd, Msg, wParam, lParam);
}

// FUNCTION: LUXOR 0x00417020
bool gameSubsystem::_initWindowAndGfx()
{
  if(!gfx)
    return true;
  
  HWND window = Platform::GetWindow();

  if(!window)
  {
    window = Platform::InitWindow(Platform::GetApp(), NULL, gameversionstring, NULL, NULL, 64, 64, 800, 600, 1, 1, LuxorWndProc);
    if(!window)
      return false;
    TEMPLOG("created window\n");
    Platform::SetWindow(window);
    TEMPLOG("set window\n");
  }
  TEMPLOG("gfx->initialize\n");
  if(gfx->initialize(preferences, window))
  {
    TEMPLOG("passed gfx->initialize\n");
    g_fullscreen = gfx->getFullscreen();
    g_graphicsDetail = gfx->getGraphicsDetail();

    TEMPLOG("g_fullscreen: %u g_graphicsDetail: %u\n", g_fullscreen, g_graphicsDetail);

    if(g_graphicsDetail != -1)
      return true;

    bool hardwareAccelerated = gfx->isHardwareAccelerated();
    if(hardwareAccelerated)
    {
      gfx->setGraphicsDetail(1);
    } else
    {
      gfx->setGraphicsDetail(0);
    }
    g_graphicsDetail = gfx->getGraphicsDetail();
    TEMPLOG("g_graphicsDetail: %u\n", g_graphicsDetail);
    return true;
  }
  TEMPLOG("gfx->initialize failed!\n");
  Platform::MessagePump();
  gfx->shutdown();
  OBJECT_DESTROY(gfx, true);
  gfx = nullptr;
  
  return false;
}

// FUNCTION: LUXOR 0x004173B0
bool gameSubsystem::_init3dSnd()
{
  if(snd3d)
  {
    TEMPLOG("snd3d exists, destroying\n");
    OBJECT_DESTROY(snd3d, true);
    Unload3dSoundAPI();
  }

  if(Load3dSoundAPI(gamepreferences->read("SoundAPI", "snd3d_fmod.dll")))
  {
    TEMPLOG("loaded soundapi\n");
    snd3d = sndCreateSnd3dSubsystem();
    if(snd3d)
    {
      TEMPLOG("created snd subsystem, initing\n");
      if(!snd3d->initialize(preferences, Platform::GetWindow(), g_fullscreen))
        return false;
      TEMPLOG("succeeded initing snd subsystem\n");
    }
  } else
  {
    udLogger::log(LOGGER_ERROR, "Failed to load sound API: ^CFFFF00%s^c\n", gamepreferences->read("SoundAPI", "snd3d_fmod.dll"));
    return false;
  }
  return true;
}

// FUNCTION: LUXOR 0x004175C0
bool gameSubsystem::_initGame()
{
  TEMPLOG("gameSubsystem::_initGame\n");
  if(current_game_state)
    OBJECT_DESTROY(current_game_state, true);
  
  current_game_state = _initGameMainState();

  if(current_game_state)
  {
    _initDepths(_getDepthFileName());

    char localeFile[MAX_PATH];
    _snprintf(localeFile, sizeof(localeFile), "%s/%s.mjz", current_game_state->getDataDirectory(), gamepreferences->read("Language", "english"));

    TEMPLOG("[gameSubsystem::_initGame] Loading locale file: %s\n", localeFile);
    if(File::loadArchive(localeFile))
    {
      File::registerThread();
      _snprintf(localeFile, sizeof(localeFile), "%s", gamepreferences->read("Language", "english"));
    } else
    {
      _snprintf(localeFile, sizeof(localeFile), "locale/%s", gamepreferences->read("Language", "english"));
      // StringTable::s_setLocalePath
    }
    File::setLocalePath(localeFile);

    // StringTable::setLanguage

    return current_game_state->initialize() != 0;
  } else
  {
    udLogger::log(LOGGER_ERROR, "initGame: out of memory\n");
  }

  return false;
}

// FUNCTION: LUXOR 0x00417790
void gameSubsystem::_initDepths(const char *) 
{
  int depth = 0;

  gfx->defineDepthNode("GameBackground", depth); uiWidget::defineDepth("GameBackground", depth++);
  gfx->defineDepthNode("Debug_SplinePathBelow", depth); uiWidget::defineDepth("Debug_SplinePathBelow", depth++);
  gfx->defineDepthNode("GamePieceHShadow", depth); uiWidget::defineDepth("GamePieceHShadow", depth++);
  gfx->defineDepthNode("GamePieceHidden", depth); uiWidget::defineDepth("GamePieceHidden", depth++);
  gfx->defineDepthNode("GamePieceHiddenOverlay", depth); uiWidget::defineDepth("GamePieceHiddenOverlay", depth++);
  gfx->defineDepthNode("GamePieceHiddenPsys", depth); uiWidget::defineDepth("GamePieceHiddenPsys", depth++);
  gfx->defineDepthNode("GameBackgroundSprites", depth); uiWidget::defineDepth("GameBackgroundSprites", depth++);
  gfx->defineDepthNode("Debug_SplinePathAbove", depth); uiWidget::defineDepth("Debug_SplinePathAbove", depth++);
  gfx->defineDepthNode("Debug_SplinePathText", depth); uiWidget::defineDepth("Debug_SplinePathText", depth++);
  gfx->defineDepthNode("GamePlayerBaseShadow", depth); uiWidget::defineDepth("GamePlayerBaseShadow", depth++);
  gfx->defineDepthNode("GamePieceNShadow", depth); uiWidget::defineDepth("GamePieceNShadow", depth++);
  gfx->defineDepthNode("GamePlayerBase", depth); uiWidget::defineDepth("GamePlayerBase", depth++);
  gfx->defineDepthNode("GameSpeedShotPsys", depth); uiWidget::defineDepth("GameSpeedShotPsys", depth++);
  gfx->defineDepthNode("GamePieceNormal", depth); uiWidget::defineDepth("GamePieceNormal", depth++);
  gfx->defineDepthNode("GamePieceNormalPsys", depth); uiWidget::defineDepth("GamePieceNormalPsys", depth++);
  gfx->defineDepthNode("GamePieceDebugText", depth); uiWidget::defineDepth("GamePieceDebugText", depth++);
  gfx->defineDepthNode("GameBullet", depth); uiWidget::defineDepth("GameBullet", depth++);
  gfx->defineDepthNode("GameBulletPsys", depth); uiWidget::defineDepth("GameBulletPsys", depth++);
  gfx->defineDepthNode("GameLevelWarningPsys", depth); uiWidget::defineDepth("GameLevelWarningPsys", depth++);
  gfx->defineDepthNode("GamePowerups", depth); uiWidget::defineDepth("GamePowerups", depth++);
  gfx->defineDepthNode("GameCollapses", depth); uiWidget::defineDepth("GameCollapses", depth++);
  gfx->defineDepthNode("GameScores", depth); uiWidget::defineDepth("GameScores", depth++);
  gfx->defineDepthNode("BannerBackground", depth); uiWidget::defineDepth("BannerBackground", depth++);
  gfx->defineDepthNode("Banner", depth); uiWidget::defineDepth("Banner", depth++);
  gfx->defineDepthNode("BannerControls", depth); uiWidget::defineDepth("BannerControls", depth++);
  gfx->defineDepthNode("BannerControls2", depth); uiWidget::defineDepth("BannerControls2", depth++);
  gfx->defineDepthNode("HudBackground", depth); uiWidget::defineDepth("HudBackground", depth++);
  gfx->defineDepthNode("Hud", depth); uiWidget::defineDepth("Hud", depth++);
  gfx->defineDepthNode("HudControls", depth); uiWidget::defineDepth("HudControls", depth++);
  gfx->defineDepthNode("HudControls2", depth); uiWidget::defineDepth("HudControls2", depth++);
  gfx->defineDepthNode("HudForegroundMask", depth); uiWidget::defineDepth("HudForegroundMask", depth++);
  gfx->defineDepthNode("MenuBackground", depth); uiWidget::defineDepth("MenuBackground", depth++);
  gfx->defineDepthNode("MenuControls", depth); uiWidget::defineDepth("MenuControls", depth++);
  gfx->defineDepthNode("MenuControls2", depth); uiWidget::defineDepth("MenuControls2", depth++);
  gfx->defineDepthNode("MenuBackgroundMask", depth); uiWidget::defineDepth("MenuBackgroundMask", depth++);
  gfx->defineDepthNode("MenuDialog", depth); uiWidget::defineDepth("MenuDialog", depth++);
  gfx->defineDepthNode("MenuDialogControls", depth); uiWidget::defineDepth("MenuDialogControls", depth++);
  gfx->defineDepthNode("MenuDialogControls2", depth); uiWidget::defineDepth("MenuDialogControls2", depth++);
  gfx->defineDepthNode("MenuDialog2", depth); uiWidget::defineDepth("MenuDialog2", depth++);
  gfx->defineDepthNode("MenuDialog2Controls", depth); uiWidget::defineDepth("MenuDialog2Controls", depth++);
  gfx->defineDepthNode("MenuDialog2Controls2", depth); uiWidget::defineDepth("MenuDialog2Controls2", depth++);
  gfx->defineDepthNode("MenuDialog3", depth); uiWidget::defineDepth("MenuDialog3", depth++);
  gfx->defineDepthNode("MenuDialog3Controls", depth); uiWidget::defineDepth("MenuDialog3Controls", depth++);
  gfx->defineDepthNode("MenuDialog3Controls2", depth); uiWidget::defineDepth("MenuDialog3Controls2", depth++);
  gfx->defineDepthNode("MenuDialog4", depth); uiWidget::defineDepth("MenuDialog4", depth++);
  gfx->defineDepthNode("MenuDialog4Controls", depth); uiWidget::defineDepth("MenuDialog4Controls", depth++);
  gfx->defineDepthNode("MenuDialog4Controls2", depth); uiWidget::defineDepth("MenuDialog4Controls2", depth++);
  gfx->defineDepthNode("PHYSICS", depth); uiWidget::defineDepth("PHYSICS", depth++);
  gfx->defineDepthNode("OTHER", depth); uiWidget::defineDepth("OTHER", depth++);
}
