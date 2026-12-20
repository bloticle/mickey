typedef int ptrdiff_t;
#define NULL 0

struct __locale_cmap {
    char pad[0x08];
    const unsigned short *ctype_map;
    char pad2[0x04];
    const unsigned char *lower_map;
};

struct __locale {
    char pad[0x38];
    struct __locale_cmap *cmap;
};

extern struct __locale _current_locale;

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
