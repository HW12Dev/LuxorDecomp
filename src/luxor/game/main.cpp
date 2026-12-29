#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include "platform.h"
#include "crash.h"
#include "memorymanager.h"
#include "commandline.h"
#include "logger.h"
#include "file.h"

#include "game/gameentry.h"

#include <string.h>
#include <stdio.h>
#include <cstdio>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include "game/uistagemap.h"

#pragma comment(lib, "User32.lib")
#pragma comment(lib, "dsetup.lib")

class MemoryModel : public MemoryMgr {
public:
  MemoryModel();

  void reportBanks();
  void report();

  // in decomp only, needs to exist because of a TLS race condition/the table of banks not being optimised into .data
  void init();
};

MemoryModel g_Memory;

// FUNCTION: LUXOR 0x0040F380
bool CreateMutices()
{
  return true;
}

// not real name. named strangely otherwise compiler inserts a stub that accepts environment variables
// FUNCTION: LUXOR 0x0040F020
int mainEntry(int argc, char* argv[])
{
  CommandLine cmd;

  g_Memory.init();

  if(g_Memory.initialize())
  {
    ReportLastError();
    return 1;
  } else if (CreateMutices())
  {
    cmd.addCommand("-logoSprite", 1, 0);
    cmd.addCommand("-logoX", 1, 0);
    cmd.addCommand("-logoY", 1, 0);
    cmd.addCommand("-timescale", 1, 0);
    cmd.addCommand("-weblink", 1, 0);
    cmd.addCommand("-unlockstages", 0, 0);
    cmd.addCommand("-unlocklevels", 0, 0);
    cmd.init(argc, argv);
    Platform::SystemCheck();
    Platform::SetCommandLine(&cmd);
    File::initialize(false);
    File::loadArchive("data/data.mjz");
    File::registerThread();
    bool showLoggerWindow = cmd.cmdExists("-logger");
    if(Platform::CreateAppFilename("", ".log"))
    {
      udLogger::start(Platform::CreateAppFilename("", ".log"));
      udLogger::registerClient("^C00FFFFMainThread^c");
      if(showLoggerWindow)
        udLogger::showWindow(true);
      
      char appTitleAndVersion[MAX_PATH];
      _snprintf(appTitleAndVersion, sizeof(appTitleAndVersion), "%s %s", Platform::GetAppTitle(), Platform::GetAppVersion());
      appTitleAndVersion[sizeof(appTitleAndVersion)-1] = '\x00';

      udLogger::log(LOGGER_INFO, "^CFFFFFF%s^c\n", appTitleAndVersion);
      udLogger::log(LOGGER_INFO, "^CFFFFFFCommandLine Arguments:^c\n   ");
      for(int i = 1; i < argc; i++)
        udLogger::log(LOGGER_INFO, "%s ", argv[i]);
      udLogger::log(LOGGER_INFO, "\n");

      g_Memory.reportBanks();

      ReportCPUInfo();

      TEMPLOG("allocating game\n");
      gameEntry* game = MEMORYMGR_NEW(MEMORY_BANK_MAIN, gameEntry, "main.cpp", 146)(appTitleAndVersion, Platform::CreateAppFilename(".\\", ".ini"), 101);

      TEMPLOG("made it to if(game)\n");
      if(game)
      {
        TEMPLOG("game was not null!\n");
        game->mainLoop();
        OBJECT_DESTROY(game, true);;
      }
      if(udLogger::isVisible()) TEMPLOG("game exited, waiting for logger to close\n");
      // MemoryModel::report
      while(udLogger::isVisible())
        Sleep(1);
      udLogger::terminate();
      File::unregisterThread();
      // sub_40F4B0
    } else
    {
      char error[MAX_PATH];
      _snprintf(error, sizeof(error), "Invalid log file name %s.", Platform::CreateAppFilename("", ".log"));
      error[sizeof(error)-1] = '\x00';
      MessageBoxA(NULL, error, Platform::GetAppTitle(), 0);
    }
    return 0;
  }
  return 1;
}

// STUB: LUXOR 0x00419250
void installWindowsHook(HINSTANCE hInstance, bool install)
{
  
}

int main(int argc, char** argv) {
  return mainEntry(argc, argv);
}

// FUNCTION: LUXOR 0x004193C0
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
  char buffer[MAX_PATH];

  _snprintf(buffer, sizeof(buffer), "%s %s", Platform::GetAppTitle(), Platform::GetAppVersion());
  if(!InitCrashHandler(buffer, Platform::GetAppFilePrefix()))  
    return FALSE;
  
  Platform::SetApp(hInstance);
  GetCPUInfo();
  Platform::BeginTimePeriod();
  installWindowsHook(hInstance, true);
  int exitcode = mainEntry(__argc, __argv);
  installWindowsHook(hInstance, false);
  Platform::EndTimePeriod();

  TEMPLOG("Exited with code %u\n", exitcode);
  return exitcode;
}


struct MemoryBankData {
  char name[32];
  e_MemoryLocation location;
  e_MemoryBankType banktype;
  unsigned int unknown;

  MemoryBankData(const char* name, e_MemoryLocation location, e_MemoryBankType banktype, unsigned int unknown) {strncpy(this->name, name, sizeof(this->name)); this->location = location; this->banktype = banktype; this->unknown = unknown;}
};

static MemoryBankData s_memoryBankData[14] = {
  MemoryBankData("Main Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("Image Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("Graphics Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("Scene Graph Blt Pool", e_MemoryLocation_Hunk, e_MemoryBankType_Unknown1, 0x140000),
  MemoryBankData("Graphics Events", e_MemoryLocation_Hunk, e_MemoryBankType_Unknown1, 0x4000),
  MemoryBankData("DX8 Command Stream", e_MemoryLocation_Hunk, e_MemoryBankType_Unknown1, 0x20000),
  MemoryBankData("Particle System Memory", e_MemoryLocation_Hunk, e_MemoryBankType_Unknown1, 0x200000),
  MemoryBankData("Sound Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("Music Memory", e_MemoryLocation_Hunk, e_MemoryBankType_Unknown1, 0),
  MemoryBankData("UI Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("3d Sound Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0xF00000),
  MemoryBankData("Game Memory", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("Physics Entities", e_MemoryLocation_Heap, e_MemoryBankType_Unknown, 0),
  MemoryBankData("Physics Collisions", e_MemoryLocation_Hunk, e_MemoryBankType_Unknown1, 0x80000),
};


MemoryModel::MemoryModel() {}
void MemoryModel::init()
{
  unknown4[1].allocfunc = ::malloc;
  unknown4[1].reallocfunc = ::realloc;
  unknown4[1].freefunc = ::free;
  for(int i = 0; i < sizeof(s_memoryBankData)/sizeof(s_memoryBankData[0]); i++)
  {
    TEMPLOG("defineBank: %u %u %s %u\n", s_memoryBankData[i].location, s_memoryBankData[i].banktype, s_memoryBankData[i].name, s_memoryBankData[i].unknown);
    defineBank(s_memoryBankData[i].location, s_memoryBankData[i].banktype, s_memoryBankData[i].name, s_memoryBankData[i].unknown);
  }
}

// FUNCTION: LUXOR 0x00418F50
void MemoryModel::reportBanks() 
{
  int totalMemoryAllocated = 0;
  if(numberofbanks > 0)
  {
    for(int i = 0; i < numberofbanks; i++)
    {
      const char* type;

      switch(banks[i].banklocation)
      {
      case e_MemoryLocation_Heap:
        type = "heap";
        break;
      case e_MemoryLocation_Hunk:
        type = "hunk";
        break;
      default:
        type = "unknown";
        break;
      }

      totalMemoryAllocated += banks[i].unknown1;
      udLogger::log(LOGGER_INFO, "^CFF0000Memory:^c Allocated %s: ^C0000FF%s^c [%d]\n", type, &banks[i].name[0], banks[i].unknown1);
    }
  }

  udLogger::log(LOGGER_INFO, "^CFFFFFFTotal Memory Allocated:^c [%d]\n", totalMemoryAllocated);
}

void MemoryModel::report() {}
