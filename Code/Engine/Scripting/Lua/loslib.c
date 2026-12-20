typedef unsigned long size_t;
typedef long time_t;
typedef long long clock_t;
typedef double lua_Number;
typedef int lua_Integer;
typedef struct lua_State lua_State;
typedef int (*lua_CFunction)(lua_State *L);

#define NULL ((void *)0)
#define LUA_TTABLE 5
#define LUA_OSLIBNAME "os"
#define LUAL_BUFFERSIZE 1024
#define EXIT_SUCCESS 0

#define LC_COLLATE  0x01
#define LC_CTYPE    0x02
#define LC_MONETARY 0x04
#define LC_NUMERIC  0x08
#define LC_TIME     0x10
#define LC_ALL      0x1F

#define CLOCKS_PER_SEC ((*(unsigned long *)0x800000F8) >> 2)

typedef struct luaL_Reg {
  const char *name;
  lua_CFunction func;
} luaL_Reg;

typedef struct luaL_Buffer {
  char *p;
  int lvl;
  lua_State *L;
  char buffer[LUAL_BUFFERSIZE];
} luaL_Buffer;

struct tm {
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
};

extern int errno;
extern char *strerror(int errnum);
extern int remove(const char *filename);
extern int rename(const char *oldname, const char *newname);
extern clock_t clock(void);
extern time_t time(time_t *timer);
extern struct tm *gmtime(const time_t *timer);
extern struct tm *localtime(const time_t *timer);
extern int strcmp(const char *s1, const char *s2);
extern size_t strftime(char *s, size_t maxsize, const char *format, const struct tm *timeptr);
extern time_t mktime(struct tm *timeptr);
extern double difftime(time_t time1, time_t time0);
extern char *setlocale(int category, const char *locale);
extern void exit(int status);

/* Lua API */
extern void fn_1_3F69A8(lua_State *L, int b);
extern void fn_1_3F6638(lua_State *L);
extern const char *fn_1_3F680C(lua_State *L, const char *fmt, ...);
extern void fn_1_3F6674(lua_State *L, lua_Integer n);
extern void fn_1_3F6654(lua_State *L, lua_Number n);
extern void fn_1_3F6DF0(lua_State *L, int idx, const char *k);
extern void fn_1_3F6A6C(lua_State *L, int idx, const char *k);
extern int  fn_1_3F5FB8(lua_State *L, int idx);
extern int  fn_1_3F62EC(lua_State *L, int idx);
extern void fn_1_3F5BC0(lua_State *L, int idx);
extern int  fn_1_3F6068(lua_State *L, int idx);
extern lua_Integer fn_1_3F6298(lua_State *L, int idx);
extern void fn_1_3F6BB8(lua_State *L, int narr, int nrec);
extern void fn_1_3F6748(lua_State *L, const char *s);

/* Lua auxlib */
extern const char *fn_1_3F7EC8(lua_State *L, int numArg, size_t *l);
extern const char *fn_1_3F7F28(lua_State *L, int numArg, const char *def, size_t *l);
extern lua_Number  fn_1_3F7FBC(lua_State *L, int numArg);
extern lua_Number  fn_1_3F8038(lua_State *L, int numArg, lua_Number def);
extern lua_Integer fn_1_3F8110(lua_State *L, int numArg, lua_Integer def);
extern void        fn_1_3F7E14(lua_State *L, int narg, int t);
extern int         fn_1_3F7BB0(lua_State *L, int narg, const char *def, const char *const lst[]);
extern int         fn_1_3F7AE4(lua_State *L, const char *fmt, ...);
extern void        fn_1_3F82BC(lua_State *L, const char *libname, const luaL_Reg *l);
extern void        fn_1_3F8954(lua_State *L, luaL_Buffer *B);
extern char       *fn_1_3F8744(luaL_Buffer *B);
extern void        fn_1_3F8784(luaL_Buffer *B, const char *s, size_t l);
extern void        fn_1_3F8858(luaL_Buffer *B);

#define lua_pushboolean(L, b)        fn_1_3F69A8(L, (b))
#define lua_pushnil(L)               fn_1_3F6638(L)
#define lua_pushfstring              fn_1_3F680C
#define lua_pushinteger(L, n)        fn_1_3F6674(L, (n))
#define lua_pushnumber(L, n)         fn_1_3F6654(L, (n))
#define lua_setfield(L, idx, k)      fn_1_3F6DF0(L, (idx), (k))
#define lua_getfield(L, idx, k)      fn_1_3F6A6C(L, (idx), (k))
#define lua_type(L, idx)             fn_1_3F5FB8(L, (idx))
#define lua_isnil(L, idx)            (lua_type(L, (idx)) == 0)
#define lua_isnoneornil(L, idx)      (lua_type(L, (idx)) <= 0)
#define lua_toboolean(L, idx)        fn_1_3F62EC(L, (idx))
#define lua_settop(L, idx)           fn_1_3F5BC0(L, (idx))
#define lua_pop(L, n)                lua_settop(L, -(n)-1)
#define lua_isnumber(L, idx)         fn_1_3F6068(L, (idx))
#define lua_tointeger(L, idx)        fn_1_3F6298(L, (idx))
#define lua_createtable(L, a, r)     fn_1_3F6BB8(L, (a), (r))
#define lua_pushstring(L, s)         fn_1_3F6748(L, (s))

#define luaL_checkstring(L, n)       fn_1_3F7EC8(L, (n), NULL)
#define luaL_optstring(L, n, d)      fn_1_3F7F28(L, (n), (d), NULL)
#define luaL_checknumber(L, n)       fn_1_3F7FBC(L, (n))
#define luaL_optnumber(L, n, d)      fn_1_3F8038(L, (n), (d))
#define luaL_optinteger(L, n, d)     fn_1_3F8110(L, (n), (d))
#define luaL_checktype(L, n, t)      fn_1_3F7E14(L, (n), (t))
#define luaL_checkoption(L, n, d, l) fn_1_3F7BB0(L, (n), (d), (l))
#define luaL_error                   fn_1_3F7AE4
#define luaL_register(L, n, l)       fn_1_3F82BC(L, (n), (l))
#define luaL_buffinit(L, B)          fn_1_3F8954(L, (B))
#define luaL_prepbuffer(B)           fn_1_3F8744(B)
#define luaL_addlstring(B, s, l)     fn_1_3F8784(B, (s), (l))
#define luaL_pushresult(B)           fn_1_3F8858(B)
#define luaL_addchar(B, c) \
  ((void)((B)->p < ((B)->buffer + LUAL_BUFFERSIZE) || luaL_prepbuffer(B)), \
   (*(B)->p++ = (char)(c)))

static int os_pushresult(lua_State *L, int i, const char *filename) {
  int en = errno;
  if (i) {
    lua_pushboolean(L, 1);
    return 1;
  }
  else {
    lua_pushnil(L);
    lua_pushfstring(L, "%s: %s", filename, strerror(en));
    lua_pushinteger(L, en);
    return 3;
  }
}

static int os_execute(lua_State *L) {
  lua_pushinteger(L, -1);
  return 1;
}

static int os_remove(lua_State *L) {
  const char *filename = luaL_checkstring(L, 1);
  return os_pushresult(L, remove(filename) == 0, filename);
}

static int os_rename(lua_State *L) {
  const char *fromname = luaL_checkstring(L, 1);
  const char *toname = luaL_checkstring(L, 2);
  return os_pushresult(L, rename(fromname, toname) == 0, fromname);
}

static int os_tmpname(lua_State *L) {
  (void)L;
  return 0;
}

static int os_getenv(lua_State *L) {
  lua_pushnil(L);
  return 1;
}

static int os_clock(lua_State *L) {
  lua_pushnumber(L, ((lua_Number)clock()) / (lua_Number)CLOCKS_PER_SEC);
  return 1;
}

static void setfield(lua_State *L, const char *key, int value) {
  lua_pushinteger(L, value);
  lua_setfield(L, -2, key);
}

static void setboolfield(lua_State *L, const char *key, int value) {
  if (value < 0)
    return;
  lua_pushboolean(L, value);
  lua_setfield(L, -2, key);
}

static int getboolfield(lua_State *L, const char *key) {
  int res;
  lua_getfield(L, -1, key);
  res = lua_isnil(L, -1) ? -1 : lua_toboolean(L, -1);
  lua_pop(L, 1);
  return res;
}

static int getfield(lua_State *L, const char *key, int d) {
  int res;
  lua_getfield(L, -1, key);
  if (lua_isnumber(L, -1))
    res = (int)lua_tointeger(L, -1);
  else {
    if (d < 0)
      return luaL_error(L, "field '%s' missing in date table", key);
    res = d;
  }
  lua_pop(L, 1);
  return res;
}

static int os_date(lua_State *L) {
  const char *s = luaL_optstring(L, 1, "%c");
  time_t t = lua_isnoneornil(L, 2) ? time(NULL) : (time_t)luaL_checknumber(L, 2);
  struct tm *stm;
  if (*s == '!') {
    stm = gmtime(&t);
    s++;
  }
  else
    stm = localtime(&t);
  if (stm == NULL)
    lua_pushnil(L);
  else if (strcmp(s, "*t") == 0) {
    lua_createtable(L, 0, 9);
    setfield(L, "sec", stm->tm_sec);
    setfield(L, "min", stm->tm_min);
    setfield(L, "hour", stm->tm_hour);
    setfield(L, "day", stm->tm_mday);
    setfield(L, "month", stm->tm_mon + 1);
    setfield(L, "year", stm->tm_year + 1900);
    setfield(L, "wday", stm->tm_wday + 1);
    setfield(L, "yday", stm->tm_yday + 1);
    setboolfield(L, "isdst", stm->tm_isdst);
  }
  else {
    char cc[3];
    luaL_Buffer b;
    cc[0] = '%'; cc[2] = '\0';
    luaL_buffinit(L, &b);
    for (; *s; s++) {
      if (*s != '%' || *(s + 1) == '\0')
        luaL_addchar(&b, *s);
      else {
        size_t reslen;
        char buff[200];
        cc[1] = *(++s);
        reslen = strftime(buff, sizeof(buff), cc, stm);
        luaL_addlstring(&b, buff, reslen);
      }
    }
    luaL_pushresult(&b);
  }
  return 1;
}

static int os_time(lua_State *L) {
  time_t t;
  if (lua_isnoneornil(L, 1))
    t = time(NULL);
  else {
    struct tm ts;
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_settop(L, 1);
    ts.tm_sec = getfield(L, "sec", 0);
    ts.tm_min = getfield(L, "min", 0);
    ts.tm_hour = getfield(L, "hour", 12);
    ts.tm_mday = getfield(L, "day", -1);
    ts.tm_mon = getfield(L, "month", -1) - 1;
    ts.tm_year = getfield(L, "year", -1) - 1900;
    ts.tm_isdst = getboolfield(L, "isdst");
    t = mktime(&ts);
  }
  if (t == (time_t)(-1))
    lua_pushnil(L);
  else
    lua_pushnumber(L, (lua_Number)t);
  return 1;
}

static int os_difftime(lua_State *L) {
  lua_pushnumber(L, difftime((time_t)(luaL_checknumber(L, 1)),
                             (time_t)(luaL_optnumber(L, 2, 0))));
  return 1;
}

static int os_setlocale(lua_State *L) {
  static const int cat[] = {LC_ALL, LC_COLLATE, LC_CTYPE, LC_MONETARY,
                            LC_NUMERIC, LC_TIME};
  static const char *const catnames[] = {"all", "collate", "ctype", "monetary",
                                         "numeric", "time", NULL};
  const char *l = luaL_optstring(L, 1, NULL);
  int op = luaL_checkoption(L, 2, "all", catnames);
  lua_pushstring(L, setlocale(cat[op], l));
  return 1;
}

static int os_exit(lua_State *L) {
  exit(luaL_optinteger(L, 1, EXIT_SUCCESS));
}

static const luaL_Reg syslib[] = {
  {"clock",     os_clock},
  {"date",      os_date},
  {"difftime",  os_difftime},
  {"execute",   os_execute},
  {"exit",      os_exit},
  {"getenv",    os_getenv},
  {"remove",    os_remove},
  {"rename",    os_rename},
  {"setlocale", os_setlocale},
  {"time",      os_time},
  {"tmpname",   os_tmpname},
  {NULL, NULL}
};

int luaopen_os(lua_State *L) {
  luaL_register(L, LUA_OSLIBNAME, syslib);
  return 1;
}
