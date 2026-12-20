#include "Scripting/ScriptStack.h"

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

#define LUA_TNIL 0
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6
#define LUA_TTHREAD 8
#define LUA_REGISTRYINDEX -10000
#define LUA_MASKCALL 1
#define LUA_MASKRET 2
#define LUA_MASKLINE 4
#define LUA_MASKCOUNT 8
#define luaL_argcheck(L, cond, numarg, extramsg) \
    ((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))

extern "C" {
extern const char ldbStrings[];
extern const char KEY_HOOK;
extern const char* hooknames[];

void lua_pushvalue(ScriptState*, int);
void lua_pushnil(ScriptState*);
void lua_pushboolean(ScriptState*, int);
void lua_pushinteger(ScriptState*, int);
void lua_pushstring(ScriptState*, const char*);
void lua_pushlightuserdata(ScriptState*, void*);
int lua_type(ScriptState*, int);
int lua_iscfunction(ScriptState*, int);
void lua_settop(ScriptState*, int);
void lua_remove(ScriptState*, int);
void lua_insert(ScriptState*, int);
void lua_call(ScriptState*, int, int);
void lua_xmove(ScriptState*, ScriptState*, int);
void lua_rawget(ScriptState*, int);
int lua_getmetatable(ScriptState*, int);
int lua_setmetatable(ScriptState*, int);
void lua_getfenv(ScriptState*, int);
int lua_setfenv(ScriptState*, int);
void lua_setfield(ScriptState*, int, const char*);
ScriptState* lua_tothread(ScriptState*, int);
int lua_getstack(ScriptState*, int, lua_Debug*);
const char* lua_getlocal(ScriptState*, const lua_Debug*, int);
const char* lua_setlocal(ScriptState*, const lua_Debug*, int);
const char* lua_getupvalue(ScriptState*, int, int);
const char* lua_setupvalue(ScriptState*, int, int);

int luaL_error(ScriptState*, const char*, ...);
int luaL_argerror(ScriptState*, int, const char*);
void luaL_checktype(ScriptState*, int, int);
void luaL_checkany(ScriptState*, int);
int luaL_checkinteger(ScriptState*, int);
const char* strchr(const char*, int);
ScriptState* getthread(ScriptState*, int*);
int auxupvalue(ScriptState*, int);

#ifdef RANGE_LdbCore
#pragma dont_inline on
int db_getregistry(ScriptState* L) {
    lua_pushvalue(L, LUA_REGISTRYINDEX);
    return 1;
}

int db_getmetatable(ScriptState* L) {
    luaL_checkany(L, 1);
    if (!lua_getmetatable(L, 1)) {
        lua_pushnil(L);
    }
    return 1;
}

int db_setmetatable(ScriptState* L) {
    int t = lua_type(L, 2);
    luaL_argcheck(L, t == LUA_TNIL || t == LUA_TTABLE, 2, ldbStrings + 0x00);
    lua_settop(L, 2);
    lua_pushboolean(L, lua_setmetatable(L, 1));
    return 1;
}

int db_getfenv(ScriptState* L) {
    lua_getfenv(L, 1);
    return 1;
}

int db_setfenv(ScriptState* L) {
    luaL_checktype(L, 2, LUA_TTABLE);
    lua_settop(L, 2);
    if (lua_setfenv(L, 1) == 0)
        luaL_error(L, ldbStrings + 0x16);
    return 1;
}

void settabss(ScriptState* L, const char* i, const char* v) {
    lua_pushstring(L, v);
    lua_setfield(L, -2, i);
}

void settabsi(ScriptState* L, const char* i, int v) {
    lua_pushinteger(L, v);
    lua_setfield(L, -2, i);
}

ScriptState* getthread(ScriptState* L, int* arg) {
    if (lua_type(L, 1) == LUA_TTHREAD) {
        *arg = 1;
        return lua_tothread(L, 1);
    } else {
        *arg = 0;
        return L;
    }
}

void treatstackoption(ScriptState* L, ScriptState* L1, const char* fname) {
    if (L == L1) {
        lua_pushvalue(L, -2);
        lua_remove(L, -3);
    } else
        lua_xmove(L1, L, 1);
    lua_setfield(L, -2, fname);
}
#endif

#ifdef RANGE_LdbLocals
#pragma dont_inline on
int db_getlocal(ScriptState* L) {
    int arg;
    ScriptState* L1 = getthread(L, &arg);
    lua_Debug ar;
    const char* name;
    if (!lua_getstack(L1, luaL_checkinteger(L, arg + 1), &ar))
        return luaL_argerror(L, arg + 1, ldbStrings + 0xE0);
    name = lua_getlocal(L1, &ar, luaL_checkinteger(L, arg + 2));
    if (name) {
        lua_xmove(L1, L, 1);
        lua_pushstring(L, name);
        lua_pushvalue(L, -2);
        return 2;
    } else {
        lua_pushnil(L);
        return 1;
    }
}

int db_setlocal(ScriptState* L) {
    int arg;
    ScriptState* L1 = getthread(L, &arg);
    lua_Debug ar;
    if (!lua_getstack(L1, luaL_checkinteger(L, arg + 1), &ar))
        return luaL_argerror(L, arg + 1, ldbStrings + 0xE0);
    luaL_checkany(L, arg + 3);
    lua_settop(L, arg + 3);
    lua_xmove(L, L1, 1);
    lua_pushstring(L, lua_setlocal(L1, &ar, luaL_checkinteger(L, arg + 2)));
    return 1;
}

int auxupvalue(ScriptState* L, int get) {
    const char* name;
    int n = luaL_checkinteger(L, 2);
    luaL_checktype(L, 1, LUA_TFUNCTION);
    if (lua_iscfunction(L, 1)) return 0;
    name = get ? lua_getupvalue(L, 1, n) : lua_setupvalue(L, 1, n);
    if (name == 0) return 0;
    lua_pushstring(L, name);
    lua_insert(L, -(get + 1));
    return get + 1;
}

int db_getupvalue(ScriptState* L) { return auxupvalue(L, 1); }

int db_setupvalue(ScriptState* L) {
    luaL_checkany(L, 3);
    return auxupvalue(L, 0);
}

void hookf(ScriptState* L, lua_Debug* ar) {
    lua_pushlightuserdata(L, (void*)&KEY_HOOK);
    lua_rawget(L, LUA_REGISTRYINDEX);
    lua_pushlightuserdata(L, L);
    lua_rawget(L, -2);
    if (lua_type(L, -1) == LUA_TFUNCTION) {
        lua_pushstring(L, hooknames[(int)ar->event]);
        if (ar->currentline >= 0)
            lua_pushinteger(L, ar->currentline);
        else
            lua_pushnil(L);
        lua_call(L, 2, 0);
    }
}

int makemask(const char* smask, int count) {
    int mask = 0;
    if (strchr(smask, 'c')) mask |= LUA_MASKCALL;
    if (strchr(smask, 'r')) mask |= LUA_MASKRET;
    if (strchr(smask, 'l')) mask |= LUA_MASKLINE;
    if (count > 0) mask |= LUA_MASKCOUNT;
    return mask;
}
#endif

typedef unsigned int size_t;
typedef void (*lua_Hook)(ScriptState*, lua_Debug*);
void lua_pushlstring(ScriptState*, const char*, size_t);
void lua_createtable(ScriptState*, int, int);
void lua_rawset(ScriptState*, int);
int lua_sethook(ScriptState*, lua_Hook, int, int);
lua_Hook lua_gethook(ScriptState*);
int lua_gethookmask(ScriptState*);
int lua_gethookcount(ScriptState*);
const char* luaL_checklstring(ScriptState*, int, size_t*);
int luaL_optinteger(ScriptState*, int, int);
void hookf(ScriptState*, lua_Debug*);
int makemask(const char*, int);
char* unmakemask(int, char*);
void gethooktable(ScriptState*);

#ifdef RANGE_LdbHooks
#pragma dont_inline on
char* unmakemask(int mask, char* smask) {
    int i = 0;
    if (mask & LUA_MASKCALL) smask[i++] = 'c';
    if (mask & LUA_MASKRET) smask[i++] = 'r';
    if (mask & LUA_MASKLINE) smask[i++] = 'l';
    smask[i] = '\0';
    return smask;
}

void gethooktable(ScriptState* L) {
    lua_pushlightuserdata(L, (void*)&KEY_HOOK);
    lua_rawget(L, LUA_REGISTRYINDEX);
    if (lua_type(L, -1) != LUA_TTABLE) {
        lua_settop(L, -2);
        lua_createtable(L, 0, 1);
        lua_pushlightuserdata(L, (void*)&KEY_HOOK);
        lua_pushvalue(L, -2);
        lua_rawset(L, LUA_REGISTRYINDEX);
    }
}

int db_sethook(ScriptState* L) {
    int arg, mask, count;
    lua_Hook func;
    ScriptState* L1 = getthread(L, &arg);
    if (lua_type(L, arg + 1) <= 0) {
        lua_settop(L, arg + 1);
        func = 0; mask = 0; count = 0;
    } else {
        const char* smask = luaL_checklstring(L, arg + 2, 0);
        luaL_checktype(L, arg + 1, LUA_TFUNCTION);
        count = luaL_optinteger(L, arg + 3, 0);
        func = hookf; mask = makemask(smask, count);
    }
    gethooktable(L);
    lua_pushlightuserdata(L, L1);
    lua_pushvalue(L, arg + 1);
    lua_rawset(L, -3);
    lua_settop(L, -2);
    lua_sethook(L1, func, mask, count);
    return 0;
}

int db_gethook(ScriptState* L) {
    int arg;
    ScriptState* L1 = getthread(L, &arg);
    char buff[5];
    int mask = lua_gethookmask(L1);
    lua_Hook hook = lua_gethook(L1);
    if (hook != 0 && hook != hookf)
        lua_pushlstring(L, ldbStrings + 0x116, 13);
    else {
        gethooktable(L);
        lua_pushlightuserdata(L, L1);
        lua_rawget(L, -2);
        lua_remove(L, -2);
    }
    lua_pushstring(L, unmakemask(mask, buff));
    lua_pushinteger(L, lua_gethookcount(L1));
    return 3;
}
#endif

struct FILE { unsigned char pad[0x50]; };
#define LEVELS1 12
#define LEVELS2 10

extern FILE __files[];
#define stdin (&__files[0])
#define stderr (&__files[2])

int lua_gettop(ScriptState*);
int lua_isnumber(ScriptState*, int);
int lua_isstring(ScriptState*, int);
int lua_tointeger(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, size_t*);
const char* lua_pushfstring(ScriptState*, const char*, ...);
int lua_pcall(ScriptState*, int, int, int);
void lua_concat(ScriptState*, int);
int lua_getinfo(ScriptState*, const char*, lua_Debug*);
const char* luaL_optlstring(ScriptState*, int, const char*, size_t*);
int luaL_loadbuffer(ScriptState*, const char*, size_t, const char*);
int fputs(const char*, FILE*);
char* fgets(char*, int, FILE*);
int strcmp(const char*, const char*);
size_t strlen(const char*);
void settabss(ScriptState*, const char*, const char*);
void settabsi(ScriptState*, const char*, int);
void treatstackoption(ScriptState*, ScriptState*, const char*);

#ifdef RANGE_LdbGetinfo
#pragma dont_inline on
int db_getinfo(ScriptState* L) {
    lua_Debug ar;
    int arg;
    ScriptState* L1 = getthread(L, &arg);
    const char* options = luaL_optlstring(L, arg + 2, ldbStrings + 0x4A, 0);
    if (lua_isnumber(L, arg + 1)) {
        if (!lua_getstack(L1, lua_tointeger(L, arg + 1), &ar)) {
            lua_pushnil(L);
            return 1;
        }
    } else if (lua_type(L, arg + 1) == LUA_TFUNCTION) {
        lua_pushfstring(L, ldbStrings + 0x50, options);
        options = lua_tolstring(L, -1, 0);
        lua_remove(L, arg + 1);
        lua_xmove(L, L1, 1);
    } else {
        return luaL_argerror(L, arg + 1, ldbStrings + 0x54);
    }
    if (!lua_getinfo(L1, options, &ar))
        return luaL_argerror(L, arg + 2, ldbStrings + 0x6F);
    lua_createtable(L, 0, 2);
    if (strchr(options, 'S')) {
        settabss(L, ldbStrings + 0x7E, ar.source);
        settabss(L, ldbStrings + 0x85, ar.short_src);
        settabsi(L, ldbStrings + 0x8F, ar.linedefined);
        settabsi(L, ldbStrings + 0x9B, ar.lastlinedefined);
        settabss(L, ldbStrings + 0xAB, ar.what);
    }
    if (strchr(options, 'l'))
        settabsi(L, ldbStrings + 0xB0, ar.currentline);
    if (strchr(options, 'u'))
        settabsi(L, ldbStrings + 0xBC, ar.nups);
    if (strchr(options, 'n')) {
        settabss(L, ldbStrings + 0xC1, ar.name);
        settabss(L, ldbStrings + 0xC6, ar.namewhat);
    }
    if (strchr(options, 'L'))
        treatstackoption(L, L1, ldbStrings + 0xCF);
    if (strchr(options, 'f'))
        treatstackoption(L, L1, ldbStrings + 0xDB);
    return 1;
}
#endif

#ifdef RANGE_LdbTail
#pragma dont_inline on
int db_debug(ScriptState* L) {
    for (;;) {
        char buffer[250];
        fputs(ldbStrings + 0x124, stderr);
        if (fgets(buffer, sizeof(buffer), stdin) == 0 ||
            strcmp(buffer, ldbStrings + 0x130) == 0)
            return 0;
        if (luaL_loadbuffer(L, buffer, strlen(buffer), ldbStrings + 0x136) ||
            lua_pcall(L, 0, 0, 0)) {
            fputs(lua_tolstring(L, -1, 0), stderr);
            fputs(ldbStrings + 0x147, stderr);
        }
        lua_settop(L, 0);
    }
}

int db_traceback(ScriptState* L) {
    int level;
    int firstpart = 1;
    int arg;
    ScriptState* L1 = getthread(L, &arg);
    lua_Debug ar;
    if (lua_isnumber(L, arg + 2)) {
        level = lua_tointeger(L, arg + 2);
        lua_settop(L, -2);
    } else {
        level = (L == L1) ? 1 : 0;
    }
    if (lua_gettop(L) == arg) {
        lua_pushlstring(L, ldbStrings + 0x149, 0);
    } else if (!lua_isstring(L, arg + 1)) {
        return 1;
    } else {
        lua_pushlstring(L, ldbStrings + 0x147, 1);
    }
    lua_pushlstring(L, ldbStrings + 0x14A, 16);
    while (lua_getstack(L1, level++, &ar)) {
        if (level > LEVELS1 && firstpart) {
            if (!lua_getstack(L1, level + LEVELS2, &ar)) {
                level--;
            } else {
                lua_pushlstring(L, ldbStrings + 0x15B, 5);
                while (lua_getstack(L1, level + LEVELS2, &ar))
                    level++;
            }
            firstpart = 0;
            continue;
        }
        lua_pushlstring(L, ldbStrings + 0x161, 2);
        lua_getinfo(L1, ldbStrings + 0x164, &ar);
        lua_pushfstring(L, ldbStrings + 0x168, ar.short_src);
        if (ar.currentline > 0)
            lua_pushfstring(L, ldbStrings + 0x16C, ar.currentline);
        if (*ar.namewhat != '\0')
            lua_pushfstring(L, ldbStrings + 0x170, ar.name);
        else {
            if (*ar.what == 'm')
                lua_pushfstring(L, ldbStrings + 0x182);
            else if (*ar.what == 'C' || *ar.what == 't')
                lua_pushlstring(L, ldbStrings + 0x191, 2);
            else
                lua_pushfstring(L, ldbStrings + 0x194, ar.short_src, ar.linedefined);
        }
        lua_concat(L, lua_gettop(L) - arg);
    }
    lua_concat(L, lua_gettop(L) - arg);
    return 1;
}
#endif
}
