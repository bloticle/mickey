// Vectors with 16-bit size and capacity: insertion and default fill of counted references.
// Element classes are unknown. The empty allocator is passed by address, as in retail.
#include "ReferenceCount.h"

class CountedObject {
public:
    virtual ~CountedObject();
    virtual void DeleteThis();
    unsigned references;

    void Retain() { IncrementReference(references); }
    void Release() {
        if (DecrementReference(references) == 0)
            DeleteThis();
    }
};

struct ObjectRef {
    CountedObject* object;

    ObjectRef(CountedObject* target) : object(target) {
        if (object)
            object->Retain();
    }
    void Assign(const ObjectRef& other) {
        if (object != other.object) {
            if (object)
                object->Release();
            object = other.object;
            if (object)
                object->Retain();
        }
    }
};

struct Allocator {
    char state;
    Allocator() : state(0) {}
};

struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

inline void* operator new(unsigned long, void* memory) { return memory; }

#ifdef FILL_REFERENCES
extern "C" void FillReferences(const Allocator&, ObjectRef* output, int count)
{
    ObjectRef* current = output;
    int i = 0;
    for (; i < count; i++) {
        new (current) ObjectRef(0);
        current++;
    }
}
#endif

#ifdef INSERT_REFERENCE
struct ReferenceVector {
    ObjectRef* begin;
    unsigned short size;
    unsigned short capacity;
};

extern "C" {
void ReserveReferences(ReferenceVector* vector, int size);
void FillReferences(const Allocator& allocator, ObjectRef* output, int count);
void DestroyReferences(const Allocator& allocator, ObjectRef* output, int count);

inline void ResizeReferences(ReferenceVector* vector, int requested)
{
    ReserveReferences(vector, requested);
    unsigned short size = requested;
    unsigned old = vector->size;
    if (size >= old)
        FillReferences(Allocator(), vector->begin + (unsigned short)old, size - old);
    else
        DestroyReferences(Allocator(), vector->begin + size, vector->size - size);
    vector->size = size;
}

void InsertReference(ReferenceVector* vector, unsigned position, const ObjectRef& value)
{
    unsigned short index = position;
    unsigned short i = vector->size;
    ResizeReferences(vector, i + 1);
    for (; i > index; i--)
        vector->begin[i].Assign(vector->begin[i - 1]);
    vector->begin[index].Assign(value);
}
}
#endif

