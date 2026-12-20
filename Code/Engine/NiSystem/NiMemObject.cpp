#include "NiSystem/NiMemObject.h"

// Only the allocator slots used by the Wii operators have been identified.
enum AllocationEvent { ObjectNew = 1, ArrayNew, ObjectDelete, ArrayDelete };

struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned&, unsigned&, unsigned&, AllocationEvent, const char*, int, const char*) = 0;
    virtual void Deallocate(void*, AllocationEvent, unsigned) = 0;
};
struct NiMemManager {
    NiAllocator* allocator;
};

extern "C" {
extern NiMemManager* memoryManager;
extern unsigned useFallback;
void* AllocateFallback(unsigned, unsigned, unsigned, unsigned);
int IsFallback(void*);
void FreeFallback(void*);

inline void* Allocate(unsigned size, unsigned flags, AllocationEvent event) {
    unsigned hint;
    unsigned alignment = 4;
    unsigned bytes = size;
    NiMemManager* manager = memoryManager;
    // The fallback allocator also handles low-byte tag 20.
    bool fallback = useFallback ? true : (flags & 0xff) == 20;
    if (fallback)
        return AllocateFallback(bytes, 4, 4, 0);
    hint = flags;
    return manager->allocator->Allocate(bytes, alignment, hint, event, 0, -1, 0);
}

void* NiNewObject(unsigned size, unsigned* flags) {
    if (!size)
        size = 1;
    *flags |= 0x400;
    return Allocate(size, *flags, ObjectNew);
}

void* NiNewArray(unsigned size, unsigned* flags) {
    if (!size)
        size = 1;
    return Allocate(size, *flags, ArrayNew);
}

inline void Deallocate(void* storage, unsigned size, AllocationEvent event) {
    if (storage) {
        NiMemManager* manager = memoryManager;
        if (IsFallback(storage))
            FreeFallback(storage);
        else
            manager->allocator->Deallocate(storage, event, size);
    }
}

void NiDeleteObject(void* storage, unsigned size) {
    Deallocate(storage, size, ObjectDelete);
}

void NiDeleteArray(void* storage) {
    Deallocate(storage, ~0u, ArrayDelete);
}
}
