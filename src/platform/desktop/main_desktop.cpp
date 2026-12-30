#include <raylib.h>
#include "input.h"
#include "draw.h"
#include "soundplayer.h"
#include "engine.h"
#include "timesystem.h"

int main() {
    const int32 WindowWidth = 640;
    const int32 WindowHeight = 480;
    InitWindow(WindowWidth, WindowHeight, "The Bob Console");

    const int32 TextureWidth = 320;
    const int32 TextureHeight = 240;
    float TextureDrawX = 0.0f;
    RenderTexture2D RenderTexture = LoadRenderTexture(TextureWidth, TextureHeight);

    int32 ViewWidth = GetScreenWidth();
    int32 ViewHeight = GetScreenHeight();

    Input::Initialize();
    Draw::Initialize();
    SoundPlayer::Initialize();
    Engine::Initialize();

    SetTargetFPS(DEFAULT_FPS);

	while (!Time::IsWaitingForFrame()) {
        if (IsKeyPressed(KEY_F4)) {
            ToggleBorderlessWindowed();

            if (IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) {
                ViewWidth = GetScreenWidth() * 3 / 4; // 4:3 Aspect ratio
                TextureDrawX = (GetScreenWidth() - ViewWidth) / 2.0f;
            } else {
                ViewWidth = GetScreenWidth();
                TextureDrawX = 0.0f;
            }

            ViewHeight = GetScreenHeight();
        }

		if (IsKeyPressed(KEY_BACKSLASH)) {
	        TakeScreenshot("screenshot.png");
	    }
	    
        Input::Update();
        Engine::RunGameLoop();
        SoundPlayer::Update();
    
        BeginTextureMode(RenderTexture);
        ClearBackground(BLACK);
        Draw::Update();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(RenderTexture.texture, { 0.0f, 0.0f, (float)RenderTexture.texture.width, (float)-RenderTexture.texture.height }, { TextureDrawX, 0.0f, (float)ViewWidth, (float)ViewHeight }, { 0.0f, 0.0f }, 0.0f, WHITE);
        EndDrawing();
    }

    SoundPlayer::Deinitialize();
    UnloadRenderTexture(RenderTexture);
    CloseWindow();

    return 0;
}