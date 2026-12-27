#pragma once

struct lua_State;

namespace API {
    void RegisterConstants(lua_State* L);
    void RegisterFunctions(lua_State* L);
    void RegisterPlatformSpecific(lua_State* L);
}