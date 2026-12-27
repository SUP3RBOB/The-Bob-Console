#include "utils.h"

#include <Entropy.h>
#include <core_pins.h>
#include <pgmspace.h>

FLASHMEM uint32 Utils::GetRandomSeed() {
    return Entropy.random();
}

void Utils::Delay(float seconds) {
    delay(seconds * 1000.0f);
}