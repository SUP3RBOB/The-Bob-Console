#include "input.h"

#include <raylib.h>
#include <raymath.h>
#include "draw.h"

#define BUTTON_LEFT_PIN KEY_LEFT
#define BUTTON_RIGHT_PIN KEY_RIGHT
#define BUTTON_UP_PIN KEY_UP
#define BUTTON_DOWN_PIN KEY_DOWN
#define BUTTON_A_PIN KEY_X
#define BUTTON_B_PIN KEY_Z
#define BUTTON_X_PIN KEY_S
#define BUTTON_Y_PIN KEY_A
#define BUTTON_START_PIN KEY_ENTER
#define BUTTON_SELECT_PIN KEY_RIGHT_SHIFT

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
}

void Input::Update() {
    for (Button& button : Buttons) {
        button.PrevState = button.State;
        button.State = IsKeyDown(button.Pin);
    }
}

bool Input::IsTouchingScreen() {
    return IsMouseButtonDown(MOUSE_BUTTON_LEFT);
}

void Input::GetTouchXY(int16& x, int16& y) {
    x = (int16)Remap(GetMouseX(), 0.0f, (float)GetScreenWidth(), 0.0f, SCREEN_WIDTH);
    y = (int16)Remap(GetMouseY(), 0.0f, (float)GetScreenHeight(), 0.0f, SCREEN_HEIGHT);
}