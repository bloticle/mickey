// Release a global reference-counted object during shutdown.
// The objects themselves are unknown; only the pointer they live in is bound.
#include "Containers/RetainedPointer.h"

extern "C" {
extern RetainedPointer instance;

void ClearInstance()
{
    instance = RetainedPointer(0);
}
}
