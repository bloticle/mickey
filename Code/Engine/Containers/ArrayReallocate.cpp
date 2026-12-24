// Move an array to a larger block: copy the elements, destroy the originals and
// free the old block. One template instance per element type.
#include "Containers/RetainedPointer.h"

struct AllocationTag { unsigned id; };

#ifdef RETAINED_ELEMENTS
typedef RetainedPointer Element;
#else
struct Element {
    char data[ELEMENT_SIZE];
};
#endif

extern "C" {
Element* AllocateElements(void* allocator, unsigned bytes, AllocationTag tag);
void DestroyElement(void* allocator, Element* element);
void FreeElements(void* allocator, Element* elements);
#ifdef RETAINED_ELEMENTS
inline void CopyElement(Element* target, const Element& source)
{
    if (target) {
        target->object = source.object;
        target->Retain();
    }
}
#else
void* PlaceElement(unsigned size, Element* target);
void CopyConstruct(void* target, const Element& source);
inline void CopyElement(Element* target, const Element& source)
{
    void* storage = PlaceElement(sizeof(Element), target);
    if (storage)
        CopyConstruct(storage, source);
}
#endif

inline void DestroyRange(void* allocator, Element* elements, int count)
{
    for (int i = 0; i < count; i++)
        DestroyElement(allocator, &elements[i]);
}

Element* Reallocate(void* allocator, Element* old, int used, int capacity, AllocationTag tag)
{
    Element* fresh = AllocateElements(allocator, capacity * sizeof(Element), tag);
    for (int i = 0; i < used && i < capacity; i++)
        CopyElement(&fresh[i], old[i]);
    DestroyRange(allocator, old, used);
    FreeElements(allocator, old);
    return fresh;
}
}
