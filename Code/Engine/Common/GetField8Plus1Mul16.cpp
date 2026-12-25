// Return (self->w8 + 1) * 16.

extern "C" {
struct ObjWith8 {
    unsigned int pad00[2];
    unsigned int w8;
};

unsigned int GetField8Plus1Mul16(ObjWith8* self)
{
    return (self->w8 + 1) * 16;
}
}
