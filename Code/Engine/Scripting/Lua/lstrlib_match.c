typedef int ptrdiff_t;
#define NULL 0

typedef struct lua_State lua_State;
#define LUA_MAXCAPTURES 32
#define CAP_UNFINISHED -1
#define CAP_POSITION -2

typedef struct MatchState {
    const char *src_init;
    const char *src_end;
    lua_State *L;
    int level;
    struct {
        const char *init;
        ptrdiff_t len;
    } capture[LUA_MAXCAPTURES];
} MatchState;

struct __locale_cmap {
    char pad[0x08];
    const unsigned short *ctype_map;
};

struct __locale {
    char pad[0x38];
    struct __locale_cmap *cmap;
};

extern struct __locale _current_locale;
extern const char lstrStrings[];

#define __msl_isctype(c, mask) (((int)(c) < 0 || (int)(c) >= 0x100) ? 0 : (_current_locale.cmap->ctype_map[(int)(c)] & (mask)))
static inline int __msl_isdigit(int c) { return __msl_isctype(c, 0x0008); }
#define isdigit(c) __msl_isdigit(c)
#define uchar(c) ((unsigned char)(c))

extern int luaL_error(lua_State *L, const char *fmt, ...);
extern const char *classend(MatchState *ms, const char *p);
extern int matchbracketclass(int c, const char *p, const char *ec);
extern int singlematch(int c, const char *p, const char *ep);
extern const char *matchbalance(MatchState *ms, const char *s, const char *p);
extern const char *max_expand(MatchState *ms, const char *s, const char *p, const char *ep);
extern const char *min_expand(MatchState *ms, const char *s, const char *p, const char *ep);
extern const char *start_capture(MatchState *ms, const char *s, const char *p, int what);
extern const char *end_capture(MatchState *ms, const char *s, const char *p);
extern const char *match_capture(MatchState *ms, const char *s, int l);

const char *match(MatchState *ms, const char *s, const char *p) {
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
            if (s == NULL) return NULL;
            p += 4; goto init;
        }
        case 'f': {
            const char *ep; char previous;
            p += 2;
            if (*p != '[')
                luaL_error(ms->L, lstrStrings + 0xDB);
            ep = classend(ms, p);
            previous = (s == ms->src_init) ? '\0' : *(s - 1);
            if (matchbracketclass(uchar(previous), p, ep - 1) ||
                !matchbracketclass(uchar(*s), p, ep - 1)) return NULL;
            p = ep; goto init;
        }
        default: {
            if (isdigit(uchar(*(p + 1)))) {
                s = match_capture(ms, s, uchar(*(p + 1)));
                if (s == NULL) return NULL;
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
            return (s == ms->src_end) ? s : NULL;
        else goto dflt;
    }
    default: dflt: {
        const char *ep = classend(ms, p);
        int m = s < ms->src_end && singlematch(uchar(*s), p, ep);
        switch (*ep) {
        case '?': {
            const char *res;
            if (m && ((res = match(ms, s + 1, ep + 1)) != NULL))
                return res;
            p = ep + 1; goto init;
        }
        case '*': {
            return max_expand(ms, s, p, ep);
        }
        case '+': {
            return (m ? max_expand(ms, s + 1, p, ep) : NULL);
        }
        case '-': {
            return min_expand(ms, s, p, ep);
        }
        default: {
            if (!m) return NULL;
            s++; p = ep; goto init;
        }
        }
    }
    }
}
