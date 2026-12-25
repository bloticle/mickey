// Compare two records by (u16@0, u32@4, u32@8), then u32@0x10.

extern "C" {
struct KeyRec14 {
    unsigned short h0;
    unsigned short pad2;
    unsigned int w4;
    unsigned int w8;
    unsigned int padC;
    unsigned int w10;
};

static inline int KeyEqualHeader(const KeyRec14* a, const KeyRec14* b)
{
    return a->h0 == b->h0 && a->w4 == b->w4 && a->w8 == b->w8;
}

int KeyRec14Equal(const KeyRec14* a, const KeyRec14* b)
{
    if (KeyEqualHeader(a, b)) {
        return b->w10 == a->w10;
    }
    return 0;
}
}
