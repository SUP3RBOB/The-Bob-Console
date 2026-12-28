#include "engine.h"
#include "bfile.h"
#include "debug.h"
#include "api.h"
#include "input.h"
#include "soundplayer.h"
#include "timesystem.h"
#include "attributes.h"
#include "utils.h"
#include "string_literals.h"

#if defined(PLATFORM_TEENSY)
    #define IS_EXTMEM(addr) (((uint32_t)(addr) >> 28) == 7)

    static void* TeensyLuaAllocator(void* ud, void* ptr, size_t osize, size_t nsize) {
        (void)ud;

        if (nsize == 0) {
            if (ptr != nullptr) {
                if (IS_EXTMEM(ptr)) {
                    extmem_free(ptr);
                } else {
                    free(ptr);
                }
            }
            return nullptr;
        }

        if (ptr == nullptr) {
            void* p = malloc(nsize);
            return p ? p : extmem_malloc(nsize);
        }

        if (IS_EXTMEM(ptr)) {
            return extmem_realloc(ptr, nsize);
        }

        // Existing block is in RAM2
        void* p = realloc(ptr, nsize);
        if (p != nullptr) {
            return p;
        }

        // RAM2 realloc failed: allocate in PSRAM, copy old bytes, free old RAM2 block
        void* ext_p = extmem_malloc(nsize);
        if (ext_p != nullptr) {
            size_t copy_len = (osize < nsize) ? osize : nsize;
            memcpy(ext_p, ptr, copy_len);
            free(ptr);
            return ext_p;
        }

        return nullptr;
    }
#endif

lua_State* Engine::LuaState = nullptr;
BString Engine::LoadedGameDirectory = "";
int32 Engine::GameLoop = LUA_REFNIL;

FLASHFUNC void Engine::RunFile(const char* filePath) {
    BFile file = BFile(filePath);
    BString gameCode = file.ReadString();
    file.Close();

    int32 status = luaL_dostring(LuaState, gameCode.c_str());
    
    if (status == LUA_OK) {
        lua_getglobal(LuaState, Strings::Lua::LoopFunction);
        luaL_unref(LuaState, LUA_REGISTRYINDEX, GameLoop);
        GameLoop = luaL_ref(LuaState, LUA_REGISTRYINDEX);
        lua_getglobal(LuaState, Strings::Lua::SetupFunction);

        if (lua_isfunction(LuaState, -1)) {
            lua_pcall(LuaState, 0, 0, 0);
        } else {
            lua_pop(LuaState, 1);
        }

        Time::SetStartTimeToNow();

    } else {
        const char* err = lua_tostring(LuaState, -1);
        DEBUG_LOG(err);
        lua_pop(LuaState, 1);
    }
}

FLASHFUNC void Engine::Restart() {
    GameLoop = LUA_REFNIL;
    LoadedGameDirectory = "";
    SoundPlayer::StopAllSounds();
    SoundPlayer::SetGameVolume(1.0f);

    if (LuaState != nullptr) {
        lua_close(LuaState);
        LuaState = nullptr;
    }

    Initialize();
}

FLASHFUNC void Engine::Initialize() {
#if defined(PLATFORM_TEENSY)
    LuaState = lua_newstate(TeensyLuaAllocator, nullptr, Utils::GetRandomSeed());
#else
    LuaState = luaL_newstate();
#endif
    
    //luaL_openlibs(LuaState);
    int included = LUA_GLIBK | LUA_COLIBK | LUA_STRLIBK | LUA_TABLIBK | LUA_MATHLIBK | LUA_UTF8LIBK;
    luaL_openselectedlibs(LuaState, included, 0);

    API::RegisterConstants(LuaState);
    API::RegisterFunctions(LuaState);
    API::RegisterPlatformSpecific(LuaState);

    RunFile(Strings::Paths::LoaderPath);
}

FLASHFUNC void Engine::SetGame(const char* directory) {
    LoadedGameDirectory = directory;
    BString fullGamePath = LoadedGameDirectory + '/' + Strings::Paths::GameExecutable;
    RunFile(fullGamePath.c_str());
}

void Engine::RunGameLoop() {
    if (GameLoop == LUA_REFNIL) {
        return;
    }

    lua_rawgeti(LuaState, LUA_REGISTRYINDEX, GameLoop);
    int32 status = lua_pcall(LuaState, 0, 0, 0);
    
    if (status != LUA_OK) {
        const char* errorMsg = lua_tostring(LuaState, -1);
        DEBUG_LOG(errorMsg);
        lua_pop(LuaState, 1);
    }

    if (Input::IsButtonPressed(BUTTON_START) && Input::IsButtonPressed(BUTTON_SELECT)) {
        Restart();
    }
}

const char* Engine::GetLoadedGameDirectory() {
    return LoadedGameDirectory.c_str();
}