// Construct a 16-byte object: zero +4, +8, +0xC and set vptr at +0.

extern "C" {
extern void* ObjVtbl;

struct SmallZero16 {
    void* vptr;
    unsigned int w04;
    unsigned int w08;
    unsigned int w0C;
};

SmallZero16* InitSmallZero16(SmallZero16* self)
{
    self->w0C = 0;
    self->w04 = 0;
    self->w08 = 0;
    self->vptr = &ObjVtbl;
    return self;
}
}
