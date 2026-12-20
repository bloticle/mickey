typedef unsigned int size_t;
typedef struct lua_State lua_State;

#define LUAL_BUFFERSIZE 1024
typedef struct luaL_Buffer {
    char *p;
    int lvl;
    lua_State *L;
    char buffer[LUAL_BUFFERSIZE];
} luaL_Buffer;

struct __locale_cmap {
    char pad[0x08];
    const unsigned short *ctype_map;
    const unsigned char *upper_map;
    const unsigned char *lower_map;
};

struct __locale {
    char pad[0x38];
    struct __locale_cmap *cmap;
};

extern struct __locale _current_locale;
static inline int tolower(int c) { return (c < 0 || c >= 0x100) ? c : _current_locale.cmap->lower_map[c]; }
static inline int toupper(int c) { return (c < 0 || c >= 0x100) ? c : _current_locale.cmap->upper_map[c]; }
#define uchar(c) ((unsigned char)(c))

extern const char *luaL_checklstring(lua_State *L, int narg, size_t *l);
extern void luaL_buffinit(lua_State *L, luaL_Buffer *B);
extern char *luaL_prepbuffer(luaL_Buffer *B);
extern void luaL_pushresult(luaL_Buffer *B);
#define luaL_addchar(B, c) \
    ((void)((B)->p < ((B)->buffer + LUAL_BUFFERSIZE) || luaL_prepbuffer(B)), \
     (*(B)->p++ = (char)(c)))

int str_lower(lua_State *L) {
    size_t l;
    size_t i;
    luaL_Buffer b;
    const char *s = luaL_checklstring(L, 1, &l);
    luaL_buffinit(L, &b);
    for (i = 0; i < l; i++)
        luaL_addchar(&b, tolower(uchar(s[i])));
    luaL_pushresult(&b);
    return 1;
}

int str_upper(lua_State *L) {
    size_t l;
    size_t i;
    luaL_Buffer b;
    const char *s = luaL_checklstring(L, 1, &l);
    luaL_buffinit(L, &b);
    for (i = 0; i < l; i++)
        luaL_addchar(&b, toupper(uchar(s[i])));
    luaL_pushresult(&b);
    return 1;
}
