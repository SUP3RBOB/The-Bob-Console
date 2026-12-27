#include <raylib.h>
#include "input.h"
#include "draw.h"
#include "soundplayer.h"
#include "engine.h"
#include "timesystem.h"

int main() {
    const int ScreenWidth = 640;
    const int ScreenHeight = 480;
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
        DrawTexturePro(view.texture, { 0.0f, 0.0f, (float)view.texture.width, (float)-view.texture.height }, { 0, 0, (float)ScreenWidth, (float)ScreenHeight }, { 0.0f, 0.0f }, 0.0f, WHITE);
        EndDrawing();
    }

    SoundPlayer::Deinitialize();
    UnloadRenderTexture(view);
    CloseWindow();

    return 0;
}