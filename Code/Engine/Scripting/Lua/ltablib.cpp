#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;

#define LUAL_BUFFERSIZE 1024
struct luaL_Buffer {
    char* p;
    int lvl;
    ScriptState* L;
    char buffer[LUAL_BUFFERSIZE];
};

#define LUA_TTABLE 5

extern "C" {
extern const char ltabStrings[];

int lua_gettop(ScriptState*);
void lua_pushvalue(ScriptState*, int);
void lua_pushnil(ScriptState*);
void lua_pushinteger(ScriptState*, int);
int lua_type(ScriptState*, int);
const char* lua_typename(ScriptState*, int);
int lua_isstring(ScriptState*, int);
size_t lua_objlen(ScriptState*, int);
void lua_rawgeti(ScriptState*, int, int);
void lua_rawseti(ScriptState*, int, int);

int luaL_error(ScriptState*, const char*, ...);
void luaL_checktype(ScriptState*, int, int);
const char* luaL_optlstring(ScriptState*, int, const char*, size_t*);
int luaL_checkinteger(ScriptState*, int);
int luaL_optinteger(ScriptState*, int, int);
void luaL_buffinit(ScriptState*, luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);
void luaL_addvalue(luaL_Buffer*);
void luaL_pushresult(luaL_Buffer*);
void addfield(ScriptState*, luaL_Buffer*, int);

#ifdef RANGE_LtabCore
#pragma dont_inline on
int getn(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_pushinteger(L, (int)lua_objlen(L, 1));
    return 1;
}

int setn(ScriptState* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_error(L, ltabStrings + 0x00);
    lua_pushvalue(L, 1);
    return 1;
}

int tinsert(ScriptState* L) {
    int e;
    int pos;
    luaL_checktype(L, 1, LUA_TTABLE);
    e = (int)lua_objlen(L, 1) + 1;
    switch (lua_gettop(L)) {
    case 2:
        pos = e;
        break;
    case 3: {
        int i;
        pos = luaL_checkinteger(L, 2);
        if (pos > e) e = pos;
        for (i = e; i > pos; i--) {
            lua_rawgeti(L, 1, i - 1);
            lua_rawseti(L, 1, i);
        }
        break;
    }
    default:
        return luaL_error(L, ltabStrings + 0x13);
    }
    lua_rawseti(L, 1, pos);
    return 0;
}

int tremove(ScriptState* L) {
    int e;
    int pos;
    luaL_checktype(L, 1, LUA_TTABLE);
    e = (int)lua_objlen(L, 1);
    pos = luaL_optinteger(L, 2, e);
    if (!(1 <= pos && pos <= e))
        return 0;
    lua_rawgeti(L, 1, pos);
    for (; pos < e; pos++) {
        lua_rawgeti(L, 1, pos + 1);
        lua_rawseti(L, 1, pos);
    }
    lua_pushnil(L);
    lua_rawseti(L, 1, e);
    return 1;
}

void addfield(ScriptState* L, luaL_Buffer* b, int i) {
    lua_rawgeti(L, 1, i);
    if (!lua_isstring(L, -1))
        luaL_error(L, ltabStrings + 0x39, lua_typename(L, lua_type(L, -1)), i);
    luaL_addvalue(b);
}

int tconcat(ScriptState* L) {
    luaL_Buffer b;
    size_t lsep;
    int i, last;
    const char* sep = luaL_optlstring(L, 2, ltabStrings + 0x6E, &lsep);
    luaL_checktype(L, 1, LUA_TTABLE);
    i = luaL_optinteger(L, 3, 1);
    last = (lua_type(L, 4) <= 0) ? (int)lua_objlen(L, 1) : luaL_checkinteger(L, 4);
    luaL_buffinit(L, &b);
    for (; i < last; i++) {
        addfield(L, &b, i);
        luaL_addlstring(&b, sep, lsep);
    }
    if (i == last)
        addfield(L, &b, i);
    luaL_pushresult(&b);
    return 1;
}

void set2(ScriptState* L, int i, int j) {
    lua_rawseti(L, 1, i);
    lua_rawseti(L, 1, j);
}
#endif

#define LUA_TFUNCTION 6
#define lua_pop(L, n) lua_settop(L, -(n)-1)

void lua_settop(ScriptState*, int);
void lua_call(ScriptState*, int, int);
int lua_toboolean(ScriptState*, int);
int lua_lessthan(ScriptState*, int, int);
void luaL_checkstack(ScriptState*, int, const char*);
void set2(ScriptState*, int, int);
int sort_comp(ScriptState*, int, int);
void auxsort(ScriptState*, int, int);

#ifdef RANGE_LtabSort
#pragma dont_inline on
int sort_comp(ScriptState* L, int a, int b) {
    if (lua_type(L, 2) != 0) {
        int res;
        lua_pushvalue(L, 2);
        lua_pushvalue(L, a - 1);
        lua_pushvalue(L, b - 2);
        lua_call(L, 2, 1);
        res = lua_toboolean(L, -1);
        lua_pop(L, 1);
        return res;
    } else
        return lua_lessthan(L, a, b);
}

void auxsort(ScriptState* L, int l, int u) {
    while (l < u) {
        int i, j;
        lua_rawgeti(L, 1, l);
        lua_rawgeti(L, 1, u);
        if (sort_comp(L, -1, -2))
            set2(L, l, u);
        else
            lua_pop(L, 2);
        if (u - l == 1) break;
        i = (l + u) / 2;
        lua_rawgeti(L, 1, i);
        lua_rawgeti(L, 1, l);
        if (sort_comp(L, -2, -1))
            set2(L, i, l);
        else {
            lua_pop(L, 1);
            lua_rawgeti(L, 1, u);
            if (sort_comp(L, -1, -2))
                set2(L, i, u);
            else
                lua_pop(L, 2);
        }
        if (u - l == 2) break;
        lua_rawgeti(L, 1, i);
        lua_pushvalue(L, -1);
        lua_rawgeti(L, 1, u - 1);
        set2(L, i, u - 1);
        i = l;
        j = u - 1;
        for (;;) {
            while (lua_rawgeti(L, 1, ++i), sort_comp(L, -1, -2)) {
                if (i > u) luaL_error(L, ltabStrings + 0x6F);
                lua_pop(L, 1);
            }
            while (lua_rawgeti(L, 1, --j), sort_comp(L, -3, -1)) {
                if (j < l) luaL_error(L, ltabStrings + 0x6F);
                lua_pop(L, 1);
            }
            if (j < i) {
                lua_pop(L, 3);
                break;
            }
            set2(L, i, j);
        }
        lua_rawgeti(L, 1, u - 1);
        lua_rawgeti(L, 1, i);
        set2(L, u - 1, i);
        if (i - l < u - i) {
            j = l; i = i - 1; l = i + 2;
        } else {
            j = i + 1; i = u; u = j - 2;
        }
        auxsort(L, j, i);
    }
}

int sort(ScriptState* L) {
    int n;
    luaL_checktype(L, 1, LUA_TTABLE);
    n = (int)lua_objlen(L, 1);
    luaL_checkstack(L, 40, ltabStrings + 0x6E);
    if (lua_type(L, 2) > 0)
        luaL_checktype(L, 2, LUA_TFUNCTION);
    lua_settop(L, 2);
    auxsort(L, 1, n);
    return 0;
}
#endif
}
