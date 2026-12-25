// Return (self->w8 + 1) * 8.

extern "C" {
struct ObjWith8 {
    unsigned int pad00[2];
    unsigned int w8;
};

unsigned int GetField8Plus1Mul8(ObjWith8* self)
{
    return (self->w8 + 1) * 8;
}
}
