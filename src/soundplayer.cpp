#include "soundplayer.h"

float SoundPlayer::GameVolume = 1.0f;

float SoundPlayer::GetGameVolume() {
    return GameVolume;
}

// This gain formula might change depending on how I want the volume to be controlled.
float SoundPlayer::ToGain(float volume) {
    return volume * volume;
}