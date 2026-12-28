#include "soundplayer.h"

#include <raylib.h>
#include <unordered_map>
#include <string>
#include <algorithm>
#include "integers.h"

namespace {
    std::unordered_map<std::string, Sound> SavedSounds;

    Sound TryGetSoundFromSaved(const char* filePath) {
        if (SavedSounds.count(filePath) > 0) {
            return LoadSoundAlias(SavedSounds[filePath]);
        }

        SavedSounds[filePath] = LoadSound(filePath);
        return SavedSounds[filePath];
    }
}

BSound SoundPlayer::Sounds[MAX_PLAYING_SOUNDS];

void SoundPlayer::Initialize() {
    InitAudioDevice();
}

void SoundPlayer::Deinitialize() {
    for (auto& keyPair : SavedSounds) {
        if (IsSoundValid(keyPair.second)) {
            UnloadSound(keyPair.second);
        }
    }

    SavedSounds.clear();
    CloseAudioDevice();
}

void SoundPlayer::Update() {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (IsSoundPlaying(Sounds[i].SoundAsset)) {
            Sounds[i].Timer += GetFrameTime();
            Sounds[i].Timer = std::min(Sounds[i].Timer, Length(&Sounds[i]));
        }
    }
}

BSound* SoundPlayer::Play(const char* filePath, float volume) {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (!IsSoundPlaying(Sounds[i].SoundAsset) && !Sounds[i].Paused) {
            volume = std::max(volume, 0.0f);
            Sounds[i].SoundAsset = TryGetSoundFromSaved(filePath);
            SetSoundVolume(Sounds[i].SoundAsset, ToGain(GameVolume * volume));
            Sounds[i].Volume = volume;
            PlaySound(Sounds[i].SoundAsset);
            Sounds[i].Timer = 0.0f;
            return &Sounds[i];
        }
    }

    return nullptr;
}

bool SoundPlayer::IsPlaying(BSound* sound) {
    if (sound == nullptr) {
        return false;
    }

    return IsSoundPlaying(sound->SoundAsset);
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

    return !IsSoundPlaying(sound->SoundAsset) && !sound->Paused;
}

void SoundPlayer::Stop(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    StopSound(sound->SoundAsset);
}

void SoundPlayer::StopAllSounds() {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        StopSound(Sounds[i].SoundAsset);
    }
}

void SoundPlayer::SetGameVolume(float volume) {
    GameVolume = std::max(volume, 0.0f);

    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        SetSoundVolume(Sounds[i].SoundAsset, ToGain(GameVolume * Sounds[i].Volume));
    }
}

void SoundPlayer::Pause(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    PauseSound(sound->SoundAsset);
}

void SoundPlayer::Resume(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    ResumeSound(sound->SoundAsset);
}

float SoundPlayer::Position(BSound* sound) {
    if (sound == nullptr) {
        return -1.0f;
    }

    return sound->Timer;
}

float SoundPlayer::Length(BSound* sound) {
    if (sound == nullptr) {
        return -1.0f;
    }

    return (float)sound->SoundAsset.frameCount / sound->SoundAsset.stream.sampleRate;
}