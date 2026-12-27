#include "bsound.h"

FLASHMEM BSound::BSound(AudioMixer4& mixer, int32 mixerChannel) :
    Wav(),
    Connection(Wav, 0, mixer, mixerChannel),
    Reserved(false),
    Mixer(&mixer),
    Channel(mixerChannel),
    Volume(1.0f)
{
}