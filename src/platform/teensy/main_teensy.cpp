#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include "input.h"
#include "draw.h"
#include "timesystem.h"
#include "engine.h"
#include "soundplayer.h"
#include <Entropy.h>

void setup() {
    Serial.begin(9600);
    SPI.begin();
    SD.begin(BUILTIN_SDCARD);

    Entropy.Initialize();
    Input::Initialize();
    Draw::Initialize();
    SoundPlayer::Initialize();
    Engine::Initialize();
}

void loop() {
    if (Time::IsWaitingForFrame()) {
        return;
    }

    Input::Update();
    Engine::RunGameLoop();
    SoundPlayer::Update();
    Draw::Update();
}