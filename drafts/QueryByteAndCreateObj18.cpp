// Query byte via vtable+0xC0, allocate 0x18-byte object via NiNewObject, construct with byte, return it.

extern "C" {
struct VtblC0 {
    unsigned char pad00[0xC0];
    void (*queryByte)(void* self, unsigned char* outByte);
};

struct ObjC0 {
    VtblC0* vtbl;
};

void* NiNewObject(unsigned int size, unsigned int* tag);
void* CtorObj18(void* obj, unsigned char byteVal);

void* QueryByteAndCreateObj18(ObjC0* self)
{
    unsigned char byteVal;
    self->vtbl->queryByte(self, &byteVal);
    unsigned int tag = 0;
    void* obj = NiNewObject(0x18, &tag);
    if (obj != 0) {
        return CtorObj18(obj, byteVal);
    }
    return 0;
}
}
