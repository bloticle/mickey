// Construct a small object: set vptr at +0 and zero fields at +8 and +0xC.

extern "C" {
extern void* ObjVtbl;

struct SmallObj16 {
    void* vptr;
    unsigned int pad04;
    unsigned int w08;
    unsigned int w0C;
};

SmallObj16* InitSmallObj16(SmallObj16* self)
{
    self->vptr = &ObjVtbl;
    self->w08 = 0;
    self->w0C = 0;
    return self;
}
}
