// GrowableArray<T>::Reserve(int needed) pattern (REL, 216 B).
struct Elem {
    char bytes[ELEM_SIZE];
};

#define CLEARED_ALLOCATOR
#define ARRAY_ELEMENT Elem
#include "Containers/GrowableArray.h"

extern "C" void Entry(GrowableArray<Elem>* arr, int needed) {
    arr->Reserve(needed);
}
