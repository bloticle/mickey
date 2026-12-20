// Draft Lua 5.1 loadlib.c for Disney Epic Mickey (Wii)
// Target range: 0x406F78..0x408170 (4,600 bytes)

typedef unsigned int size_t;
typedef struct lua_State lua_State;
typedef int (*lua_CFunction)(lua_State *L);
typedef struct luaL_Reg {
    const char *name;
    lua_CFunction func;
} luaL_Reg;
typedef struct lua_Debug {
    int event;
    const char *name;
    const char *namewhat;
    const char *what;
    const char *source;
    int currentline;
    int nups;
    int linedefined;
    int lastlinedefined;
    char short_src[60];
    int i_ci;
} lua_Debug;
typedef struct FILE FILE;

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX  (-10001)
#define LUA_GLOBALSINDEX  (-10002)

#define LUA_TNIL      0
#define LUA_TTABLE    5
#define LUA_TFUNCTION 6

#define LUA_LOADLIBNAME "package"
#define LIBPREFIX       "LOADLIB: "
#define POF             "luaopen_"
#define LIB_FAIL        "open"
#define ERRLIB          1
#define ERRFUNC         2

#define LUA_DIRSEP      "/"
#define LUA_PATHSEP     ";"
#define LUA_PATH_MARK   "?"
#define LUA_EXECDIR     "!"
#define LUA_IGMARK      "-"
#define LUA_PATH_DEFAULT \
    "./?.lua;!/share/lua/5.1/?.lua;!/share/lua/5.1/?/init.lua;!/lib/lua/5.1/?.lua;!/lib/lua/5.1/?/init.lua"
#define LUA_CPATH_DEFAULT \
    "./?.so;!/lib/lua/5.1/?.so;!/lib/lua/5.1/loadall.so"
#define LUA_PATH        "LUA_PATH"
#define LUA_CPATH       "LUA_CPATH"

#define DLMSG "dynamic libraries not enabled; check your Lua installation"

#define setprogdir(L) ((void)0)

FILE *fopen(const char *filename, const char *mode);
int fclose(FILE *stream);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
size_t strlen(const char *s);

int lua_gettop(lua_State *L);
void lua_settop(lua_State *L, int idx);
void lua_remove(lua_State *L, int idx);
void lua_insert(lua_State *L, int idx);
void lua_replace(lua_State *L, int idx);
void lua_pushvalue(lua_State *L, int idx);
int lua_type(lua_State *L, int idx);
int lua_iscfunction(lua_State *L, int idx);
int lua_isstring(lua_State *L, int idx);
int lua_toboolean(lua_State *L, int idx);
const char *lua_tolstring(lua_State *L, int idx, size_t *len);
void *lua_touserdata(lua_State *L, int idx);
void lua_pushnil(lua_State *L);
void lua_pushlstring(lua_State *L, const char *s, size_t l);
void lua_pushstring(lua_State *L, const char *s);
const char *lua_pushfstring(lua_State *L, const char *fmt, ...);
void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);
void lua_pushboolean(lua_State *L, int b);
void lua_pushlightuserdata(lua_State *L, void *p);
void lua_gettable(lua_State *L, int idx);
void lua_getfield(lua_State *L, int idx, const char *k);
void lua_rawgeti(lua_State *L, int idx, int n);
void lua_createtable(lua_State *L, int narr, int nrec);
int lua_getmetatable(lua_State *L, int objindex);
void lua_settable(lua_State *L, int idx);
void lua_setfield(lua_State *L, int idx, const char *k);
void lua_rawseti(lua_State *L, int idx, int n);
int lua_setmetatable(lua_State *L, int objindex);
int lua_setfenv(lua_State *L, int idx);
void lua_call(lua_State *L, int nargs, int nresults);
void lua_concat(lua_State *L, int n);
void *lua_newuserdata(lua_State *L, size_t sz);

int luaL_error(lua_State *L, const char *fmt, ...);
int luaL_newmetatable(lua_State *L, const char *tname);
void *luaL_checkudata(lua_State *L, int ud, const char *tname);
void luaL_checktype(lua_State *L, int narg, int t);
const char *luaL_checklstring(lua_State *L, int numArg, size_t *l);
void luaL_register(lua_State *L, const char *libname, const luaL_Reg *l);
const char *luaL_gsub(lua_State *L, const char *s, const char *p, const char *r);
const char *luaL_findtable(lua_State *L, int idx, const char *fname, int szhint);
int luaL_loadfile(lua_State *L, const char *filename);

int lua_getstack(lua_State *L, int level, lua_Debug *ar);
int lua_getinfo(lua_State *L, const char *what, lua_Debug *ar);

#define lua_pop(L,n)            lua_settop(L, -(n)-1)
#define lua_pushcfunction(L,f)  lua_pushcclosure(L, (f), 0)
#define lua_pushliteral(L, s)   lua_pushlstring(L, "" s, (sizeof(s)/sizeof(char))-1)
#define lua_tostring(L,i)       lua_tolstring(L, (i), 0)
#define lua_isnil(L,n)          (lua_type(L, (n)) == LUA_TNIL)
#define lua_istable(L,n)        (lua_type(L, (n)) == LUA_TTABLE)
#define lua_isfunction(L,n)     (lua_type(L, (n)) == LUA_TFUNCTION)
#define lua_newtable(L)         lua_createtable(L, 0, 0)
#define lua_setglobal(L,s)      lua_setfield(L, LUA_GLOBALSINDEX, (s))
#define luaL_checkstring(L,n)   (luaL_checklstring(L, (n), 0))
#define luaL_getmetatable(L,n)  (lua_getfield(L, LUA_REGISTRYINDEX, (n)))

static void ll_unloadlib(void *lib) {
    (void)lib;
}

static void *ll_load(lua_State *L, const char *path) {
    (void)path;
    lua_pushliteral(L, DLMSG);
    return 0;
}

static lua_CFunction ll_sym(lua_State *L, void *lib, const char *sym) {
    (void)lib;
    (void)sym;
    lua_pushliteral(L, DLMSG);
    return 0;
}

static void **ll_register(lua_State *L, const char *path) {
    void **plib;
    lua_pushfstring(L, "%s%s", LIBPREFIX, path);
    lua_gettable(L, LUA_REGISTRYINDEX);
    if (!lua_isnil(L, -1))
        plib = (void **)lua_touserdata(L, -1);
    else {
        lua_pop(L, 1);
        plib = (void **)lua_newuserdata(L, sizeof(const void *));
        *plib = 0;
        luaL_getmetatable(L, "_LOADLIB");
        lua_setmetatable(L, -2);
        lua_pushfstring(L, "%s%s", LIBPREFIX, path);
        lua_pushvalue(L, -2);
        lua_settable(L, LUA_REGISTRYINDEX);
    }
    return plib;
}

int gctm(lua_State *L) {
    void **lib = (void **)luaL_checkudata(L, 1, "_LOADLIB");
    if (*lib) ll_unloadlib(*lib);
    *lib = 0;
    return 0;
}

static int ll_loadfunc(lua_State *L, const char *path, const char *sym) {
    void **reg = ll_register(L, path);
    if (*reg == 0) *reg = ll_load(L, path);
    if (*reg == 0) return ERRLIB;
    else {
        lua_CFunction f = ll_sym(L, *reg, sym);
        if (f == 0) return ERRFUNC;
        lua_pushcfunction(L, f);
        return 0;
    }
}

int ll_loadlib(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    const char *init = luaL_checkstring(L, 2);
    int stat = ll_loadfunc(L, path, init);
    if (stat == 0)
        return 1;
    else {
        lua_pushnil(L);
        lua_insert(L, -2);
        lua_pushstring(L, (stat == ERRLIB) ? "absent" : "init");
        return 3;
    }
}

static int readable(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == 0) return 0;
    fclose(f);
    return 1;
}

static const char *pushnexttemplate(lua_State *L, const char *path) {
    const char *l;
    while (*path == *LUA_PATHSEP) path++;
    if (*path == '\0') return 0;
    l = strchr(path, *LUA_PATHSEP);
    if (l == 0) l = path + strlen(path);
    lua_pushlstring(L, path, l - path);
    return l;
}

static const char *findfile(lua_State *L, const char *name, const char *pname) {
    const char *path;
    name = luaL_gsub(L, name, ".", LUA_DIRSEP);
    lua_getfield(L, LUA_ENVIRONINDEX, pname);
    path = lua_tostring(L, -1);
    if (path == 0)
        luaL_error(L, "'package.%s' must be a string", pname);
    lua_pushliteral(L, "");
    while ((path = pushnexttemplate(L, path)) != 0) {
        const char *filename;
        filename = luaL_gsub(L, lua_tostring(L, -1), LUA_PATH_MARK, name);
        lua_remove(L, -2);
        if (readable(filename))
            return filename;
        lua_pushfstring(L, "\n\tno file '%s'", filename);
        lua_remove(L, -2);
        lua_concat(L, 2);
    }
    return 0;
}

static void loaderror(lua_State *L, const char *filename) {
    luaL_error(L, "error loading module '%s' from file '%s':\n\t%s",
               lua_tostring(L, 1), filename, lua_tostring(L, -1));
}

int loader_Lua(lua_State *L) {
    const char *filename;
    const char *name = luaL_checkstring(L, 1);
    filename = findfile(L, name, "path");
    if (filename == 0) return 1;
    if (luaL_loadfile(L, filename) != 0)
        loaderror(L, filename);
    return 1;
}

static const char *mkfuncname(lua_State *L, const char *modname) {
    const char *funcname;
    const char *mark = strchr(modname, *LUA_IGMARK);
    if (mark) modname = mark + 1;
    funcname = luaL_gsub(L, modname, ".", "_");
    funcname = lua_pushfstring(L, POF"%s", funcname);
    lua_remove(L, -2);
    return funcname;
}

int loader_C(lua_State *L) {
    const char *funcname;
    const char *name = luaL_checkstring(L, 1);
    const char *filename = findfile(L, name, "cpath");
    if (filename == 0) return 1;
    funcname = mkfuncname(L, name);
    if (ll_loadfunc(L, filename, funcname) != 0)
        loaderror(L, filename);
    return 1;
}

int loader_Croot(lua_State *L) {
    const char *funcname;
    const char *filename;
    const char *name = luaL_checkstring(L, 1);
    const char *p = strchr(name, '.');
    int stat;
    if (p == 0) return 0;
    lua_pushlstring(L, name, p - name);
    filename = findfile(L, lua_tostring(L, -1), "cpath");
    if (filename == 0) return 1;
    funcname = mkfuncname(L, name);
    if ((stat = ll_loadfunc(L, filename, funcname)) != 0) {
        if (stat != ERRFUNC) loaderror(L, filename);
        lua_pushfstring(L, "\n\tno module '%s' in file '%s'", name, filename);
        return 1;
    }
    return 1;
}

int loader_preload(lua_State *L) {
    const char *name = luaL_checkstring(L, 1);
    lua_getfield(L, LUA_ENVIRONINDEX, "preload");
    if (!lua_istable(L, -1))
        luaL_error(L, "'package.preload' must be a table");
    lua_getfield(L, -1, name);
    if (lua_isnil(L, -1))
        lua_pushfstring(L, "\n\tno field package.preload['%s']", name);
    return 1;
}

static const int sentinel_ = 0;
#define sentinel ((void *)&sentinel_)

int ll_require(lua_State *L) {
    const char *name = luaL_checkstring(L, 1);
    int i;
    lua_settop(L, 1);
    lua_getfield(L, LUA_REGISTRYINDEX, "_LOADED");
    lua_getfield(L, 2, name);
    if (lua_toboolean(L, -1)) {
        if (lua_touserdata(L, -1) == sentinel)
            luaL_error(L, "loop or previous error loading module '%s'", name);
        return 1;
    }
    lua_getfield(L, LUA_ENVIRONINDEX, "loaders");
    if (!lua_istable(L, -1))
        luaL_error(L, "'package.loaders' must be a table");
    lua_pushliteral(L, "");
    for (i = 1; ; i++) {
        lua_rawgeti(L, -2, i);
        if (lua_isnil(L, -1))
            luaL_error(L, "module '%s' not found:%s",
                       name, lua_tostring(L, -2));
        lua_pushstring(L, name);
        lua_call(L, 1, 1);
        if (lua_isfunction(L, -1))
            break;
        else if (lua_isstring(L, -1))
            lua_concat(L, 2);
        else
            lua_pop(L, 1);
    }
    lua_pushlightuserdata(L, sentinel);
    lua_setfield(L, 2, name);
    lua_pushstring(L, name);
    lua_call(L, 1, 1);
    if (!lua_isnil(L, -1))
        lua_setfield(L, 2, name);
    lua_getfield(L, 2, name);
    if (lua_touserdata(L, -1) == sentinel) {
        lua_pushboolean(L, 1);
        lua_pushvalue(L, -1);
        lua_setfield(L, 2, name);
    }
    return 1;
}

static void setfenv(lua_State *L) {
    lua_Debug ar;
    if (lua_getstack(L, 1, &ar) == 0 ||
        lua_getinfo(L, "f", &ar) == 0 ||
        lua_iscfunction(L, -1))
        luaL_error(L, "'module' not called from a Lua function");
    lua_pushvalue(L, -2);
    lua_setfenv(L, -2);
    lua_pop(L, 1);
}

static void dooptions(lua_State *L, int n) {
    int i;
    for (i = 2; i <= n; i++) {
        lua_pushvalue(L, i);
        lua_pushvalue(L, -2);
        lua_call(L, 1, 0);
    }
}

static void modinit(lua_State *L, const char *modname) {
    const char *dot;
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "_M");
    lua_pushstring(L, modname);
    lua_setfield(L, -2, "_NAME");
    dot = strrchr(modname, '.');
    if (dot == 0) dot = modname;
    else dot++;
    lua_pushlstring(L, modname, dot - modname);
    lua_setfield(L, -2, "_PACKAGE");
}

int ll_module(lua_State *L) {
    const char *modname = luaL_checkstring(L, 1);
    int loaded = lua_gettop(L) + 1;
    lua_getfield(L, LUA_REGISTRYINDEX, "_LOADED");
    lua_getfield(L, loaded, modname);
    if (!lua_istable(L, -1)) {
        lua_pop(L, 1);
        if (luaL_findtable(L, LUA_GLOBALSINDEX, modname, 1) != 0)
            return luaL_error(L, "name conflict for module '%s'", modname);
        lua_pushvalue(L, -1);
        lua_setfield(L, loaded, modname);
    }
    lua_getfield(L, -1, "_NAME");
    if (!lua_isnil(L, -1))
        lua_pop(L, 1);
    else {
        lua_pop(L, 1);
        modinit(L, modname);
    }
    lua_pushvalue(L, -1);
    setfenv(L);
    dooptions(L, loaded - 1);
    return 0;
}

int ll_seeall(lua_State *L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    if (!lua_getmetatable(L, 1)) {
        lua_createtable(L, 0, 1);
        lua_pushvalue(L, -1);
        lua_setmetatable(L, 1);
    }
    lua_pushvalue(L, LUA_GLOBALSINDEX);
    lua_setfield(L, -2, "__index");
    return 0;
}

static void setpath(lua_State *L, const char *fieldname, const char *envname,
                    const char *def) {
    (void)envname;
    lua_pushstring(L, def);
    lua_setfield(L, -2, fieldname);
}

static const luaL_Reg pk_funcs[] = {
    {"loadlib", ll_loadlib},
    {"seeall", ll_seeall},
    {0, 0}
};

static const luaL_Reg ll_funcs[] = {
    {"module", ll_module},
    {"require", ll_require},
    {0, 0}
};

static const lua_CFunction loaders[] = {
    loader_preload,
    loader_Lua,
    loader_C,
    loader_Croot,
    0
};

int luaopen_package(lua_State *L) {
    int i;
    luaL_newmetatable(L, "_LOADLIB");
    lua_pushcfunction(L, gctm);
    lua_setfield(L, -2, "__gc");
    luaL_register(L, LUA_LOADLIBNAME, pk_funcs);
    lua_pushvalue(L, -1);
    lua_replace(L, LUA_ENVIRONINDEX);
    lua_createtable(L, 0, sizeof(loaders)/sizeof(loaders[0]) - 1);
    for (i = 0; loaders[i] != 0; i++) {
        lua_pushcfunction(L, loaders[i]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "loaders");
    setpath(L, "path", LUA_PATH, LUA_PATH_DEFAULT);
    setpath(L, "cpath", LUA_CPATH, LUA_CPATH_DEFAULT);
    lua_pushliteral(L, LUA_DIRSEP "\n" LUA_PATHSEP "\n" LUA_PATH_MARK "\n"
                       LUA_EXECDIR "\n" LUA_IGMARK);
    lua_setfield(L, -2, "config");
    luaL_findtable(L, LUA_REGISTRYINDEX, "_LOADED", 2);
    lua_setfield(L, -2, "loaded");
    lua_newtable(L);
    lua_setfield(L, -2, "preload");
    lua_pushvalue(L, LUA_GLOBALSINDEX);
    luaL_register(L, 0, ll_funcs);
    lua_pop(L, 1);
    return 1;
}
