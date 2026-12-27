#include <raylib.h>
#include "input.h"
#include "draw.h"
#include "soundplayer.h"
#include "engine.h"
#include "timesystem.h"
#include <emscripten/emscripten.h>

static constexpr int ScreenWidth = 640;
static constexpr int ScreenHeight = 480;
static RenderTexture2D view;

static void StepFrame() {
    if (IsKeyPressed(KEY_BACKSLASH)) {
        TakeScreenshot("screenshot.png");
    }

    Input::Update();
    Engine::RunGameLoop();

    BeginTextureMode(view);
    ClearBackground(BLACK);
    SoundPlayer::Update();
    Draw::Update();
    EndTextureMode();

    BeginDrawing();
    DrawTexturePro(
        view.texture,
        { 0.0f, 0.0f, (float)view.texture.width, (float)-view.texture.height },
        { 0.0f, 0.0f, (float)ScreenWidth, (float)ScreenHeight },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );
    EndDrawing();
}

int main() {
    InitWindow(ScreenWidth, ScreenHeight, "The Bob Console");

    view = LoadRenderTexture(320, 240);

    Input::Initialize();
    Draw::Initialize();
    SoundPlayer::Initialize();
    Engine::Initialize();

    SetTargetFPS(DEFAULT_FPS);

    emscripten_set_main_loop(StepFrame, 0, 1);

    SoundPlayer::Deinitialize();
    UnloadRenderTexture(view);
    CloseWindow();

    return 0;
}