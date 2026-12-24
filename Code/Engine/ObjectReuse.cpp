// Create counted objects, either new or rebuilt in place. The marker -1 in the
// arguments hands over an existing object, whose reference count is kept.
#include "NiSystem/NiMemObject.h"
#include "ReferenceCount.h"

struct CountedObject {
    virtual void Destroy(int mode);
    unsigned references;
};

struct ReuseArguments {
    const int* marker;
    CountedObject* object;
};

extern "C" {
CountedObject* Construct(void* storage);
void CopyMembers(const void* source, CountedObject* target, void* context);
}

inline CountedObject* NewObject()
{
    unsigned flags = 0;
    void* object = NiNewObject(OBJECT_SIZE, &flags);
    if (object)
        object = Construct(object);
    return static_cast<CountedObject*>(object);
}

extern "C" {
#ifdef CLONE
CountedObject* CloneObject(const void* source, void* context)
{
    CountedObject* copy = NewObject();
    CopyMembers(source, copy, context);
    return copy;
}
#endif

#ifdef CREATE
CountedObject* CreateOrReuse(ReuseArguments* arguments, unsigned count)
{
    CountedObject* object = 0;
    if (count == 2 && arguments && *arguments->marker == -1) {
        object = arguments->object;
        unsigned references = object->references;
        object->Destroy(-1);
        if (object)
            Construct(object);
        for (unsigned i = 0; i < references; ++i)
            IncrementReference(object->references);
    }
    if (!object)
        object = NewObject();
    return object;
}
#endif
}
