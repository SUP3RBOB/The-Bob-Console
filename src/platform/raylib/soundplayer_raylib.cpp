#include "soundplayer.h"

#include <raylib.h>
#include <unordered_map>
#include <string>
#include <algorithm>
#include "integers.h"

BSound SoundPlayer::Sounds[MAX_PLAYING_SOUNDS];

void SoundPlayer::Initialize() {
    InitAudioDevice();
}

void SoundPlayer::Deinitialize() {
    for (BSound& sound : Sounds) {
        if (IsMusicValid(sound.SoundAsset)) {
            UnloadMusicStream(sound.SoundAsset);
        }
    }

    CloseAudioDevice();
}

void SoundPlayer::Update() {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (IsMusicValid(Sounds[i].SoundAsset)) {
            UpdateMusicStream(Sounds[i].SoundAsset);
        }
    }
}

BSound* SoundPlayer::Play(const char* filePath, float volume) {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (!IsMusicStreamPlaying(Sounds[i].SoundAsset) && !Sounds[i].Paused) {
            if (IsMusicValid(Sounds[i].SoundAsset)) {
                StopMusicStream(Sounds[i].SoundAsset);
                UnloadMusicStream(Sounds[i].SoundAsset);
            }

            Sounds[i].SoundAsset = LoadMusicStream(filePath);
            if (!IsMusicValid(Sounds[i].SoundAsset)) {
                return nullptr;
            }

            volume = std::max(volume, 0.0f);
            Sounds[i].SoundAsset.looping = false;
            SetMusicVolume(Sounds[i].SoundAsset, ToGain(GameVolume * volume));
            Sounds[i].Volume = volume;
            Sounds[i].Paused = false;
            
            PlayMusicStream(Sounds[i].SoundAsset);

            return &Sounds[i];
        }
    }

    return nullptr;
}

bool SoundPlayer::IsPlaying(BSound* sound) {
    if (sound == nullptr) {
        return false;
    }

    return IsMusicStreamPlaying(sound->SoundAsset);
}

bool SoundPlayer::IsPaused(BSound* sound) {
    if (sound == nullptr) {
        return false;
    }

    return sound->Paused;
}

bool SoundPlayer::IsStopped(BSound* sound) {
    if (sound == nullptr) {
        return true;
    }

    return !IsMusicStreamPlaying(sound->SoundAsset) && !sound->Paused;
}

void SoundPlayer::Stop(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    StopMusicStream(sound->SoundAsset);
}

void SoundPlayer::StopAllSounds() {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        StopMusicStream(Sounds[i].SoundAsset);
    }
}

void SoundPlayer::SetGameVolume(float volume) {
    GameVolume = std::max(volume, 0.0f);

    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        SetMusicVolume(Sounds[i].SoundAsset, ToGain(GameVolume * Sounds[i].Volume));
    }
}

void SoundPlayer::Pause(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    PauseMusicStream(sound->SoundAsset);
    sound->Paused = true;
}

void SoundPlayer::Resume(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    ResumeMusicStream(sound->SoundAsset);
    sound->Paused = false;
}

float SoundPlayer::Position(BSound* sound) {
    if (sound == nullptr) {
        return -1.0f;
    }

    return GetMusicTimePlayed(sound->SoundAsset);
}

float SoundPlayer::Length(BSound* sound) {
    if (sound == nullptr) {
        return -1.0f;
    }

    return GetMusicTimeLength(sound->SoundAsset);
}