struct __locale {
    char pad[0x38];
    struct {
        char pad[0x10];
        const unsigned char *lower_map_ptr;
    } *ctype_cmpt_ptr;
};

extern struct __locale _current_locale;

static __inline int msl_tolower(int c) {
    return (c < 0 || c >= 0x100) ? c : _current_locale.ctype_cmpt_ptr->lower_map_ptr[c];
}

char *strlwr(char *string) {
    char *s = string;
    while (*s) {
        *s = (char)msl_tolower(*s);
        s++;
    }
    return string;
}

int stricmp(const char *s1, const char *s2) {
    char c1, c2;
    for (;;) {
        c1 = (char)msl_tolower(*s1++);
        c2 = (char)msl_tolower(*s2++);
        if (c1 < c2)
            return -1;
        if (c1 > c2)
            return 1;
        if (c1 == 0)
            return 0;
    }
}
