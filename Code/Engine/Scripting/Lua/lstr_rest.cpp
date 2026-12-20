#include "Scripting/ScriptStack.h"

typedef unsigned long size_t;
typedef int ptrdiff_t;

#define LUAL_BUFFERSIZE 1024
#define LUA_MAXCAPTURES 32
#define LUA_MULTRET -1

#define LUA_TNONE          (-1)
#define LUA_TNIL           0
#define LUA_TBOOLEAN       1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER        3
#define LUA_TSTRING        4
#define LUA_TTABLE         5
#define LUA_TFUNCTION      6
#define LUA_TUSERDATA      7
#define LUA_TTHREAD        8

#define LUA_GLOBALSINDEX (-10002)

#define FLAGS "-+ #0"
#define MAX_FORMAT (sizeof(FLAGS) + 1 + 4 + 2)
#define MAX_ITEM 512

struct luaL_Buffer {
    char* p;
    int lvl;
    ScriptState* L;
    char buffer[LUAL_BUFFERSIZE];
};

struct luaL_Reg {
    const char* name;
    int (*func)(ScriptState*);
};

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

struct _loc_ctype {
    char pad[0x08];
    const unsigned short* ctype_map_ptr;
    char pad2[0x04];
    const unsigned char* lower_map;
    const unsigned char* upper_map;
};

struct _locale_t {
    char pad[0x38];
    _loc_ctype* ctype_component;
};

struct PackBuf {
    void* ptr;
    int unk;
    size_t size;
};

extern "C" {
extern _locale_t _current_locale;
extern const char lstrStrings[];
extern const char badCodeStr[];
extern const luaL_Reg strlib[];
extern const luaL_Reg packlib[];

void* memcpy(void*, const void*, size_t);
size_t strlen(const char*);
int sprintf(char*, const char*, ...);
char* strcpy(char*, const char*);
char* strncpy(char*, const char*, size_t);
char* strchr(const char*, int);

const char* match(MatchState* ms, const char* s, const char* p);
void add_s(MatchState* ms, luaL_Buffer* b, const char* s, const char* e);

void lua_settop(ScriptState*, int);
void lua_insert(ScriptState*, int);
void lua_pushvalue(ScriptState*, int);
int lua_type(ScriptState*, int);
const char* lua_typename(ScriptState*, int);
int lua_toboolean(ScriptState*, int);
size_t lua_objlen(ScriptState*, int);
void lua_pushnil(ScriptState*);
void lua_pushnumber(ScriptState*, double);
void lua_pushinteger(ScriptState*, int);
void lua_pushlstring(ScriptState*, const char*, size_t);
void lua_pushboolean(ScriptState*, int);
void lua_getfield(ScriptState*, int, const char*);
void lua_createtable(ScriptState*, int, int);
void lua_setfield(ScriptState*, int, const char*);
int lua_setmetatable(ScriptState*, int);
int luaL_argerror(ScriptState*, int, const char*);
int luaL_typerror(ScriptState*, int, const char*);
int luaL_error(ScriptState*, const char*, ...);
const char* luaL_checklstring(ScriptState*, int, size_t*);
double luaL_checknumber(ScriptState*, int);
double luaL_optnumber(ScriptState*, int, double);
int luaL_optinteger(ScriptState*, int, int);
void luaL_register(ScriptState*, const char*, const luaL_Reg*);
void luaL_openlib(ScriptState*, const char*, const luaL_Reg*, int);
char* luaL_prepbuffer(luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);
void luaL_addstring(luaL_Buffer*, const char*);
void luaL_pushresult(luaL_Buffer*);
void luaL_addvalue(luaL_Buffer*);
void luaL_buffinit(ScriptState*, luaL_Buffer*);
void packbuf_resize(ScriptState*, PackBuf*, int);

#define luaL_addchar(B, c) \
    ((void)((B)->p < ((B)->buffer + LUAL_BUFFERSIZE) || luaL_prepbuffer(B)), \
     (*(B)->p++ = (char)(c)))

#define luaL_argcheck(L, cond, numarg, extramsg) \
    ((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))

#define lua_newtable(L) lua_createtable(L, 0, 0)
#define lua_pop(L, n) lua_settop(L, -(n)-1)

#define uchar(c) ((unsigned char)(c))

static inline int msl_isdigit(int c) {
    return (c < 0 || c >= 256) ? 0 : (_current_locale.ctype_component->ctype_map_ptr[c] & 0x0008);
}

static inline int msl_isprint(int c) {
    return (c < 0 || c >= 256) ? 0 : (_current_locale.ctype_component->ctype_map_ptr[c] & 0x0040);
}

// 0x40EAD0..0x40EC78
int str_gsub(ScriptState* L) {
    size_t srcl;
    const char* src = luaL_checklstring(L, 1, &srcl);
    const char* p = luaL_checklstring(L, 2, 0);
    int tr = lua_type(L, 3);
    int max_s = luaL_optinteger(L, 4, (int)srcl + 1);
    int anchor = (*p == '^') ? (p++, 1) : 0;
    int n = 0;
    MatchState ms;
    luaL_Buffer b;
    luaL_argcheck(L, tr == LUA_TNUMBER || tr == LUA_TSTRING ||
                     tr == LUA_TFUNCTION || tr == LUA_TTABLE, 3,
                     lstrStrings + 0x16B);
    luaL_buffinit(L, &b);
    ms.L = L;
    ms.src_init = src;
    ms.src_end = src + srcl;
    while (n < max_s) {
        const char* e;
        ms.level = 0;
        e = match(&ms, src, p);
        if (e) {
            n++;
            add_s(&ms, &b, src, e);
        }
        if (e && e > src)
            src = e;
        else if (src < ms.src_end)
            luaL_addchar(&b, *src++);
        else
            break;
        if (anchor)
            break;
    }
    luaL_addlstring(&b, src, ms.src_end - src);
    luaL_pushresult(&b);
    lua_pushinteger(L, n);
    return 2;
}

// 0x40EC78..0x40EE24
void addquoted(ScriptState* L, luaL_Buffer* b, int arg) {
    size_t l;
    const char* s = luaL_checklstring(L, arg, &l);
    luaL_addchar(b, '"');
    while (l--) {
        switch (*s) {
        case '"':
        case '\\':
        case '\n': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, *s);
            break;
        }
        case '\r': {
            luaL_addlstring(b, lstrStrings + 0x18A, 2);
            break;
        }
        case '\0': {
            luaL_addlstring(b, lstrStrings + 0x18D, 4);
            break;
        }
        default: {
            luaL_addchar(b, *s);
            break;
        }
        }
        s++;
    }
    luaL_addchar(b, '"');
}

// 0x40EE24..0x40F26C
void addquoted_Q(ScriptState* L, luaL_Buffer* b, int arg) {
    size_t l;
    const char* s = luaL_checklstring(L, arg, &l);
    luaL_addchar(b, '"');
    while (l--) {
        switch (*s) {
        case '"':
        case '\\': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, *s);
            break;
        }
        case '\a': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 'a');
            break;
        }
        case '\b': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 'b');
            break;
        }
        case '\f': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 'f');
            break;
        }
        case '\n': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 'n');
            break;
        }
        case '\r': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 'r');
            break;
        }
        case '\t': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 't');
            break;
        }
        case '\v': {
            luaL_addchar(b, '\\');
            luaL_addchar(b, 'v');
            break;
        }
        default: {
            if (msl_isprint(uchar(*s))) {
                luaL_addchar(b, *s);
            } else {
                char buf[5];
                sprintf(buf, lstrStrings + 0x192, uchar(*s));
                luaL_addstring(b, buf);
            }
            break;
        }
        }
        s++;
    }
    luaL_addchar(b, '"');
}

// 0x40F26C..0x40F4BC
const char* scanformat(ScriptState* L, const char* strfrmt, char* form) {
    const char* p = strfrmt;
    while (*p != '\0' && strchr(lstrStrings + 0x199, *p) != 0) p++;
    if ((size_t)(p - strfrmt) >= 6)
        luaL_error(L, lstrStrings + 0x19F);
    if (msl_isdigit(uchar(*p))) p++;
    if (msl_isdigit(uchar(*p))) p++;
    if (*p == '.') {
        p++;
        if (msl_isdigit(uchar(*p))) p++;
        if (msl_isdigit(uchar(*p))) p++;
    }
    if (msl_isdigit(uchar(*p)))
        luaL_error(L, lstrStrings + 0x1BF);
    *(form++) = '%';
    strncpy(form, strfrmt, p - strfrmt + 1);
    form += p - strfrmt + 1;
    *form = '\0';
    return p;
}

// 0x40F4BC..0x40F528
void addintlen(char* form) {
    size_t l = strlen(form);
    char spec = form[l - 1];
    strcpy(form + l - 1, lstrStrings + 0x1EC);
    form[l + sizeof("l") - 2] = spec;
    form[l + sizeof("l") - 1] = '\0';
}

// 0x40F528..0x40F840
int str_format_buf(luaL_Buffer* b, ScriptState* L, int arg) {
    size_t sfl;
    const char* strfrmt = luaL_checklstring(L, arg, &sfl);
    const char* strfrmt_end = strfrmt + sfl;
    luaL_buffinit(L, b);
    while (strfrmt < strfrmt_end) {
        if (*strfrmt != '%') {
            luaL_addchar(b, *strfrmt++);
        } else if (*++strfrmt == '%') {
            luaL_addchar(b, *strfrmt++);
        } else {
            char form[24];
            char buff[MAX_ITEM];
            arg++;
            strfrmt = scanformat(L, strfrmt, form);
            switch (*strfrmt++) {
            case 'c': {
                sprintf(buff, form, (int)luaL_checknumber(L, arg));
                break;
            }
            case 'd':
            case 'i': {
                addintlen(form);
                sprintf(buff, form, (long)luaL_checknumber(L, arg));
                break;
            }
            case 'o':
            case 'u':
            case 'x':
            case 'X': {
                addintlen(form);
                sprintf(buff, form, (unsigned long)luaL_checknumber(L, arg));
                break;
            }
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G': {
                sprintf(buff, form, (double)luaL_checknumber(L, arg));
                break;
            }
            case 'q': {
                addquoted(L, b, arg);
                continue;
            }
            case 's': {
                size_t l;
                const char* s = luaL_checklstring(L, arg, &l);
                if (!strchr(form, '.') && l >= 100) {
                    lua_pushvalue(L, arg);
                    luaL_addvalue(b);
                    continue;
                } else {
                    sprintf(buff, form, s);
                    break;
                }
            }
            default: {
                return luaL_error(L, lstrStrings + 0x1EE, *(strfrmt - 1));
            }
            case 'B': {
                if (lua_type(L, arg) != LUA_TBOOLEAN && lua_type(L, arg) != LUA_TNIL) {
                    luaL_typerror(L, arg, lua_typename(L, LUA_TBOOLEAN));
                }
                strcpy(buff, lua_toboolean(L, arg) ? (lstrStrings + 0x210) : (lstrStrings + 0x215));
                break;
            }
            case 'Q': {
                addquoted_Q(L, b, arg);
                continue;
            }
            }
            luaL_addlstring(b, buff, strlen(buff));
        }
    }
    return 1;
}

// 0x40F840..0x40F878
int str_format(ScriptState* L) {
    luaL_Buffer b;
    str_format_buf(&b, L, 1);
    luaL_pushresult(&b);
    return 1;
}

// 0x40F878..0x40F918
void createmetatable(ScriptState* L) {
    lua_createtable(L, 0, 1);
    lua_pushlstring(L, lstrStrings + 0, 0);
    lua_pushvalue(L, -2);
    lua_setmetatable(L, -2);
    lua_pop(L, 1);
    lua_pushvalue(L, -2);
    lua_setfield(L, -2, lstrStrings + 0x26E);
    lua_pop(L, 1);
}

// 0x40F918..0x40F96C
void badcode(ScriptState* L, int c) {
    char s[] = "bad code `?'";
    s[10] = (char)c;
    luaL_argerror(L, 1, s);
}

// 0x40F96C..0x40F9B0
int doendian(int c) {
    int x = 1;
    int e = *(char*)&x;
    if (c == '<') return !e;
    if (c == '>') return e;
    if (c == '=') return 0;
    return 0;
}

// 0x40F9B0..0x40FA8C
void doswap(int swap, void* p, size_t n) {
    if (swap) {
        char* a = (char*)p;
        int i, j;
        for (i = 0, j = (int)n - 1, n /= 2; n--; i++, j--) {
            char t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    }
}

// 0x40FA8C..0x4101D0
int l_unpack(ScriptState* L) {
    const char* s = luaL_checklstring(L, 1, 0);
    const char* f = luaL_checklstring(L, 2, 0);
    int i = (int)luaL_optnumber(L, 3, 1.0) - 1;
    size_t sz = lua_objlen(L, 1);
    PackBuf buf;
    int n = 0;
    int swap = 0;
    buf.ptr = 0;
    buf.size = 0;
    lua_pushnil(L);
    while (*f) {
        int c = *f++;
        int N = 0;
        while (msl_isdigit(*f)) N = 10 * N + *f++ - '0';
        if (N == 0) N = 1;
        while (N--) {
            switch (c) {
            case '<':
            case '>':
            case '=':
                swap = doendian(c);
                N = 0;
                break;
            case ' ':
            case ',':
                break;
            case 'A': {
                if (i + N + 1 > (int)sz) goto done;
                lua_pushlstring(L, s + i, N + 1);
                i += N + 1;
                n++;
                N = 0;
                break;
            }
            case 'z': {
                const char* q;
                size_t l;
                if (i >= (int)sz) goto done;
                q = s + i;
                l = strlen(q);
                lua_pushlstring(L, q, l);
                i += l + 1;
                n++;
                break;
            }
            case 'p': {
                unsigned char l;
                if (i + 1 > (int)sz) goto done;
                memcpy(&l, s + i, 1);
                doswap(swap, &l, 1);
                if (l + i + 1 > (int)sz) goto done;
                i += 1;
                lua_pushlstring(L, s + i, l);
                i += l;
                n++;
                break;
            }
            case 'P': {
                unsigned short l;
                if (i + 2 > (int)sz) goto done;
                memcpy(&l, s + i, 2);
                doswap(swap, &l, 2);
                if (l + i + 2 > (int)sz) goto done;
                i += 2;
                lua_pushlstring(L, s + i, l);
                i += l;
                n++;
                break;
            }
            case 'a': {
                size_t l;
                if (i + 4 > (int)sz) goto done;
                memcpy(&l, s + i, 4);
                doswap(swap, &l, 4);
                if (i + 4 + l > sz) goto done;
                i += 4;
                lua_pushlstring(L, s + i, l);
                i += (int)l;
                n++;
                break;
            }
            case 'n': {
                double a;
                if (i + 8 > (int)sz) goto done;
                memcpy(&a, s + i, 8);
                i += 8;
                doswap(swap, &a, 8);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'd': {
                double a;
                if (i + 8 > (int)sz) goto done;
                memcpy(&a, s + i, 8);
                i += 8;
                doswap(swap, &a, 8);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'f': {
                float a;
                if (i + 4 > (int)sz) goto done;
                memcpy(&a, s + i, 4);
                i += 4;
                doswap(swap, &a, 4);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'c': {
                signed char a;
                if (i + 1 > (int)sz) goto done;
                memcpy(&a, s + i, 1);
                i += 1;
                doswap(swap, &a, 1);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'b': {
                unsigned char a;
                if (i + 1 > (int)sz) goto done;
                memcpy(&a, s + i, 1);
                i += 1;
                doswap(swap, &a, 1);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'h': {
                short a;
                if (i + 2 > (int)sz) goto done;
                memcpy(&a, s + i, 2);
                i += 2;
                doswap(swap, &a, 2);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'H': {
                unsigned short a;
                if (i + 2 > (int)sz) goto done;
                memcpy(&a, s + i, 2);
                i += 2;
                doswap(swap, &a, 2);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'i': {
                int a;
                if (i + 4 > (int)sz) goto done;
                memcpy(&a, s + i, 4);
                i += 4;
                doswap(swap, &a, 4);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'I': {
                unsigned int a;
                if (i + 4 > (int)sz) goto done;
                memcpy(&a, s + i, 4);
                i += 4;
                doswap(swap, &a, 4);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'l': {
                long a;
                if (i + 4 > (int)sz) goto done;
                memcpy(&a, s + i, 4);
                i += 4;
                doswap(swap, &a, 4);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'L': {
                unsigned long a;
                if (i + 4 > (int)sz) goto done;
                memcpy(&a, s + i, 4);
                i += 4;
                doswap(swap, &a, 4);
                lua_pushnumber(L, a);
                n++;
                break;
            }
            case 'B': {
                unsigned char a;
                if (i + 1 > (int)sz) goto done;
                memcpy(&a, s + i, 1);
                i += 1;
                doswap(swap, &a, 1);
                lua_pushboolean(L, a != 0);
                n++;
                break;
            }
            default:
                badcode(L, c);
                break;
            }
        }
    }
done:
    lua_pushnumber(L, i + 1);
    lua_insert(L, -n - 2);
    packbuf_resize(L, &buf, 0);
    return n + 1;
}

// 0x4101D0..0x4108AC
int l_pack(ScriptState* L) {
    int i = 2;
    const char* f = luaL_checklstring(L, 1, 0);
    int swap = 0;
    int align = 0;
    int anchor = 0;
    char pad = 0;
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    while (*f) {
        int c = *f++;
        int N = 0;
        if (c == 'w') {
            c = *f++;
            if (c == 0) break;
        } else if (c == '@') {
            if (align == 0) {
                while (msl_isdigit(*f)) align = 10 * align + *f++ - '0';
                if (*f == ':') {
                    f++;
                    while (msl_isdigit(*f)) pad = (char)(10 * pad + (*f++ - '0'));
                }
                anchor = (int)(b.p - b.buffer);
                continue;
            } else {
                align -= (int)(b.p - b.buffer) - anchor;
                while (align-- > 0) {
                    luaL_addlstring(&b, &pad, 1);
                }
                continue;
            }
        }
        while (msl_isdigit(*f)) N = 10 * N + *f++ - '0';
        if (N == 0) N = 1;
        while (N--) {
            switch (c) {
            case '<':
            case '>':
            case '=':
                swap = doendian(c);
                N = 0;
                break;
            case ' ':
            case ',':
                break;
            case 'A':
            case 'z': {
                size_t l;
                const char* a = luaL_checklstring(L, i++, &l);
                luaL_addlstring(&b, a, l + (c == 'z'));
                break;
            }
            case 'p': {
                size_t l;
                const char* a = luaL_checklstring(L, i++, &l);
                unsigned char ll = (unsigned char)l;
                doswap(swap, &ll, 1);
                luaL_addlstring(&b, (char*)&ll, 1);
                luaL_addlstring(&b, a, l);
                break;
            }
            case 'P': {
                size_t l;
                const char* a = luaL_checklstring(L, i++, &l);
                unsigned short ll = (unsigned short)l;
                doswap(swap, &ll, 2);
                luaL_addlstring(&b, (char*)&ll, 2);
                luaL_addlstring(&b, a, l);
                break;
            }
            case 'a': {
                size_t l;
                const char* a = luaL_checklstring(L, i++, &l);
                unsigned int ll = (unsigned int)l;
                doswap(swap, &ll, 4);
                luaL_addlstring(&b, (char*)&ll, 4);
                luaL_addlstring(&b, a, l);
                break;
            }
            case 'n': {
                double a = luaL_checknumber(L, i++);
                doswap(swap, &a, 8);
                luaL_addlstring(&b, (char*)&a, 8);
                break;
            }
            case 'd': {
                double a = luaL_checknumber(L, i++);
                doswap(swap, &a, 8);
                luaL_addlstring(&b, (char*)&a, 8);
                break;
            }
            case 'f': {
                float a = (float)luaL_checknumber(L, i++);
                doswap(swap, &a, 4);
                luaL_addlstring(&b, (char*)&a, 4);
                break;
            }
            case 'c': {
                signed char a = (signed char)luaL_checknumber(L, i++);
                doswap(swap, &a, 1);
                luaL_addlstring(&b, (char*)&a, 1);
                break;
            }
            case 'b': {
                unsigned char a = (unsigned char)luaL_checknumber(L, i++);
                doswap(swap, &a, 1);
                luaL_addlstring(&b, (char*)&a, 1);
                break;
            }
            case 'h': {
                short a = (short)luaL_checknumber(L, i++);
                doswap(swap, &a, 2);
                luaL_addlstring(&b, (char*)&a, 2);
                break;
            }
            case 'H': {
                unsigned short a = (unsigned short)luaL_checknumber(L, i++);
                doswap(swap, &a, 2);
                luaL_addlstring(&b, (char*)&a, 2);
                break;
            }
            case 'i': {
                int a = (int)luaL_checknumber(L, i++);
                doswap(swap, &a, 4);
                luaL_addlstring(&b, (char*)&a, 4);
                break;
            }
            case 'I': {
                unsigned int a = (unsigned int)luaL_checknumber(L, i++);
                doswap(swap, &a, 4);
                luaL_addlstring(&b, (char*)&a, 4);
                break;
            }
            case 'l': {
                long a = (long)luaL_checknumber(L, i++);
                doswap(swap, &a, 4);
                luaL_addlstring(&b, (char*)&a, 4);
                break;
            }
            case 'L': {
                unsigned long a = (unsigned long)luaL_checknumber(L, i++);
                doswap(swap, &a, 4);
                luaL_addlstring(&b, (char*)&a, 4);
                break;
            }
            case 'B': {
                char a;
                if (lua_type(L, i) != LUA_TBOOLEAN) {
                    luaL_error(L, lstrStrings + 0x276);
                }
                a = (char)lua_toboolean(L, i++);
                luaL_addlstring(&b, &a, 1);
                break;
            }
            default:
                badcode(L, c);
                break;
            }
        }
    }
    luaL_pushresult(&b);
    return 1;
}

// 0x4108AC..0x4108E8
int luaopen_pack(ScriptState* L) {
    luaL_openlib(L, lstrStrings + 0x295, packlib, 0);
    return 0;
}

// 0x4108E8..0x410964
int luaopen_string(ScriptState* L) {
    luaL_register(L, lstrStrings + 0x295, strlib);
    lua_getfield(L, -1, lstrStrings + 0x23C);
    lua_setfield(L, -2, lstrStrings + 0x236);
    luaopen_pack(L);
    createmetatable(L);
    return 1;
}
}
