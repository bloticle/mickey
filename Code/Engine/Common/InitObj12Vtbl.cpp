// Initialize a 12-byte object with vptr = &Vtbl, w4 = a, w8 = b.

extern "C" {
extern void* VtblSym;

struct Obj12Vtbl {
    void* vptr;
    unsigned int w4;
    unsigned int w8;
};

void InitObj12Vtbl(Obj12Vtbl* self, unsigned int a, unsigned int b)
{
    self->w4 = a;
    self->vptr = &VtblSym;
    self->w8 = b;
}
}
