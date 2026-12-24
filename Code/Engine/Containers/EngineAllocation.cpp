// Allocate storage for an array through the engine allocator and report the
// block to an optional tracking hook. One instance per element type.
struct EngineAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Allocate(unsigned bytes, void** storage);
};

extern "C" {
extern EngineAllocator* engineAllocator;
extern void (*allocationHook)(void* storage, unsigned bytes, int status);

void* AllocateElements(void*, unsigned count)
{
    void* storage = 0;
    unsigned bytes = count * ELEMENT_SIZE;
    int status = engineAllocator->Allocate(bytes, &storage);
    if (allocationHook)
        allocationHook(storage, bytes, status);
    return storage;
}
}
