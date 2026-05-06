#include "Windows.h"

#define PLATFORM_INTERNAL
#include "platform.h"

#include "logger.h"

#include <stdio.h>

#pragma comment(lib, "Winmm.lib")
#pragma comment(lib, "User32.lib")
#pragma comment(lib, "Gdi32.lib")
#pragma comment(lib, "Shell32.lib")
#pragma comment(lib, "Version.lib")

// GLOBAL: CORE 0x1000D9B8
HINSTANCE g_App;

// GLOBAL: CORE 0x1000D818
char g_RenderAPI[0x80];

// GLOBAL: CORE 0x1000BDF0
int g_PlatformOS = -1;
// reccmp doesn't accept enums for these global types
//e_OperatingSystem g_PlatformOS;


// GLOBAL: CORE 0x1000D9B4
int g_AppState;
//e_AppState g_AppState;


// GLOBAL: CORE 0x1000D8B0
char g_WindowClassName[MAX_PATH];

// GLOBAL: CORE 0x1000D9C4
int g_WindowX;
// GLOBAL: CORE 0x1000D9C8
int g_WindowY;
// GLOBAL: CORE 0x1000D9CC
int g_WindowWidth;
// GLOBAL: CORE 0x1000D9D0
int g_WindowHeight;

// GLOBAL: CORE 0x1000D897
bool g_1000D897;

// GLOBAL: CORE 0x1000D9C1
bool g_Active;

// GLOBAL: CORE 0x1000D9BC
HWND g_hWnd;

// GLOBAL: CORE 0x1000D8A4
char g_1000D8A4;

// GLOBAL: CORE 0x1000D9C0
bool g_Minimized;

// GLOBAL: CORE 0x1000BDF8
char g_AppFilename[MAX_PATH] = "application";

// GLOBAL: CORE 0x1000D7FC
HMODULE g_GraphicsDll;
// GLOBAL: CORE 0x1000D800
PLATFORM_API gfxSubsystem*(__stdcall*gfxCreateGfxSubsystem)();
// GLOBAL: CORE 0x1000D804
HMODULE g_SoundDll;
// GLOBAL: CORE 0x1000D808
PLATFORM_API sndSubsystem*(__stdcall*sndCreateSndSubsystem)();
// GLOBAL: CORE 0x1000D80C
HMODULE g_3dSoundDll;
// GLOBAL: CORE 0x1000D810
PLATFORM_API snd3dSubsystem*(__stdcall*sndCreateSnd3dSubsystem)();

// FUNCTION: CORE 0x10004E10
bool LoadGraphicsAPI(const char *api)
{
  g_GraphicsDll = LoadLibraryA(api);
  if(!g_GraphicsDll)
    return false;
  Platform::SetRenderAPI(api);
  gfxCreateGfxSubsystem = (gfxSubsystem*(__stdcall*)())GetProcAddress(g_GraphicsDll, "CreateGfxSubsystem");
  return true;
}

// FUNCTION: CORE 0x10004E70
bool LoadSoundAPI(const char *api)
{
  g_SoundDll = LoadLibraryA(api);
  if(!g_SoundDll)
    return false;
  sndCreateSndSubsystem = (sndSubsystem*(__stdcall*)())GetProcAddress(g_SoundDll, "CreateSndSubsystem");
  return true;
}

// FUNCTION: CORE 0x10004EC0
bool Load3dSoundAPI(const char* api)
{
  g_3dSoundDll = LoadLibraryA(api);
  if(!g_3dSoundDll)
    return false;
  sndCreateSnd3dSubsystem = (snd3dSubsystem*(__stdcall*)())GetProcAddress(g_3dSoundDll, "CreateSnd3dSubsystem");
  return true;
}

// FUNCTION: CORE 0x10004DF0
bool UnloadGraphicsAPI()
{
  if(g_GraphicsDll)
    FreeLibrary(g_GraphicsDll);
  g_GraphicsDll = NULL;
  return true;
}
// FUNCTION: CORE 0x10004E50
bool UnloadSoundAPI()
{
  if(g_SoundDll)
    FreeLibrary(g_GraphicsDll);
  g_SoundDll = NULL;
  return true;
}
// FUNCTION: CORE 0x10004EA0
bool Unload3dSoundAPI()
{
  if(g_3dSoundDll)
    FreeLibrary(g_GraphicsDll);
  g_3dSoundDll = NULL;
  return true;
}

// FUNCTION: CORE 0x10005410
HINSTANCE Platform::GetApp()
{
  return g_App;
}

// FUNCTION: CORE 0x100053F0
void Platform::SetApp(HINSTANCE app)
{
  g_App = app;
}

// FUNCTION: CORE 0x100054A0
unsigned int Platform::GetTime()
{
  return timeGetTime();
}

// FUNCTION: CORE 0x10005000
const char *Platform::CreateAppFilename(const char *a1, const char *a2)
{
  // GLOBAL: CORE 0x1000BEFB
  static bool hasRan = false;

  _snprintf(g_AppFilename, sizeof(g_AppFilename), "%s%s%s", a1, GetAppFilePrefix(), a2);
  hasRan = true;
  return g_AppFilename;
}

// FUNCTION: CORE 0x100052D0
const char *Platform::GetAppDataDir()
{
  return ".";
}

// FUNCTION: CORE 0x10005040
const char *Platform::GetAppFilePrefix()
{
  // GLOBAL: CORE 0x1000D9EC
  static bool hasRan = false;
  // GLOBAL: CORE 0x1000BF00
  static char appFilePrefix[MAX_PATH];
  // GLOBAL: CORE 0x1000C003
  static bool unknown = false;

  if(hasRan)
    return appFilePrefix;
  hasRan = true;

  char filename[MAX_PATH];
  HMODULE moduleHandle = GetModuleHandleA(NULL);
  GetModuleFileNameA(moduleHandle, filename, sizeof(filename));

  DWORD versionInfoSize_SetToZero; // useless
  DWORD versionInfoSize = GetFileVersionInfoSizeA(filename, &versionInfoSize_SetToZero);
  if(!versionInfoSize)
    return appFilePrefix;

  void* versionInfo = malloc(versionInfoSize);
  if(!versionInfo)
    return appFilePrefix;

  GetFileVersionInfoA(filename, 0, versionInfoSize, versionInfo);

  LPVOID internalNameBuffer = NULL;
  UINT internalNameBufferLen = 0;
  VerQueryValueA(versionInfo, "\\StringFileInfo\\040904B0\\InternalName", &internalNameBuffer, &internalNameBufferLen);
  strncpy(appFilePrefix, (const char*)internalNameBuffer, sizeof(appFilePrefix));

  unknown = false;

  free(versionInfo);

  return appFilePrefix;
}

// FUNCTION: CORE 0x10005210
const char *Platform::GetAppTitle()
{
  // GLOBAL: CORE 0x1000D9EE
  static bool hasRan = false;
  // GLOBAL: CORE 0x1000C110
  static char appTitle[MAX_PATH] = {'G', 'a', 'm', 'e', '\x00'};
  // GLOBAL: CORE 0x1000C213
  static bool unknown = false;

  if(hasRan)
    return appTitle;
  hasRan = true;

  char filename[MAX_PATH];
  HMODULE moduleHandle = GetModuleHandleA(NULL);
  GetModuleFileNameA(moduleHandle, filename, sizeof(filename));

  DWORD versionInfoSize_SetToZero; // useless
  DWORD versionInfoSize = GetFileVersionInfoSizeA(filename, &versionInfoSize_SetToZero);
  if(!versionInfoSize)
    return appTitle;

  void* versionInfo = malloc(versionInfoSize);
  if(!versionInfo)
    return appTitle;

  GetFileVersionInfoA(filename, 0, versionInfoSize, versionInfo);

  LPVOID internalNameBuffer = NULL;
  UINT internalNameBufferLen = 0;
  VerQueryValueA(versionInfo, "\\StringFileInfo\\040904B0\\InternalName", &internalNameBuffer, &internalNameBufferLen);
  strncpy(appTitle, (const char*)internalNameBuffer, sizeof(appTitle));

  unknown = false;

  free(versionInfo);

  return appTitle;
}
// FUNCTION: CORE 0x10005100
const char *Platform::GetAppVersion()
{
  // GLOBAL: CORE 0x1000D9ED
  static bool hasRan = false;
  // GLOBAL: CORE 0x1000C008
  static char appVersion[MAX_PATH] = {'x', '.', 'x', '.', 'x', '.', 'x', '\x00'};
  // GLOBAL: CORE 0x1000C10B
  static bool unknown = false;

  if(hasRan)
    return appVersion;
  hasRan = true;

  char filename[MAX_PATH];
  HMODULE moduleHandle = GetModuleHandleA(NULL);
  GetModuleFileNameA(moduleHandle, filename, sizeof(filename));

  DWORD versionInfoSize_SetToZero; // useless
  DWORD versionInfoSize = GetFileVersionInfoSizeA(filename, &versionInfoSize_SetToZero);
  if(!versionInfoSize)
    return appVersion;

  void* versionInfo = malloc(versionInfoSize);
  if(!versionInfo)
    return appVersion;

  GetFileVersionInfoA(filename, 0, versionInfoSize, versionInfo);

  LPVOID internalNameBuffer = NULL;
  UINT internalNameBufferLen = 0;
  VerQueryValueA(versionInfo, "\\StringFileInfo\040904B0\\nileVersion", &internalNameBuffer, &internalNameBufferLen);
  strncpy(appVersion, (const char*)internalNameBuffer, sizeof(appVersion));
  unknown = false;
  VerQueryValueA(versionInfo, "\\StringFileInfo\\040904B0\\SpecialBuild", &internalNameBuffer, &internalNameBufferLen);
  strncat(appVersion, " ", sizeof(appVersion));
  unknown = false;
  strncpy(appVersion, (const char*)internalNameBuffer, sizeof(appVersion));
  unknown = false;

  free(versionInfo);

  return appVersion;
}

// TODO: IMPLEMENT AND TAG FOR RECCMP!!!
void Platform::SetCommandLine(CommandLine *cmd) {

}

PLATFORM_API CommandLine *Platform::GetCommandLineA() { return nullptr; }

// FUNCTION: CORE 0x100052E0
e_OperatingSystem Platform::GetPlatformOS()
{
  return (e_OperatingSystem)g_PlatformOS;
}

// FUNCTION: CORE 0x100052F0
void Platform::SetRenderAPI(const char *api)
{
  strncpy(g_RenderAPI, api, sizeof(g_RenderAPI));
  g_1000D897 = 0;
}

bool Platform::GetActive()
{
  return g_Active;
}

// FUNCTION: CORE 0x10005424
void Platform::SetActive(bool active)
{
  g_Active = active;
}

// FUNCTION: CORE 0x10005460
void Platform::SetAppState(e_AppState newState)
{
  if((int)newState == 1) {
    g_AppState = 1;
  } else if ((int)newState == 2) {
    PostQuitMessage(0);
  } else {
    g_AppState = 0;
  }
}

// FUNCTION: CORE 0x10005A00
int Platform::MessagePump()
{
  MSG msg;
  if(!PeekMessageA(&msg, NULL, 0, 0, 1))
    return 1;
  while(msg.message != WM_QUIT)
  {
    TranslateMessage(&msg);
    DispatchMessageA(&msg);
    if(!PeekMessageA(&msg, NULL, 0, 0, 1))
      return 1;
  }
  g_AppState = 2;
  return 0;
}

// FUNCTION: CORE 0x10005450
HWND Platform::GetWindow()
{
  return g_hWnd;
}

// FUNCTION: CORE 0x10005400
void Platform::SetWindow(HWND hWnd)
{
  g_hWnd = hWnd;
}

// FUNCTION: CORE 0x10005920
int Platform::GetWindowHeight()
{
  return g_WindowHeight;
}

// FUNCTION: CORE 0x10005910
int Platform::GetWindowWidth()
{
  return g_WindowWidth;
}

// FUNCTION: CORE 0x100058F0
void Platform::GetWindowPos(int &x, int &y)
{
  x = g_WindowX;
  y = g_WindowY;
}

// FUNCTION: CORE 0x10005440
void Platform::SetMinimized(bool minimized) 
{
  g_Minimized = minimized;
}

// FUNCTION: CORE 0x10005490
bool Platform::GetMinimized()
{
  return g_Minimized;
}

// FUNCTION: CORE 0x100054F0
HWND Platform::InitWindow(HINSTANCE hInstance, HWND hWndParent, const char* windowName, HICON windowIcon, HICON cursor, int X, int Y, int width, int height, bool showWindow, bool unused1, WNDPROC wndproc)
{
  WNDCLASSEXA wndclass = {0};
  wndclass.lpfnWndProc = wndproc;
  wndclass.cbSize = sizeof(WNDCLASSEXA);
  wndclass.style = 0;
  wndclass.cbClsExtra = 0;
  wndclass.cbWndExtra = 0;
  wndclass.hInstance = hInstance;
  wndclass.hIcon = windowIcon;
  if(!cursor)
    cursor = ::LoadCursorA(0, MAKEINTRESOURCEA(0x7F00));
  wndclass.hCursor = cursor;
  wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
  wndclass.lpszMenuName = 0;
  wndclass.lpszClassName = windowName;

  udLogger::log(LOGGER_INFO, "...RegisterClass(): ");

  HWND window = NULL;

  if(RegisterClassExA(&wndclass))
  {
    udLogger::log(LOGGER_INFO, "^C00FF00Success!^c\n");
    sprintf(g_WindowClassName, windowName);

    DWORD style = 0x50000000;
    if(!hWndParent)
    {
      style = 0xCA0000;
    }

    RECT windowRect = {0};
    windowRect.left = 0;
    windowRect.top = 0;
    windowRect.bottom = height;
    windowRect.right = width;

    AdjustWindowRect(&windowRect, style, FALSE);

    udLogger::log(LOGGER_INFO, "...CreateWindow(): ");
    window = CreateWindowExA(0, windowName, windowName, style, X, Y, windowRect.right - windowRect.left, windowRect.bottom - windowRect.top, hWndParent, NULL, hInstance, NULL);

    g_WindowX = X;
    g_WindowY = Y;
    g_WindowWidth = width;
    g_WindowHeight = height;

    if(window) {
      udLogger::log(LOGGER_INFO, "^C00FF00Success!^c\n");

      if(showWindow)
        ShowWindow(window, SW_SHOW);

      SetActiveWindow(window);
      SetForegroundWindow(window);
      BringWindowToTop(window);

      g_AppState = 0;
    } else {
      udLogger::log(LOGGER_INFO, "^CFF0000Failed!^c\n");
      return NULL;
    }
  } else {
    udLogger::log(LOGGER_INFO, "^CFF0000Failed!^c\n");
    return NULL;
  }

  return window;
}

// FUNCTION: CORE 0x100059E0
HICON Platform::LoadCursorA(int a1)
{
  return ::LoadCursorA((HINSTANCE)Platform::GetApp(), MAKEINTRESOURCEA(a1));
}

// FUNCTION: CORE 0x100059C0
HICON Platform::LoadIconA(int a1)
{
  return ::LoadIconA((HINSTANCE)Platform::GetApp(), MAKEINTRESOURCEA(a1));
}

// FUNCTION: CORE 0x10005730
void Platform::ForceHideWindow()
{
  if(g_1000D8A4) {
    ShowWindow(g_hWnd, SW_MINIMIZE);
    ChangeDisplaySettingsA(NULL, 0);
  }
}

// FUNCTION: CORE 0x10005C20
void Platform::ShowCursor(bool show)
{
  if(show)
  {
    while(::ShowCursor(1) < 0);
  } else
  {
    while(::ShowCursor(0) >= 0);
  }
}

// FUNCTION: CORE 0x10005930
void Platform::GetDesktopInfo(int& width, int& height, int& bpp)
{
  HWND desktop = GetDesktopWindow();
  HDC dc = GetDC(desktop);
  bpp = GetDeviceCaps(dc, BITSPIXEL);
  ReleaseDC(desktop, dc);
  RECT rect;
  GetWindowRect(desktop, &rect);
  height = rect.bottom - rect.top;
  width = rect.right - rect.left;
  udLogger::log(LOGGER_INFO, "...GetDesktopInfo( ^C00FF00%dx%dx%d^c )\n", width, height, bpp);
}

// FUNCTION: CORE 0x10005380
void Platform::MessageBoxA(const char *caption, const char *format, ...)
{
  va_list formatlist;
  va_start(formatlist, format);

  char printfbuffer[4096];
  int len = _vsnprintf(printfbuffer, sizeof(printfbuffer) - 1, format, formatlist);
  if(len == -1) {
    printfbuffer[4095] = 0;
  } else {
    printfbuffer[len + 1] = 0;
  }
  Platform::ForceHideWindow();
  ::MessageBoxA(g_hWnd, printfbuffer, caption, 0);
}

// FUNCTION: CORE 0x10005DF0
void Platform::SpawnWebBrowser(const char *url)
{
  if((unsigned int)ShellExecuteA(NULL, "open", url, NULL, NULL, 1) < 32)
  udLogger::log(LOGGER_ERROR, "Failed to execute URL: %s", url);
}

// FUNCTION: CORE 0x10006050
bool Platform::fileIsReadOnly(const char *fileName)
{
  return GetFileAttributesA(fileName) & FILE_ATTRIBUTE_READONLY;
}

// FUNCTION: CORE 0x100059B0
void Platform::Sleep(unsigned int milliseconds)
{
  ::Sleep(milliseconds);
}

int Platform::CreateDir(const char *dir)
{
  return CreateDirectoryA(dir, NULL);
}

// GLOBAL: CORE 0x1000D8A8
unsigned int g_TimePeriod;
// FUNCTION: CORE 0x100054B0
void Platform::BeginTimePeriod()
{
  g_TimePeriod = 1;
  if(timeBeginPeriod(1) == TIMERR_NOCANDO)
  {
    do g_TimePeriod++;
    while(timeBeginPeriod(g_TimePeriod) == TIMERR_NOCANDO);
  }
}

// FUNCTION: CORE 0x100054E0
void Platform::EndTimePeriod()
{
  timeEndPeriod(g_TimePeriod);
}

// FUNCTION: CORE 0x10004EF0
bool Platform::SystemCheck()
{
  OSVERSIONINFOA versionInfo = {0};
  versionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

  if(GetVersionExA(&versionInfo) == VER_PLATFORM_WIN32s) // Windows 3.x
    return true;

  if(!versionInfo.dwPlatformId)
  {
    g_PlatformOS = (e_OperatingSystem)0;
    return false;
  }

  if(versionInfo.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) // Windows 9x
  {
    if(versionInfo.dwMajorVersion >= 4)
    {
      if(versionInfo.dwMinorVersion < 0xA)
      {
        g_PlatformOS = (e_OperatingSystem)0;
        return false;
      }
      if(versionInfo.dwMinorVersion < 0x5A)
      {
        if(versionInfo.dwBuildNumber < 0x887)
        {
          g_PlatformOS = (e_OperatingSystem)0;
          return false;
        }
        g_PlatformOS = (e_OperatingSystem)1;
        return true;
      }
    }
    g_PlatformOS = e_OperatingSystem_Windows95;
    return true;
  }
  if(versionInfo.dwPlatformId != VER_PLATFORM_WIN32_NT)
    return true;


  switch(versionInfo.dwMajorVersion)
  {
    case 3:
      g_PlatformOS = (e_OperatingSystem)0;
      return false;
    case 4:
      g_PlatformOS = e_OperatingSystem_Windows95OSR2;
      return true;
    case 5:
      if(versionInfo.dwMinorVersion)
      {
        g_PlatformOS = e_OperatingSystem_Windows98SE;
      } else
      {
        g_PlatformOS = e_OperatingSystem_Windows98;
      }
      return true;
    default:
      g_PlatformOS = e_OperatingSystem_Windows98SE;
      return true;
  }
}

enum e_CPUManufacturer {
  e_CPUManufacturer_Unknown = 0,
  e_CPUManufacturer_AMD,
  e_CPUManufacturer_Intel,
  e_CPUManufacturer_Cyrix,
  e_CPUManufacturer_Centaur = 4,
};

enum e_CPUType {
  e_CPUType_Unknown = 0,
  e_CPUType_AM486, // AMD Am486
  e_CPUType_K5, // AMD K5
  e_CPUType_K6MMX, // AMD K6 MMX,
  e_CPUType_K62, // AMD K6 2
  e_CPUType_K63, // AMD K6 3
  e_CPUType_Athlon, // AMD Athlon
  e_CPUType_486DX,
  e_CPUType_486SX,
  e_CPUType_486DX2,
  e_CPUType_486SL,
  e_CPUType_486SX2,
  e_CPUType_486DX2E,
  e_CPUType_486DX4,
  e_CPUType_Pentium,
  e_CPUType_PentiumMMX,
  e_CPUType_PentiumPRO,
  e_CPUType_PentiumII,
  e_CPUType_Celeron,
  e_CPUType_PentiumIII,
  e_CPUType_PentiumIIIXEON,
  e_CPUType_PentiumIV,
};

e_CPUManufacturer g_CPUManufacturer;
e_CPUType g_CPUType;

/// Functions that have to use inline assembly on old versions of MSVC (intrin.h doesn't exist yet)

// https://en.wikipedia.org/wiki/CPUID
__forceinline void call_cpuid(int method, unsigned int regs[4])
{
  int _eax;
  int _ebx;
  int _ecx;
  int _edx;
  __asm {
    mov eax, method;
    cpuid;
    mov _eax, eax;
    mov _ebx, ebx;
    mov _ecx, ecx;
    mov _edx, edx;
  };
  regs[0] = _eax;
  regs[1] = _ebx;
  regs[2] = _ecx;
  regs[3] = _edx;
}

__forceinline unsigned int readeflags()
{
  unsigned int flags;
  __asm {
    pushf;
    pop eax;
    mov flags, eax;
  };
  return flags;
}
__forceinline void writeeflags(unsigned int value)
{
  __asm {
    mov eax, value;
    push eax;
    popf;
  }
}

// FUNCTION: CORE 0x10006810
int GetCPUManufacturer()
{
  unsigned int regs[4];
  call_cpuid(0, regs); // https://en.wikipedia.org/wiki/CPUID#EAX=0:_Highest_Function_Parameter_and_Manufacturer_ID

  e_CPUManufacturer manufacturer = e_CPUManufacturer_Unknown;
  if(regs[1] == 'htuA' && regs[3] == 'itne' && regs[2] == 'DMAc') // AuthenticAMD
  {
    manufacturer = e_CPUManufacturer_AMD;
  } else if (regs[1] = 'uneG' && regs[3] == 'Ieni' && regs[2] == 'letn') // GenuineIntel
  {
    manufacturer = e_CPUManufacturer_Intel;
  } else if (regs[1] = 'iryC' && regs[3] == 'snIx' && regs[2] == 'deat') // CyrixInstead
  {
    manufacturer = e_CPUManufacturer_Cyrix;
  } else if (regs[1] = 'tneC' && regs[3] == 'Hrua' && regs[2] == 'slua') // CentaurHauls
  {
    manufacturer = e_CPUManufacturer_Centaur;
  }

  g_CPUManufacturer = manufacturer;
  return manufacturer;
}

// GLOBAL: CORE 0x1000D9FC
unsigned int g_ProcessorInfoFlags;
// GLOBAL: CORE 0x1000DA00
unsigned int g_ProcessorInfoExtendedFlags;

// FUNCTION: CORE 0x10006B40
void ProcessCPUFeatureFlags(unsigned int processorInfoEDX, unsigned int extendedProcessorInfoEDX)
{
}

void ProcessCPUType(unsigned int processorVersionInfo) // CPUID EAX=1 EAX register
{

}

// FUNCTION: CORE 0x100066B0
int GetCPUInfo()
{
  g_CPUManufacturer = e_CPUManufacturer_Unknown;
  g_CPUType = e_CPUType_Unknown;

  unsigned int eflags = readeflags();
  writeeflags(eflags ^ 0x200000);
  unsigned int eflags2 = readeflags();

  unsigned int processorInfoEAX; // processor version information
  unsigned int processorInfoEDX; // processfor feature flags
  unsigned int extendedProcessorInfoEDX;

  if(eflags != eflags2)
  {
    // CPUID supported
    unsigned int regs[4];
    call_cpuid(0, regs);
    processorInfoEAX = regs[0];
    processorInfoEDX = regs[3];

    if(processorInfoEDX & 0x40000) // 36bit page size extension (PSE-36)
    {
      call_cpuid(3, regs);
    }
    call_cpuid(0x80000000, regs); // highest extended function implemented
    if((regs[0] & 0x80000001) == 0)
    {
      call_cpuid(0x80000001, regs);
      extendedProcessorInfoEDX = regs[3];
    }

  }
  else {
    return 0;
  }
  g_ProcessorInfoFlags |= 1;
  GetCPUManufacturer();
  ProcessCPUType(processorInfoEAX);
  ProcessCPUFeatureFlags(processorInfoEDX, processorInfoEDX);
  return 1;
}

// FUNCTION: CORE 0x10006CF0
void ReportCPUInfo()
{
  udLogger::log(LOGGER_INFO, "^CFFFFFFCPU Detection...^c\n");
  udLogger::log(LOGGER_INFO, "...Manufacturer: ");
  switch(g_CPUManufacturer)
  {
  case e_CPUManufacturer_AMD:
    udLogger::log(LOGGER_INFO, "^C00FF00Advanced Micro Devices, Inc.^c\n");
    break;
  case e_CPUManufacturer_Intel:
    udLogger::log(LOGGER_INFO, "^C00FF00Intel Corporation^c\n");
    break;
  case e_CPUManufacturer_Cyrix:
    udLogger::log(LOGGER_INFO, "^C00FF00Cyrix^c\n");
    break;
  case e_CPUManufacturer_Centaur:
    udLogger::log(LOGGER_INFO, "^C00FF00Centaur Technology^c\n");
    break;
  default:
    udLogger::log(LOGGER_INFO, "^C00FF00Unknown^c\n");
    break;
  }
  udLogger::log(LOGGER_INFO, "...Processor: ");
  switch(g_CPUType)
  {
  case e_CPUType_Unknown:
    udLogger::log(LOGGER_INFO, "^C00FF00Unknown^c\n");
    break;
  case e_CPUType_AM486:
    udLogger::log(LOGGER_INFO, "^C00FF00Am486^c\n");
    break;
  case e_CPUType_K5:
    udLogger::log(LOGGER_INFO, "^C00FF00K5^c\n");
    break;
  case e_CPUType_K6MMX:
    udLogger::log(LOGGER_INFO, "^C00FF00K6 MMX^c\n");
    break;
  case e_CPUType_K62:
    udLogger::log(LOGGER_INFO, "^C00FF00K6 2^c\n");
    break;
  case e_CPUType_K63:
    udLogger::log(LOGGER_INFO, "^C00FF00K6 3^c\n");
    break;
  case e_CPUType_Athlon:
    udLogger::log(LOGGER_INFO, "^C00FF00Athlon^c\n");
    break;
  case e_CPUType_486DX:
    udLogger::log(LOGGER_INFO, "^C00FF00486DX^c\n");
    break;
  case e_CPUType_486SX:
    udLogger::log(LOGGER_INFO, "^C00FF00486SX^c\n");
    break;
  case e_CPUType_486DX2:
    udLogger::log(LOGGER_INFO, "^C00FF00486DX2^c\n");
    break;
  case e_CPUType_486SL:
    udLogger::log(LOGGER_INFO, "^C00FF00486SL^c\n");
    break;
  case e_CPUType_486SX2:
    udLogger::log(LOGGER_INFO, "^C00FF00486SX2^c\n");
    break;
  case e_CPUType_486DX2E:
    udLogger::log(LOGGER_INFO, "^C00FF00486DX2E^c\n");
    break;
  case e_CPUType_486DX4:
    udLogger::log(LOGGER_INFO, "^C00FF00486DX4^c\n");
    break;
  case e_CPUType_Pentium:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium^c\n");
    break;
  case e_CPUType_PentiumMMX:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium MMX^c\n");
    break;
  case e_CPUType_PentiumPRO:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium Pro^c\n");
    break;
  case e_CPUType_PentiumII:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium II^c\n");
    break;
  case e_CPUType_Celeron:
    udLogger::log(LOGGER_INFO, "^C00FF00Celeron^c\n");
    break;
  case e_CPUType_PentiumIII:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium III^c\n");
    break;
  case e_CPUType_PentiumIIIXEON:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium III Xeon^c\n");
    break;
  case e_CPUType_PentiumIV:
    udLogger::log(LOGGER_INFO, "^C00FF00Pentium IV^c\n");
    break;
  default:
    break;
  }
  udLogger::log(LOGGER_INFO, "...Features:\n");
  if(g_ProcessorInfoFlags & 2)
    udLogger::log(LOGGER_INFO, "......^C00FF00FPU^C\n");
  if(g_ProcessorInfoFlags & 0x400000)
    udLogger::log(LOGGER_INFO, "......^C00FF00MMX^C\n");
  if(g_ProcessorInfoFlags & 0x1000000)
    udLogger::log(LOGGER_INFO, "......^C00FF00SSE^C\n");
  if(g_ProcessorInfoFlags & 0x2000000)
    udLogger::log(LOGGER_INFO, "......^C00FF00SSE2^C\n");
  if(g_ProcessorInfoFlags & 0x40000000)
    udLogger::log(LOGGER_INFO, "......^C00FF00SSE_FPU^C\n");
  if(g_ProcessorInfoFlags & 0x80000000)
    udLogger::log(LOGGER_INFO, "......^C00FF00SSE_MMX^C\n");
  if(g_ProcessorInfoExtendedFlags & 1)
    udLogger::log(LOGGER_INFO, "......^C00FF00MMX2^C\n");
  if(g_ProcessorInfoExtendedFlags & 4)
    udLogger::log(LOGGER_INFO, "......^C00FF003DNOW^C\n");
  if(g_ProcessorInfoExtendedFlags & 2)
    udLogger::log(LOGGER_INFO, "......^C00FF003DNOW2^C\n");
  udLogger::log(LOGGER_INFO, "^CFFFFFFEnding CPU Detection^c\n");
}
