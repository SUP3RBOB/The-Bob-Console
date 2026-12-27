#pragma once

#include "integers.h"
#include "static_class.h"
#include "attributes.h"

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define SCREEN_PIXEL_COUNT 76800
#define DEFAULT_SPRITE_TRANSPARENT_COLOUR 0x07E0

#ifndef PI
    #define PI 3.14159265358979323846f
#endif
#ifndef DEG2RAD
    #define DEG2RAD (PI/180.0f)
#endif

class BSprite;
class BFile;

enum class TextAlignH : uint8 {
    Left,
    Center,
    Right
};

enum class TextAlignV : uint8 {
    Top,
    Middle,
    Bottom
};

enum class TextWrap : uint8 {
    None,
    Char,
    Word
};

class Draw {
    STATIC_CLASS(Draw)

private:
    RAM2 static Colour ScreenBuffer[SCREEN_PIXEL_COUNT];
    static Colour SpriteTransparentColour;
    static bool SpriteTransparency;

    static Colour BlendColours(Colour a, Colour b);
    static Colour BlendAlpha(uint32 sourceColour, uint32 backgroundColour, float alpha);
    static void ClipRectangleHorizontal(int16& outX, int16& outWidth);
    static void ClipRectangleVertical(int16& outY, int16& outHeight);
    static void LineHorizontal(int16 x, int16 y, int16 width, Colour colour, float alpha);
    static void LineVertical(int16 x, int16 y, int16 height, Colour colour, float alpha);
    static void GetNextLineLength(const char* text, int16 maxWidth, uint8 size, TextWrap wrap, int32& charsToDraw, int32& charsToAdvance);
    static uint16 Read16(BFile& file);
    static uint32 Read32(BFile& file);

public:
    static void Initialize();
    static void Update();

    static BSprite* LoadSprite(const char* spritePath);
    static int32 GetSpriteWidth(BSprite* sprite);
    static int32 GetSpriteHeight(BSprite* sprite);
 
    static void Pixel(int16 x, int16 y, Colour colour, float alpha);
    static void Rectangle(int16 x, int16 y, int16 width, int16 height, Colour colour, float alpha);
    static void Line(int16 x1, int16 y1, int16 x2, int16 y2, Colour colour, float alpha);
    static void Circle(int16 x, int16 y, int16 radius, Colour colour, float alpha);
    static void Triangle(int16 x1, int16 y1, int16 x2, int16 y2, int16 x3, int16 y3, Colour colour, float alpha);
 
    static void FillScreen(Colour colour, float alpha);
    static void Char(int16 x, int16 y, char character, uint8 size, Colour colour, float alpha);
    static void Text(int16 x, int16 y, const char* text, uint8 size, Colour colour, float alpha, int16 width, TextAlignH hAlign, TextAlignV vAlign, TextWrap wrap);

    static void Sprite(int16 x, int16 y, BSprite* sprite, float xScale, float yScale, float rotation, Colour colour, float alpha);
    static void SpritePart(int16 x, int16 y, BSprite* sprite, int16 left, int16 top, int16 width, int16 height, float xScale, float yScale, float rotation, Colour colour, float alpha);

    static void SetSpriteTransparentColour(Colour colour);
    static void SetEnableSpriteTransparency(bool enable);
};