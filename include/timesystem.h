#pragma once

#include "static_class.h"

#define DEFAULT_FPS 30.0f

class Time {
    STATIC_CLASS(Time)

private:
    static float StartTime;

public:
    static void SetStartTimeToNow();

    static bool IsWaitingForFrame();
    static float GetElapsed();
    static float GetDeltaTime();
    static float GetCurrentFPS();
    static void SetFPS(float newFPS);
};
