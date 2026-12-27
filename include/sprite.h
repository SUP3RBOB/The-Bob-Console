#pragma once

#include "integers.h"

#if defined(PLATFORM_TEENSY)
    #include <wiring.h>
    #define SPRITE_ALLOC(size) extmem_malloc(size)
    #define SPRITE_FREE(memory) extmem_free(memory)

#else
    #include <cstdlib>
    #define SPRITE_ALLOC(size) malloc(size)
    #define SPRITE_FREE(memory) free(memory)
#endif

class BSprite {
public:
    int32 Width = 0;
    int32 Height = 0;
    Colour* Pixels = nullptr;

    BSprite(int32 width, int32 height, Colour* pixels);
    BSprite(const BSprite&) = delete;
    BSprite& operator=(const BSprite&) = delete;
    ~BSprite();
};