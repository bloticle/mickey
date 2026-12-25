// If self->w38 != 0, construct a 0x18-byte guard buffer, call Apply(&pair, &buf), and destroy buf.

extern "C" {
struct Owner34 {
    unsigned char pad00[0x34];
    unsigned int w34;
    unsigned int w38;
};

struct Pair8 {
    unsigned int w0;
    unsigned int w4;
};

void CtorBuf(void* buf);
void ApplyPairBuf(Pair8* pair, void* buf);
void DtorBuf(void* buf, int flags);

void ApplyWithTempBuf(Owner34* self)
{
    if (self->w38 != 0) {
        Pair8 pair;
        pair.w0 = self->w34;
        pair.w4 = self->w38;
        unsigned char buf[0x18];
        CtorBuf(buf);
        ApplyPairBuf(&pair, buf);
        DtorBuf(buf, -1);
    }
}
}
