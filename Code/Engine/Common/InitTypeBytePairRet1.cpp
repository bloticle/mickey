// Initialize a small descriptor (word type, byte 1, byte 0) and return 1.

extern "C" {
struct Desc {
    unsigned int type;
    unsigned char flagA;
    unsigned char flagB;
};

int InitTypeBytePairRet1(void* unused, Desc* out)
{
    (void)unused;
    out->type = CONST_VAL;
    out->flagA = 1;
    out->flagB = 0;
    return 1;
}
}
