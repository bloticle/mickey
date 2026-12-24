// Deleting destructor of classes that add nothing to the counted base object:
// restore the base table and lower the global count of live objects.
#include "ReferenceCount.h"

extern "C" {
void NiDeleteObject(void*, unsigned bytes);
extern const char baseTable[];
extern unsigned liveObjects;
}

struct CountedObject {
    const void* dispatch;
    unsigned references;
};

inline void DestroyBase(CountedObject* self)
{
    if (self) {
        self->dispatch = baseTable;
        DecrementReference(liveObjects);
    }
}

extern "C" CountedObject* DestroyObject(CountedObject* self, short deleting)
{
    if (self) {
        DestroyBase(self);
        if (deleting > 0)
            NiDeleteObject(self, sizeof(CountedObject));
    }
    return self;
}
