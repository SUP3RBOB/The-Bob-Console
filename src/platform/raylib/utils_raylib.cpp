#include "utils.h"

#include <random>
#include <raylib.h>

uint32 Utils::GetRandomSeed() {
    std::random_device RandomDevice;
    return (uint32)RandomDevice();
}

void Utils::Delay(float seconds) {
    WaitTime(seconds);
}