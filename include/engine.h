#pragma once

#include "integers.h"
#include "static_class.h"
#include <lua.hpp>
#include "bstring.h"

class Engine {
    STATIC_CLASS(Engine)

private:
    static lua_State* LuaState;
    static BString LoadedGameDirectory;
    static int32 GameLoop;

    static void RunFile(const char* filePath);
    static void Restart();

public:
    static void Initialize();
    static void SetGame(const char* directory);
    static void RunGameLoop();
    static const char* GetLoadedGameDirectory();
};