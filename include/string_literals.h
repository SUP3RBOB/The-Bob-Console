#pragma once

#include "attributes.h"

// These are all in flash memory so I can save on a super tiny bit of RAM (even though it probably doesn't matter).

namespace Strings {
    namespace Paths {
#if defined(PLATFORM_TEENSY)
        FLASHVAR inline constexpr const char LoaderPath[] = "bob_os.lua";
        FLASHVAR inline constexpr const char GamesPath[] = "/games";
#elif defined(PLATFORM_NX)
        inline constexpr const char LoaderPath[] = "romfs:/bob_os.lua";
        inline constexpr const char GamesPath[] = "romfs:/games";
#else
        inline constexpr const char LoaderPath[] = "sdcard/bob_os.lua";
        inline constexpr const char GamesPath[] = "sdcard/games";
#endif

        FLASHVAR inline constexpr const char GameExecutable[] = "game.lua";
    }

    namespace Lua {
        FLASHVAR inline constexpr const char SetupFunction[] = "setup";
        FLASHVAR inline constexpr const char LoopFunction[] = "loop";
        FLASHVAR inline constexpr const char SpriteMetatable[] = "BSprite";
        FLASHVAR inline constexpr const char FileMetatable[] = "BFile";
        FLASHVAR inline constexpr const char GCField[] = "__gc";
    }
    
    namespace Constants {
        FLASHVAR inline constexpr const char ButtonLeft[] = "BUTTON_LEFT";
        FLASHVAR inline constexpr const char ButtonRight[] = "BUTTON_RIGHT";
        FLASHVAR inline constexpr const char ButtonUp[] = "BUTTON_UP";
        FLASHVAR inline constexpr const char ButtonDown[] = "BUTTON_DOWN";
        FLASHVAR inline constexpr const char ButtonA[] = "BUTTON_A";
        FLASHVAR inline constexpr const char ButtonB[] = "BUTTON_B";
        FLASHVAR inline constexpr const char ButtonX[] = "BUTTON_X";
        FLASHVAR inline constexpr const char ButtonY[] = "BUTTON_Y";
        FLASHVAR inline constexpr const char ButtonStart[] = "BUTTON_START";
        FLASHVAR inline constexpr const char ButtonSelect[] = "BUTTON_SELECT";

        FLASHVAR inline constexpr const char ScreenWidth[] = "SCREEN_WIDTH";
        FLASHVAR inline constexpr const char ScreenHeight[] = "SCREEN_HEIGHT";

        FLASHVAR inline constexpr const char TextAlignLeft[] = "TEXT_ALIGN_LEFT";
        FLASHVAR inline constexpr const char TextAlignCenter[] = "TEXT_ALIGN_CENTER";
        FLASHVAR inline constexpr const char TextAlignRight[] = "TEXT_ALIGN_RIGHT";
        FLASHVAR inline constexpr const char TextAlignTop[] = "TEXT_ALIGN_TOP";
        FLASHVAR inline constexpr const char TextAlignMiddle[] = "TEXT_ALIGN_MIDDLE";
        FLASHVAR inline constexpr const char TextAlignBottom[] = "TEXT_ALIGN_BOTTOM";
        FLASHVAR inline constexpr const char TextWrapNone[] = "TEXT_WRAP_NONE";
        FLASHVAR inline constexpr const char TextWrapChar[] = "TEXT_WRAP_CHAR";
        FLASHVAR inline constexpr const char TextWrapWord[] = "TEXT_WRAP_WORD";
    }

    namespace Functions {
        FLASHVAR inline constexpr const char SetGame[] = "set_game";
        FLASHVAR inline constexpr const char GetAllGames[] = "get_all_games";

        FLASHVAR inline constexpr const char IsButtonHeld[] = "is_button_held";
        FLASHVAR inline constexpr const char IsButtonPressed[] = "is_button_pressed";
        FLASHVAR inline constexpr const char IsButtonReleased[] = "is_button_released";
        FLASHVAR inline constexpr const char IsTouchingScreen[] = "is_touching_screen";
        FLASHVAR inline constexpr const char GetTouchXY[] = "get_touch_xy";
        
        FLASHVAR inline constexpr const char DrawFillScreen[] = "draw_fill_screen";
        FLASHVAR inline constexpr const char DrawRectangle[] = "draw_rectangle";
        FLASHVAR inline constexpr const char DrawPixel[] = "draw_pixel";
        FLASHVAR inline constexpr const char DrawLine[] = "draw_line";
        FLASHVAR inline constexpr const char DrawChar[] = "draw_char";
        FLASHVAR inline constexpr const char DrawText[] = "draw_text";
        FLASHVAR inline constexpr const char DrawCircle[] = "draw_circle";
        FLASHVAR inline constexpr const char DrawTriangle[] = "draw_triangle";
        FLASHVAR inline constexpr const char LoadSprite[] = "load_sprite";
        FLASHVAR inline constexpr const char DrawSprite[] = "draw_sprite";
        FLASHVAR inline constexpr const char DrawSpritePart[] = "draw_sprite_part";
        FLASHVAR inline constexpr const char GetSpriteWidth[] = "get_sprite_width";
        FLASHVAR inline constexpr const char GetSpriteHeight[] = "get_sprite_height";

        FLASHVAR inline constexpr const char SoundPlay[] = "sound_play";
        FLASHVAR inline constexpr const char IsSoundPlaying[] = "is_sound_playing";
        FLASHVAR inline constexpr const char SoundStop[] = "sound_stop";
        FLASHVAR inline constexpr const char SoundStopAll[] = "sound_stop_all";
        FLASHVAR inline constexpr const char IsSoundPaused[] = "is_sound_paused";
        FLASHVAR inline constexpr const char IsSoundStopped[] = "is_sound_stopped";
        FLASHVAR inline constexpr const char SoundPause[] = "sound_pause";
        FLASHVAR inline constexpr const char SoundResume[] = "sound_resume";
        FLASHVAR inline constexpr const char GetSoundPosition[] = "get_sound_position";
        FLASHVAR inline constexpr const char GetSoundLength[] = "get_sound_length";
        FLASHVAR inline constexpr const char GetGameVolume[] = "get_game_volume";
        FLASHVAR inline constexpr const char SetGameVolume[] = "set_game_volume";

        FLASHVAR inline constexpr const char FileOpen[] = "file_open";
        FLASHVAR inline constexpr const char FileGetSize[] = "file_get_size";
        FLASHVAR inline constexpr const char FileAvailable[] = "file_available";
        FLASHVAR inline constexpr const char FileSeek[] = "file_seek";
        FLASHVAR inline constexpr const char FileRead[] = "file_read";
        FLASHVAR inline constexpr const char FileReadLine[] = "file_read_line";
        FLASHVAR inline constexpr const char FileReadAll[] = "file_read_all";
        FLASHVAR inline constexpr const char FileClose[] = "file_close";

        FLASHVAR inline constexpr const char GetElapsedTime[] = "get_elapsed_time";
        FLASHVAR inline constexpr const char GetDeltaTime[] = "get_delta_time";
        FLASHVAR inline constexpr const char GetFPS[] = "get_fps";
        FLASHVAR inline constexpr const char SetFPS[] = "set_fps";

        FLASHVAR inline constexpr const char GetRandomSeed[] = "get_random_seed";
        FLASHVAR inline constexpr const char DebugLog[] = "debug_log";
        FLASHVAR inline constexpr const char RequireScript[] = "require_script";
        FLASHVAR inline constexpr const char Delay[] = "delay";
    }
}