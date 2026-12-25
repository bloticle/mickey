// Init 12-byte obj: h6 = 1, vptr = &Vtbl, w8 = a.

extern "C" {
extern void* VtblSym;

struct ObjH6Vtbl {
    void* vptr;
    unsigned short h4;
    unsigned short h6;
    unsigned int w8;
};

void InitObjH6OneVtbl(ObjH6Vtbl* self, unsigned int a)
{
    self->h6 = 1;
    self->vptr = &VtblSym;
    self->w8 = a;
}
}
