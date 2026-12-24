// Arrays of pointers with 16-bit counts, a virtual destructor and a growth step.
// The base class owns the storage. The derived class only installs its own
// method table, so its identity is still unknown.
#include "NiSystem/NiMemObject.h"

typedef unsigned short Index;

extern "C" {
extern const char arrayMethods[];
extern const char derivedMethods[];
void** AllocatePointers(unsigned size, unsigned* flags);
void FreePointers(void** data);
void DestroyArray(void* data, void (*destroy)(void*, int), void (*release)(void*), int hasCount);
void DestroyElement(void* element, int mode);
}

struct PointerArray {
    const void* methods;
    void** data;
    Index capacity;
    Index end;
    Index used;
    Index growBy;

    void Clear(Index index) {
        if (data[index]) {
            data[index] = 0;
            --used;
        }
    }

    void SetSize(unsigned requested) {
        if (requested == capacity)
            return;
        Index i;
        if (requested < capacity) {
            for (i = requested; i < end; ++i)
                Clear(i);
            end = requested;
        }
        capacity = requested;
        void** old = data;
        if (capacity) {
            unsigned flags = 0;
            data = AllocatePointers(capacity * sizeof(void*), &flags);
            for (i = 0; i < end; ++i)
                data[i] = old[i];
            for (i = end; i < capacity; ++i)
                data[i] = 0;
        } else {
            data = 0;
        }
        FreePointers(old);
    }

    void DestroyBase() {
        if (this) {
            methods = arrayMethods;
            DestroyArray(data, DestroyElement, NiDeleteArray, 1);
        }
    }
};


extern "C" {
#ifdef DERIVED_DESTRUCTOR
void* DestroyDerivedArray(PointerArray* array, int mode)
{
    if (array) {
        array->DestroyBase();
        if (mode > 0)
            NiDeleteObject(array, sizeof(PointerArray));
    }
    return array;
}
#endif

#ifdef BASE_DESTRUCTOR
void* DestroyPointerArray(PointerArray* array, int mode)
{
    if (array) {
        array->methods = arrayMethods;
        DestroyArray(array->data, DestroyElement, NiDeleteArray, 1);
        if (mode > 0)
            NiDeleteObject(array, sizeof(PointerArray));
    }
    return array;
}
#endif

#ifdef CONSTRUCTOR
PointerArray* ConstructPointerArray(PointerArray* array, unsigned size, Index growth)
{
    array->methods = arrayMethods;
    array->data = 0;
    array->capacity = 0;
    array->end = 0;
    array->used = 0;
    array->growBy = growth;
    array->SetSize(size & 0xFFFF);
    array->methods = derivedMethods;
    return array;
}
#endif
}
