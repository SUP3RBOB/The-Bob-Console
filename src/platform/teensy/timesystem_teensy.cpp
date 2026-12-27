#include "timesystem.h"

#include <Arduino.h>

namespace {
    int32 FPS = DEFAULT_FPS;
    float DeltaTimeMillis = 1000.0f / FPS;
    uint32 LastFrame = 0;
}

float Time::StartTime = 0.0f;
float Time::DeltaTime = 1.0f / DEFAULT_FPS;

FLASHMEM void Time::SetStartTimeToNow() {
    StartTime = (float)millis();
}

bool Time::IsWaitingForFrame() {
    uint32 now = millis();

    if (LastFrame == 0) {
        LastFrame = now;
        return false;
    }

    float elapsed = (float)(now - LastFrame);

    if (elapsed < DeltaTimeMillis) {
        return true;
    }

    LastFrame = now;
    return false;
}

float Time::GetElapsed() {
    return (millis() - StartTime) / 1000.0f;
}

float Time::GetDeltaTime() {
    return DeltaTime;
}

int32 Time::GetCurrentFPS() {
    return FPS;
}

void Time::SetFPS(int32 newFPS) {
    FPS = newFPS;
    DeltaTime = 1.0f / FPS;
    DeltaTimeMillis = 1000.0f / FPS;
}