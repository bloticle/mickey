// If self != 0, set self->h6 = 1 and self->vptr = &Vtbl.

extern "C" {
extern void* VtblSym;

struct ObjH6Opt {
    void* vptr;
    unsigned short h4;
    unsigned short h6;
};

void InitObjH6IfNonNull(ObjH6Opt* self)
{
    if (self != 0) {
        self->h6 = 1;
        self->vptr = &VtblSym;
    }
}
}
