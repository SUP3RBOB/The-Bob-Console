#include "sprite.h"

#include "attributes.h"

FLASHFUNC BSprite::BSprite(int32 width, int32 height, Colour* pixels) :
    Width(width),
    Height(height),
    Pixels(pixels)
{
}

FLASHFUNC BSprite::~BSprite() {
    if (Pixels != nullptr) {
        SPRITE_FREE(Pixels);
    }
}