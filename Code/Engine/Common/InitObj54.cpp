// Init fields w0=a, w4=(d-1)*2, w4C=b, w50=(d-1)*2.

extern "C" {
struct Obj54 {
    unsigned int w0;
    unsigned int w4;
    unsigned char pad08[0x44];
    unsigned int w4C;
    unsigned int w50;
};

void InitObj54(Obj54* self, unsigned int a, unsigned int b, unsigned int /*c*/, unsigned int d)
{
    unsigned int v = (d - 1) * 2;
    self->w0 = a;
    self->w4 = v;
    self->w4C = b;
    self->w50 = v;
}
}
