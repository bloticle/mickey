// Kynapse Kaim::CreateAndRegisterClass factory patterns (REL, 224/240/256 B).
struct KaimAlloc {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0;
    virtual void Pad0C() = 0; virtual void Pad10() = 0;
    virtual void* Alloc(unsigned int size, void** outPtr) = 0; // +0x1C
};

struct ClassMeta {
    void* pad;
    void* vtable;
};

struct RegistryList {
    ClassMeta* entries[0xF00];
    unsigned int count; // +0x3C00
};

extern "C" {
extern KaimAlloc* kaimAllocator;
extern void (*kaimAllocHook)(void* ptr, unsigned int size, void* tag);
extern ClassMeta classMeta;
extern signed char registryInitFlag;
extern RegistryList registryList;

#ifdef VARIANT_0ARG
void* ObjCtor(void* mem);

void* Entry() {
    void* ptr = 0;
    void* tag = kaimAllocator->Alloc(OBJ_SIZE, &ptr);
    if (kaimAllocHook) {
        kaimAllocHook(ptr, OBJ_SIZE, tag);
    }
    void* obj = ptr;
    if (obj) {
        obj = ObjCtor(obj);
    }
    void* vt = *static_cast<void**>(obj);
    if (!classMeta.vtable) {
        classMeta.vtable = vt;
        if (!registryInitFlag) {
            registryList.count = 0;
            registryInitFlag = 1;
        }
        registryList.entries[registryList.count++] = &classMeta;
    }
    return obj;
}
#endif

#ifdef VARIANT_1ARG
void* ObjCtor(void* mem, void* arg);

void* Entry(void* arg) {
    void* ptr = 0;
    void* tag = kaimAllocator->Alloc(OBJ_SIZE, &ptr);
    if (kaimAllocHook) {
        kaimAllocHook(ptr, OBJ_SIZE, tag);
    }
    void* obj = ptr;
    if (obj) {
        obj = ObjCtor(obj, arg);
    }
    void* vt = *static_cast<void**>(obj);
    if (!classMeta.vtable) {
        classMeta.vtable = vt;
        if (!registryInitFlag) {
            registryList.count = 0;
            registryInitFlag = 1;
        }
        registryList.entries[registryList.count++] = &classMeta;
    }
    return obj;
}
#endif

#ifdef VARIANT_2ARG
void* ObjCtor(void* mem, void* arg0, void* arg1);

void* Entry(void* arg0, void* arg1) {
    void* ptr = 0;
    void* tag = kaimAllocator->Alloc(OBJ_SIZE, &ptr);
    if (kaimAllocHook) {
        kaimAllocHook(ptr, OBJ_SIZE, tag);
    }
    void* obj = ptr;
    if (obj) {
        obj = ObjCtor(obj, arg0, arg1);
    }
    void* vt = *static_cast<void**>(obj);
    if (!classMeta.vtable) {
        classMeta.vtable = vt;
        if (!registryInitFlag) {
            registryList.count = 0;
            registryInitFlag = 1;
        }
        registryList.entries[registryList.count++] = &classMeta;
    }
    return obj;
}
#endif
}
