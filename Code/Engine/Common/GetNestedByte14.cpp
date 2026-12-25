// Return self->p24 ? self->p24->b14 : 0.

extern "C" {
struct Inner14 {
    unsigned char pad00[0x14];
    unsigned char b14;
};

struct Outer24 {
    unsigned char pad00[0x24];
    Inner14* p24;
};

unsigned char GetNestedByte14(Outer24* self)
{
    Inner14* p = self->p24;
    if (p != 0) {
        return p->b14;
    }
    return 0;
}
}
