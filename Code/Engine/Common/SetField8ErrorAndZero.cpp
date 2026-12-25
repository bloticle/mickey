// Set field at +8 to 0x80000001 and return 0.

extern "C" {
struct ObjWith8 {
    unsigned int pad00[2];
    unsigned int w8;
};

int SetField8ErrorAndZero(ObjWith8* self)
{
    self->w8 = 0x80000001u;
    return 0;
}
}
