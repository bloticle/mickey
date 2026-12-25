// Init 8-byte object: w4 = 0, vptr = &Vtbl.

extern "C" {
extern void* VtblSym;

struct Obj8VtblZ {
    void* vptr;
    unsigned int w4;
};

void InitObj8VtblZero(Obj8VtblZ* self)
{
    self->w4 = 0;
    self->vptr = &VtblSym;
}
}
