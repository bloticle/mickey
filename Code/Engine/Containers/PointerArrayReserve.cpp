// Make room for at least the requested number of elements, doubling the capacity.
// One template instance per element type.
#include "Containers/GrowableArray.h"

extern "C" void ReserveArray(GrowableArray<ARRAY_ELEMENT>* array, int needed)
{
    array->Reserve(needed);
}
