typedef struct lua_State lua_State;
typedef int (*lua_CFunction)(lua_State *L);
typedef unsigned long size_t;

typedef struct luaL_Reg {
    const char *name;
    lua_CFunction func;
} luaL_Reg;

#define LUA_GLOBALSINDEX (-10002)

extern const char lbaseStrings[];
extern const luaL_Reg base_funcs[];
extern const luaL_Reg co_funcs[];

extern void lua_pushvalue(lua_State *L, int idx);
extern void lua_setfield(lua_State *L, int idx, const char *k);
extern void luaL_register(lua_State *L, const char *libname, const luaL_Reg *l);
extern void lua_pushlstring(lua_State *L, const char *s, size_t l);
extern void auxopen(lua_State *L, const char *name, lua_CFunction f, lua_CFunction u);
extern void lua_createtable(lua_State *L, int narr, int nrec);
extern int lua_setmetatable(lua_State *L, int objindex);
extern void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);

extern int luaB_ipairs(lua_State *L);
extern int ipairsaux(lua_State *L);
extern int luaB_pairs(lua_State *L);
extern int luaB_next(lua_State *L);
extern int luaB_newproxy(lua_State *L);

#define lua_setglobal(L, s) lua_setfield(L, LUA_GLOBALSINDEX, (s))

static void base_open(lua_State *L) {
    lua_pushvalue(L, LUA_GLOBALSINDEX);
    lua_setglobal(L, lbaseStrings + 0x38C);
    luaL_register(L, lbaseStrings + 0x38C, base_funcs);
    lua_pushlstring(L, lbaseStrings + 0x38F, sizeof("Lua 5.1") - 1);
    lua_setglobal(L, lbaseStrings + 0x397);
    auxopen(L, lbaseStrings + 0x3A0, luaB_ipairs, ipairsaux);
    auxopen(L, lbaseStrings + 0x3A7, luaB_pairs, luaB_next);
    lua_createtable(L, 0, 1);
    lua_pushvalue(L, -1);
    lua_setmetatable(L, -2);
    lua_pushlstring(L, lbaseStrings + 0x3AD, sizeof("kv") - 1);
    lua_setfield(L, -2, lbaseStrings + 0x3B0);
    lua_pushcclosure(L, luaB_newproxy, 1);
    lua_setglobal(L, lbaseStrings + 0x3B7);
}

int luaopen_base(lua_State *L) {
    base_open(L);
    luaL_register(L, lbaseStrings + 0x3C0, co_funcs);
    return 2;
}
