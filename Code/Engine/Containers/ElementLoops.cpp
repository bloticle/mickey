// Loops over contiguous elements: construct, load, release, clear and append.
// One body per define and one unit per element type. The element types are unknown.
#include "Containers/RetainedPointer.h"

struct AllocationHint { unsigned value; };
struct EmptyAllocator { };
struct Allocator { char unused; };

extern "C" {
void* NiNewArray(unsigned bytes, const AllocationHint& hint);
void NiDeleteObject(void* object, unsigned bytes);
void* ConstructNewArray(void* storage, void (*construct)(void*), void (*destroy)(void*, int),
                        unsigned size, unsigned count);

#if defined(NEW_ARRAY) || defined(LOAD_NEW_ARRAY)
struct Element { int words[ELEMENT_WORDS]; };
void ConstructElement(void* element);
void DestroyElement(void* element, int release);

inline Element* NewElements(unsigned count)
{
    AllocationHint hint = { 0 };
    void* storage = NiNewArray(count * sizeof(Element) + 16, hint);
    return (Element*)ConstructNewArray(storage, ConstructElement, DestroyElement, sizeof(Element), count);
}
#endif

#ifdef NEW_ARRAY
Element* AllocateElements(unsigned count)
{
    return NewElements(count);
}
#endif

#ifdef VISIT_ELEMENTS
struct Element { int words[ELEMENT_WORDS]; };
void Visit(void* self, Element* element);

void VisitElements(void* self, Element* elements, unsigned count)
{
    for (unsigned i = 0; i < count; i++)
        Visit(self, &elements[i]);
}
#endif

#ifdef CONSTRUCT_RANGE
struct Element { int words[ELEMENT_WORDS]; };
void ConstructElement(Element* element);

void ConstructRange(Element* elements, unsigned count)
{
    Element* element = elements;
    for (unsigned i = 0; i < count; i++, element++)
        if (element)
            ConstructElement(element);
}
#endif

#ifdef DELETE_NAME_PAIRS
struct NamePair {
    void* first;
    void* second;
};
struct PairList {
    char unknown00[8];
    NamePair** items;
    int unknown0C;
    unsigned count;
};
void DestroyName(void** name, int release);

inline void DeletePair(NamePair* pair)
{
    if (pair) {
        DestroyName(&pair->second, -1);
        DestroyName(&pair->first, -1);
        NiDeleteObject(pair, sizeof(NamePair));
    }
}

void DeletePairs(PairList* list)
{
    for (unsigned i = 0; i < list->count; i++)
        DeletePair(list->items[i]);
    list->count = 0;
}
#endif

#ifdef ADD_GROWING
struct GrowingArray {
    const void* dispatch;
    void* items;
    unsigned short capacity;
    unsigned short used;
    unsigned short occupied;
    unsigned short growth;
};
void SetCapacity(GrowingArray* array, unsigned capacity);
void SetAt(GrowingArray* array, unsigned index, const void* value);

unsigned AddGrowing(GrowingArray* array, const void* value)
{
    unsigned index = array->used;
    if (index >= array->capacity)
        SetCapacity(array, index + array->growth);
    SetAt(array, index, value);
    return index;
}
#endif

#ifdef CHANGE_SIZE_TRIVIAL
struct Vector {
    void* items;
    unsigned size;
    unsigned capacity;
};
void Reallocate(Vector* vector, void* allocator, unsigned capacity);

void ChangeSize(Vector* vector, void* allocator, unsigned size)
{
    if (size < vector->size) {
        if (size < vector->capacity >> 1)
            Reallocate(vector, allocator, size);
    } else if (size >= vector->capacity) {
        Reallocate(vector, allocator, size + (size >> 2));
    }
    vector->size = size;
}
#endif

#ifdef NEXT_IN_RANGE
struct Node {
    int unknown;
    Node* next;
};
struct NodeRange {
    Node* current;
    Node* end;
};

Node* TakeNext(NodeRange* range)
{
    Node* node = range->current;
    if (node == range->end)
        node = 0;
    else
        range->current = node->next;
    return node;
}
#endif
}
