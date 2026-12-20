#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(ap))
#define va_end(ap) ((void)0)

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

struct luaL_Reg {
    const char* name;
    ScriptFunction func;
};

#define LUAL_BUFFERSIZE 1024
struct luaL_Buffer {
    char* p;
    int lvl;
    ScriptState* L;
    char buffer[LUAL_BUFFERSIZE];
};

#define LUA_TNONE -1
#define LUA_TNIL 0
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_REGISTRYINDEX -10000
#define LUA_GLOBALSINDEX -10002
#define LUA_NOREF (-2)
#define LUA_REFNIL (-1)
#define FREELIST_REF 0
#define BUFF_LIMIT 10

extern "C" {
extern const char lauxStrings[];
extern const double zeroVal;
int strcmp(const char*, const char*);
size_t strlen(const char*);
const char* strstr(const char*, const char*);
const char* strchr(const char*, int);
void* memcpy(void*, const void*, size_t);

int lua_getstack(ScriptState*, int, lua_Debug*);
int lua_getinfo(ScriptState*, const char*, lua_Debug*);
int lua_gettop(ScriptState*);
int lua_type(ScriptState*, int);
const char* lua_typename(ScriptState*, int);
void lua_pushlstring(ScriptState*, const char*, size_t);
void lua_pushstring(ScriptState*, const char*);
const char* lua_pushfstring(ScriptState*, const char*, ...);
const char* lua_pushvfstring(ScriptState*, const char*, va_list);
void lua_pushcclosure(ScriptState*, ScriptFunction, int);
void lua_pushinteger(ScriptState*, int);
void lua_concat(ScriptState*, int);
int lua_error(ScriptState*);
void lua_getfield(ScriptState*, int, const char*);
void lua_setfield(ScriptState*, int, const char*);
void lua_rawget(ScriptState*, int);
void lua_rawgeti(ScriptState*, int, int);
void lua_rawseti(ScriptState*, int, int);
void lua_settable(ScriptState*, int);
void lua_createtable(ScriptState*, int, int);
void lua_pushvalue(ScriptState*, int);
void lua_remove(ScriptState*, int);
void lua_insert(ScriptState*, int);
void lua_call(ScriptState*, int, int);
void* lua_touserdata(ScriptState*, int);
int lua_getmetatable(ScriptState*, int);
int lua_rawequal(ScriptState*, int, int);
void lua_settop(ScriptState*, int);
int lua_checkstack(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, size_t*);
size_t lua_objlen(ScriptState*, int);
double lua_tonumber(ScriptState*, int);
int lua_tointeger(ScriptState*, int);
int lua_isnumber(ScriptState*, int);

int luaL_error(ScriptState*, const char*, ...);
int luaL_argerror(ScriptState*, int, const char*);
int luaL_typerror(ScriptState*, int, const char*);
const char* luaL_checklstring(ScriptState*, int, size_t*);
const char* luaL_optlstring(ScriptState*, int, const char*, size_t*);
double luaL_checknumber(ScriptState*, int);
int luaL_checkinteger(ScriptState*, int);
int luaL_getmetafield(ScriptState*, int, const char*);
const char* luaL_findtable(ScriptState*, int, const char*, int);
void luaI_openlib(ScriptState*, const char*, const luaL_Reg*, int);
void luaL_buffinit(ScriptState*, luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);
void luaL_addstring(luaL_Buffer*, const char*);
void luaL_pushresult(luaL_Buffer*);

#ifdef RANGE_LauxCore
#pragma dont_inline on
int luaL_argerror(ScriptState* L, int narg, const char* extramsg) {
    lua_Debug ar;
    if (!lua_getstack(L, 0, &ar))
        return luaL_error(L, lauxStrings + 0x00, narg, extramsg);
    lua_getinfo(L, lauxStrings + 0x16, &ar);
    if (strcmp(ar.namewhat, lauxStrings + 0x18) == 0) {
        narg--;
        if (narg == 0)
            return luaL_error(L, lauxStrings + 0x1F, ar.name, extramsg);
    }
    if (ar.name == 0)
        ar.name = lauxStrings + 0x3D;
    return luaL_error(L, lauxStrings + 0x3F, narg, ar.name, extramsg);
}

int luaL_typerror(ScriptState* L, int narg, const char* tname) {
    const char* msg = lua_pushfstring(L, lauxStrings + 0x5D,
                                      tname, lua_typename(L, lua_type(L, narg)));
    return luaL_argerror(L, narg, msg);
}

static void tag_error(ScriptState* L, int narg, int tag) {
    luaL_typerror(L, narg, lua_typename(L, tag));
}

void luaL_where(ScriptState* L, int level) {
    lua_Debug ar;
    if (lua_getstack(L, level, &ar)) {
        lua_getinfo(L, lauxStrings + 0x71, &ar);
        if (ar.currentline > 0) {
            lua_pushfstring(L, lauxStrings + 0x74, ar.short_src, ar.currentline);
            return;
        }
    }
    lua_pushlstring(L, lauxStrings + 0x7C, 0);
}

int luaL_error(ScriptState* L, const char* fmt, ...) {
    va_list argp;
    va_start(argp, fmt);
    luaL_where(L, 1);
    lua_pushvfstring(L, fmt, argp);
    va_end(argp);
    lua_concat(L, 2);
    return lua_error(L);
}

int luaL_checkoption(ScriptState* L, int narg, const char* def, const char* const lst[]) {
    const char* name = (def) ? luaL_optlstring(L, narg, def, 0) : luaL_checklstring(L, narg, 0);
    int i;
    for (i = 0; lst[i]; i++)
        if (strcmp(lst[i], name) == 0)
            return i;
    return luaL_argerror(L, narg, lua_pushfstring(L, lauxStrings + 0x7D, name));
}

int luaL_newmetatable(ScriptState* L, const char* tname) {
    lua_getfield(L, LUA_REGISTRYINDEX, tname);
    if (lua_type(L, -1) != LUA_TNIL)
        return 0;
    lua_settop(L, -2);
    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -1);
    lua_setfield(L, LUA_REGISTRYINDEX, tname);
    return 1;
}

void* luaL_checkudata(ScriptState* L, int ud, const char* tname) {
    void* p = lua_touserdata(L, ud);
    if (p != 0) {
        if (lua_getmetatable(L, ud)) {
            lua_getfield(L, LUA_REGISTRYINDEX, tname);
            if (lua_rawequal(L, -1, -2)) {
                lua_settop(L, -3);
                return p;
            }
        }
    }
    luaL_typerror(L, ud, tname);
    return 0;
}

void luaL_checkstack(ScriptState* L, int space, const char* mes) {
    if (!lua_checkstack(L, space))
        luaL_error(L, lauxStrings + 0x91, mes);
}

void luaL_checktype(ScriptState* L, int narg, int t) {
    if (lua_type(L, narg) != t)
        tag_error(L, narg, t);
}

void luaL_checkany(ScriptState* L, int narg) {
    if (lua_type(L, narg) == LUA_TNONE)
        luaL_argerror(L, narg, lauxStrings + 0xA5);
}

const char* luaL_checklstring(ScriptState* L, int narg, size_t* len) {
    const char* s = lua_tolstring(L, narg, len);
    if (!s) tag_error(L, narg, LUA_TSTRING);
    return s;
}

const char* luaL_optlstring(ScriptState* L, int narg, const char* def, size_t* len) {
    if (lua_type(L, narg) <= 0) {
        if (len) *len = (def ? strlen(def) : 0);
        return def;
    }
    else return luaL_checklstring(L, narg, len);
}

double luaL_checknumber(ScriptState* L, int narg) {
    double d = lua_tonumber(L, narg);
    if (zeroVal == d && !lua_isnumber(L, narg))
        tag_error(L, narg, LUA_TNUMBER);
    return d;
}

double luaL_optnumber(ScriptState* L, int narg, double def) {
    return (lua_type(L, narg) <= 0) ? def : luaL_checknumber(L, narg);
}

int luaL_checkinteger(ScriptState* L, int narg) {
    int d = lua_tointeger(L, narg);
    if (d == 0 && !lua_isnumber(L, narg))
        tag_error(L, narg, LUA_TNUMBER);
    return d;
}

int luaL_optinteger(ScriptState* L, int narg, int def) {
    return (lua_type(L, narg) <= 0) ? def : luaL_checkinteger(L, narg);
}
#endif

#ifdef RANGE_LauxLibs
#pragma dont_inline on
int luaL_getmetafield(ScriptState* L, int obj, const char* event) {
    if (!lua_getmetatable(L, obj))
        return 0;
    lua_pushstring(L, event);
    lua_rawget(L, -2);
    if (lua_type(L, -1) == LUA_TNIL) {
        lua_settop(L, -3);
        return 0;
    } else {
        lua_remove(L, -2);
        return 1;
    }
}

int luaL_callmeta(ScriptState* L, int obj, const char* event) {
    obj = (obj > 0 || obj <= LUA_REGISTRYINDEX) ? obj : (lua_gettop(L) + obj + 1);
    if (!luaL_getmetafield(L, obj, event))
        return 0;
    lua_pushvalue(L, obj);
    lua_call(L, 1, 1);
    return 1;
}

void luaL_register(ScriptState* L, const char* libname, const luaL_Reg* l) {
    luaI_openlib(L, libname, l, 0);
}

static int libsize(const luaL_Reg* l) {
    int size = 0;
    for (; l->name; l++) size++;
    return size;
}

void luaI_openlib(ScriptState* L, const char* libname, const luaL_Reg* l, int nup) {
    if (libname) {
        int size = libsize(l);
        luaL_findtable(L, LUA_REGISTRYINDEX, lauxStrings + 0xB4, 1);
        lua_getfield(L, -1, libname);
        if (lua_type(L, -1) != LUA_TTABLE) {
            lua_settop(L, -2);
            if (luaL_findtable(L, LUA_GLOBALSINDEX, libname, size) != 0)
                luaL_error(L, lauxStrings + 0xBC, libname);
            lua_pushvalue(L, -1);
            lua_setfield(L, -3, libname);
        }
        lua_remove(L, -2);
        lua_insert(L, -(nup + 1));
    }
    for (; l->name; l++) {
        int i;
        for (i = 0; i < nup; i++)
            lua_pushvalue(L, -nup);
        lua_pushcclosure(L, l->func, nup);
        lua_setfield(L, -(nup + 2), l->name);
    }
    lua_settop(L, -(nup) - 1);
}

const char* luaL_gsub(ScriptState* L, const char* s, const char* p, const char* r) {
    const char* wild;
    size_t l = strlen(p);
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    while ((wild = strstr(s, p)) != 0) {
        luaL_addlstring(&b, s, wild - s);
        luaL_addstring(&b, r);
        s = wild + l;
    }
    luaL_addstring(&b, s);
    luaL_pushresult(&b);
    return lua_tolstring(L, -1, 0);
}

const char* luaL_findtable(ScriptState* L, int idx, const char* fname, int szhint) {
    const char* e;
    lua_pushvalue(L, idx);
    do {
        e = strchr(fname, '.');
        if (e == 0) e = fname + strlen(fname);
        lua_pushlstring(L, fname, e - fname);
        lua_rawget(L, -2);
        if (lua_type(L, -1) == LUA_TNIL) {
            lua_settop(L, -2);
            lua_createtable(L, 0, (*e == '.' ? 1 : szhint));
            lua_pushlstring(L, fname, e - fname);
            lua_pushvalue(L, -2);
            lua_settable(L, -4);
        } else if (lua_type(L, -1) != LUA_TTABLE) {
            lua_settop(L, -3);
            return fname;
        }
        lua_remove(L, -2);
        fname = e + 1;
    } while (*e == '.');
    return 0;
}

static int emptybuffer(luaL_Buffer* B) {
    size_t l = B->p - B->buffer;
    if (l == 0) return 0;
    else {
        lua_pushlstring(B->L, B->buffer, l);
        B->p = B->buffer;
        B->lvl++;
        return 1;
    }
}

static void adjuststack(luaL_Buffer* B) {
    if (B->lvl > 1) {
        ScriptState* L = B->L;
        int toget = 1;
        size_t toplen = lua_objlen(L, -1);
        do {
            size_t l = lua_objlen(L, -(toget + 1));
            if (B->lvl - toget + 1 >= BUFF_LIMIT || toplen > l) {
                toplen += l;
                toget++;
            } else break;
        } while (toget < B->lvl);
        lua_concat(L, toget);
        B->lvl = B->lvl - toget + 1;
    }
}

char* luaL_prepbuffer(luaL_Buffer* B) {
    if (emptybuffer(B))
        adjuststack(B);
    return B->buffer;
}

void luaL_addlstring(luaL_Buffer* B, const char* s, size_t l) {
    while (l--) {
        if (B->p >= &B->buffer[LUAL_BUFFERSIZE])
            luaL_prepbuffer(B);
        *B->p++ = *s++;
    }
}

void luaL_addstring(luaL_Buffer* B, const char* s) {
    luaL_addlstring(B, s, strlen(s));
}

void luaL_pushresult(luaL_Buffer* B) {
    emptybuffer(B);
    lua_concat(B->L, B->lvl);
    B->lvl = 1;
}

void luaL_addvalue(luaL_Buffer* B) {
    ScriptState* L = B->L;
    size_t vl;
    const char* s = lua_tolstring(L, -1, &vl);
    if (vl <= (size_t)(LUAL_BUFFERSIZE - (B->p - B->buffer))) {
        memcpy(B->p, s, vl);
        B->p += vl;
        lua_settop(L, -2);
    } else {
        if (emptybuffer(B))
            lua_insert(L, -2);
        B->lvl++;
        adjuststack(B);
    }
}

void luaL_buffinit(ScriptState* L, luaL_Buffer* B) {
    B->L = L;
    B->p = B->buffer;
    B->lvl = 0;
}
#endif

#ifdef RANGE_LauxRef
#pragma dont_inline on
int luaL_ref(ScriptState* L, int t) {
    int ref;
    t = (t > 0 || t <= LUA_REGISTRYINDEX) ? t : (lua_gettop(L) + t + 1);
    if (lua_type(L, -1) == LUA_TNIL) {
        lua_settop(L, -2);
        return LUA_REFNIL;
    }
    lua_rawgeti(L, t, FREELIST_REF);
    ref = lua_tointeger(L, -1);
    lua_settop(L, -2);
    if (ref != 0) {
        lua_rawgeti(L, t, ref);
        lua_rawseti(L, t, FREELIST_REF);
    } else {
        ref = (int)lua_objlen(L, t);
        ref++;
    }
    lua_rawseti(L, t, ref);
    return ref;
}

void luaL_unref(ScriptState* L, int t, int ref) {
    if (ref >= 0) {
        t = (t > 0 || t <= LUA_REGISTRYINDEX) ? t : (lua_gettop(L) + t + 1);
        lua_rawgeti(L, t, FREELIST_REF);
        lua_rawseti(L, t, ref);
        lua_pushinteger(L, ref);
        lua_rawseti(L, t, FREELIST_REF);
    }
}
#endif

typedef const char* (*lua_Reader)(ScriptState*, void*, size_t*);
struct LoadS {
    const char* s;
    size_t size;
};
int lua_load(ScriptState*, lua_Reader, void*, const char*);
const char* getS(ScriptState*, void*, size_t*);
int luaL_loadbuffer(ScriptState*, const char*, size_t, const char*);

#ifdef RANGE_LauxLoadBuf
#pragma dont_inline on
const char* getS(ScriptState* L, void* ud, size_t* size) {
    LoadS* ls = (LoadS*)ud;
    (void)L;
    if (ls->size == 0) return 0;
    *size = ls->size;
    ls->size = 0;
    return ls->s;
}

int luaL_loadbuffer(ScriptState* L, const char* buff, size_t size, const char* name) {
    LoadS ls;
    ls.s = buff;
    ls.size = size;
    return lua_load(L, getS, &ls, name);
}

int luaL_loadstring(ScriptState* L, const char* s) {
    return luaL_loadbuffer(L, s, strlen(s), s);
}
#endif
}
