#include "api.h"

#include <lua.hpp>
#include <pgmspace.h>
#include <SD.h>
#include "integers.h"
#include "string_literals.h"

namespace {
    FLASHMEM int Lua_GetAllGames(lua_State* L) {
        File root = SD.open(Strings::Paths::GamesPath);

        lua_newtable(L);
        int32 i = 1;

        while (true) {
            File entry = root.openNextFile();
            if (!entry) {
                break;
            }
            
            if (entry.isDirectory()) {
                String gameDirName = String(root.name()) + '/' + String(entry.name());
                File gameDir = SD.open(gameDirName.c_str());
                while (true) {
                    File subEntry = gameDir.openNextFile();
                    if (!subEntry) {
                        break;
                    }

                    String fileName = subEntry.name();
                    if (fileName == Strings::Paths::GameExecutable) {
                        String folderedGame = String(root.name()) + '/' + String(gameDir.name()) + '\n' + String(gameDir.name());
                        lua_pushstring(L, folderedGame.c_str());
                        lua_rawseti(L, -2, i);
                        i++;
                    }

                    subEntry.close();
                }
                gameDir.close();
            }

            entry.close();
        }
        
        root.close();
        return 1;
    }
}

FLASHMEM void API::RegisterPlatformSpecific(lua_State* L) {
    lua_register(L, Strings::Functions::GetAllGames, Lua_GetAllGames);
}