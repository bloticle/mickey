// Make room for at least the requested number of elements, doubling the capacity.
// One template instance per element type.
#ifdef ARRAY_ELEMENT_BYTES
struct ArrayElement { unsigned char data[ARRAY_ELEMENT_BYTES]; };
#define ARRAY_ELEMENT ArrayElement
#endif
#include "Containers/GrowableArray.h"

extern "C" void ReserveArray(GrowableArray<ARRAY_ELEMENT>* array, int needed)
{
    array->Reserve(needed);
}
