#include "draw.h"

#include "bfile.h"
#include "sprite.h"
#include "attributes.h"

#if defined(PLATFORM_TEENSY)
    #include <Arduino.h>

    extern const unsigned char glcdfont[];

#else
    #include <cmath>
    #include <cstring>
    #include "glcdfont.h"
#endif

Colour Draw::ScreenBuffer[SCREEN_PIXEL_COUNT];
Colour Draw::SpriteTransparentColour = DEFAULT_SPRITE_TRANSPARENT_COLOUR;
bool Draw::SpriteTransparency = true;

Colour Draw::BlendColours(Colour a, Colour b) {
    if (b == 0xFFFF) {
        return a;
    }

    if (a == 0xFFFF) {
        return b;
    }

    if (a == 0x0000 || b == 0x0000) {
        return 0x0000;
    }

    if (a == b) {
        return a;
    }

    uint32 ar = (a >> 11) & 0x1F;
    uint32 ag = (a >> 5) & 0x3F;
    uint32 ab = a & 0x1F;

    uint32 br = (b >> 11) & 0x1F;
    uint32 bg = (b >> 5) & 0x3F;
    uint32 bb = b & 0x1F;

    ar = (ar * br) >> 5;
    ag = (ag * bg) >> 6;
    ab = (ab * bb) >> 5;

    return (ar << 11) | (ag << 5) | ab;
}

Colour Draw::BlendAlpha(uint32 sourceColour, uint32 backgroundColour, float alpha) {
    if (alpha >= 1.0f) {
        return sourceColour;
    }

    if (alpha <= 0.0f) {
        return backgroundColour;
    }

    uint32 trimmedAlpha = (uint32)((alpha * 32.0f) + 0.5f);
    backgroundColour = (backgroundColour | (backgroundColour << 16)) & 0b00000111111000001111100000011111;
    sourceColour = (sourceColour | (sourceColour << 16)) & 0b00000111111000001111100000011111;
    uint32 result = ((((sourceColour - backgroundColour) * trimmedAlpha) >> 5) + backgroundColour) & 0b00000111111000001111100000011111;

    return (Colour)((result >> 16) | result);
}

void Draw::ClipRectangleHorizontal(int16& outX, int16& outWidth) {
    if (outX < 0) {
        outWidth += outX;
        outX = 0;
    }
    
    if ((outX + outWidth - 1) >= SCREEN_WIDTH) {
        outWidth = SCREEN_WIDTH - outX;
    }
}

void Draw::ClipRectangleVertical(int16& outY, int16& outHeight) {
    if (outY < 0) {
        outHeight += outY;
        outY = 0;
    }

    if ((outY + outHeight - 1) >= SCREEN_HEIGHT) {
        outHeight = SCREEN_HEIGHT - outY;
    }
}

void Draw::LineHorizontal(int16 x, int16 y, int16 width, Colour colour, float alpha) {
    if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT || y < 0) {
        return;
    }

    ClipRectangleHorizontal(x, width);

    Colour* pixel = &ScreenBuffer[y * SCREEN_WIDTH + x];

    while (width > 0) {
        *pixel = BlendAlpha(colour, *pixel, alpha);
        pixel++;
        width--;
    }
}

void Draw::LineVertical(int16 x, int16 y, int16 height, Colour colour, float alpha) {
    if (x >= SCREEN_WIDTH || x < 0 || y >= SCREEN_HEIGHT) {
        return;
    }

    ClipRectangleVertical(y, height);

    Colour* pixel = &ScreenBuffer[y * SCREEN_WIDTH + x];

    while (height > 0) {
        *pixel = BlendAlpha(colour, *pixel, alpha);
        pixel += SCREEN_WIDTH;
        height--;
    }
}

void Draw::GetNextLineLength(const char* text, int16 maxWidth, uint8 size, TextWrap wrap, int32& charsToDraw, int32& charsToAdvance) {
    int32 charWidth = 6 * size;
    int32 currentWidth = 0;
    int32 lastSpaceIndex = -1;
    int32 i = 0;

    while (text[i] != '\0' && text[i] != '\n') {
        if (wrap != TextWrap::None && (currentWidth + charWidth) > maxWidth) {
            if (wrap == TextWrap::Word && lastSpaceIndex != -1) {
                charsToDraw = lastSpaceIndex;
                charsToAdvance = lastSpaceIndex + 1;
                return;
            } else {
                charsToDraw = i;
                charsToAdvance = i;
                return;
            }
        }
        if (text[i] == ' ') {
            lastSpaceIndex = i;
        }

        currentWidth += charWidth;
        i++;
    }

    charsToDraw = i;
    charsToAdvance = (text[i] == '\n') ? i + 1 : i;
}

FLASHFUNC uint16 Draw::Read16(BFile& file) {
    uint8 b[2];
    file.Read(b, 2);
    return b[0] | (b[1] << 8);
}

FLASHFUNC uint32 Draw::Read32(BFile& file) {
    uint8 b[4];
    file.Read(b, 4);
    return b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24);
}

FLASHFUNC BSprite* Draw::LoadSprite(const char* spritePath) {
    BFile bmp = BFile(spritePath);
    if (!bmp.IsOpen()) {
        return nullptr;
    }

    if (Read16(bmp) != 0x4D42) {
        return nullptr;
    }

    bmp.Seek(0x0A);
    uint32 dataOffset = Read32(bmp);

    bmp.Seek(0x12);
    int32 width  = (int32)Read32(bmp);
    int32 height = (int32)Read32(bmp);

    bool flip = true;
    if (height < 0) {
        height = -height;
        flip = false;
    }

    bmp.Seek(0x1C);
    uint16 bpp = Read16(bmp);

    if (bpp != 16) {
        return nullptr;
    }

    bmp.Seek(dataOffset);

    int32 rowSize = ((width * 2 + 3) / 4) * 4;

    Colour* pixels = (uint16*)SPRITE_ALLOC(sizeof(Colour) * width * height);
    uint8* row = (uint8*)SPRITE_ALLOC(rowSize);

    for (int32 y = 0; y < height; y++) {
        bmp.Read(row, rowSize);

        int32 destY = flip ? (height - 1 - y) : y;

        memcpy(pixels + destY * width, row, width * 2);
    }

    SPRITE_FREE(row);

    BSprite* sprite = new BSprite(width, height, pixels);

    bmp.Close();

    return sprite;
}

FLASHFUNC int32 Draw::GetSpriteWidth(BSprite* sprite) {
    if (sprite == nullptr) {
        return -1;
    }

    return sprite->Width;
}

FLASHFUNC int32 Draw::GetSpriteHeight(BSprite* sprite) {
    if (sprite == nullptr) {
        return -1;
    }

    return sprite->Height;
}

void Draw::Pixel(int16 x, int16 y, Colour colour, float alpha) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;
    }

    int32 pixelIndex = y * SCREEN_WIDTH + x;
    ScreenBuffer[pixelIndex] = BlendAlpha(colour, ScreenBuffer[pixelIndex], alpha);
}

void Draw::Rectangle(int16 x, int16 y, int16 width, int16 height, Colour colour, float alpha) {
    if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT) {
        return;
    }

    ClipRectangleHorizontal(x, width);
    ClipRectangleVertical(y, height);

    Colour* row = &ScreenBuffer[y * SCREEN_WIDTH + x];

    for (int32 i = 0; i < height; i++) {
        Colour* pixel = row;
        Colour* lastPixel = row + width;

        while (pixel < lastPixel) {
            *pixel = BlendAlpha(colour, *pixel, alpha);
            pixel++;
        }

        row += SCREEN_WIDTH;
    }
}

void Draw::Line(int16 x1, int16 y1, int16 x2, int16 y2, Colour colour, float alpha) {
    if (x1 == x2 && y1 == y2) {
        Pixel(x1, y1, colour, alpha);
        return;
    }

    if (x1 == x2) {
        int16 height = abs(y2 - y1) + 1;
        LineVertical(x1, std::min(y1, y2), height, colour, alpha);
        return;
    }

    if (y1 == y2) {
        int16 width = abs(x2 - x1) + 1;
        LineHorizontal(std::min(x1, x2), y1, width, colour, alpha);
        return;
    }

    bool steep = abs(y2 - y1) > abs(x2 - x1);

    if (steep) {
        std::swap(x1, y1);
        std::swap(x2, y2);
    }

    if (x1 > x2) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }

    int16 dx = x2 - x1;
    int16 dy = abs(y2 - y1);
    int16 error = dx / 2;
    int16 ystep = (y1 < y2) ? 1 : -1;
    int16 y = y1;

    for (int16 x = x1; x <= x2; ++x) {
        if (steep) {
            Pixel(y, x, colour, alpha);
        } else {
            Pixel(x, y, colour, alpha);
        }

        error -= dy;
        if (error < 0) {
            y += ystep;
            error += dx;
        }
    }
}

void Draw::Circle(int16 x, int16 y, int16 radius, Colour colour, float alpha) {
    if (radius <= 0) {
        return;
    }

    int16 currentX = 0;
    int16 currentY = radius;
    int16 decisionParam = 1 - radius;

    LineHorizontal(x - radius, y, 2 * radius + 1, colour, alpha);
    LineHorizontal(x - currentX, y - currentY, 2 * currentX + 1, colour, alpha);
    LineHorizontal(x - currentX, y + currentY, 2 * currentX + 1, colour, alpha);

    while (currentX < currentY) {
        if (decisionParam < 0) {
            decisionParam += 2 * currentX + 3;
        } else {
            decisionParam += 2 * (currentX - currentY) + 5;
            currentY--;
        }

        currentX++;

        // Draw points in all octants
        LineHorizontal(x - currentX, y - currentY, 2 * currentX + 1, colour, alpha);
        LineHorizontal(x - currentX, y + currentY, 2 * currentX + 1, colour, alpha);

        if (currentX != currentY) {
            LineHorizontal(x - currentY, y - currentX, 2 * currentY + 1, colour, alpha);
            LineHorizontal(x - currentY, y + currentX, 2 * currentY + 1, colour, alpha);
        }
    }
}

void Draw::Triangle(int16 x1, int16 y1, int16 x2, int16 y2, int16 x3, int16 y3, Colour colour, float alpha) {
    if ((x1 == x2 && y1 == y2) || (x1 == x3 && y1 == y3) || (x2 == x3 && y2 == y3)) {
        return;
    }

    if (y1 > y2) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }

    if (y1 > y3) {
        std::swap(x1, x3);
        std::swap(y1, y3);
    }

    if (y2 > y3) {
        std::swap(x2, x3);
        std::swap(y2, y3);
    }

    float slopeLeft = (float)(x2 - x1) / (y2 - y1);
    float slopeRight = (float)(x3 - x1) / (y3 - y1);

    for (int16 y = y1; y <= y2; y++) {
        int16 leftX = (int16)(x1 + slopeLeft * (y - y1));
        int16 rightX = (int16)(x1 + slopeRight * (y - y1));

        if (leftX > rightX) {
            std::swap(leftX, rightX);
        }

        LineHorizontal(leftX, y, rightX - leftX + 1, colour, alpha);
    }

    slopeLeft = (float)(x3 - x2) / (y3 - y2);
    slopeRight = (float)(x3 - x1) / (y3 - y1);

    for (int16 y = y2; y <= y3; y++) {
        int16 leftX = (int16)(x2 + slopeLeft * (y - y2));
        int16 rightX = (int16)(x1 + slopeRight * (y - y1));

        if (leftX > rightX) {
            std::swap(leftX, rightX);
        }

        LineHorizontal(leftX, y, rightX - leftX + 1, colour, alpha);
    }
}

void Draw::FillScreen(Colour colour, float alpha) {
    Colour* pixel = ScreenBuffer;
    Colour* end = pixel + SCREEN_PIXEL_COUNT;

    while (pixel < end) {
        *pixel = BlendAlpha(colour, *pixel, alpha);
        pixel++;
    }
}

void Draw::Char(int16 x, int16 y, char character, uint8 size, Colour colour, float alpha) {
    if ((x >= SCREEN_WIDTH) || (y >= SCREEN_HEIGHT) || ((x + 6 * size - 1) < 0) || ((y + 8 * size - 1) < 0)) {
        return;
    }

    int16 xoff, yoff, count;
    uint8 mask = 0x1;
    uint8* s = (uint8*)&glcdfont[character * 5];
    for (yoff = 0; yoff < 8; yoff++) {
        xoff = 0;
        while (xoff < 5) {
            while (xoff < 5 && !(s[xoff] & mask)) {
                xoff++; // skip transparent bg
            }

            count = 0;
            while (xoff < 5 && s[xoff] & mask) { // fg
                count++;
                xoff++;
            }

            if (count) {
                if (size == 1) {
                    LineHorizontal(x + xoff-count, y + yoff, count, colour, alpha);
                } else {
                    Rectangle(x + (xoff-count) * size, y + yoff * size, count * size, size, colour, alpha);
                }
            }
        } // while xoff

        mask = mask << 1;
    }
}

void Draw::Text(int16 x, int16 y, const char* text, uint8 size, Colour colour, float alpha, int16 width, TextAlignH hAlign, TextAlignV vAlign, TextWrap wrap) {
    if (text == nullptr || *text == '\0') {
        return;
    }

    int16 numLines = 0;
    const char* p = text;
    while (*p) {
        int32 drawCount, advCount;
        GetNextLineLength(p, width, size, wrap, drawCount, advCount);
        numLines++;
        p += advCount;

        if (advCount == 0) {
            break;
        }
    }

    int16 totalHeight = numLines * 8 * size;
    int16 cursorY = y;

    if (vAlign == TextAlignV::Middle) {
        cursorY -= totalHeight / 2;
    } else if (vAlign == TextAlignV::Bottom) {
        cursorY -= totalHeight;
    }

    p = text;
    while (*p) {
        int32 drawCount, advCount;
        GetNextLineLength(p, width, size, wrap, drawCount, advCount);

        int16 lineWidth = drawCount * 6 * size;
        int16 cursorX = x;

        if (hAlign == TextAlignH::Center) {
            cursorX += (width - lineWidth) / 2;
        } else if (hAlign == TextAlignH::Right) {
            cursorX += width - lineWidth;
        }

        for (int32 i = 0; i < drawCount; i++) {
            Char(cursorX, cursorY, p[i], size, colour, alpha);
            cursorX += 6 * size;
        }

        p += advCount;
        cursorY += 8 * size;
    }
}

void Draw::Sprite(int16 x, int16 y, BSprite* sprite, float xScale, float yScale, float rotation, Colour colour, float alpha) {
    int32 width = GetSpriteWidth(sprite);
    int32 height = GetSpriteHeight(sprite);
    SpritePart(x, y, sprite, 0, 0, width, height, xScale, yScale, rotation, colour, alpha);
}

void Draw::SpritePart(int16 x, int16 y, BSprite* sprite, int16 left, int16 top, int16 width, int16 height, float xScale, float yScale, float rotation, Colour colour, float alpha) {
    if (sprite == nullptr) {
        return;
    }

    const float Epsilon = 0.0001f;
    float sinR = 0.0f;
    float cosR = 0.0f;

    while (rotation >= 360.0f) rotation -= 360.0f;
    while (rotation < 0.0f) rotation += 360.0f;
    
    if (fabsf(rotation) < Epsilon) {
        sinR = 0.0f;
        cosR = 1.0f;
    } else if (fabsf(rotation - 90.0f) < Epsilon) {
        sinR = 1.0f;
        cosR = 0.0f;
    } else if (fabsf(rotation - 180.0f) < Epsilon) {
        sinR = 0.0f;
        cosR = -1.0f;
    } else if (fabsf(rotation - 270.0f) < Epsilon) {
        sinR = -1.0f;
        cosR = 0.0f;
    } else {
        float radians = rotation * DEG2RAD;
        sinR = sinf(radians);
        cosR = cosf(radians);
    }

    float bbWidth = fabsf(width * xScale * cosR) + fabsf(height * yScale * sinR);
    float bbHeight = fabsf(width * xScale * sinR) + fabsf(height * yScale * cosR);
    int32 outWidth = (int32)ceilf(bbWidth);
    int32 outHeight = (int32)ceilf(bbHeight);

    int32 drawCenterX = outWidth / 2;
    int32 drawCenterY = outHeight / 2;

    float fCenterX = outWidth / 2.0f;
    float fCenterY = outHeight / 2.0f;

    float pivotX = left + width / 2.0f;
    float pivotY = top + height / 2.0f;

    for (int32 cy = 0; cy < outHeight; cy++) {
        for (int32 cx = 0; cx < outWidth; cx++) {
            int32 dx = cx - drawCenterX;
            int32 dy = cy - drawCenterY;

            float mx = (cx + 0.5f) - fCenterX;
            float my = (cy + 0.5f) - fCenterY;

            float sx = (mx * cosR + my * sinR) / xScale + pivotX;
            float sy = (-mx * sinR + my * cosR) / yScale + pivotY;

            int32 rx = (int32)floorf(sx);
            int32 ry = (int32)floorf(sy);

            if (rx < left || rx >= left + width || ry < top || ry >= top + height) {
                continue;
            }

            Colour pixelColour = sprite->Pixels[ry * sprite->Width + rx];
            if (SpriteTransparency && pixelColour == SpriteTransparentColour) {
                continue;
            }

            Colour finalColour = BlendColours(pixelColour, colour);
            Pixel(x + dx, y + dy, finalColour, alpha);
        }
    }
}

void Draw::SetSpriteTransparentColour(Colour colour) {
    SpriteTransparentColour = colour;
}

void Draw::SetEnableSpriteTransparency(bool enable) {
    SpriteTransparency = enable;
}