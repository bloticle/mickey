#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;
typedef int ptrdiff_t;
#define LUAL_BUFFERSIZE 1024

struct luaL_Buffer {
    char* p;
    int lvl;
    ScriptState* L;
    char buffer[LUAL_BUFFERSIZE];
};

extern "C" {
extern const char lstrStrings[];

int lua_gettop(ScriptState*);
void lua_pushinteger(ScriptState*, int);
void lua_pushlstring(ScriptState*, const char*, size_t);
const char* luaL_checklstring(ScriptState*, int, size_t*);
int luaL_checkinteger(ScriptState*, int);
int luaL_optinteger(ScriptState*, int, int);
void luaL_buffinit(ScriptState*, luaL_Buffer*);
char* luaL_prepbuffer(luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);
void luaL_pushresult(luaL_Buffer*);
void luaL_checkstack(ScriptState*, int, const char*);
int luaL_error(ScriptState*, const char*, ...);
int luaL_argerror(ScriptState*, int, const char*);
ptrdiff_t posrelat(ptrdiff_t, size_t);

#define luaL_addchar(B, c) \
    ((void)((B)->p < ((B)->buffer + LUAL_BUFFERSIZE) || luaL_prepbuffer(B)), \
     (*(B)->p++ = (char)(c)))
#define luaL_argcheck(L, cond, numarg, extramsg) \
    ((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))
#define uchar(c) ((unsigned char)(c))

#ifdef RANGE_LstrStart
#pragma dont_inline on
int str_len(ScriptState* L) {
    size_t l;
    luaL_checklstring(L, 1, &l);
    lua_pushinteger(L, l);
    return 1;
}

ptrdiff_t posrelat(ptrdiff_t pos, size_t len) {
    if (pos < 0) pos += (ptrdiff_t)len + 1;
    return (pos >= 0) ? pos : 0;
}

int str_sub(ScriptState* L) {
    size_t l;
    const char* s = luaL_checklstring(L, 1, &l);
    ptrdiff_t start = posrelat(luaL_checkinteger(L, 2), l);
    ptrdiff_t end = posrelat(luaL_optinteger(L, 3, -1), l);
    if (start < 1) start = 1;
    if (end > (ptrdiff_t)l) end = (ptrdiff_t)l;
    if (start <= end)
        lua_pushlstring(L, s + start - 1, end - start + 1);
    else
        lua_pushlstring(L, lstrStrings + 0, 0);
    return 1;
}

int str_reverse(ScriptState* L) {
    size_t l;
    luaL_Buffer b;
    const char* s = luaL_checklstring(L, 1, &l);
    luaL_buffinit(L, &b);
    while (l--) luaL_addchar(&b, s[l]);
    luaL_pushresult(&b);
    return 1;
}
#endif

#ifdef RANGE_LstrMid
#pragma dont_inline on
int str_rep(ScriptState* L) {
    size_t l;
    luaL_Buffer b;
    const char* s = luaL_checklstring(L, 1, &l);
    int n = luaL_checkinteger(L, 2);
    luaL_buffinit(L, &b);
    while (n-- > 0)
        luaL_addlstring(&b, s, l);
    luaL_pushresult(&b);
    return 1;
}

int str_byte(ScriptState* L) {
    size_t l;
    const char* s = luaL_checklstring(L, 1, &l);
    ptrdiff_t posi = posrelat(luaL_optinteger(L, 2, 1), l);
    ptrdiff_t pose = posrelat(luaL_optinteger(L, 3, posi), l);
    int n, i;
    if (posi <= 0) posi = 1;
    if ((size_t)pose > l) pose = l;
    if (posi > pose) return 0;
    n = (int)(pose - posi + 1);
    if (posi + n <= pose)
        luaL_error(L, lstrStrings + 1);
    luaL_checkstack(L, n, lstrStrings + 1);
    for (i = 0; i < n; i++)
        lua_pushinteger(L, uchar(s[posi + i - 1]));
    return n;
}

int str_char(ScriptState* L) {
    int n = lua_gettop(L);
    int i;
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    for (i = 1; i <= n; i++) {
        int c = luaL_checkinteger(L, i);
        luaL_argcheck(L, uchar(c) == c, i, lstrStrings + 0x17);
        luaL_addchar(&b, uchar(c));
    }
    luaL_pushresult(&b);
    return 1;
}

int writer(ScriptState* L, const void* b, size_t size, void* B) {
    (void)L;
    luaL_addlstring((luaL_Buffer*)B, (const char*)b, size);
    return 0;
}
#endif

#define LUA_TFUNCTION 6
#define CAP_UNFINISHED -1
#define LUA_MAXCAPTURES 32

struct MatchState {
    const char* src_init;
    const char* src_end;
    ScriptState* L;
    int level;
    struct {
        const char* init;
        ptrdiff_t len;
    } capture[LUA_MAXCAPTURES];
};

int lua_isnumber(ScriptState*, int);
int lua_isstring(ScriptState*, int);
int lua_tointeger(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, size_t*);
void lua_settop(ScriptState*, int);
int lua_dump(ScriptState*, int (*)(ScriptState*, const void*, size_t, void*), void*, int, signed char);
void luaL_checktype(ScriptState*, int, int);
int writer(ScriptState*, const void*, size_t, void*);

#ifdef RANGE_LstrDump
#pragma dont_inline on
int str_dump(ScriptState* L) {
    luaL_Buffer b;
    int arg;
    const char* mode = lstrStrings + 0x25;
    int strip = 0;
    luaL_checktype(L, 1, LUA_TFUNCTION);
    arg = 2;
    if (lua_isnumber(L, 2)) {
        strip = lua_tointeger(L, 2);
        arg = 3;
    }
    if (lua_isstring(L, arg)) {
        mode = lua_tolstring(L, arg, 0);
    }
    lua_settop(L, 1);
    luaL_buffinit(L, &b);
    if (lua_dump(L, writer, &b, strip, mode[0]) != 0)
        luaL_error(L, lstrStrings + 0x27);
    luaL_pushresult(&b);
    return 1;
}
#endif

#ifdef RANGE_LstrPatStart
#pragma dont_inline on
int check_capture(MatchState* ms, int l) {
    l -= '1';
    if (l < 0 || l >= ms->level || ms->capture[l].len == CAP_UNFINISHED)
        return luaL_error(ms->L, lstrStrings + 0x45);
    return l;
}

int capture_to_close(MatchState* ms) {
    int level = ms->level;
    for (level--; level >= 0; level--)
        if (ms->capture[level].len == CAP_UNFINISHED) return level;
    return luaL_error(ms->L, lstrStrings + 0x5B);
}

const char* classend(MatchState* ms, const char* p) {
    switch (*p++) {
    case '%': {
        if (*p == '\0')
            luaL_error(ms->L, lstrStrings + 0x73);
        return p + 1;
    }
    case '[': {
        if (*p == '^') p++;
        do {
            if (*p == '\0')
                luaL_error(ms->L, lstrStrings + 0x96);
            if (*(p++) == '%' && *p != '\0')
                p++;
        } while (*p != ']');
        return p + 1;
    }
    default: {
        return p;
    }
    }
}
#endif
}
