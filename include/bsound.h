#pragma once

#if defined(PLATFORM_TEENSY)

    #include "integers.h"
    #include <Audio.h>

    class BSound {
    public:
        AudioPlaySdWav Wav;
        AudioConnection Connection;
        bool Reserved;
        AudioMixer4* Mixer;
        int32 Channel;
        float Volume;

        BSound(AudioMixer4& mixer, int32 mixerChannel);
    };

#else

    #include <raylib.h>

    class BSound {
    public:
        Sound SoundAsset;
        float Volume;
        bool Paused;
        float Timer;
        
        BSound();
    };

#endif