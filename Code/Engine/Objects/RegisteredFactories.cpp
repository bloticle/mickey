// Allocate an object from the global allocator and record its class the first time it is made.
// The registry keeps one descriptor per class. Class names are unknown.
struct Allocator {
    virtual void unknown08();
    virtual void unknown0C();
    virtual void unknown10();
    virtual void unknown14();
    virtual void unknown18();
    virtual int Allocate(unsigned size, void** result);
};

struct ClassDescriptor {
    int field00;
    const void* dispatch;
};

struct ClassRegistry {
    ClassDescriptor* entries[0xF00];
    int count;

    ClassRegistry() : count(0) {}
    void Add(ClassDescriptor* descriptor) { entries[count++] = descriptor; }
};

typedef void (*AllocationHook)(void* storage, unsigned size, int status);

struct Clock {
    char unknown00[12];
    float scale;
};

extern "C" {
extern Allocator* lbl_1_bss_4E1BC;
extern AllocationHook lbl_1_bss_4E1C0;
extern signed char lbl_1_bss_11E2;
extern ClassRegistry lbl_1_bss_11E4;
extern Clock* lbl_1_bss_5A108;
extern ClassDescriptor Descriptor;
extern const void* const Dispatch[];
extern const float DefaultScale;
extern const float BaseValue;
void ConstructBase(void* object, void* first, void* second);
}

inline void* AllocateObject(unsigned size)
{
    void* result = 0;
    int status = lbl_1_bss_4E1BC->Allocate(size, &result);
    if (lbl_1_bss_4E1C0 != 0)
        lbl_1_bss_4E1C0(result, size, status);
    return result;
}

inline ClassRegistry& Registry()
{
    if (!lbl_1_bss_11E2) {
        lbl_1_bss_11E4.count = 0;
        lbl_1_bss_11E2 = 1;
    }
    return lbl_1_bss_11E4;
}

inline void RegisterClass(ClassDescriptor& descriptor, const void* dispatch)
{
    if (descriptor.dispatch == 0) {
        descriptor.dispatch = dispatch;
        Registry().Add(&descriptor);
    }
}

#ifdef CREATE_WITH_ARGUMENTS
struct Object {
    const void* dispatch;
    char unknown04[0x10];

    static void* operator new(unsigned long size) { return AllocateObject(size); }
    Object(void* first, void* second)
    {
        ConstructBase(this, first, second);
        dispatch = Dispatch;
    }
};

extern "C" Object* CreateObject(void* first, void* second)
{
    Object* object = new Object(first, second);
    RegisterClass(Descriptor, object->dispatch);
    return object;
}
#endif

#ifdef CREATE_SCALED
struct Object {
    const void* dispatch;
    float value;

    static void* operator new(unsigned long size) { return AllocateObject(size); }
    Object()
    {
        dispatch = Dispatch;
        value = BaseValue * (lbl_1_bss_5A108 != 0 ? lbl_1_bss_5A108->scale : DefaultScale);
    }
};
#endif

#ifdef CREATE_CLEARED
struct Object {
    const void* dispatch;
    int value;

    static void* operator new(unsigned long size) { return AllocateObject(size); }
    Object()
    {
        value = 0;
        dispatch = Dispatch;
    }
};
#endif

#ifdef CREATE_SIZED
struct Object {
    const void* dispatch;
    char unknown04[0x244];
};

extern "C" Object* ConstructObject(void* storage);

extern "C" Object* CreateObject()
{
    Object* object = (Object*)AllocateObject(sizeof(Object));
    if (object != 0)
        object = ConstructObject(object);
    RegisterClass(Descriptor, object->dispatch);
    return object;
}
#endif

#if defined(CREATE_SCALED) || defined(CREATE_CLEARED)
extern "C" Object* CreateObject()
{
    Object* object = new Object;
    RegisterClass(Descriptor, object->dispatch);
    return object;
}
#endif
