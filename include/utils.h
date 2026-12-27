#pragma once

#include "integers.h"

// This is literally just for random other stuff that can be cateogirzed but I'm too lazy to make a script for.

namespace Utils {
    // Don't spam call this. Use once to initialize Lua's random seed.
    uint32 GetRandomSeed();

    void Delay(float seconds);
}