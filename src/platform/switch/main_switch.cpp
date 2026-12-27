#include <raylib.h>
#include "input.h"
#include "draw.h"
#include "soundplayer.h"
#include "engine.h"
#include "timesystem.h"

extern "C" {
    #include <switch.h>
}

int main() {
    romfsInit();

    const int ScreenWidth = 1280;
    const int ScreenHeight = 720;
    InitWindow(ScreenWidth, ScreenHeight, "The Bob Console");

    const int ViewWidth = 320;
    const int ViewHeight = 240;
    RenderTexture2D view = LoadRenderTexture(ViewWidth, ViewHeight);

    Input::Initialize();
    Draw::Initialize();
    SoundPlayer::Initialize();
    Engine::Initialize();

    SetTargetFPS(DEFAULT_FPS);

	while (!Time::IsWaitingForFrame()) {
        Input::Update();
        Engine::RunGameLoop();
    
        BeginTextureMode(view);
        ClearBackground(BLACK);
        SoundPlayer::Update();
        Draw::Update();
        EndTextureMode();

        BeginDrawing();
        DrawTexturePro(view.texture, { 0.0f, 0.0f, (float)view.texture.width, (float)-view.texture.height }, { 160.0f, 0.0f, 960.0f, (float)ScreenHeight }, { 0.0f, 0.0f }, 0.0f, WHITE);
        EndDrawing();
    }

    SoundPlayer::Deinitialize();
    UnloadRenderTexture(view);
    CloseWindow();
    romfsExit();

    return 0;
}