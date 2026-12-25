// Allocate ALLOC_SZ bytes via virtual slot +0x0C and install vptr = &Vtbl if non-null.

#ifndef ALLOC_SZ
#define ALLOC_SZ 0x14
#endif

extern "C" extern void* VtblSym;

struct AllocBase {
    virtual void Slot00();
    virtual void* Alloc(unsigned int size);
};

struct ObjWithVptr {
    void* vptr;
};

extern "C" ObjWithVptr* AllocAndSetVptr(AllocBase* alloc)
{
    ObjWithVptr* obj = static_cast<ObjWithVptr*>(alloc->Alloc(ALLOC_SZ));
    if (obj != 0) {
        obj->vptr = &VtblSym;
    }
    return obj;
}
