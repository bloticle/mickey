// Install vptr = &Vtbl, call Init4(self + 4, arg2), set self->w8 = arg1, return self.

extern "C" {
extern void* VtblSym;

struct Obj12Init {
    void* vptr;
    unsigned int w4;
    unsigned int w8;
};

void Init4(void* sub4, void* arg2);

Obj12Init* InitObj12VtblAndSub4(Obj12Init* self, unsigned int arg1, void* arg2)
{
    self->vptr = &VtblSym;
    Init4(&self->w4, arg2);
    self->w8 = arg1;
    return self;
}
}
