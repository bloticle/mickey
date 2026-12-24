// Create an object from the global allocator and record its class on first use.
// The registry keeps one descriptor per class. Class names are unknown, and so is
// the subsystem; the allocator, hook and registry globals are bound per unit.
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
};

typedef void (*AllocationHook)(void* storage, unsigned size, int status);

extern "C" {
extern Allocator* globalAllocator;
extern AllocationHook allocationHook;
extern signed char registryReady;
extern ClassRegistry classRegistry;
extern ClassDescriptor Descriptor;
extern const void* const Dispatch[];
}

inline void* AllocateObject(unsigned size)
{
    void* result = 0;
    int status = globalAllocator->Allocate(size, &result);
    if (allocationHook != 0)
        allocationHook(result, size, status);
    return result;
}

inline ClassRegistry& Registry()
{
    if (!registryReady) {
        classRegistry.count = 0;
        registryReady = 1;
    }
    return classRegistry;
}

inline void RegisterClass(ClassDescriptor& descriptor, const void* dispatch)
{
    if (descriptor.dispatch == 0) {
        descriptor.dispatch = dispatch;
        ClassRegistry& registry = Registry();
        registry.entries[registry.count++] = &descriptor;
    }
}

struct ManagedObject {
    const void* dispatch;
    int value;
};

#ifdef CONSTRUCTED_SIZE
extern "C" ManagedObject* ConstructObject(void* storage);

inline ManagedObject* NewObject()
{
    void* object = AllocateObject(CONSTRUCTED_SIZE);
    if (object != 0)
        object = ConstructObject(object);
    return static_cast<ManagedObject*>(object);
}
#else
inline ManagedObject* NewObject()
{
    ManagedObject* object = static_cast<ManagedObject*>(AllocateObject(sizeof(ManagedObject)));
    if (object != 0) {
        object->dispatch = Dispatch;
        object->value = 0;
    }
    return object;
}
#endif

extern "C" ManagedObject* CreateManaged()
{
    ManagedObject* object = NewObject();
    RegisterClass(Descriptor, object->dispatch);
    return object;
}
