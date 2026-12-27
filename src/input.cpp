#include "input.h"

#include "attributes.h"

Input::Button Input::Buttons[BUTTON_COUNT];

FLASHFUNC Input::Button::Button() {
    Button(0);
}

FLASHFUNC Input::Button::Button(PinType pin) {
    Pin = pin;
    State = false;
    PrevState = false;
}

bool Input::IsButtonHeld(int32 button) {
    return Buttons[button].State;
}

bool Input::IsButtonPressed(int32 button) {
    return Buttons[button].State && !Buttons[button].PrevState;
}

bool Input::IsButtonReleased(int32 button) {
    return !Buttons[button].State && Buttons[button].PrevState;
}