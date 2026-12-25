// Initialize an object's vtable pointer at +0x0 and zero the word at +0x4.

extern "C" {
extern char Vtable[];

struct Obj {
    void* vt;
    unsigned int field4;
};

void InitVtableAndZero4(Obj* obj)
{
    obj->vt = Vtable;
    obj->field4 = 0;
}
}
