#pragma once

#include <integers.h>
#include "static_class.h"

#if defined(PLATFORM_TEENSY)
    typedef uint8 PinType;
#else
    typedef uint16 PinType;
#endif

#define BUTTON_LEFT 0
#define BUTTON_RIGHT 1
#define BUTTON_UP 2
#define BUTTON_DOWN 3
#define BUTTON_A 4
#define BUTTON_B 5
#define BUTTON_X 6
#define BUTTON_Y 7
#define BUTTON_START 8
#define BUTTON_SELECT 9
#define BUTTON_COUNT 10

class Input {
    STATIC_CLASS(Input)

private:
    struct Button {
        PinType Pin = 0;
        bool State = false;
        bool PrevState = false;

        Button();
        Button(PinType pin);
    };

    static Button Buttons[BUTTON_COUNT];

public:
    static void Initialize();
    static void Update();

    static bool IsButtonHeld(int32 button);
    static bool IsButtonPressed(int32 button);
    static bool IsButtonReleased(int32 button);

    static bool IsTouchingScreen();
    static void GetTouchXY(int16& x, int16& y);
};