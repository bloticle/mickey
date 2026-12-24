// Factory used while cloning: when the caller supplies an existing object (marked by -1),
// destroy and rebuild it in place while keeping its reference count. Otherwise allocate one.
#include "ReferenceCount.h"

struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

// The first virtual slot is the deleting destructor; it takes the release mode explicitly.
class CountedObject {
public:
    virtual void Destroy(int release);
    unsigned references;
};

struct RecreateArguments {
    const int* marker;
    CountedObject* object;
};

extern "C" {
void* NiNewObject(unsigned size, const AllocationHint& hint);
CountedObject* ConstructObject(void* storage);

CountedObject* RecreateObject(const RecreateArguments* arguments, unsigned count)
{
    CountedObject* object = 0;
    if (count == 2 && arguments && *arguments->marker == -1) {
        object = arguments->object;
        unsigned references = object->references;
        object->Destroy(-1);
        if (object)
            ConstructObject(object);
        for (unsigned i = 0; i < references; i++)
            IncrementReference(object->references);
    }
    if (!object) {
        void* storage = NiNewObject(OBJECT_SIZE, AllocationHint());
        if (storage)
            storage = ConstructObject(storage);
        object = (CountedObject*)storage;
    }
    return object;
}
}
