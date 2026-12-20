#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int linedefined;
    int lastlinedefined;
    char short_src[60];
    int i_ci;
};

#define LUA_TNONE -1
#define LUA_TNIL 0
#define LUA_TBOOLEAN 1
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6
#define LUA_GLOBALSINDEX -10002
#define LUA_MULTRET -1
#define LUA_YIELD 1
#define LUA_GCCOUNT 3
#define CO_RUN 0
#define CO_SUS 1
#define CO_NORM 2
#define CO_DEAD 3
#define lua_upvalueindex(i) (-10002 - (i))
#define lua_pop(L, n) lua_settop(L, -(n)-1)
#define luaL_argcheck(L, cond, numarg, extramsg) \
    ((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))

extern "C" {
extern const char lbaseStrings[];
extern const char* statnames[];
extern const double zeroVal;

int lua_type(ScriptState*, int);
const char* lua_typename(ScriptState*, int);
int lua_isnumber(ScriptState*, int);
int lua_isstring(ScriptState*, int);
int lua_iscfunction(ScriptState*, int);
double lua_tonumber(ScriptState*, int);
int lua_toboolean(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, size_t*);
size_t lua_objlen(ScriptState*, int);
const void* lua_topointer(ScriptState*, int);
ScriptState* lua_tothread(ScriptState*, int);
int lua_gettop(ScriptState*);
void lua_settop(ScriptState*, int);
void lua_pushvalue(ScriptState*, int);
void lua_pushnil(ScriptState*);
void lua_pushboolean(ScriptState*, int);
void lua_pushinteger(ScriptState*, int);
void lua_pushstring(ScriptState*, const char*);
void lua_pushlstring(ScriptState*, const char*, size_t);
const char* lua_pushfstring(ScriptState*, const char*, ...);
int lua_pushthread(ScriptState*);
void lua_insert(ScriptState*, int);
void lua_replace(ScriptState*, int);
void lua_concat(ScriptState*, int);
int lua_error(ScriptState*);
int lua_next(ScriptState*, int);
int lua_checkstack(ScriptState*, int);
void lua_call(ScriptState*, int, int);
int lua_pcall(ScriptState*, int, int, int);
void* lua_newuserdata(ScriptState*, size_t);
void lua_createtable(ScriptState*, int, int);
int lua_getmetatable(ScriptState*, int);
int lua_setmetatable(ScriptState*, int);
void lua_getfenv(ScriptState*, int);
int lua_setfenv(ScriptState*, int);
int lua_rawequal(ScriptState*, int, int);
void lua_rawget(ScriptState*, int);
void lua_rawgeti(ScriptState*, int, int);
void lua_rawset(ScriptState*, int);
int lua_status(ScriptState*);
int lua_gc(ScriptState*, int, int);
int lua_getstack(ScriptState*, int, lua_Debug*);
int lua_getinfo(ScriptState*, const char*, lua_Debug*);

int luaL_error(ScriptState*, const char*, ...);
int luaL_argerror(ScriptState*, int, const char*);
void luaL_where(ScriptState*, int);
void luaL_checktype(ScriptState*, int, int);
void luaL_checkany(ScriptState*, int);
const char* luaL_checklstring(ScriptState*, int, size_t*);
const char* luaL_optlstring(ScriptState*, int, const char*, size_t*);
int luaL_checkinteger(ScriptState*, int);
int luaL_optinteger(ScriptState*, int, int);
int luaL_getmetafield(ScriptState*, int, const char*);
int luaL_callmeta(ScriptState*, int, const char*);
int luaL_loadbuffer(ScriptState*, const char*, size_t, const char*);
int luaL_loadfile(ScriptState*, const char*);

#ifdef RANGE_LbaseCore
#pragma dont_inline on
int luaB_error(ScriptState* L) {
    int level = luaL_optinteger(L, 2, 1);
    lua_settop(L, 1);
    if (lua_isstring(L, 1) && level > 0) {
        luaL_where(L, level);
        lua_pushvalue(L, 1);
        lua_concat(L, 2);
    }
    return lua_error(L);
}

int luaB_getmetatable(ScriptState* L) {
    luaL_checkany(L, 1);
    if (!lua_getmetatable(L, 1)) {
        lua_pushnil(L);
        return 1;
    }
    luaL_getmetafield(L, 1, lbaseStrings + 0x4A);
    return 1;
}

int luaB_setmetatable(ScriptState* L) {
    int t = lua_type(L, 2);
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_argcheck(L, t == LUA_TNIL || t == LUA_TTABLE, 2, lbaseStrings + 0x56);
    if (luaL_getmetafield(L, 1, lbaseStrings + 0x4A))
        luaL_error(L, lbaseStrings + 0x6C);
    lua_settop(L, 2);
    lua_setmetatable(L, 1);
    return 1;
}

void getfunc(ScriptState* L, int opt) {
    if (lua_type(L, 1) == LUA_TFUNCTION)
        lua_pushvalue(L, 1);
    else {
        lua_Debug ar;
        int level = opt ? luaL_optinteger(L, 1, 1) : luaL_checkinteger(L, 1);
        if (level < 0)
            luaL_argerror(L, 1, lbaseStrings + 0x90);
        if (lua_getstack(L, level, &ar) == 0)
            luaL_argerror(L, 1, lbaseStrings + 0xAB);
        lua_getinfo(L, lbaseStrings + 0xB9, &ar);
        if (lua_type(L, -1) == LUA_TNIL)
            luaL_error(L, lbaseStrings + 0xBB, level);
    }
}

int luaB_getfenv(ScriptState* L) {
    getfunc(L, 1);
    if (lua_iscfunction(L, -1))
        lua_pushvalue(L, LUA_GLOBALSINDEX);
    else
        lua_getfenv(L, -1);
    return 1;
}

int luaB_setfenv(ScriptState* L) {
    luaL_checktype(L, 2, LUA_TTABLE);
    getfunc(L, 0);
    lua_pushvalue(L, 2);
    if (lua_isnumber(L, 1) && zeroVal == lua_tonumber(L, 1)) {
        lua_pushthread(L);
        lua_insert(L, -2);
        lua_setfenv(L, -2);
        return 0;
    } else if (lua_iscfunction(L, -2) || lua_setfenv(L, -2) == 0)
        luaL_error(L, lbaseStrings + 0xED);
    return 1;
}

int luaB_rawequal(ScriptState* L) {
    luaL_checkany(L, 1);
    luaL_checkany(L, 2);
    lua_pushboolean(L, lua_rawequal(L, 1, 2));
    return 1;
}

int luaB_rawget(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_checkany(L, 2);
    lua_settop(L, 2);
    lua_rawget(L, 1);
    return 1;
}

int luaB_rawset(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_checkany(L, 2);
    luaL_checkany(L, 3);
    lua_settop(L, 3);
    lua_rawset(L, 1);
    return 1;
}

int luaB_gcinfo(ScriptState* L) {
    lua_pushinteger(L, lua_gc(L, LUA_GCCOUNT, 0));
    return 1;
}
#endif

#ifdef RANGE_LbaseIter
#pragma dont_inline on
int luaB_type(ScriptState* L) {
    luaL_checkany(L, 1);
    lua_pushstring(L, lua_typename(L, lua_type(L, 1)));
    return 1;
}

int luaB_next(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_settop(L, 2);
    if (lua_next(L, 1))
        return 2;
    else {
        lua_pushnil(L);
        return 1;
    }
}

int luaB_pairs(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_pushvalue(L, lua_upvalueindex(1));
    lua_pushvalue(L, 1);
    lua_pushnil(L);
    return 3;
}

int ipairsaux(ScriptState* L) {
    int i = luaL_checkinteger(L, 2);
    luaL_checktype(L, 1, LUA_TTABLE);
    i++;
    lua_pushinteger(L, i);
    lua_rawgeti(L, 1, i);
    return (lua_type(L, -1) == LUA_TNIL) ? 0 : 2;
}

int luaB_ipairs(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_pushvalue(L, lua_upvalueindex(1));
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

int load_aux(ScriptState* L, int status) {
    if (status == 0)
        return 1;
    else {
        lua_pushnil(L);
        lua_insert(L, -2);
        return 2;
    }
}

int luaB_loadstring(ScriptState* L) {
    size_t l;
    const char* s = luaL_checklstring(L, 1, &l);
    const char* chunkname = luaL_optlstring(L, 2, s, 0);
    return load_aux(L, luaL_loadbuffer(L, s, l, chunkname));
}
#endif

#ifdef RANGE_LbaseCall
#pragma dont_inline on
int luaB_dofile(ScriptState* L) {
    const char* fname = luaL_optlstring(L, 1, 0, 0);
    int n = lua_gettop(L);
    if (luaL_loadfile(L, fname) != 0) lua_error(L);
    lua_call(L, 0, LUA_MULTRET);
    return lua_gettop(L) - n;
}

int luaB_assert(ScriptState* L) {
    luaL_checkany(L, 1);
    if (!lua_toboolean(L, 1))
        return luaL_error(L, lbaseStrings + 0x19C, luaL_optlstring(L, 2, lbaseStrings + 0x19F, 0));
    return lua_gettop(L);
}

int luaB_unpack(ScriptState* L) {
    int i, e, n;
    luaL_checktype(L, 1, LUA_TTABLE);
    i = luaL_optinteger(L, 2, 1);
    e = (lua_type(L, 3) <= 0) ? (int)lua_objlen(L, 1) : luaL_checkinteger(L, 3);
    if (i > e) return 0;
    n = e - i + 1;
    if (n <= 0 || !lua_checkstack(L, n))
        return luaL_error(L, lbaseStrings + 0x1B1);
    lua_rawgeti(L, 1, i);
    while (i++ < e)
        lua_rawgeti(L, 1, i);
    return n;
}

int luaB_select(ScriptState* L) {
    int n = lua_gettop(L);
    if (lua_type(L, 1) == LUA_TSTRING && *lua_tolstring(L, 1, 0) == '#') {
        lua_pushinteger(L, n - 1);
        return 1;
    } else {
        int i = luaL_checkinteger(L, 1);
        if (i < 0) i = n + i;
        else if (i > n) i = n;
        luaL_argcheck(L, 1 <= i, 1, lbaseStrings + 0x1CC);
        return n - i;
    }
}

int luaB_pcall(ScriptState* L) {
    int status;
    luaL_checkany(L, 1);
    status = lua_pcall(L, lua_gettop(L) - 1, LUA_MULTRET, 0);
    lua_pushboolean(L, (status == 0));
    lua_insert(L, 1);
    return lua_gettop(L);
}

int luaB_xpcall(ScriptState* L) {
    int status;
    luaL_checkany(L, 2);
    lua_settop(L, 2);
    lua_insert(L, 1);
    status = lua_pcall(L, 0, LUA_MULTRET, 1);
    lua_pushboolean(L, (status == 0));
    lua_replace(L, 1);
    return lua_gettop(L);
}
#endif

#ifdef RANGE_LbaseTail
#pragma dont_inline on
int luaB_tostring(ScriptState* L) {
    luaL_checkany(L, 1);
    if (luaL_callmeta(L, 1, lbaseStrings + 0x1DF))
        return 1;
    switch (lua_type(L, 1)) {
    case LUA_TNUMBER:
        lua_pushstring(L, lua_tolstring(L, 1, 0));
        break;
    case LUA_TSTRING:
        lua_pushvalue(L, 1);
        break;
    case LUA_TBOOLEAN:
        lua_pushstring(L, lua_toboolean(L, 1) ? (lbaseStrings + 0x1EA) : (lbaseStrings + 0x1EF));
        break;
    case LUA_TNIL:
        lua_pushlstring(L, lbaseStrings + 0x1F5, 3);
        break;
    default:
        lua_pushfstring(L, lbaseStrings + 0x1F9,
                        lua_typename(L, lua_type(L, 1)), lua_topointer(L, 1));
        break;
    }
    return 1;
}

int luaB_newproxy(ScriptState* L) {
    lua_settop(L, 1);
    lua_newuserdata(L, 0);
    if (lua_toboolean(L, 1) == 0)
        return 1;
    else if (lua_type(L, 1) == LUA_TBOOLEAN) {
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_pushboolean(L, 1);
        lua_rawset(L, lua_upvalueindex(1));
    } else {
        int validproxy = 0;
        if (lua_getmetatable(L, 1)) {
            lua_rawget(L, lua_upvalueindex(1));
            validproxy = lua_toboolean(L, -1);
            lua_pop(L, 1);
        }
        luaL_argcheck(L, validproxy, 1, lbaseStrings + 0x200);
        lua_getmetatable(L, 1);
    }
    lua_setmetatable(L, 2);
    return 1;
}

int costatus(ScriptState* L, ScriptState* co) {
    if (L == co) return CO_RUN;
    switch (lua_status(co)) {
    case LUA_YIELD:
        return CO_SUS;
    case 0: {
        lua_Debug ar;
        if (lua_getstack(co, 0, &ar) > 0)
            return CO_NORM;
        else if (lua_gettop(co) == 0)
            return CO_DEAD;
        else
            return CO_SUS;
    }
    default:
        return CO_DEAD;
    }
}

int luaB_costatus(ScriptState* L) {
    ScriptState* co = lua_tothread(L, 1);
    luaL_argcheck(L, co, 1, lbaseStrings + 0x2F0);
    lua_pushstring(L, statnames[costatus(L, co)]);
    return 1;
}
#endif

#define CO_SUS 1
#define LUA_YIELD 1
#define luaL_argcheck(L, cond, numarg, extramsg) \
    ((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))
typedef int (*lua_CFunction)(ScriptState*);
int lua_checkstack(ScriptState*, int);
void lua_xmove(ScriptState*, ScriptState*, int);
void lua_setlevel(ScriptState*, ScriptState*);
void lua_pushcclosure(ScriptState*, lua_CFunction, int);
int lua_pushthread(ScriptState*);
ScriptState* lua_newthread(ScriptState*);
void lua_setfield(ScriptState*, int, const char*);
void lua_concat(ScriptState*, int);
int lua_error(ScriptState*);
int lua_load(ScriptState*, const char* (*)(ScriptState*, void*, size_t*), void*, const char*);
int lua_resume(ScriptState*, int);
int lua_yield(ScriptState*, int);
void luaL_checkstack(ScriptState*, int, const char*);
int luaL_loadfile(ScriptState*, const char*);
void luaL_where(ScriptState*, int);
int load_aux(ScriptState*, int);
int costatus(ScriptState*, ScriptState*);
const char* generic_reader(ScriptState*, void*, size_t*);
int auxresume(ScriptState*, ScriptState*, int);
int luaB_auxwrap(ScriptState*);
int luaB_cocreate(ScriptState*);

#ifdef RANGE_LbaseLoad
#pragma dont_inline on
int luaB_loadfile(ScriptState* L) {
    const char* fname = luaL_optlstring(L, 1, 0, 0);
    return load_aux(L, luaL_loadfile(L, fname));
}

const char* generic_reader(ScriptState* L, void* ud, size_t* size) {
    (void)ud;
    luaL_checkstack(L, 2, lbaseStrings + 0x155);
    lua_pushvalue(L, 1);
    lua_call(L, 0, 1);
    if (lua_type(L, -1) == 0) {
        *size = 0;
        return 0;
    } else if (lua_isstring(L, -1)) {
        lua_replace(L, 3);
        return lua_tolstring(L, 3, size);
    } else {
        luaL_error(L, lbaseStrings + 0x16F);
    }
    return 0;
}

int luaB_load(ScriptState* L) {
    int status;
    const char* cname = luaL_optlstring(L, 2, lbaseStrings + 0x194, 0);
    luaL_checktype(L, 1, LUA_TFUNCTION);
    lua_settop(L, 3);
    status = lua_load(L, generic_reader, 0, cname);
    return load_aux(L, status);
}
#endif

#ifdef RANGE_LbaseCoro
#pragma dont_inline on
int auxresume(ScriptState* L, ScriptState* co, int narg) {
    int status = costatus(L, co);
    if (!lua_checkstack(co, narg))
        luaL_error(L, lbaseStrings + 0x303);
    if (status != CO_SUS) {
        lua_pushfstring(L, lbaseStrings + 0x320, statnames[status]);
        return -1;
    }
    lua_xmove(L, co, narg);
    lua_setlevel(L, co);
    status = lua_resume(co, narg);
    if (status == 0 || status == LUA_YIELD) {
        int nres = lua_gettop(co);
        if (!lua_checkstack(L, nres + 1))
            luaL_error(L, lbaseStrings + 0x33B);
        lua_xmove(co, L, nres);
        return nres;
    } else {
        lua_xmove(co, L, 1);
        return -1;
    }
}

int luaB_coresume(ScriptState* L) {
    ScriptState* co = lua_tothread(L, 1);
    int r;
    luaL_argcheck(L, co, 1, lbaseStrings + 0x2F0);
    r = auxresume(L, co, lua_gettop(L) - 1);
    if (r < 0) {
        lua_pushboolean(L, 0);
        lua_insert(L, -2);
        return 2;
    } else {
        lua_pushboolean(L, 1);
        lua_insert(L, -(r + 1));
        return r + 1;
    }
}

int luaB_auxwrap(ScriptState* L) {
    ScriptState* co = lua_tothread(L, lua_upvalueindex(1));
    int r = auxresume(L, co, lua_gettop(L));
    if (r < 0) {
        if (lua_isstring(L, -1)) {
            luaL_where(L, 1);
            lua_insert(L, -2);
            lua_concat(L, 2);
        }
        lua_error(L);
    }
    return r;
}

int luaB_cocreate(ScriptState* L) {
    ScriptState* NL = lua_newthread(L);
    luaL_argcheck(L, lua_type(L, 1) == LUA_TFUNCTION && !lua_iscfunction(L, 1),
                  1, lbaseStrings + 0x356);
    lua_pushvalue(L, 1);
    lua_xmove(L, NL, 1);
    return 1;
}

int luaB_cowrap(ScriptState* L) {
    luaB_cocreate(L);
    lua_pushcclosure(L, luaB_auxwrap, 1);
    return 1;
}

int luaB_yield(ScriptState* L) {
    return lua_yield(L, lua_gettop(L));
}

int luaB_corunning(ScriptState* L) {
    if (lua_pushthread(L))
        lua_pushnil(L);
    return 1;
}

void auxopen(ScriptState* L, const char* name, lua_CFunction f, lua_CFunction u) {
    lua_pushcclosure(L, u, 0);
    lua_pushcclosure(L, f, 1);
    lua_setfield(L, -2, name);
}
#endif
}
