#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;
typedef int ptrdiff_t;
#define LUAL_BUFFERSIZE 1024
#define CAP_UNFINISHED -1
#define CAP_POSITION -2
#define LUA_MAXCAPTURES 32
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6

struct luaL_Buffer {
    char* p;
    int lvl;
    ScriptState* L;
    char buffer[LUAL_BUFFERSIZE];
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

struct __locale_cmap {
    char pad[0x08];
    const unsigned short* ctype_map;
    char pad2[0x04];
    const unsigned char* lower_map;
};

struct __locale {
    char pad[0x38];
    __locale_cmap* cmap;
};

extern "C" {
extern __locale _current_locale;
extern const char lstrStrings[];

#define __msl_isctype(c, mask) (((int)(c) < 0 || (int)(c) >= 0x100) ? 0 : (_current_locale.cmap->ctype_map[(int)(c)] & (mask)))
static inline int __msl_isalpha(int c)  { return __msl_isctype(c, 0x0001); }
static inline int __msl_iscntrl(int c)  { return __msl_isctype(c, 0x0004); }
static inline int __msl_isdigit(int c)  { return __msl_isctype(c, 0x0008); }
static inline int __msl_islower(int c)  { return __msl_isctype(c, 0x0020); }
static inline int __msl_ispunct(int c)  { return __msl_isctype(c, 0x0080); }
static inline int __msl_isspace(int c)  { return __msl_isctype(c, 0x0100); }
static inline int __msl_isupper(int c)  { return __msl_isctype(c, 0x0200); }
static inline int __msl_isalnum(int c)  { return __msl_isctype(c, 0x0009); }
static inline int __msl_isxdigit(int c) { return __msl_isctype(c, 0x0400); }
static inline int __msl_tolower(int c) {
    return (c < 0 || c >= 0x100) ? c : _current_locale.cmap->lower_map[c];
}

#define isalpha(c)  __msl_isalpha(c)
#define iscntrl(c)  __msl_iscntrl(c)
#define isdigit(c)  __msl_isdigit(c)
#define islower(c)  __msl_islower(c)
#define ispunct(c)  __msl_ispunct(c)
#define isspace(c)  __msl_isspace(c)
#define isupper(c)  __msl_isupper(c)
#define isalnum(c)  __msl_isalnum(c)
#define isxdigit(c) __msl_isxdigit(c)
#define tolower(c)  __msl_tolower(c)

#define uchar(c) ((unsigned char)(c))
#define SPECIALS (lstrStrings + 0x111)
#define luaL_addchar(B, c) \
    ((void)((B)->p < ((B)->buffer + LUAL_BUFFERSIZE) || luaL_prepbuffer(B)), \
     (*(B)->p++ = (char)(c)))

int memcmp(const void*, const void*, size_t);
const void* memchr(const void*, int, size_t);
const char* strpbrk(const char*, const char*);

int luaL_error(ScriptState*, const char*, ...);
void luaL_checkstack(ScriptState*, int, const char*);
const char* luaL_checklstring(ScriptState*, int, size_t*);
int luaL_optinteger(ScriptState*, int, int);
void lua_pushlstring(ScriptState*, const char*, size_t);
void lua_pushinteger(ScriptState*, int);
void lua_pushnil(ScriptState*);
int lua_toboolean(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, size_t*);
int lua_tointeger(ScriptState*, int);
void lua_settop(ScriptState*, int);
void lua_pushvalue(ScriptState*, int);
void lua_pushcclosure(ScriptState*, int (*)(ScriptState*), int);
void lua_call(ScriptState*, int, int);
void lua_gettable(ScriptState*, int);
int lua_type(ScriptState*, int);
int lua_isstring(ScriptState*, int);
const char* lua_typename(ScriptState*, int);
char* luaL_prepbuffer(luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);
void luaL_addvalue(luaL_Buffer*);
void lua_replace(ScriptState*, int);

ptrdiff_t posrelat(ptrdiff_t, size_t);
int check_capture(MatchState*, int);
int capture_to_close(MatchState*);
const char* classend(MatchState*, const char*);

int match_class(int c, int cl);
int matchbracketclass(int c, const char* p, const char* ec);
int singlematch(int c, const char* p, const char* ep);
const char* matchbalance(MatchState* ms, const char* s, const char* p);
const char* max_expand(MatchState* ms, const char* s, const char* p, const char* ep);
const char* min_expand(MatchState* ms, const char* s, const char* p, const char* ep);
const char* start_capture(MatchState* ms, const char* s, const char* p, int what);
const char* end_capture(MatchState* ms, const char* s, const char* p);
const char* match_capture(MatchState* ms, const char* s, int l);
const char* match(MatchState* ms, const char* s, const char* p);
const char* lmemfind(const char* s1, size_t l1, const char* s2, size_t l2);
void push_onecapture(MatchState* ms, int i, const char* s, const char* e);
int push_captures(MatchState* ms, const char* s, const char* e);
int str_find_aux(ScriptState* L, int find);
int str_find(ScriptState* L);
int str_match(ScriptState* L);
int gmatch_aux(ScriptState* L);
int gmatch(ScriptState* L);
int gfind_nodef(ScriptState* L);
void add_s(MatchState* ms, luaL_Buffer* b, const char* s, const char* e);
void add_value(MatchState* ms, luaL_Buffer* b, const char* s, const char* e);

#ifdef RANGE_LstrMatchClass
#pragma dont_inline off
int match_class(int c, int cl) {
    int res;
    switch (tolower(cl)) {
    case 'a': res = isalpha(c); break;
    case 'c': res = iscntrl(c); break;
    case 'd': res = isdigit(c); break;
    case 'l': res = islower(c); break;
    case 'p': res = ispunct(c); break;
    case 's': res = isspace(c); break;
    case 'u': res = isupper(c); break;
    case 'w': res = isalnum(c); break;
    case 'x': res = isxdigit(c); break;
    case 'z': res = (c == 0); break;
    default: return (cl == c);
    }
    return (islower(cl) ? res : !res);
}
#endif

#ifdef RANGE_LstrPatA
#pragma dont_inline on
int matchbracketclass(int c, const char* p, const char* ec) {
    int sig = 1;
    if (*(p + 1) == '^') {
        sig = 0;
        p++;
    }
    while (++p < ec) {
        if (*p == '%') {
            p++;
            if (match_class(c, uchar(*p)))
                return sig;
        } else if ((*(p + 1) == '-') && (p + 2 < ec)) {
            p += 2;
            if (uchar(*(p - 2)) <= c && c <= uchar(*p))
                return sig;
        } else if (uchar(*p) == c) {
            return sig;
        }
    }
    return !sig;
}

int singlematch(int c, const char* p, const char* ep) {
    switch (*p) {
    case '.': return 1;
    case '%': return match_class(c, uchar(*(p + 1)));
    case '[': return matchbracketclass(c, p, ep - 1);
    default: return (uchar(*p) == c);
    }
}

const char* matchbalance(MatchState* ms, const char* s, const char* p) {
    if (*p == 0 || *(p + 1) == 0)
        luaL_error(ms->L, lstrStrings + 0xB6);
    if (*s != *p) return 0;
    else {
        int b = *p;
        int e = *(p + 1);
        int cont = 1;
        while (++s < ms->src_end) {
            if (*s == e) {
                if (--cont == 0) return s + 1;
            } else if (*s == b) cont++;
        }
    }
    return 0;
}

const char* max_expand(MatchState* ms, const char* s, const char* p, const char* ep) {
    ptrdiff_t i = 0;
    while ((s + i) < ms->src_end && singlematch(uchar(*(s + i)), p, ep))
        i++;
    while (i >= 0) {
        const char* res = match(ms, (s + i), ep + 1);
        if (res) return res;
        i--;
    }
    return 0;
}

const char* min_expand(MatchState* ms, const char* s, const char* p, const char* ep) {
    for (;;) {
        const char* res = match(ms, s, ep + 1);
        if (res != 0)
            return res;
        else if (s < ms->src_end && singlematch(uchar(*s), p, ep))
            s++;
        else return 0;
    }
}

const char* start_capture(MatchState* ms, const char* s, const char* p, int what) {
    const char* res;
    int level = ms->level;
    if (level >= LUA_MAXCAPTURES) luaL_error(ms->L, lstrStrings + 0xC9);
    ms->capture[level].init = s;
    ms->capture[level].len = what;
    ms->level = level + 1;
    if ((res = match(ms, s, p)) == 0)
        ms->level--;
    return res;
}

const char* end_capture(MatchState* ms, const char* s, const char* p) {
    int l = capture_to_close(ms);
    const char* res;
    ms->capture[l].len = s - ms->capture[l].init;
    if ((res = match(ms, s, p)) == 0)
        ms->capture[l].len = CAP_UNFINISHED;
    return res;
}

const char* match_capture(MatchState* ms, const char* s, int l) {
    size_t len;
    l = check_capture(ms, l);
    len = ms->capture[l].len;
    if ((size_t)(ms->src_end - s) >= len &&
        memcmp(ms->capture[l].init, s, len) == 0)
        return s + len;
    else return 0;
}
#endif

#ifdef RANGE_LstrMatch
#pragma dont_inline off
const char* match(MatchState* ms, const char* s, const char* p) {
init:
    switch (*p) {
    case '(': {
        if (*(p + 1) == ')')
            return start_capture(ms, s, p + 2, CAP_POSITION);
        else
            return start_capture(ms, s, p + 1, CAP_UNFINISHED);
    }
    case ')': {
        return end_capture(ms, s, p + 1);
    }
    case '%': {
        switch (*(p + 1)) {
        case 'b': {
            s = matchbalance(ms, s, p + 2);
            if (s == 0) return 0;
            p += 4; goto init;
        }
        case 'f': {
            const char* ep; char previous;
            p += 2;
            if (*p != '[')
                luaL_error(ms->L, lstrStrings + 0xDB);
            ep = classend(ms, p);
            previous = (s == ms->src_init) ? '\0' : (char)*(s - 1);
            if (matchbracketclass(uchar(previous), p, ep - 1) ||
                !matchbracketclass(uchar(*s), p, ep - 1)) return 0;
            p = ep; goto init;
        }
        default: {
            if (isdigit(uchar(*(p + 1)))) {
                s = match_capture(ms, s, uchar(*(p + 1)));
                if (s == 0) return 0;
                p += 2; goto init;
            }
            goto dflt;
        }
        }
    }
    case '\0': {
        return s;
    }
    case '$': {
        if (*(p + 1) == '\0')
            return (s == ms->src_end) ? s : 0;
        else goto dflt;
    }
    default: dflt: {
        const char* ep = classend(ms, p);
        int m = s < ms->src_end && singlematch(uchar(*s), p, ep);
        switch (*ep) {
        case '?': {
            const char* res;
            if (m && ((res = match(ms, s + 1, ep + 1)) != 0))
                return res;
            p = ep + 1; goto init;
        }
        case '*': {
            return max_expand(ms, s, p, ep);
        }
        case '+': {
            return (m ? max_expand(ms, s + 1, p, ep) : 0);
        }
        case '-': {
            return min_expand(ms, s, p, ep);
        }
        default: {
            if (!m) return 0;
            s++; p = ep; goto init;
        }
        }
    }
    }
}
#endif

#ifdef RANGE_LstrPatB
#pragma dont_inline on
const char* lmemfind(const char* s1, size_t l1, const char* s2, size_t l2) {
    if (l2 == 0) return s1;
    else if (l2 > l1) return 0;
    else {
        const char* init;
        l2--;
        l1 = l1 - l2;
        while (l1 > 0 && (init = (const char*)memchr(s1, *s2, l1)) != 0) {
            init++;
            if (memcmp(init, s2 + 1, l2) == 0)
                return init - 1;
            else {
                l1 -= init - s1;
                s1 = init;
            }
        }
        return 0;
    }
}

void push_onecapture(MatchState* ms, int i, const char* s, const char* e) {
    if (i >= ms->level) {
        if (i == 0)
            lua_pushlstring(ms->L, s, e - s);
        else
            luaL_error(ms->L, lstrStrings + 0x45);
    } else {
        ptrdiff_t l = ms->capture[i].len;
        if (l == CAP_UNFINISHED) luaL_error(ms->L, lstrStrings + 0xFE);
        if (l == CAP_POSITION)
            lua_pushinteger(ms->L, ms->capture[i].init - ms->src_init + 1);
        else
            lua_pushlstring(ms->L, ms->capture[i].init, l);
    }
}

int push_captures(MatchState* ms, const char* s, const char* e) {
    int i;
    int nlevels = (ms->level == 0 && s) ? 1 : ms->level;
    luaL_checkstack(ms->L, nlevels, lstrStrings + 0xC9);
    for (i = 0; i < nlevels; i++)
        push_onecapture(ms, i, s, e);
    return nlevels;
}

int str_find_aux(ScriptState* L, int find) {
    size_t l1, l2;
    const char* s = luaL_checklstring(L, 1, &l1);
    const char* p = luaL_checklstring(L, 2, &l2);
    ptrdiff_t init = posrelat(luaL_optinteger(L, 3, 1), l1) - 1;
    if (init < 0) init = 0;
    else if ((size_t)(init) > l1) init = (ptrdiff_t)l1;
    if (find && (lua_toboolean(L, 4) || strpbrk(p, SPECIALS) == 0)) {
        const char* s2 = lmemfind(s + init, l1 - init, p, l2);
        if (s2) {
            lua_pushinteger(L, s2 - s + 1);
            lua_pushinteger(L, s2 - s + l2);
            return 2;
        }
    } else {
        MatchState ms;
        int anchor = (*p == '^') ? (p++, 1) : 0;
        const char* s1 = s + init;
        ms.L = L;
        ms.src_init = s;
        ms.src_end = s + l1;
        do {
            const char* res;
            ms.level = 0;
            if ((res = match(&ms, s1, p)) != 0) {
                if (find) {
                    lua_pushinteger(L, s1 - s + 1);
                    lua_pushinteger(L, res - s);
                    return push_captures(&ms, 0, 0) + 2;
                } else
                    return push_captures(&ms, s1, res);
            }
        } while (s1++ < ms.src_end && !anchor);
    }
    lua_pushnil(L);
    return 1;
}

int str_find(ScriptState* L) {
    return str_find_aux(L, 1);
}

int str_match(ScriptState* L) {
    return str_find_aux(L, 0);
}

int gmatch_aux(ScriptState* L) {
    MatchState ms;
    size_t ls;
    const char* s = lua_tolstring(L, lua_upvalueindex(1), &ls);
    const char* p = lua_tolstring(L, lua_upvalueindex(2), 0);
    const char* src;
    ms.L = L;
    ms.src_init = s;
    ms.src_end = s + ls;
    for (src = s + (size_t)lua_tointeger(L, lua_upvalueindex(3));
         src <= ms.src_end;
         src++) {
        const char* e;
        ms.level = 0;
        if ((e = match(&ms, src, p)) != 0) {
            ptrdiff_t newstart = e - s;
            if (e == src) newstart++;
            lua_pushinteger(L, newstart);
            lua_replace(L, lua_upvalueindex(3));
            return push_captures(&ms, src, e);
        }
    }
    return 0;
}

int gmatch(ScriptState* L) {
    luaL_checklstring(L, 1, 0);
    luaL_checklstring(L, 2, 0);
    lua_settop(L, 2);
    lua_pushinteger(L, 0);
    lua_pushcclosure(L, gmatch_aux, 3);
    return 1;
}

int gfind_nodef(ScriptState* L) {
    return luaL_error(L, lstrStrings + 0x11C);
}
#endif

#ifdef RANGE_LstrAddS
#pragma dont_inline off
void add_s(MatchState* ms, luaL_Buffer* b, const char* s, const char* e) {
    size_t l, i;
    const char* news = lua_tolstring(ms->L, 3, &l);
    for (i = 0; i < l; i++) {
        if (news[i] != '%')
            luaL_addchar(b, news[i]);
        else {
            i++;
            if (!isdigit(uchar(news[i])))
                luaL_addchar(b, news[i]);
            else if (news[i] == '0')
                luaL_addlstring(b, s, e - s);
            else {
                push_onecapture(ms, news[i] - '1', s, e);
                luaL_addvalue(b);
            }
        }
    }
}
#endif

#ifdef RANGE_LstrAddValue
#pragma dont_inline on
void add_value(MatchState* ms, luaL_Buffer* b, const char* s, const char* e) {
    ScriptState* L = ms->L;
    switch (lua_type(L, 3)) {
    case LUA_TNUMBER:
    case LUA_TSTRING: {
        add_s(ms, b, s, e);
        return;
    }
    case LUA_TFUNCTION: {
        int n;
        lua_pushvalue(L, 3);
        n = push_captures(ms, s, e);
        lua_call(L, n, 1);
        break;
    }
    case LUA_TTABLE: {
        push_onecapture(ms, 0, s, e);
        lua_gettable(L, 3);
        break;
    }
    }
    if (!lua_toboolean(L, -1)) {
        lua_settop(L, -(1) - 1);
        lua_pushlstring(L, s, e - s);
    } else if (!lua_isstring(L, -1)) {
        luaL_error(L, lstrStrings + 0x14A, lua_typename(L, lua_type(L, -1)));
    }
    luaL_addvalue(b);
}
#endif

}
