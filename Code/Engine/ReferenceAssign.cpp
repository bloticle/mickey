// Assign a counted pointer: release the old target, then retain the new one.
#include "ReferenceCount.h"

struct CountedObject {
    virtual void Destroy(int mode);
    virtual void DeleteSelf();
    unsigned references;

    void Retain() { IncrementReference(references); }
    void Release() {
        if (DecrementReference(references) == 0)
            DeleteSelf();
    }
};

struct CountedPointer {
    CountedObject* target;
};

extern "C" CountedPointer* AssignReference(CountedPointer* self, const CountedPointer& other)
{
    if (self->target != other.target) {
        if (self->target)
            self->target->Release();
        self->target = other.target;
        if (self->target)
            self->target->Retain();
    }
    return self;
}
