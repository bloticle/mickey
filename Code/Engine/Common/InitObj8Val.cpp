// Construct an 8-byte object: set field4 = val and vptr = &ObjVtbl.

extern "C" {
extern void* ObjVtbl;

struct Obj8 {
    void* vptr;
    void* field4;
};

Obj8* InitObj8Val(Obj8* self, void* val)
{
    self->field4 = val;
    self->vptr = &ObjVtbl;
    return self;
}
}
