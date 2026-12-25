// Allocate a 0x1C-byte object from a global pool, construct it, set its vtable, and call PostInit.

extern "C" {
extern void* Pool;
extern char Vtable[];

void* Alloc(void* pool, unsigned int size);
void Construct(void* obj, void* a, void* b);
void PostInit(void* obj);

struct Obj {
    void* vtbl;
    unsigned char pad04[0x18];
};

Obj* CreateAndInit28(void* a, void* b)
{
    Obj* obj = static_cast<Obj*>(Alloc(Pool, 0x1C));
    if (obj != 0) {
        Construct(obj, a, b);
        obj->vtbl = Vtable;
    }
    if (obj != 0)
        PostInit(obj);
    return obj;
}
}
