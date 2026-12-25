// Small constructor initializing vtable at +0x00 and zeroing +0x08, +0x0C, and byte +0x10.
// Matches retail 32-byte constructors in REL.

struct SmallObject {
    void* vtable;
    unsigned int field04;
    unsigned int field08;
    unsigned int field0C;
    unsigned char field10;
};

extern "C" {
extern char vtableSym[];

void Init(SmallObject* object)
{
    object->vtable = vtableSym;
    object->field08 = 0;
    object->field0C = 0;
    object->field10 = 0;
}
}
