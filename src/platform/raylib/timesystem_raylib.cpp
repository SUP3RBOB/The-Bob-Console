#include "timesystem.h"

#include <raylib.h>

float Time::StartTime = 0.0f;
float Time::DeltaTime = 1.0f / DEFAULT_FPS;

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
    return DeltaTime;
}

int32 Time::GetCurrentFPS() {
    return GetFPS();
}

void Time::SetFPS(int32 newFPS) {
    SetTargetFPS(newFPS);
    DeltaTime = 1.0f / newFPS;
}