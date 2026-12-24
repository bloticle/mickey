// Move array elements into newly allocated storage and release the old block.
// The allocator and element types are unknown; ELEMENT_SIZE is the size in bytes.
struct AllocationTag {
    int value;
};

struct Element;
struct ElementAllocator;

extern "C" {
Element* AllocateStorage(ElementAllocator* allocator, unsigned bytes, AllocationTag tag);
void FreeStorage(ElementAllocator* allocator, Element* storage);
}

struct Element {
    int words[ELEMENT_SIZE / 4];

    static void* operator new(unsigned long, void* storage) { return storage; }
};

extern "C" Element* Reallocate(ElementAllocator* allocator, Element* source, int count, int capacity,
                               AllocationTag tag)
{
    Element* target = AllocateStorage(allocator, capacity * sizeof(Element), tag);
    int i;
    for (i = 0; i < count && i < capacity; i++)
        new (&target[i]) Element(source[i]);
    FreeStorage(allocator, source);
    return target;
}
