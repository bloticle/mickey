// Init 16-byte object: vptr = &Vtbl, zero w4, w8, wC.

extern "C" {
extern void* VtblSym;

struct Obj16Vtbl {
    void* vptr;
    unsigned int w4;
    unsigned int w8;
    unsigned int wC;
};

void InitObj16VtblZero(Obj16Vtbl* self)
{
    self->vptr = &VtblSym;
    self->w4 = 0;
    self->w8 = 0;
    self->wC = 0;
}
}
