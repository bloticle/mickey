typedef unsigned short wchar_t;
typedef unsigned long size_t;

struct __locale {
    char pad[0x38];
    struct {
        char pad[0x18];
        const wchar_t *lower_map_ptr;
        const wchar_t *upper_map_ptr;
    } *ctype_cmpt_ptr;
};

extern struct __locale _current_locale;
extern void *memcpy(void *dst, const void *src, size_t n);

wchar_t towupper(wchar_t c) {
    return (c >= 0x100) ? c : _current_locale.ctype_cmpt_ptr->upper_map_ptr[c];
}

wchar_t towlower(wchar_t c) {
    return (c >= 0x100) ? c : _current_locale.ctype_cmpt_ptr->lower_map_ptr[c];
}

wchar_t *wmemcpy(wchar_t *dst, const wchar_t *src, size_t n) {
    return (wchar_t *)memcpy(dst, src, n * 2);
}

wchar_t *wmemchr(const wchar_t *src, wchar_t val, size_t n) {
    while (n) {
        if (*src == val)
            return (wchar_t *)src;
        src++;
        n--;
    }
    return 0;
}
