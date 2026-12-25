// Return 1 if byte at +0x38 is non-zero, else 2.

extern "C" {
struct Obj38B {
    unsigned char pad00[0x38];
    unsigned char b38;
};

int Select1Or2ByByte38(const Obj38B* self)
{
    int ret = 2;
    if (self->b38 != 0) {
        ret = 1;
    }
    return ret;
}
}
