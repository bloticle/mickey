// Clear and deallocate a Havok hkArray buffer with element size 8.

extern "C" {
struct Allocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* ptr, int count, int elemSize);
};

struct MemorySystem {
    unsigned char pad00[0x10];
    Allocator* alloc;
};

MemorySystem* GetMemorySystem();

struct HkArray8 {
    void* data;
    int size;
    unsigned int capacityAndFlags;

    int GetCapacity() const { return static_cast<int>(capacityAndFlags & 0x3FFFFFFFu); }
    bool IsLocked() const { return (capacityAndFlags & 0x80000000u) != 0; }
};

void ClearAndDeallocateHkArray8(HkArray8* self)
{
    MemorySystem* mem = GetMemorySystem();
    bool locked = self->IsLocked();
    self->size = 0;
    Allocator* alloc = mem->alloc;
    if (!locked) {
        alloc->Free(self->data, self->GetCapacity(), 8);
    }
    self->data = 0;
    self->capacityAndFlags = 0x80000000u;
}
}
