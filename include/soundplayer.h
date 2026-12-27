#pragma once

#include "static_class.h"
#include "bsound.h"
#include "bstring.h"

#define MAX_PLAYING_SOUNDS 16

class SoundPlayer {
    STATIC_CLASS(SoundPlayer)

private:
    static float GameVolume;
    static BSound Sounds[MAX_PLAYING_SOUNDS];

    static float ToGain(float volume);

public:
    static void Initialize();
    static void Deinitialize();
    static void Update();
    static BSound* Play(const char* filePath, float volume);
    static bool IsPlaying(BSound* sound);
    static bool IsPaused(BSound* sound);
    static bool IsStopped(BSound* sound);
    static void Stop(BSound* sound);
    static void StopAllSounds();
    static float GetGameVolume();
    static void SetGameVolume(float volume);
    static void Pause(BSound* sound);
    static void Resume(BSound* sound);
    static float Position(BSound* sound);
    static float Length(BSound* sound);
};