typedef double lua_Number;

extern double strtod(const char *nptr, char **endptr);
extern unsigned long strtoul(const char *nptr, char **endptr, int base);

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

int luaO_str2d(const char *s, lua_Number *result) {
    char *endptr;
    *result = strtod(s, &endptr);
    if (endptr == s) return 0;
    if (*endptr == 'x' || *endptr == 'X')
        *result = (lua_Number)strtoul(s, &endptr, 16);
    if (*endptr == '\0') return 1;
    while (isspace((unsigned char)(*endptr))) endptr++;
    if (*endptr != '\0') return 0;
    return 1;
}
