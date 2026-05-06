#define SND3D_INTERNAL
#include "snd3dsubsystem.h"

//snd3dSubsystem* g_snd3d;

int snd3dSubsystem::initialize(Preferences *, HWND, bool)
{
  return 0;
}

void snd3dSubsystem::update(float) {}

int snd3dSubsystem::loadSoundLibrary(const char *) {return 0;}

void snd3dSubsystem::startPlaylist(const char *, const char *, bool) {}

void snd3dSubsystem::stopPlaylist(bool) {}

float snd3dSubsystem::getMasterVolume(e_snd3dSoundTypes) { return 0.0f; }

void snd3dSubsystem::setMasterVolume(e_snd3dSoundTypes, float) {}

snd3dHandle *snd3dSubsystem::playSound(e_snd3dSoundTypes soundtype, const char *name, bool, bool) {
  return nullptr;
}

void snd3dSubsystem::suspend(bool) {}

int snd3dSubsystem::shutdown() {return 0;}

void snd3dHandle::setFrequencyScale(float) {}

void snd3dHandle::setLoop(bool loop) {}

void snd3dHandle::stop() {}
