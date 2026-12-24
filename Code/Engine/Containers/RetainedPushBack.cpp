// Append to a growable array of reference-counted pointers, doubling the storage when full.
// One template instance per retained type; type names are unknown.
#include "Containers/RetainedPointer.h"

extern "C" {
void* NiNewArray(unsigned bytes, unsigned* tag);
void NiDeleteArray(void* storage);
void ConstructElement(void* element);
void DestroyElement(void* element, int release);
void* fn_8000D334(void* storage, void (*construct)(void*), void (*destroy)(void*, int),
                  unsigned size, unsigned count);
void fn_8000D664(void* elements, void (*destroy)(void*, int), void (*release)(void*), int flag);
}

struct RetainedList {
    RetainedPointer* items;
    unsigned capacity;
    unsigned count;

    void SetCapacity(unsigned size)
    {
        if (size == capacity)
            return;
        RetainedPointer* fresh;
        if (size != 0) {
            fresh = Allocate(size);
            for (unsigned i = 0; i < count; i++)
                fresh[i] = items[i];
        } else {
            fresh = 0;
        }
        fn_8000D664(items, DestroyElement, NiDeleteArray, 1);
        items = fresh;
        capacity = size;
    }

    static RetainedPointer* Allocate(unsigned size)
    {
        unsigned tag = 0;
        void* storage = NiNewArray(size * sizeof(RetainedPointer) + 16, &tag);
        return (RetainedPointer*)fn_8000D334(storage, ConstructElement, DestroyElement,
                                             sizeof(RetainedPointer), size);
    }

    void Reserve(unsigned size)
    {
        if (size < count)
            size = count;
        SetCapacity(size);
    }
};

extern "C" unsigned PushBack(RetainedList* list, const RetainedPointer& value)
{
    if (list->count == list->capacity)
        list->Reserve(list->capacity != 0 ? list->capacity * 2 : 1);
    list->items[list->count++] = value;
    return list->count - 1;
}
