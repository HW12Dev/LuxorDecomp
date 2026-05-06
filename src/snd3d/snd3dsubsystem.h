#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include "preferences.h"
#include "object.h"

#ifdef SND3D_INTERNAL
#define SND3D_API __declspec(dllexport)
#else
#define SND3D_API __declspec(dllimport)
#endif

class snd3dSubsystem;
SND3D_API snd3dSubsystem* g_snd3d;

class snd3dHandle;

enum e_snd3dSoundTypes {
  e_snd3dSoundTypes_SFX = 0,
  e_snd3dSoundTypes_Music
};


class SND3D_API snd3dSubsystem : public Allocator<snd3dSubsystem, MEMORY_BANK_3DSOUND> {
public:
  int initialize(Preferences*, HWND, bool);
  void update(float);

  int loadSoundLibrary(const char*);

  void startPlaylist(const char*, const char*, bool);
  void stopPlaylist(bool);

  float getMasterVolume(e_snd3dSoundTypes);
  void setMasterVolume(e_snd3dSoundTypes, float);

  snd3dHandle* playSound(e_snd3dSoundTypes soundtype, const char* name, bool, bool);

  void suspend(bool);
  int shutdown();
};

class SND3D_API snd3dHandle {
public:
  void setFrequencyScale(float);

  void setLoop(bool loop);
  void stop();
};
