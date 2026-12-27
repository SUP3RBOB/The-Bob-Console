#include "api.h"

#include <lua.hpp>
#include <filesystem>
#include "integers.h"
#include "string_literals.h"
#include <iostream>

namespace {
    int Lua_GetAllGames(lua_State* L) {
        std::filesystem::path rootPath = Strings::Paths::GamesPath;

        lua_newtable(L);
        int32 i = 1;

        for (const auto& entry : std::filesystem::directory_iterator(rootPath)) {

            if (entry.is_directory()) {
                std::filesystem::path gameDirPath = entry.path();

                for (const auto& subEntry : std::filesystem::directory_iterator(gameDirPath)) {
                    if (!subEntry.is_regular_file()) {
                        continue;
                    }

                    if (subEntry.path().filename() == Strings::Paths::GameExecutable) {
                        std::string folderedGame = std::string(Strings::Paths::GamesPath) + '/' + gameDirPath.filename().string() + '\n' + gameDirPath.filename().string();

                        lua_pushstring(L, folderedGame.c_str());
                        lua_rawseti(L, -2, i++);
                    }
                }
            }
        }

        return 1;
    }
}

void API::RegisterPlatformSpecific(lua_State* L) {
    lua_register(L, Strings::Functions::GetAllGames, Lua_GetAllGames);
}