/* SEME4Q .init, 0x8000429C through 0x8000437F. */
typedef unsigned long size_t;

#ifdef __MWERKS__
#pragma section code_type ".init"
#endif

void __fill_mem(void *dst, int value, size_t size)
{
    unsigned char *p;
    unsigned long pattern = (unsigned char)value;
    unsigned long *words;
    unsigned long count;

    p = (unsigned char *)dst - 1;
    if (size >= 32) {
        /* Advance to the first aligned word. Both cursors use pre-increment. */
        count = ~(unsigned long)p & 3;
        if (count) {
            size -= count;
            do {
                *++p = (unsigned char)pattern;
            } while (--count);
        }

        if (pattern)
            pattern = (pattern | (pattern << 8)) | ((pattern << 24) | (pattern << 16));

        words = (unsigned long *)(p - 3);
        count = size >> 5;
        if (count) {
            do {
                *++words = pattern;
                *++words = pattern;
                *++words = pattern;
                *++words = pattern;
                *++words = pattern;
                *++words = pattern;
                *++words = pattern;
                *++words = pattern;
            } while (--count);
        }

        count = (size >> 2) & 7;
        if (count) {
            do {
                *++words = pattern;
            } while (--count);
        }

        p = (unsigned char *)words + 3;
        size &= 3;
    }

    if ((long)size) {
        do {
            *++p = (unsigned char)pattern;
        } while (--size);
    }
}

void *memset(void *dst, int value, size_t size)
{
    __fill_mem(dst, value, size);
    return dst;
}
