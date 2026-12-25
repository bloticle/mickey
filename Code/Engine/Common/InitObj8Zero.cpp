// Construct an 8-byte object: set vptr = &ObjVtbl and zero field4.

extern "C" {
extern void* ObjVtbl;

struct Obj8 {
    void* vptr;
    void* field4;
};

Obj8* InitObj8Zero(Obj8* self)
{
    self->vptr = &ObjVtbl;
    self->field4 = 0;
    return self;
}
}
