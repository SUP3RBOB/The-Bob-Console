#include "input.h"

#include <Arduino.h>
#include <XPT2046_Touchscreen.h>

#define T_CS 5
#define T_IRQ 2

#define TOUCH_MIN_X 296
#define TOUCH_MAX_X 3969
#define TOUCH_MIN_Y 208
#define TOUCH_MAX_Y 3924

#define BUTTON_LEFT_PIN 36
#define BUTTON_RIGHT_PIN 23
#define BUTTON_UP_PIN 38
#define BUTTON_DOWN_PIN 37
#define BUTTON_A_PIN 18
#define BUTTON_B_PIN 16
#define BUTTON_X_PIN 22
#define BUTTON_Y_PIN 19
#define BUTTON_START_PIN 17
#define BUTTON_SELECT_PIN 39

namespace {
    XPT2046_Touchscreen TouchScreen = XPT2046_Touchscreen(T_CS, T_IRQ);
}

FLASHMEM void Input::Initialize() {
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

    for (Button& button : Buttons) {
        pinMode(button.Pin, INPUT_PULLUP);
    }

    TouchScreen.begin();
    TouchScreen.setRotation(1);
}

void Input::Update() {
    for (Button& button : Buttons) {
        button.PrevState = button.State;
        button.State = (digitalRead(button.Pin) == LOW);
    }
}

bool Input::IsTouchingScreen() {
    return TouchScreen.touched();
}

void Input::GetTouchXY(int16& x, int16& y) {
    TS_Point touchPosition = TouchScreen.getPoint();
    x = (int16)map(touchPosition.x, TOUCH_MIN_X, TOUCH_MAX_X, 0, 319);
    y = (int16)map(touchPosition.y, TOUCH_MIN_Y, TOUCH_MAX_Y, 0, 239);
}