#include "draw.h"

#include <raylib.h>
#include <cstring>

namespace {
    Image ScreenImage = {
        .data = nullptr,
        .width = SCREEN_WIDTH,
        .height = SCREEN_HEIGHT,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R5G6B5
    };

    Texture2D ScreenTexture = {};
}

Colour Draw::ScreenBuffer[SCREEN_PIXEL_COUNT];

void Draw::Initialize() {
    ScreenImage.data = ScreenBuffer;
    ScreenTexture = LoadTextureFromImage(ScreenImage);
    SetTextureFilter(ScreenTexture, TEXTURE_FILTER_POINT);

    memset(ScreenBuffer, 0x0000, SCREEN_PIXEL_COUNT * sizeof(Colour));
}

void Draw::Update() {
    UpdateTexture(ScreenTexture, ScreenBuffer);
    DrawTexture(ScreenTexture, 0, 0, WHITE);
}