typedef unsigned int size_t;
typedef struct lua_State lua_State;

#define NULL 0
#define LUA_GLOBALSINDEX (-10002)

typedef struct FILE {
    char pad0[0x09];
    unsigned char eof;
    unsigned char error;
    char pad1[0x19];
    unsigned char *buffer_ptr;
    int buffer_len;
    char pad2[0x24];
} FILE;
extern FILE __files[];
#define stdout (&__files[1])
extern int fputs(const char *s, FILE *stream);
extern unsigned long strtoul(const char *nptr, char **endptr, int base);

extern const char lbaseStrings[];

struct __locale_cmap {
    char pad[0x08];
    const unsigned short *ctype_map;
};
struct __locale {
    char pad[0x38];
    struct __locale_cmap *cmap;
};
extern struct __locale _current_locale;
#define __msl_isctype(c, mask) (((int)(c) < 0 || (int)(c) >= 0x100) ? 0 : (_current_locale.cmap->ctype_map[(int)(c)] & (mask)))
static inline int isspace(int c) { return __msl_isctype(c, 0x0100); }

extern int lua_gettop(lua_State *L);
extern void lua_settop(lua_State *L, int idx);
extern void lua_pushvalue(lua_State *L, int idx);
extern int lua_isnumber(lua_State *L, int idx);
extern double lua_tonumber(lua_State *L, int idx);
extern const char *lua_tolstring(lua_State *L, int idx, size_t *len);
extern void lua_pushnil(lua_State *L);
extern void lua_pushnumber(lua_State *L, double n);
extern void lua_getfield(lua_State *L, int idx, const char *k);
extern void lua_call(lua_State *L, int nargs, int nresults);
extern int luaL_argerror(lua_State *L, int narg, const char *extramsg);
extern int luaL_error(lua_State *L, const char *fmt, ...);
extern void luaL_checkany(lua_State *L, int narg);
extern const char *luaL_checklstring(lua_State *L, int narg, size_t *l);
extern int luaL_optinteger(lua_State *L, int narg, int def);

int luaB_print(lua_State *L) {
    int n = lua_gettop(L);
    int i;
    lua_getfield(L, LUA_GLOBALSINDEX, lbaseStrings);
    for (i = 1; i <= n; i++) {
        const char *s;
        lua_pushvalue(L, -1);
        lua_pushvalue(L, i);
        lua_call(L, 1, 1);
        s = lua_tolstring(L, -1, NULL);
        if (s == NULL)
            return luaL_error(L, lbaseStrings + 0x09);
        if (i > 1) fputs(lbaseStrings + 0x34, stdout);
        fputs(s, stdout);
        lua_settop(L, -2);
    }
    fputs(lbaseStrings + 0x36, stdout);
    return 0;
}

int luaB_tonumber(lua_State *L) {
    int base = luaL_optinteger(L, 2, 10);
    if (base == 10) {
        luaL_checkany(L, 1);
        if (lua_isnumber(L, 1)) {
            lua_pushnumber(L, lua_tonumber(L, 1));
            return 1;
        }
    } else {
        const char *s1 = luaL_checklstring(L, 1, NULL);
        char *s2;
        unsigned long n;
        ((void)((2 <= base && base <= 36) || luaL_argerror(L, 2, lbaseStrings + 0x38)));
        n = strtoul(s1, &s2, base);
        if (s1 != s2) {
            while (isspace((unsigned char)(*s2))) s2++;
            if (*s2 == '\0') {
                lua_pushnumber(L, (double)n);
                return 1;
            }
        }
    }
    lua_pushnil(L);
    return 1;
}
