// Assign a raw pointer to a counted pointer: release the old object, keep the new one.
#include "Containers/RetainedPointer.h"

extern "C" RetainedPointer& AssignRetained(RetainedPointer& self, RetainedObject* object)
{
    if (self.object != object) {
        self.Release();
        self.object = object;
        self.Retain();
    }
    return self;
}
