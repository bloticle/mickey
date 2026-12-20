#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;
typedef void* (*lua_Alloc)(void* ud, void* ptr, size_t osize, size_t nsize,
                           const char* file, int line);

struct LuaGlobals {
    char fields[0x0C];
    lua_Alloc frealloc;
    void* ud;
    char fields1[0x44 - 0x14];
    unsigned int totalbytes;
};

struct ScriptState {
    char fields[0x10];
    LuaGlobals* l_G;
};

#define MINSIZEARRAY 4
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)
#define LUA_ERRMEM 4

extern "C" {
extern const char lmemStrings[];
void luaG_runerror(ScriptState*, const char*, ...);
void luaD_throw(ScriptState*, int);
void* luaM_realloc_(ScriptState*, void*, size_t, size_t);
void* luaM_toobig(ScriptState*);

#ifdef RANGE_Lmem
#pragma dont_inline on
void* luaM_growaux_(ScriptState* L, void* block, int* size, size_t size_elems,
                    int limit, const char* limit_errormsg) {
    void* newblock;
    int newsize;
    if (*size >= limit / 2) {
        if (*size >= limit)
            luaG_runerror(L, limit_errormsg);
        newsize = limit;
    } else {
        newsize = (*size) * 2;
        if (newsize < MINSIZEARRAY)
            newsize = MINSIZEARRAY;
    }
    newblock = (newsize + 1 <= MAX_SIZET / size_elems)
        ? luaM_realloc_(L, block, (size_t)(*size) * size_elems, (size_t)newsize * size_elems)
        : luaM_toobig(L);
    *size = newsize;
    return newblock;
}

void* luaM_toobig(ScriptState* L) {
    luaG_runerror(L, lmemStrings);
    return 0;
}

void* luaM_realloc_(ScriptState* L, void* block, size_t osize, size_t nsize) {
    LuaGlobals* g = L->l_G;
    block = (*g->frealloc)(g->ud, block, osize, nsize, lmemStrings + 0x27, 0);
    if (block == 0 && nsize > 0)
        luaD_throw(L, LUA_ERRMEM);
    g->totalbytes = (g->totalbytes - osize) + nsize;
    return block;
}
#endif
}
