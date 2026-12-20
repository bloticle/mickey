typedef unsigned long size_t;
#define NULL ((void *)0)

typedef unsigned long __uint32;
typedef unsigned short __uint16;
typedef unsigned char __uint8;

extern size_t strlen(const char *str);
extern void *malloc(size_t size);
extern void free(void *ptr);
extern int sprintf(char *s, const char *format, ...);

struct _loc_coll_cmpt {
    char CmptName[8];
    int char_start_value;
    int char_coll_tab_size;
    short char_spec_accents;
    unsigned short *char_coll_table_ptr;
    unsigned short *wchar_coll_seq_ptr;
};

struct __locale {
    struct __locale *next_locale;
    char locale_name[48];
    struct _loc_coll_cmpt *coll_cmpt_ptr;
    /* other fields omitted */
};

extern struct __locale _current_locale;

#define K1 0x80808080
#define K2 0xfefefeff

#define __max_errstr 40

char *strcpy(char *dst, const char *src)
{
    register unsigned char *destb, *fromb;
    register unsigned long w, t, align;
    register unsigned long k1;
    register unsigned long k2;

    fromb = (unsigned char *)src;
    destb = (unsigned char *)dst;

    if ((align = ((unsigned long)fromb & 3)) != ((unsigned long)destb & 3))
        goto bytecopy;

    if (align) {
        if ((*destb = *fromb) == 0)
            return dst;
        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0)
                return dst;
        }
        ++destb;
        ++fromb;
    }

    k1 = K1;
    k2 = K2;

    w = *((unsigned long *)fromb);
    t = w + k2;
    t &= ~w;
    t &= k1;
    if (t)
        goto bytecopy;
    --((unsigned long *)destb);

    do {
        *(++((unsigned long *)destb)) = w;
        w = *(++((unsigned long *)fromb));
        t = w + k2;
        t &= ~w;
        t &= k1;
        if (t)
            goto adjust;
    } while (1);

adjust:
    ++((unsigned long *)destb);
bytecopy:
    if ((*destb = *fromb) == 0)
        return dst;
    do {
        if ((*(++destb) = *(++fromb)) == 0)
            return dst;
    } while (1);
}

char *strncpy(char *dst, const char *src, size_t n)
{
    const unsigned char *p = (const unsigned char *)src - 1;
    unsigned char *q = (unsigned char *)dst - 1;

    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            while (--n)
                *++q = 0;
            break;
        }
    }
    return dst;
}

char *strcat(char *dst, const char *src)
{
    const unsigned char *p = (const unsigned char *)src - 1;
    unsigned char *q = (unsigned char *)dst - 1;

    while (*++q)
        ;
    q--;
    while ((*++q = *++p) != 0)
        ;
    return dst;
}

char *strncat(char *dst, const char *src, size_t n)
{
    const unsigned char *p = (const unsigned char *)src - 1;
    unsigned char *q = (unsigned char *)dst - 1;

    while (*++q)
        ;
    q--;
    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            q--;
            break;
        }
    }
    *++q = 0;
    return dst;
}

int strcmp(const char *str1, const char *str2)
{
    register unsigned char *left = (unsigned char *)str1;
    register unsigned char *right = (unsigned char *)str2;
    unsigned long align, l1, r1, x;

    l1 = *left;
    r1 = *right;
    if (l1 - r1)
        return l1 - r1;

    if ((align = ((unsigned long)left & 3)) != ((unsigned long)right & 3))
        goto bytecopy;
    if (align) {
        if (l1 == 0)
            return 0;
        for (align = 3 - align; align; align--) {
            l1 = *(++left);
            r1 = *(++right);
            if (l1 - r1)
                return l1 - r1;
            if (l1 == 0)
                return 0;
        }
        left++;
        right++;
    }

    l1 = *(unsigned long *)left;
    r1 = *(unsigned long *)right;
    x = l1 + K2;
    x &= ~l1;
    if (x & K1)
        goto tail;
    while (l1 == r1) {
        l1 = *(++((unsigned long *)left));
        r1 = *(++((unsigned long *)right));
        x = l1 + K2;
        if (x & K1)
            break;
    }

tail:
    l1 = *left;
    r1 = *right;
    if (l1 - r1)
        return l1 - r1;
bytecopy:
    if (l1 == 0)
        return 0;
    do {
        l1 = *(++left);
        r1 = *(++right);
        if (l1 - r1)
            return l1 - r1;
    } while (l1);
    return 0;
}

int strncmp(const char *str1, const char *str2, size_t n)
{
    const unsigned char *p1 = (const unsigned char *)str1 - 1;
    const unsigned char *p2 = (const unsigned char *)str2 - 1;
    unsigned long c1, c2;

    n++;
    while (--n) {
        if ((c1 = *++p1) != (c2 = *++p2))
            return c1 - c2;
        else if (!c1)
            break;
    }
    return 0;
}

char *strchr(const char *str, int chr)
{
    const unsigned char *p = (const unsigned char *)str - 1;
    unsigned long c = (chr & 0xff);
    unsigned long ch;

    while ((ch = *++p) != 0) {
        if (ch == c)
            return (char *)p;
    }
    return c ? 0 : (char *)p;
}

size_t strxfrm(char *str1, const char *str2, size_t n);

int strcoll(const char *str1, const char *str2)
{
    int i;
    char *str1coll;
    char *str2coll;
    int res;
    int len1, len2;

    len1 = __max_errstr;
    len1 = 3 * (strlen(str1) + 1);
    len2 = 3 * (strlen(str2) + 1);
    str1coll = malloc(len1);
    str2coll = malloc(len2);
    i = strxfrm(str1coll, str1, len1);
    i = strxfrm(str2coll, str2, len2);
    res = strcmp(str1coll, str2coll);
    free(str1coll);
    free(str2coll);
    return res;
}

size_t strxfrm(char *str1, const char *str2, size_t n)
{
    int len = strlen(str2);
    unsigned char *chptr;
    unsigned char *collptr;
    unsigned char *weight1;
    unsigned char *weight2;
    unsigned char *wt1ptr, *wt2ptr, *tempptr;
    struct __locale *current_locale_ptr;
    int offset;
    int tabsize;
    int i;
    unsigned short ch;
    int chrval;
    size_t reslen;
    unsigned char *localstr1 = malloc(3 * (strlen(str2) + 1));

    current_locale_ptr = &_current_locale;
    offset = current_locale_ptr->coll_cmpt_ptr->char_start_value;
    tabsize = current_locale_ptr->coll_cmpt_ptr->char_coll_tab_size;
    chptr = (unsigned char *)str2;
    collptr = localstr1;
    weight1 = malloc(len);
    weight2 = malloc(len);
    for (wt1ptr = weight1; wt1ptr < weight1 + len; wt1ptr++)
        *wt1ptr = 0;
    for (wt2ptr = weight2; wt2ptr < weight2 + len; wt2ptr++)
        *wt2ptr = 0;
    wt1ptr = weight1;
    wt2ptr = weight2;

    for (i = 0; i < strlen(str2); i++) {
        chrval = *chptr++;
        if ((chrval >= offset) && (chrval <= offset + tabsize)) {
            ch = *(current_locale_ptr->coll_cmpt_ptr->char_coll_table_ptr + (chrval - offset));
            if (ch != 0) {
                *collptr++ = (unsigned char)(ch & 0x00ff);
                if ((ch & 0x0f00) != 0)
                    *wt1ptr++ = (unsigned char)((ch & 0x0f00) >> 8);
                if ((ch & 0xf000) != 0)
                    *wt2ptr++ = (unsigned char)((ch & 0xf000) >> 12);
            }
        }
    }

    if (current_locale_ptr->coll_cmpt_ptr->char_spec_accents) {
        for (tempptr = wt1ptr - 1; tempptr >= weight1; tempptr--)
            *collptr++ = *tempptr;
    } else {
        for (tempptr = weight1; tempptr < wt1ptr; tempptr++)
            *collptr++ = *tempptr;
    }

    for (tempptr = weight2; tempptr < wt2ptr; tempptr++)
        *collptr++ = *tempptr;

    *collptr = '\0';
    free(weight1);
    free(weight2);
    reslen = strlen((char *)localstr1);
    if (str1 != NULL)
        strncpy(str1, (char *)localstr1, n);
    free(localstr1);
    return reslen;
}

char *strrchr(const char *str, int chr)
{
    const unsigned char *p = (const unsigned char *)str - 1;
    const unsigned char *q = 0;
    unsigned long c = (chr & 0xff);
    unsigned long ch;

    while ((ch = *++p) != 0) {
        if (ch == c)
            q = p;
    }
    if (q)
        return (char *)q;
    return c ? 0 : (char *)p;
}

typedef unsigned char char_map[32];

#define set_char_map(map, ch) map[(unsigned char)(ch) >> 3] |= (unsigned char)(1 << ((ch) & 7))
#define tst_char_map(map, ch) (map[(unsigned char)(ch) >> 3] & (unsigned char)(1 << ((ch) & 7)))

char *strpbrk(const char *str, const char *set)
{
    const unsigned char *p;
    int c;
    char_map map = {0};

    p = (const unsigned char *)set - 1;
    while ((c = *++p) != 0)
        set_char_map(map, c);

    p = (const unsigned char *)str - 1;
    while ((c = *++p) != 0) {
        if (tst_char_map(map, c))
            return (char *)p;
    }
    return NULL;
}

size_t strspn(const char *str, const char *set)
{
    const unsigned char *p;
    int c;
    char_map map = {0};

    p = (const unsigned char *)set - 1;
    while ((c = *++p) != 0)
        set_char_map(map, c);

    p = (const unsigned char *)str - 1;
    while ((c = *++p) != 0) {
        if (!tst_char_map(map, c))
            break;
    }
    return (size_t)(p - (const unsigned char *)str);
}

size_t strcspn(const char *str, const char *set)
{
    const unsigned char *p;
    int c;
    char_map map = {0};

    p = (const unsigned char *)set - 1;
    while ((c = *++p) != 0)
        set_char_map(map, c);

    p = (const unsigned char *)str - 1;
    while ((c = *++p) != 0) {
        if (tst_char_map(map, c))
            break;
    }
    return (size_t)(p - (const unsigned char *)str);
}

char *strtok(char *str, const char *set)
{
    unsigned char *p, *q;
    extern unsigned char __empty_str[];
    static unsigned char *__strtok_n = __empty_str;
    static unsigned char *__strtok_s = __empty_str;
    static const char * const _pad = "";
    int c;
    char_map map = {0};

    if (str)
        __strtok_s = (unsigned char *)str;

    p = (unsigned char *)set - 1;
    while ((c = *++p) != 0)
        set_char_map(map, c);

    p = __strtok_s - 1;
    while ((c = *++p) != 0) {
        if (!tst_char_map(map, c))
            break;
    }
    if (!c) {
        __strtok_s = __strtok_n;
        return NULL;
    }

    q = p;
    while ((c = *++p) != 0) {
        if (tst_char_map(map, c))
            break;
    }
    if (!c)
        __strtok_s = __strtok_n;
    else {
        __strtok_s = p + 1;
        *p = 0;
    }
    return (char *)q;
}

char *strstr(const char *str, const char *pat)
{
    unsigned char *s1 = (unsigned char *)str - 1;
    unsigned char *p1 = (unsigned char *)pat;
    unsigned char firstc, c1, c2;

    if ((pat == NULL) || (!(firstc = *p1)))
        return (char *)str;

    while ((c1 = *++s1) != 0) {
        if (c1 == firstc) {
            const unsigned char *s2 = s1 - 1;
            const unsigned char *p2 = p1 - 1;
            do {
                c1 = *++s2;
                c2 = *++p2;
            } while (c1 == c2 && c1);
            if (!c2)
                return (char *)s1;
        }
    }
    return NULL;
}

char *__strerror(int errnum, char *str);

char *strerror(int errnum)
{
    static char errstr[__max_errstr];
    return __strerror(errnum, errstr);
}

#define ENOERR 0
#define EPERM 1
#define ENOENT 2
#define ESRCH 3
#define EINTR 4
#define EIO 5
#define ENXIO 6
#define E2BIG 7
#define ENOEXEC 8
#define EBADF 9
#define ECHILD 10
#define EAGAIN 11
#define ENOMEM 12
#define EACCES 13
#define EFAULT 14
#define EBUSY 16
#define EEXIST 17
#define EXDEV 18
#define ENODEV 19
#define ENOTDIR 20
#define EISDIR 21
#define EINVAL 22
#define ENFILE 23
#define EMFILE 24
#define ENOTTY 25
#define ESIGPARM 26
#define EFBIG 27
#define ENOSPC 28
#define ESPIPE 29
#define EROFS 30
#define EMLINK 31
#define EPIPE 32
#define EDOM 33
#define ERANGE 34
#define EDEADLK 35
#define ENAMETOOLONG 36
#define ENOSYS 38
#define ENOTEMPTY 39
#define EFPOS 40
#define ENOLCK 77
#define EILSEQ 88
#define EUNKNOWN 99

char *__strerror(int errnum, char *str)
{
    switch (errnum) {
    case E2BIG:        strcpy(str, "Argument list too long"); break;
    case EACCES:       strcpy(str, "Permission denied"); break;
    case EAGAIN:       strcpy(str, "Resource temporarily unavailable"); break;
    case EBADF:        strcpy(str, "Bad file descriptor"); break;
    case EBUSY:        strcpy(str, "Device busy"); break;
    case ECHILD:       strcpy(str, "No child processes"); break;
    case EDEADLK:      strcpy(str, "Resource deadlock avoided"); break;
    case EDOM:         strcpy(str, "Numerical argument out of domain"); break;
    case EEXIST:       strcpy(str, "File exists"); break;
    case EFAULT:       strcpy(str, "Bad address"); break;
    case EFBIG:        strcpy(str, "File too large"); break;
    case EFPOS:        strcpy(str, "File Position Error"); break;
    case EILSEQ:       strcpy(str, "Wide character encoding error"); break;
    case EINTR:        strcpy(str, "Interrupted system call"); break;
    case EINVAL:       strcpy(str, "Invalid argument"); break;
    case EIO:          strcpy(str, "Input/output error"); break;
    case EISDIR:       strcpy(str, "Is a directory"); break;
    case EMFILE:       strcpy(str, "Too many open files"); break;
    case EMLINK:       strcpy(str, "Too many links"); break;
    case ENAMETOOLONG: strcpy(str, "File name too long"); break;
    case ENFILE:       strcpy(str, "Too many open files in system"); break;
    case ENODEV:       strcpy(str, "Operation not supported by device"); break;
    case ENOENT:       strcpy(str, "No such file or directory"); break;
    case ENOERR:       strcpy(str, "No error detected"); break;
    case ENOEXEC:      strcpy(str, "Exec format error"); break;
    case ENOLCK:       strcpy(str, "No locks available"); break;
    case ENOMEM:       strcpy(str, "Cannot allocate memory"); break;
    case ENOSPC:       strcpy(str, "No space left on device"); break;
    case ENOSYS:       strcpy(str, "Function not implemented"); break;
    case ENOTDIR:      strcpy(str, "Not a directory"); break;
    case ENOTEMPTY:    strcpy(str, "Directory not empty"); break;
    case ENOTTY:       strcpy(str, "Inappropriate ioctl for device"); break;
    case ENXIO:        strcpy(str, "Device not configured"); break;
    case EPERM:        strcpy(str, "Operation not permitted"); break;
    case EPIPE:        strcpy(str, "Broken pipe"); break;
    case ERANGE:       strcpy(str, "Result too large"); break;
    case EROFS:        strcpy(str, "Read-only file system"); break;
    case ESIGPARM:     strcpy(str, "Signal error"); break;
    case ESPIPE:       strcpy(str, "Illegal seek"); break;
    case ESRCH:        strcpy(str, "No such process"); break;
    case EUNKNOWN:     strcpy(str, "Unknown error"); break;
    case EXDEV:        strcpy(str, "Cross-device link"); break;
    default:           sprintf(str, "Unknown Error (%d)", errnum); break;
    }
    return str;
}
