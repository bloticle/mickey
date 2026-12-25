// Init 8-byte object: w4 = a, vptr = &Vtbl.

extern "C" {
extern void* VtblSym;

struct Obj8Vtbl {
    void* vptr;
    unsigned int w4;
};

void InitObj8Vtbl(Obj8Vtbl* self, unsigned int a)
{
    self->w4 = a;
    self->vptr = &VtblSym;
}
}
