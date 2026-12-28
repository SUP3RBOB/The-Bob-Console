#include "input.h"

#include <raylib.h>
#include <raymath.h>
#include "draw.h"

extern "C" {
    #include <switch/runtime/pad.h>
}

#define BUTTON_LEFT_PIN HidNpadButton_Left
#define BUTTON_RIGHT_PIN HidNpadButton_Right
#define BUTTON_UP_PIN HidNpadButton_Up
#define BUTTON_DOWN_PIN HidNpadButton_Down
#define BUTTON_A_PIN HidNpadButton_A
#define BUTTON_B_PIN HidNpadButton_B
#define BUTTON_X_PIN HidNpadButton_X
#define BUTTON_Y_PIN HidNpadButton_Y
#define BUTTON_START_PIN HidNpadButton_Plus
#define BUTTON_SELECT_PIN HidNpadButton_Minus

namespace {
    PadState Pad = {};
    HidTouchScreenState TouchScreen = {};
}

void Input::Initialize() {
    Buttons[BUTTON_LEFT] = Button(BUTTON_LEFT_PIN);
    Buttons[BUTTON_RIGHT] = Button(BUTTON_RIGHT_PIN);
    Buttons[BUTTON_UP] = Button(BUTTON_UP_PIN);
    Buttons[BUTTON_DOWN] = Button(BUTTON_DOWN_PIN);
    Buttons[BUTTON_A] = Button(BUTTON_A_PIN);
    Buttons[BUTTON_B] = Button(BUTTON_B_PIN);
    Buttons[BUTTON_X] = Button(BUTTON_X_PIN);
    Buttons[BUTTON_Y] = Button(BUTTON_Y_PIN);
    Buttons[BUTTON_START] = Button(BUTTON_START_PIN);
    Buttons[BUTTON_SELECT] = Button(BUTTON_SELECT_PIN);

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&Pad);
    hidInitializeTouchScreen();
}

void Input::Update() {
    padUpdate(&Pad);
    hidGetTouchScreenStates(&TouchScreen, 1);

    uint64 heldButtons = padGetButtons(&Pad);

    for (Button& button : Buttons) {
        button.PrevState = button.State;
        button.State = (heldButtons & button.Pin);
    }
}

bool Input::IsTouchingScreen() {
    if (TouchScreen.count > 0) {
        if (TouchScreen.touches[0].x < 160 || TouchScreen.touches[0].x >= 1120) {
            return false;
        } else {
            return true;
        }
    }

    return false;
}

void Input::GetTouchXY(int16& x, int16& y) {
    if (IsTouchingScreen()) {
        x = (int16)((TouchScreen.touches[0].x - 160) / 3);
        y = (int16)(TouchScreen.touches[0].y / 3);
    } else {
        x = -1;
        y = -1;
    }
}