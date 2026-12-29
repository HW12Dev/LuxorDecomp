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

enum e_snd3dSoundTypes {
  e_snd3dSoundTypes_SFX = 0,
  e_snd3dSoundTypes_Music = 1,
  // Special, do not use
  e_snd3dSoundTypes_All = 0xff
};

class snd3dHandle;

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

enum snd3dHandle_Overrides {
  snd3dHandle_Overrides_Volume = 0x1,
  snd3dHandle_Overrides_FrequencyScale = 0x2,
  snd3dHandle_Overrides_Pan = 0x4,
  snd3dHandle_Overrides_Priority = 0x8,
  snd3dHandle_Overrides_Attenuation = 0x10,
  snd3dHandle_Overrides_3D = 0x20,
  snd3dHandle_Overrides_Loop = 0x40,
  snd3dHandle_Overrides_Pause = 0x80,
};

class snd3dSound;

class SND3D_API snd3dHandle : public Allocator<snd3dHandle, MEMORY_BANK_SOUND> {
public:
  void setFrequencyScale(float);

  void setLoop(bool loop);
  void stop();

  
  enum e_eventCbType {e_eventCbType_Ended = 0, e_eventCbType_Unknown = 1, e_eventCbType_SyncPoint = 2};
  typedef bool (__cdecl *eventCbType)(int, void *, snd3dHandle *, void *, int);

  int unknown1;
  snd3dSound* source_sound;
  e_snd3dSoundTypes type;
  snd3dHandle_Overrides override_flags;
  float volume;
  float frequency_scale;
  float pan;
  int priority;
  float attenuation_min_distance;
  float attenuation_max_distance;
  float _3d_position_x;
  float _3d_position_y;
  float _3d_position_z;
  float _3d_acceleration_x;
  float _3d_acceleration_y;
  float _3d_acceleration_z;
  bool looping;
  bool paused;
  bool muted;

  eventCbType ended_event;
  void* ended_event_userdata;
  eventCbType unknown_event;
  void* unknown_event_userdata;
  eventCbType syncpoint_event;
  void* syncpoint_event_userdata;
};
