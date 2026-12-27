#include "draw.h"

#include <ILI9341_t3.h>

#define TFT_CS 10
#define TFT_DC 9
#define TFT_RST -1

namespace {
    DMAMEM Colour PreviousScreenBuffer[SCREEN_PIXEL_COUNT];
    ILI9341_t3 Tft = ILI9341_t3(TFT_CS, TFT_DC, TFT_RST);
}

Colour Draw::ScreenBuffer[SCREEN_PIXEL_COUNT];

FLASHMEM void Draw::Initialize() {
    Tft.begin();
    Tft.setRotation(3);

    memset(ScreenBuffer, 0x0000, SCREEN_PIXEL_COUNT * sizeof(Colour));
    memset(PreviousScreenBuffer, DEFAULT_SPRITE_TRANSPARENT_COLOUR, SCREEN_PIXEL_COUNT * sizeof(Colour));
}

void Draw::Update() {
    const int MERGE_GAP = 16; 

    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        int rectStart = -1;
        int lastDirtyX = -1;
        int32 row = y * SCREEN_WIDTH;

        for (int x = 0; x < SCREEN_WIDTH; x++) {
            int i = row + x;

            if (ScreenBuffer[i] != PreviousScreenBuffer[i]) {
                if (rectStart < 0) {
                    rectStart = x; // Start of a new dirty block
                }
                
                lastDirtyX = x; // Keep tracking the last seen dirty pixel
            } else if (rectStart >= 0) {
                // We hit a clean pixel. Is the gap big enough to justify stopping?
                if ((x - lastDirtyX) >= MERGE_GAP) {
                    int recLength = lastDirtyX - rectStart + 1;
                    // Send the block (which includes some unchanged pixels up to lastDirtyX)
                    Tft.writeRect(rectStart, y, recLength, 1, &ScreenBuffer[row + rectStart]);
                    rectStart = -1;
                }
            }
        }

        // Flush anything left at the end of the scanline
        if (rectStart >= 0) {
            int recLength = lastDirtyX - rectStart + 1;
            Tft.writeRect(rectStart, y, recLength, 1, &ScreenBuffer[row + rectStart]);
        }
    }

    memcpy(PreviousScreenBuffer, ScreenBuffer, SCREEN_PIXEL_COUNT * sizeof(Colour));
}