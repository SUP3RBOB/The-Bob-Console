#pragma once

#include "static_class.h"
#include "integers.h"

#define DEFAULT_FPS 30

class Time {
    STATIC_CLASS(Time)

private:
    static float StartTime;
    static float DeltaTime;

public:
    static void SetStartTimeToNow();

    static bool IsWaitingForFrame();
    static float GetElapsed();
    static float GetDeltaTime();
    static int32 GetCurrentFPS();
    static void SetFPS(int32 newFPS);
};
