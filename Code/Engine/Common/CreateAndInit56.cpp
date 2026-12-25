// Allocate a 0x38-byte object from a global allocator, construct it, set its vtable, three
// float fields to a shared constant, and word +0x34 to 2; call virtual slot +0x10 if Validate() != 1.

extern "C" {
extern void* Pool;
extern char Vtable[];
extern const float InitVal;

void* Alloc(void* pool, unsigned int size);
void Construct(void* obj, void* a, void* b);
int Validate(void* obj);

struct Obj {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();

    unsigned char pad04[0x24];
    float f28;
    float f2C;
    float f30;
    unsigned int field34;
};

Obj* CreateAndInit56(void* a, void* b)
{
    Obj* obj = static_cast<Obj*>(Alloc(Pool, 0x38));
    if (obj != 0) {
        Construct(obj, a, b);
        *reinterpret_cast<void**>(obj) = Vtable;
        float val = InitVal;
        obj->f28 = val;
        obj->f2C = val;
        obj->f30 = val;
        obj->field34 = 2;
    }
    if (obj != 0 && Validate(obj) != 1) {
        obj->Destroy();
        obj = 0;
    }
    return obj;
}
}
