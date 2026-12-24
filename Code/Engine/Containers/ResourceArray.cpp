// Fixed-size arrays of one-word resource handles, built with new[]. The runtime
// helper stores the element count ahead of the data and runs each constructor.
#include "NiSystem/NiMemObject.h"

extern "C" {
void ConstructElement(void* element);
void DestroyElement(void* element, int mode);
void* ConstructArray(void* block, void (*construct)(void*), void (*destroy)(void*, int),
                     unsigned size, unsigned count);

struct ResourceArray {
    void* data;
    unsigned count;
    unsigned used;
};

ResourceArray* InitResourceArray(ResourceArray* array, unsigned count)
{
    if (count) {
        unsigned flags = 0;
        array->data = ConstructArray(NiNewArray(count * sizeof(void*) + 16, &flags),
                                     ConstructElement, DestroyElement, sizeof(void*), count);
    } else {
        array->data = 0;
    }
    array->count = count;
    array->used = 0;
    return array;
}
}
