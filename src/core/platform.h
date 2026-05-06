#pragma once


#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

enum e_OperatingSystem {
  e_OperatingSystem_Windows3x = 1,

  e_OperatingSystem_Windows95 = 2,
  e_OperatingSystem_Windows95OSR2 = 3,
  e_OperatingSystem_Windows98 = 4,
  e_OperatingSystem_Windows98SE = 5
};
enum e_AppState {};

#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

class CommandLine;

class gfxSubsystem;
class sndSubsystem;
class snd3dSubsystem;

extern PLATFORM_API gfxSubsystem*(__stdcall* gfxCreateGfxSubsystem)();
extern PLATFORM_API sndSubsystem*(__stdcall* sndCreateSndSubsystem)();
extern PLATFORM_API snd3dSubsystem*(__stdcall* sndCreateSnd3dSubsystem)();

PLATFORM_API bool LoadGraphicsAPI(const char* api);
PLATFORM_API bool LoadSoundAPI(const char* api);
PLATFORM_API bool Load3dSoundAPI(const char* api);

PLATFORM_API bool UnloadGraphicsAPI();
PLATFORM_API bool UnloadSoundAPI();
PLATFORM_API bool Unload3dSoundAPI();

namespace Platform {
  PLATFORM_API HINSTANCE GetApp();
  PLATFORM_API void SetApp(HINSTANCE app);
  
  PLATFORM_API unsigned int GetTime();
  
  PLATFORM_API const char* CreateAppFilename(const char* a1, const char* a2);
  PLATFORM_API const char* GetAppDataDir();
  PLATFORM_API const char* GetAppFilePrefix();
  PLATFORM_API const char* GetAppTitle();
  PLATFORM_API const char* GetAppVersion();

  PLATFORM_API void SetCommandLine(CommandLine* cmd);
  PLATFORM_API CommandLine* GetCommandLineA();

  PLATFORM_API e_OperatingSystem GetPlatformOS();

  PLATFORM_API void SetRenderAPI(const char* api);

  PLATFORM_API bool GetActive();
  PLATFORM_API void SetActive(bool active);

  PLATFORM_API void SetAppState(e_AppState newState);
  PLATFORM_API int MessagePump();

  PLATFORM_API HWND GetWindow();
  PLATFORM_API void SetWindow(HWND hWnd);

  PLATFORM_API int GetWindowHeight();
  PLATFORM_API int GetWindowWidth();
  PLATFORM_API void GetWindowPos(int& x, int& y);

  PLATFORM_API void SetMinimized(bool minimized);
  PLATFORM_API bool GetMinimized();

  PLATFORM_API HWND InitWindow(HINSTANCE hInstance, HWND hWndParent, const char* windowName, HICON windowIcon, HICON cursor, int X, int Y, int width, int height, bool showWindow, bool unused1, WNDPROC wndproc);

  PLATFORM_API HICON LoadCursorA(int a1);
  PLATFORM_API HICON LoadIconA(int a1);

  PLATFORM_API void ForceHideWindow();
  PLATFORM_API void ShowCursor(bool show);

  PLATFORM_API void GetDesktopInfo(int& width, int& height, int& bpp);

  PLATFORM_API void MessageBoxA(const char* caption, const char* format, ...);

  PLATFORM_API void SpawnWebBrowser(const char* url);
  PLATFORM_API bool fileIsReadOnly(const char* fileName);
  PLATFORM_API void Sleep(unsigned int milliseconds);

  PLATFORM_API int CreateDir(const char* dir);

  PLATFORM_API void BeginTimePeriod();
  PLATFORM_API void EndTimePeriod();

  PLATFORM_API bool SystemCheck();
};


PLATFORM_API int GetCPUInfo();
PLATFORM_API void ReportCPUInfo();