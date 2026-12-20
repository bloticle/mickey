typedef double lua_Number;
typedef int lua_Integer;
typedef struct lua_State lua_State;

#define LUA_TNIL 0
#define LUA_TNUMBER 3
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6
#define lua_pop(L, n) lua_settop(L, -(n) - 1)
#define lua_isnil(L, n) (lua_type(L, (n)) == LUA_TNIL)

void luaL_checktype(lua_State *L, int narg, int t);
int luaL_getn(lua_State *L, int t);
void lua_pushvalue(lua_State *L, int idx);
void lua_pushinteger(lua_State *L, lua_Integer n);
void lua_rawgeti(lua_State *L, int idx, int n);
void lua_call(lua_State *L, int nargs, int nresults);
int lua_type(lua_State *L, int idx);
void lua_settop(lua_State *L, int idx);
void lua_pushnil(lua_State *L);
int lua_next(lua_State *L, int idx);
lua_Number lua_tonumber(lua_State *L, int idx);
void lua_pushnumber(lua_State *L, lua_Number n);

#pragma dont_inline on
int foreachi(lua_State *L) {
    int i;
    int n;
    luaL_checktype(L, 1, LUA_TTABLE);
    n = luaL_getn(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    for (i = 1; i <= n; i++) {
        lua_pushvalue(L, 2);
        lua_pushinteger(L, i);
        lua_rawgeti(L, 1, i);
        lua_call(L, 2, 1);
        if (!lua_isnil(L, -1))
            return 1;
        lua_pop(L, 1);
    }
    return 0;
}

int foreach(lua_State *L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    lua_pushnil(L);
    while (lua_next(L, 1)) {
        lua_pushvalue(L, 2);
        lua_pushvalue(L, -3);
        lua_pushvalue(L, -3);
        lua_call(L, 2, 1);
        if (!lua_isnil(L, -1))
            return 1;
        lua_pop(L, 2);
    }
    return 0;
}

int maxn(lua_State *L) {
    lua_Number max = 0;
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_pushnil(L);
    while (lua_next(L, 1)) {
        lua_pop(L, 1);
        if (lua_type(L, -1) == LUA_TNUMBER) {
            lua_Number v = lua_tonumber(L, -1);
            if (v > max) max = v;
        }
    }
    lua_pushnumber(L, max);
    return 1;
}
