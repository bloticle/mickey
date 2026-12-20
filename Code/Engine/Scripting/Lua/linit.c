#define NULL ((void *)0)

typedef struct lua_State lua_State;
typedef int (*lua_CFunction)(lua_State *L);

typedef struct luaL_Reg {
  const char *name;
  lua_CFunction func;
} luaL_Reg;

extern void fn_1_3F68C8(lua_State *L, lua_CFunction fn, int n);
extern void fn_1_3F6748(lua_State *L, const char *s);
extern void fn_1_3F71BC(lua_State *L, int nargs, int nresults);
extern void fn_1_3F2928(lua_State *L);

extern int fn_1_3FAB80(lua_State *L);
extern int fn_1_407FB0(lua_State *L);
extern int fn_1_4129B0(lua_State *L);
extern int fn_1_404528(lua_State *L);
extern int fn_1_409168(lua_State *L);
extern int fn_1_4108E8(lua_State *L);
extern int fn_1_406D60(lua_State *L);
extern int fn_1_3FDBC4(lua_State *L);

#define lua_pushcfunction(L, f) fn_1_3F68C8(L, (f), 0)
#define lua_pushstring(L, s)    fn_1_3F6748(L, (s))
#define lua_call(L, n, r)       fn_1_3F71BC(L, (n), (r))

static const luaL_Reg lualibs[] = {
  {"", fn_1_3FAB80},
  {"package", fn_1_407FB0},
  {"table", fn_1_4129B0},
  {"io", fn_1_404528},
  {"os", fn_1_409168},
  {"string", fn_1_4108E8},
  {"math", fn_1_406D60},
  {"debug", fn_1_3FDBC4},
  {NULL, NULL}
};

void luaL_openlibs(lua_State *L) {
  const luaL_Reg *lib = lualibs;
  for (; lib->func; lib++) {
    lua_pushcfunction(L, lib->func);
    lua_pushstring(L, lib->name);
    lua_call(L, 1, 0);
  }
  fn_1_3F2928(L);
}
