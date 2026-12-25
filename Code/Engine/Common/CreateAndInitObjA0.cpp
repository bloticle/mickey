// Allocate and construct a 0xA0-byte object, pass it to InitObj, and return it.

extern "C" {
void* NiNewObject(unsigned int size, unsigned int* tag);
void* CtorObj(void* obj);
void InitObj(void* self, void* obj, void* arg);

void* CreateAndInitObjA0(void* self, void* arg)
{
    unsigned int tag = 0;
    void* obj = NiNewObject(0xA0, &tag);
    if (obj != 0) {
        obj = CtorObj(obj);
    }
    InitObj(self, obj, arg);
    return obj;
}
}
