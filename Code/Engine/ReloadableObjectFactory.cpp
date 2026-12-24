// Create an object, or rebuild one in place when the caller passes a reload
// request (tag -1) together with the old object. References held on the old
// object are carried over. The object's class is unidentified.
#include "ReferenceCount.h"

class ReloadableObject {
public:
    virtual void Destroy(int deleting);

    unsigned references;

    void AddReference() { IncrementReference(references); }
};

extern "C" {
ReloadableObject* ConstructObject(void* memory);
void* NiNewObject(unsigned bytes, const unsigned& tag);

#if defined(PLAIN_OBJECT)
extern const char objectTable[];

struct PlainObject {
    const void* dispatch;
    unsigned references;
    unsigned word;
    void* first;
    void* second;
};
#define OBJECT_SIZE sizeof(PlainObject)

// Constructor of a class that adds two null pointers to its base.
inline void* InitObject(void* memory)
{
    PlainObject* object = (PlainObject*)memory;
    ConstructObject(object);
    object->dispatch = objectTable;
    object->second = 0;
    object->first = 0;
    return object;
}
#else
inline void* InitObject(void* memory) { return ConstructObject(memory); }
#endif

inline ReloadableObject* NewObject()
{
    unsigned tag = 0;
    void* memory = NiNewObject(OBJECT_SIZE, tag);
    if (memory)
        memory = InitObject(memory);
    return (ReloadableObject*)memory;
}

ReloadableObject* CreateObject(void** arguments, unsigned count)
{
    ReloadableObject* object = 0;
    if (count == 2 && arguments && *(int*)arguments[0] == -1) {
        object = (ReloadableObject*)arguments[1];
        unsigned references = object->references;
        object->Destroy(-1);
        if (object)
            InitObject(object);
        for (unsigned i = 0; i < references; ++i)
            object->AddReference();
    }
    if (!object)
        object = NewObject();
    return object;
}
}
