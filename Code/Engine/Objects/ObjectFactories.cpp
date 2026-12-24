// Create an engine object of a fixed size and hand it to its loader or clone helper.
// The object types are unknown; only their allocation sizes are established.
#include "Containers/RetainedPointer.h"

extern "C" {
void* NiNewObject(unsigned size, unsigned* flags);
void Initialize(void* source, void* object, void* context);
}

#ifdef REUSE_STREAM_OBJECT
// Base constructor followed by four cleared fields; the class name is unknown.
extern "C" {
void ConstructBase(void* object);
extern const void* const Dispatch[];
}

struct ClearedObject {
    const void* dispatch;
    unsigned references;
    int field08;
    int field0C;
    int field10;
    bool field14;
};

inline void* Construct(void* storage)
{
    ClearedObject* object = (ClearedObject*)storage;
    ConstructBase(object);
    object->dispatch = Dispatch;
    object->field08 = 0;
    object->field0C = 0;
    object->field10 = 0;
    object->field14 = false;
    return object;
}
#define CREATE_OR_REUSE
#else
extern "C" void* Construct(void* storage);
#endif

inline void* CreateObject()
{
    unsigned tag = 0;
    void* object = NiNewObject(OBJECT_SIZE, &tag);
    if (object != 0)
        object = Construct(object);
    return object;
}

#ifdef CREATE_AND_INITIALIZE
extern "C" void* CreateFrom(void* source, void* context)
{
    void* object = CreateObject();
    Initialize(source, object, context);
    return object;
}
#endif

#ifdef CREATE_OR_REUSE
struct CreationArguments {
    int* mode;
    RetainedObject* existing;
};

// Mode -1 rebuilds an existing object in place while keeping its reference count.
extern "C" void* CreateOrReuse(CreationArguments* arguments, unsigned count)
{
    RetainedObject* object = 0;
    if (count == 2 && arguments != 0 && *arguments->mode == -1) {
        object = arguments->existing;
        unsigned references = object->references;
        object->~RetainedObject();
        if (object != 0)
            Construct(object);
        for (unsigned i = 0; i < references; i++)
            object->Retain();
    }
    if (object == 0)
        object = (RetainedObject*)CreateObject();
    return object;
}
#endif
