#include "timesystem.h"

#include <raylib.h>

float Time::StartTime = 0.0f;

void Time::SetStartTimeToNow() {
    StartTime = GetTime();
}

bool Time::IsWaitingForFrame() {
    return WindowShouldClose();
}

float Time::GetElapsed() {
    return GetTime() - StartTime;
}

float Time::GetDeltaTime() {
    return GetFrameTime();
}

float Time::GetCurrentFPS() {
    return GetFPS();
}

void Time::SetFPS(float newFPS) {
    SetTargetFPS(newFPS);
}