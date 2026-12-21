typedef unsigned long size_t;

#define cps  ((unsigned char *) src)
#define cpd  ((unsigned char *) dst)
#define lps  ((unsigned long *) src)
#define lpd  ((unsigned long *) dst)
#define deref_auto_inc(p) *++(p)

void __copy_longs_rev_aligned(void * dst, const void * src, size_t n)
{
    unsigned long i;

    cpd = cpd + n;
    cps = cps + n;

    i = ((unsigned long) dst) & 3;
    if (i)
    {
        n -= i;
        do
            *--cpd = *--cps;
        while (--i);
    }

    i = n >> 5;
    if (i)
        do
        {
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
        }
        while (--i);

    i = (n & 31) >> 2;
    if (i)
        do
            *--lpd = *--lps;
        while (--i);

    n &= 3;
    if (n)
        do
            *--cpd = *--cps;
        while (--n);
}

void __copy_longs_unaligned(void * dst, const void * src, size_t n)
{
    unsigned long i, v1, v2;
    unsigned int  src_offset, left_shift, right_shift;

    i = (-(unsigned long) dst) & 3;
    cps = cps - 1;
    cpd = cpd - 1;
    if (i)
    {
        n -= i;
        do
            deref_auto_inc(cpd) = deref_auto_inc(cps);
        while (--i);
    }

    src_offset = ((unsigned int) (cps + 1)) & 3;
    left_shift  = src_offset << 3;
    right_shift = 32 - left_shift;

    cps = cps - src_offset;
    cpd = cpd - 3;
    i = n >> 3;
    v1 = *(unsigned long *)(cps += 1);
    do
    {
        v2 = deref_auto_inc(lps);
        deref_auto_inc(lpd) = (v1 << left_shift) | (v2 >> right_shift);
        v1 = deref_auto_inc(lps);
        deref_auto_inc(lpd) = (v2 << left_shift) | (v1 >> right_shift);
    }
    while (--i);

    if (n & 4)
    {
        v2 = deref_auto_inc(lps);
        deref_auto_inc(lpd) = (v1 << left_shift) | (v2 >> right_shift);
    }

    n &= 3;
    cps = cps + 3;
    cpd = cpd + 3;
    if (n)
    {
        cps -= (4 - src_offset);
        do
            deref_auto_inc(cpd) = deref_auto_inc(cps);
        while (--n);
    }
}

void __copy_longs_rev_unaligned(void * dst, const void * src, size_t n)
{
    unsigned long i, v1, v2;
    unsigned int  src_offset, left_shift, right_shift;

    cpd = cpd + n;
    cps = cps + n;

    i = ((unsigned long) dst) & 3;
    if (i)
    {
        n -= i;
        do
            *--cpd = *--cps;
        while (--i);
    }

    src_offset = ((unsigned int) cps) & 3;
    left_shift  = src_offset << 3;
    right_shift = 32 - left_shift;

    cps = cps + (4 - src_offset);

    i = n >> 3;
    v1 = *--lps;
    do
    {
        v2 = *--lps;
        *--lpd = (v2 << left_shift) | (v1 >> right_shift);
        v1 = *--lps;
        *--lpd = (v1 << left_shift) | (v2 >> right_shift);
    }
    while (--i);

    if (n & 4)
    {
        v2 = *--lps;
        *--lpd = (v2 << left_shift) | (v1 >> right_shift);
    }

    n &= 3;
    if (n)
    {
        cps = cps + src_offset;
        do
            *--cpd = *--cps;
        while (--n);
    }
}
