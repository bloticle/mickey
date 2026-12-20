typedef unsigned short wchar_t;

struct __locale {
    char pad[0x38];
    struct {
        char pad[0x10];
        const unsigned char *lower_map_ptr;
        const unsigned char *upper_map_ptr;
        const wchar_t *wlower_map_ptr;
        const wchar_t *wupper_map_ptr;
    } *ctype_cmpt_ptr;
};

extern struct __locale _current_locale;

static __inline wchar_t msl_towupper(wchar_t c) {
    return (c >= 0x100) ? c : _current_locale.ctype_cmpt_ptr->wupper_map_ptr[c];
}

int wcsicmp(const wchar_t *s1, const wchar_t *s2) {
    wchar_t c1, c2;
    for (;;) {
        c1 = msl_towupper(*s1++);
        c2 = msl_towupper(*s2++);
        if (c1 < c2)
            return -1;
        if (c1 > c2)
            return 1;
        if (c1 == 0)
            return 0;
    }
}
