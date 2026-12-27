#include "soundplayer.h"

#include <Audio.h>

namespace {
    AudioOutputI2S I2S;
    AudioMixer4 MixerMain;
    AudioMixer4 Mixer1;
    AudioMixer4 Mixer2;
    AudioMixer4 Mixer3;
    AudioMixer4 Mixer4;
    AudioConnection MainConnection(MixerMain, 0, I2S, 0);
    AudioConnection MixerConnection1(Mixer1, 0, MixerMain, 0);
    AudioConnection MixerConnection2(Mixer2, 0, MixerMain, 1);
    AudioConnection MixerConnection3(Mixer3, 0, MixerMain, 2);
    AudioConnection MixerConnection4(Mixer4, 0, MixerMain, 3);
}

BSound SoundPlayer::Sounds[MAX_PLAYING_SOUNDS] {
    BSound(Mixer1, 0), BSound(Mixer1, 1), BSound(Mixer1, 2), BSound(Mixer1, 3),
    BSound(Mixer2, 0), BSound(Mixer2, 1), BSound(Mixer2, 2), BSound(Mixer2, 3),
    BSound(Mixer3, 0), BSound(Mixer3, 1), BSound(Mixer3, 2), BSound(Mixer3, 3),
    BSound(Mixer4, 0), BSound(Mixer4, 1), BSound(Mixer4, 2), BSound(Mixer4, 3)
};

FLASHMEM void SoundPlayer::Initialize() {
    AudioMemory(150);

    MixerMain.gain(0, 1.0f);

    for (int32 i = 0; i < 4; i++) {
        Mixer1.gain(i, 1.0f);
        Mixer2.gain(i, 1.0f);
        Mixer3.gain(i, 1.0f);
        Mixer4.gain(i, 1.0f);
    }
}

FLASHMEM void SoundPlayer::Deinitialize() {
    // Do nothing here
    // I could stop all the sounds here but that shouldn't matter right?.... Right!!?
}

void SoundPlayer::Update() {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (Sounds[i].Reserved) {
            Sounds[i].Reserved = false;
        }
    }
}

BSound* SoundPlayer::Play(const char* filePath, float volume) {
    for (int32 i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (!Sounds[i].Reserved && Sounds[i].Wav.isStopped()) {
            volume = std::max(volume, 0.0f);
            Sounds[i].Wav.play(filePath);
            Sounds[i].Mixer->gain(Sounds[i].Channel, ToGain(GameVolume * volume));
            Sounds[i].Reserved = true;
            Sounds[i].Volume = volume;
            return &Sounds[i];
        }
    }

    return nullptr;
}

bool SoundPlayer::IsPlaying(BSound* sound) {
    if (sound == nullptr) {
        return false;
    }

    return sound->Reserved || sound->Wav.isPlaying();
}

bool SoundPlayer::IsPaused(BSound* sound) {
    if (sound == nullptr) {
        return false;
    }

    return sound->Wav.isPaused();
}

bool SoundPlayer::IsStopped(BSound* sound) {
    if (sound == nullptr) {
        return true;
    }

    return sound->Wav.isStopped();
}

void SoundPlayer::Stop(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    sound->Wav.stop();
}

void SoundPlayer::StopAllSounds() {
    for (int i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        Sounds[i].Wav.stop();
        Sounds[i].Reserved = false;
    }
}

void SoundPlayer::SetGameVolume(float volume) {
    GameVolume = std::max(volume, 0.0f);

    for (int i = 0; i < MAX_PLAYING_SOUNDS; i++) {
        if (!Sounds[i].Wav.isStopped()) {
            Sounds[i].Mixer->gain(Sounds[i].Channel, ToGain(GameVolume * Sounds[i].Volume));
        }
    }
}

void SoundPlayer::Pause(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    if (sound->Wav.isPlaying()) {
        sound->Wav.togglePlayPause();
    }
}

void SoundPlayer::Resume(BSound* sound) {
    if (sound == nullptr) {
        return;
    }

    if (sound->Wav.isPaused()) {
        sound->Wav.togglePlayPause();
    }
}

float SoundPlayer::Position(BSound* sound) {
    if (sound == nullptr) {
        return -1.0f;
    }

    return sound->Wav.positionMillis() / 1000.0f;
}

float SoundPlayer::Length(BSound* sound) {
    if (sound == nullptr) {
        return -1.0f;
    }

    return sound->Wav.lengthMillis() / 1000.0f;
}