// Zero fields w0, w4, w8, bC, bD.

extern "C" {
struct ZeroObjE {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned char bC;
    unsigned char bD;
};

void ZeroStructE(ZeroObjE* self)
{
    self->w0 = 0;
    self->w4 = 0;
    self->w8 = 0;
    self->bC = 0;
    self->bD = 0;
}
}
