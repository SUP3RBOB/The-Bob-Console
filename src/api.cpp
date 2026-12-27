#include "api.h"

#include <cmath>
#include "sprite.h"
#include "engine.h"
#include "input.h"
#include "draw.h"
#include "soundplayer.h"
#include "timesystem.h"
#include "debug.h"
#include "utils.h"
#include "bfile.h"
#include "attributes.h"
#include "string_literals.h"

namespace {
    BString GetAbsolutePath(const char* relativePath) {
        return BString(Engine::GetLoadedGameDirectory()) + "/" + relativePath;
    }

    // BSprite
    FLASHFUNC int Lua_Sprite_GC(lua_State* L) {
        BSprite** sprite = (BSprite**)luaL_checkudata(L, 1, Strings::Lua::SpriteMetatable);
        if (sprite != nullptr && (*sprite) != nullptr) {
            delete (*sprite);
            *sprite = nullptr;
        }

        return 0;
    }

    FLASHFUNC void Lua_Sprite_RegisterBindings(lua_State* L) {
        luaL_newmetatable(L, Strings::Lua::SpriteMetatable);
        lua_pushcfunction(L, Lua_Sprite_GC);
        lua_setfield(L, -2, Strings::Lua::GCField);
        lua_pop(L, 1);
    }

    FLASHFUNC int Lua_File_GC(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        if (file != nullptr) {
            file->Close();
        }

        return 0;
    }

    FLASHFUNC void Lua_File_RegisterBindings(lua_State* L) {
        luaL_newmetatable(L, Strings::Lua::FileMetatable);
        lua_pushcfunction(L, Lua_File_GC);
        lua_setfield(L, -2, Strings::Lua::GCField);
        lua_pop(L, 1);
    }

    // Engine
    FLASHFUNC int Lua_SetGame(lua_State* L) {
        const char* gameDir = luaL_checkstring(L, 1);
        Engine::SetGame(gameDir);
        return 0;
    }

    // Input
    int Lua_IsButtonHeld(lua_State* L) {
        int32 button = luaL_checkinteger(L, 1);
        bool held = Input::IsButtonHeld(button);
        lua_pushboolean(L, held);
        return 1;
    }

    int Lua_IsButtonPressed(lua_State* L) {
        int32 button = luaL_checkinteger(L, 1);
        bool pressed = Input::IsButtonPressed(button);
        lua_pushboolean(L, pressed);
        return 1;
    }

    int Lua_IsButtonReleased(lua_State* L) {
        int32 button = luaL_checkinteger(L, 1);
        bool released = Input::IsButtonReleased(button);
        lua_pushboolean(L, released);
        return 1;
    }

    int Lua_IsTouchingScreen(lua_State* L) {
        bool touching = Input::IsTouchingScreen();
        lua_pushboolean(L, touching);
        return 1;
    }

    int Lua_GetTouchXY(lua_State* L) {
        int16 x;
        int16 y;
        Input::GetTouchXY(x, y);
        lua_pushinteger(L, x);
        lua_pushinteger(L, y);
        return 2;
    }

    // Draw
    FLASHFUNC int Lua_LoadSprite(lua_State* L) {
        const char* filePath = luaL_checkstring(L, 1);
        BSprite** spriteSlot = (BSprite**)lua_newuserdata(L, sizeof(BSprite*));
        luaL_getmetatable(L, Strings::Lua::SpriteMetatable);
        lua_setmetatable(L, -2);
        (*spriteSlot) = Draw::LoadSprite(GetAbsolutePath(filePath).c_str());

        if ((*spriteSlot) == nullptr) {
            lua_pop(L, 1);
            lua_pushnil(L);
            return 1;
        }

        return 1;
    }

    FLASHFUNC int Lua_GetSpriteWidth(lua_State* L) {
        BSprite** sprite = (BSprite**)luaL_checkudata(L, 1, Strings::Lua::SpriteMetatable);
        int16 width = Draw::GetSpriteWidth(*sprite);
        lua_pushinteger(L, width);
        return 1;
    }

    FLASHFUNC int Lua_GetSpriteHeight(lua_State* L) {
        BSprite** sprite = (BSprite**)luaL_checkudata(L, 1, Strings::Lua::SpriteMetatable);
        int16 height = Draw::GetSpriteHeight(*sprite);
        lua_pushinteger(L, height);
        return 1;
    }

    int Lua_DrawPixel(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        Colour colour = luaL_checkinteger(L, 3);
        float alpha = luaL_optnumber(L, 4, 1.0f);
        Draw::Pixel(x, y, colour, alpha);
        return 0;
    }

    int Lua_DrawRectangle(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        int16 width = (int16)roundf(luaL_checknumber(L, 3));
        int16 height = (int16)roundf(luaL_checknumber(L, 4));
        Colour colour = luaL_checkinteger(L, 5);
        float alpha = luaL_optnumber(L, 6, 1.0f);
        Draw::Rectangle(x, y, width, height, colour, alpha);
        return 0;
    }

    int Lua_DrawLine(lua_State* L) {
        int16 x1 = (int16)roundf(luaL_checknumber(L, 1));
        int16 y1 = (int16)roundf(luaL_checknumber(L, 2));
        int16 x2 = (int16)roundf(luaL_checknumber(L, 3));
        int16 y2 = (int16)roundf(luaL_checknumber(L, 4));
        Colour colour = luaL_checkinteger(L, 5);
        float alpha = luaL_optnumber(L, 6, 1.0f);
        Draw::Line(x1, y1, x2, y2, colour, alpha);
        return 0;
    }

    int Lua_DrawCircle(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        int16 radius = (int16)roundf(luaL_checknumber(L, 3));
        Colour colour = luaL_checkinteger(L, 4);
        float alpha = luaL_optnumber(L, 5, 1.0f);
        Draw::Circle(x, y, radius, colour, alpha);
        return 0;
    }

    int Lua_DrawTriangle(lua_State* L) {
        int16 x1 = (int16)roundf(luaL_checknumber(L, 1));
        int16 y1 = (int16)roundf(luaL_checknumber(L, 2));
        int16 x2 = (int16)roundf(luaL_checknumber(L, 3));
        int16 y2 = (int16)roundf(luaL_checknumber(L, 4));
        int16 x3 = (int16)roundf(luaL_checknumber(L, 5));
        int16 y3 = (int16)roundf(luaL_checknumber(L, 6));
        Colour colour = luaL_checkinteger(L, 7);
        float alpha = luaL_optnumber(L, 8, 1.0f);
        Draw::Triangle(x1, y1, x2, y2, x3, y3, colour, alpha);
        return 0;
    }

    int Lua_DrawFillScreen(lua_State* L) {
        Colour colour = luaL_checkinteger(L, 1);
        float alpha = luaL_optnumber(L, 2, 1.0f);
        Draw::FillScreen(colour, alpha);
        return 0;
    }

    int Lua_DrawChar(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        const char* character = luaL_checkstring(L, 3);
        uint8 size = (uint8)roundf(luaL_checknumber(L, 4));
        Colour colour = luaL_checkinteger(L, 5);
        float alpha = luaL_optnumber(L, 6, 1.0f);
        Draw::Char(x, y, character[0], size, colour, alpha);
        return 0;
    }

    int Lua_DrawText(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        const char* text = luaL_checkstring(L, 3);
        uint8 size = (uint8)roundf(luaL_checknumber(L, 4));
        Colour colour = luaL_checkinteger(L, 5);
        float alpha = luaL_optnumber(L, 6, 1.0f);
        int16 width = (int16)roundf(luaL_optnumber(L, 7, (float)SCREEN_WIDTH));
        TextAlignH hAlign = (TextAlignH)luaL_optinteger(L, 8, (uint8)TextAlignH::Left);
        TextAlignV vAlign = (TextAlignV)luaL_optinteger(L, 9, (uint8)TextAlignV::Top);
        TextWrap wrap = (TextWrap)luaL_optinteger(L, 10, (uint8)TextWrap::None);
        Draw::Text(x, y, text, size, colour, alpha, width, hAlign, vAlign, wrap);
        return 0;
    }

    int Lua_DrawSprite(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        BSprite** spriteSlot = (BSprite**)luaL_checkudata(L, 3, Strings::Lua::SpriteMetatable);
        float xScale = luaL_optnumber(L, 4, 1.0f);
        float yScale = luaL_optnumber(L, 5, 1.0f);
        float rotation = luaL_optnumber(L, 6, 0.0f);
        Colour colour = luaL_optinteger(L, 7, 0xFFFF);
        float alpha = luaL_optnumber(L, 8, 1.0f);
        
        BSprite* sprite = spriteSlot != nullptr ? (*spriteSlot) : nullptr;
        Draw::Sprite(x, y, sprite, xScale, yScale, rotation, colour, alpha);
        return 0;
    }

    int Lua_DrawSpritePart(lua_State* L) {
        int16 x = (int16)roundf(luaL_checknumber(L, 1));
        int16 y = (int16)roundf(luaL_checknumber(L, 2));
        BSprite** spriteSlot = (BSprite**)luaL_checkudata(L, 3, Strings::Lua::SpriteMetatable);
        int16 left = luaL_checkinteger(L, 4);
        int16 top = luaL_checkinteger(L, 5);
        int16 width = luaL_checkinteger(L, 6);
        int16 height = luaL_checkinteger(L, 7);
        float xScale = luaL_optnumber(L, 8, 1.0f);
        float yScale = luaL_optnumber(L, 9, 1.0f);
        float rotation = luaL_optnumber(L, 10, 0.0f);
        Colour colour = luaL_optinteger(L, 11, 0xFFFF);
        float alpha = luaL_optnumber(L, 12, 1.0f);

        BSprite* sprite = spriteSlot != nullptr ? (*spriteSlot) : nullptr;
        Draw::SpritePart(x, y, sprite, left, top, width, height, xScale, yScale, rotation, colour, alpha);
        return 0;
    }

    // Sound
    int Lua_SoundPlayerPlay(lua_State* L) {
        const char* filePath = luaL_checkstring(L, 1);
        float volume = luaL_checknumber(L, 2);
        BSound* sound = SoundPlayer::Play(GetAbsolutePath(filePath).c_str(), volume);
        lua_pushlightuserdata(L, (void*)sound);
        return 1;
    }

    int Lua_SoundPlayerIsPlaying(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        bool playing = SoundPlayer::IsPlaying(sound);
        lua_pushboolean(L, playing);
        return 1;
    }

    int Lua_SoundPlayerIsPaused(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        bool paused = SoundPlayer::IsPaused(sound);
        lua_pushboolean(L, paused);
        return 1;
    }

    int Lua_SoundPlayerIsStopped(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        bool stopped = SoundPlayer::IsStopped(sound);
        lua_pushboolean(L, stopped);
        return 1;
    }

    int Lua_SoundPlayerStop(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        SoundPlayer::Stop(sound);
        return 0;
    }

    int Lua_SoundPlayerStopAll(lua_State* L) {
        SoundPlayer::StopAllSounds();
        return 0;
    }

    int Lua_GetGameVolume(lua_State* L) {
        float gameVolume = SoundPlayer::GetGameVolume();
        lua_pushnumber(L, gameVolume);
        return 1;
    }

    int Lua_SetGameVolume(lua_State* L) {
        float gameVolume = luaL_checknumber(L, 1);
        SoundPlayer::SetGameVolume(gameVolume);
        return 0;
    }

    int Lua_SoundPlayerPause(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        SoundPlayer::Pause(sound);
        return 0;
    }

    int Lua_SoundPlayerResume(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        SoundPlayer::Resume(sound);
        return 0;
    }

    int Lua_SoundPlayerGetPosition(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        float position = SoundPlayer::Position(sound);
        lua_pushnumber(L, position);
        return 1;
    }

    int Lua_SoundPlayerGetLength(lua_State* L) {
        BSound* sound = (BSound*)lua_touserdata(L, 1);
        float length = SoundPlayer::Length(sound);
        lua_pushnumber(L, length);
        return 1;
    }

    // File
    int Lua_FileOpen(lua_State* L) {
        const char* path = luaL_checkstring(L, 1);
        BString absolutePath = GetAbsolutePath(path);
        BFile* file = (BFile*)lua_newuserdata(L, sizeof(BFile));
        luaL_getmetatable(L, Strings::Lua::FileMetatable);
        lua_setmetatable(L, -2);
        new (file) BFile(absolutePath.c_str());

        if (!file->IsOpen()) {
            lua_pop(L, 1);
            lua_pushnil(L);
            return 1;
        }

        return 1;
    }

    int Lua_FileGetSize(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        int32 size = file->GetSize();
        lua_pushinteger(L, size);
        return 1;
    }

    int Lua_FileAvailable(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        bool available = file->Available();
        lua_pushboolean(L, available);
        return 1;
    }

    int Lua_FileSeek(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        int32 position = luaL_checkinteger(L, 2);
        file->Seek(position);
        return 0;
    }

    int Lua_FileRead(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        int32 count = luaL_checkinteger(L, 2);
        
        luaL_Buffer buffer;
        char* destination = luaL_buffinitsize(L, &buffer, count);
        file->Read((uint8*)destination, count);
        luaL_pushresultsize(&buffer, count);
        return 1;
    }

    int Lua_FileReadLine(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        BString line = file->ReadLine();
        lua_pushstring(L, line.c_str());
        return 1;
    }

    int Lua_FileReadAll(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        int32 size = file->GetSize();

        luaL_Buffer buffer;
        char* destination = luaL_buffinitsize(L, &buffer, size);
        file->Read((uint8*)destination, size);
        luaL_pushresultsize(&buffer, size);
        return 1;
    }

    int Lua_FileClose(lua_State* L) {
        BFile* file = (BFile*)luaL_checkudata(L, 1, Strings::Lua::FileMetatable);
        file->Close();
        return 0;
    }

    // Time
    int Lua_GetElapsedTime(lua_State* L) {
        float elapsed = Time::GetElapsed();
        lua_pushnumber(L, elapsed);
        return 1;
    }

    int Lua_GetDeltaTime(lua_State* L) {
        float deltaTime = Time::GetDeltaTime();
        lua_pushnumber(L, deltaTime);
        return 1;
    }

    int Lua_GetFPS(lua_State* L) {
        int32 fps = Time::GetCurrentFPS();
        lua_pushinteger(L, fps);
        return 1;
    }

    int Lua_SetFPS(lua_State* L) {
        int32 fps = luaL_checkinteger(L, 1);
        Time::SetFPS(fps);
        return 0;
    }
    
    // Random
    int Lua_GetRandomSeed(lua_State* L) {
        uint32 seed = Utils::GetRandomSeed();
        lua_pushinteger(L, seed);
        return 1;
    }

    // Utilities
    int Lua_DebugLog(lua_State* L) {
        const char* log = luaL_checkstring(L, 1);
        DEBUG_LOG(log);
        return 0;
    }

    int Lua_RequireScript(lua_State* L) {
        const char* filePath = luaL_checkstring(L, 1);
        BString fullPath = GetAbsolutePath(filePath);

        BFile script = BFile(fullPath.c_str());
        if (!script.IsOpen()) {
            BString errorMessage = BString("Could not open script file: ") + fullPath;
            DEBUG_LOG(errorMessage);
            return 0;
        }
        
        int32 status = luaL_dostring(L, script.ReadString().c_str());
        script.Close();

        if (status != LUA_OK) {
            DEBUG_LOG(BString("Could not import script file: ") + fullPath);
            const char* errorMsg = lua_tostring(L, -1);
            DEBUG_LOG(errorMsg);
            lua_pop(L, 1);
            return 0;
        }

        return 0;
    }

    int Lua_Delay(lua_State* L) {
        float waitTime = luaL_checknumber(L, 1);
        Utils::Delay(waitTime);
        return 0;
    }
}

FLASHFUNC void API::RegisterConstants(lua_State* L) {
    lua_pushinteger(L, BUTTON_LEFT);
    lua_setglobal(L, Strings::Constants::ButtonLeft);
    lua_pushinteger(L, BUTTON_RIGHT);
    lua_setglobal(L, Strings::Constants::ButtonRight);
    lua_pushinteger(L, BUTTON_UP);
    lua_setglobal(L, Strings::Constants::ButtonUp);
    lua_pushinteger(L, BUTTON_DOWN);
    lua_setglobal(L, Strings::Constants::ButtonDown);
    lua_pushinteger(L, BUTTON_A);
    lua_setglobal(L, Strings::Constants::ButtonA);
    lua_pushinteger(L, BUTTON_B);
    lua_setglobal(L, Strings::Constants::ButtonB);
    lua_pushinteger(L, BUTTON_X);
    lua_setglobal(L, Strings::Constants::ButtonX);
    lua_pushinteger(L, BUTTON_Y);
    lua_setglobal(L, Strings::Constants::ButtonY);
    lua_pushinteger(L, BUTTON_START);
    lua_setglobal(L, Strings::Constants::ButtonStart);
    lua_pushinteger(L, BUTTON_SELECT);
    lua_setglobal(L, Strings::Constants::ButtonSelect);

    lua_pushinteger(L, SCREEN_WIDTH);
    lua_setglobal(L, Strings::Constants::ScreenWidth);
    lua_pushinteger(L, SCREEN_HEIGHT);
    lua_setglobal(L, Strings::Constants::ScreenHeight);

    lua_pushinteger(L, (uint8)TextAlignH::Left);
    lua_setglobal(L, Strings::Constants::TextAlignLeft);
    lua_pushinteger(L, (uint8)TextAlignH::Center);
    lua_setglobal(L, Strings::Constants::TextAlignCenter);
    lua_pushinteger(L, (uint8)TextAlignH::Right);
    lua_setglobal(L, Strings::Constants::TextAlignRight);
    lua_pushinteger(L, (uint8)TextAlignV::Top);
    lua_setglobal(L, Strings::Constants::TextAlignTop);
    lua_pushinteger(L, (uint8)TextAlignV::Middle);
    lua_setglobal(L, Strings::Constants::TextAlignMiddle);
    lua_pushinteger(L, (uint8)TextAlignV::Bottom);
    lua_setglobal(L, Strings::Constants::TextAlignBottom);
    lua_pushinteger(L, (uint8)TextWrap::None);
    lua_setglobal(L, Strings::Constants::TextWrapNone);
    lua_pushinteger(L, (uint8)TextWrap::Char);
    lua_setglobal(L, Strings::Constants::TextWrapChar);
    lua_pushinteger(L, (uint8)TextWrap::Word);
    lua_setglobal(L, Strings::Constants::TextWrapWord);
}

FLASHFUNC void API::RegisterFunctions(lua_State* L) {
    Lua_Sprite_RegisterBindings(L);
    Lua_File_RegisterBindings(L);
    
    lua_register(L, Strings::Functions::SetGame, Lua_SetGame);

    lua_register(L, Strings::Functions::IsButtonHeld, Lua_IsButtonHeld);
    lua_register(L, Strings::Functions::IsButtonPressed, Lua_IsButtonPressed);
    lua_register(L, Strings::Functions::IsButtonReleased, Lua_IsButtonReleased);
    lua_register(L, Strings::Functions::IsTouchingScreen, Lua_IsTouchingScreen);
    lua_register(L, Strings::Functions::GetTouchXY, Lua_GetTouchXY);

    lua_register(L, Strings::Functions::DrawFillScreen, Lua_DrawFillScreen);
    lua_register(L, Strings::Functions::DrawRectangle, Lua_DrawRectangle);
    lua_register(L, Strings::Functions::DrawPixel, Lua_DrawPixel);
    lua_register(L, Strings::Functions::DrawLine, Lua_DrawLine);
    lua_register(L, Strings::Functions::DrawChar, Lua_DrawChar);
    lua_register(L, Strings::Functions::DrawText, Lua_DrawText);
    lua_register(L, Strings::Functions::DrawCircle, Lua_DrawCircle);
    lua_register(L, Strings::Functions::DrawTriangle, Lua_DrawTriangle);
    lua_register(L, Strings::Functions::LoadSprite, Lua_LoadSprite);
    lua_register(L, Strings::Functions::DrawSprite, Lua_DrawSprite);
    lua_register(L, Strings::Functions::DrawSpritePart, Lua_DrawSpritePart);
    lua_register(L, Strings::Functions::GetSpriteWidth, Lua_GetSpriteWidth);
    lua_register(L, Strings::Functions::GetSpriteHeight, Lua_GetSpriteHeight);

    lua_register(L, Strings::Functions::SoundPlay, Lua_SoundPlayerPlay);
    lua_register(L, Strings::Functions::IsSoundPlaying, Lua_SoundPlayerIsPlaying);
    lua_register(L, Strings::Functions::SoundStop, Lua_SoundPlayerStop);
    lua_register(L, Strings::Functions::SoundStopAll, Lua_SoundPlayerStopAll);
    lua_register(L, Strings::Functions::IsSoundPaused, Lua_SoundPlayerIsPaused);
    lua_register(L, Strings::Functions::IsSoundStopped, Lua_SoundPlayerIsStopped);
    lua_register(L, Strings::Functions::SoundPause, Lua_SoundPlayerPause);
    lua_register(L, Strings::Functions::SoundResume, Lua_SoundPlayerResume);
    lua_register(L, Strings::Functions::GetSoundPosition, Lua_SoundPlayerGetPosition);
    lua_register(L, Strings::Functions::GetSoundLength, Lua_SoundPlayerGetLength);
    lua_register(L, Strings::Functions::GetGameVolume, Lua_GetGameVolume);
    lua_register(L, Strings::Functions::SetGameVolume, Lua_SetGameVolume);

    lua_register(L, Strings::Functions::FileOpen, Lua_FileOpen);
    lua_register(L, Strings::Functions::FileGetSize, Lua_FileGetSize);
    lua_register(L, Strings::Functions::FileAvailable, Lua_FileAvailable);
    lua_register(L, Strings::Functions::FileSeek, Lua_FileSeek);
    lua_register(L, Strings::Functions::FileRead, Lua_FileRead);
    lua_register(L, Strings::Functions::FileReadLine, Lua_FileReadLine);
    lua_register(L, Strings::Functions::FileReadAll, Lua_FileReadAll);
    lua_register(L, Strings::Functions::FileClose, Lua_FileClose);

    lua_register(L, Strings::Functions::GetElapsedTime, Lua_GetElapsedTime);
    lua_register(L, Strings::Functions::GetDeltaTime, Lua_GetDeltaTime);
    lua_register(L, Strings::Functions::GetFPS, Lua_GetFPS);
    lua_register(L, Strings::Functions::SetFPS, Lua_SetFPS);

    lua_register(L, Strings::Functions::GetRandomSeed, Lua_GetRandomSeed);

    lua_register(L, Strings::Functions::DebugLog, Lua_DebugLog);
    lua_register(L, Strings::Functions::RequireScript, Lua_RequireScript);
    lua_register(L, Strings::Functions::Delay, Lua_Delay);
}