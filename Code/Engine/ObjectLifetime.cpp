// Destruction, recreation and lazy creation of engine objects whose classes are not named yet.
// Layouts and table slots come from the retail accesses.
#include "ReferenceCount.h"

#ifdef RELEASE_GLOBAL
class GlobalObject {
public:
    int state;
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual ~GlobalObject();
};

extern "C" {
extern GlobalObject* Instance;

void ReleaseGlobal()
{
    if (Instance)
        delete Instance;
    Instance = 0;
}
}
#endif

#ifdef DELETE_POOLED
struct PooledObject {
    const void* dispatch;
    unsigned short size;
};

class Pool {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* memory, int size);
};

struct ThreadMemory {
    char fields[0x10];
    Pool* pool;
};

extern "C" {
void DestroyObject(PooledObject* object, int mode);
ThreadMemory* GetThreadMemory();

PooledObject* DeletePooled(PooledObject* object, int mode)
{
    if (object) {
        DestroyObject(object, 0);
        if (mode > 0)
            GetThreadMemory()->pool->Free(object, object->size);
    }
    return object;
}
}
#endif

#ifdef DELETE_ELEMENTS
struct ElementOwner {
    const void* dispatch;
    void* elements;
};

extern "C" {
extern const char OwnerDispatch[];
extern void (*ReleaseObject)(void*);
void DestroyElement(void* element, int mode);
void ReleaseElements(void* memory);
void DestroyNewArray(void* elements, void (*destroy)(void*, int), void (*release)(void*), int sized);

ElementOwner* DeleteElementOwner(ElementOwner* owner, int mode)
{
    if (owner) {
        owner->dispatch = OwnerDispatch;
        if (owner->elements)
            if (owner->elements)
                DestroyNewArray(owner->elements, DestroyElement, ReleaseElements, 0);
        if (mode > 0)
            ReleaseObject(owner);
    }
    return owner;
}
}
#endif

#ifdef RECREATE_OBJECT
class CreatedObject {
public:
    virtual ~CreatedObject();
    unsigned references;
};

struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

struct CreationArguments {
    const int* mode;
    CreatedObject* object;
};

extern "C" {
void* NiNewObject(unsigned bytes, const AllocationHint& hint);
CreatedObject* ConstructObject(void* memory);

CreatedObject* RecreateObject(const CreationArguments* arguments, unsigned count)
{
    CreatedObject* object = 0;
    if (count == 2 && arguments && *arguments->mode == -1) {
        object = arguments->object;
        unsigned references = object->references;
        object->~CreatedObject();
        if (object)
            ConstructObject(object);
        for (unsigned i = 0; i < references; i++)
            IncrementReference(object->references);
    }
    if (!object) {
        void* memory = NiNewObject(0x24, AllocationHint());
        if (memory)
            memory = ConstructObject(memory);
        object = (CreatedObject*)memory;
    }
    return object;
}
}
#endif

#ifdef WITH_STREAM
struct TextStream {
    char fields[12];
    int result;
    char buffer[0x2F0];
};

extern "C" {
void OpenStream(TextStream* stream, void* source);
void SetStreamOption(TextStream* stream, void* option);
void ProcessStream(TextStream* stream, void* argument);
void FinishStream(TextStream* stream);
void CloseStream(TextStream* stream, int mode);

int RunStream(void* source, void* option, void* argument)
{
    TextStream stream;
    OpenStream(&stream, source);
    SetStreamOption(&stream, option);
    ProcessStream(&stream, argument);
    FinishStream(&stream);
    int result = stream.result;
    CloseStream(&stream, -1);
    return result;
}
}
#endif

#ifdef DELETE_COMPONENT
struct ComponentState {
    char base[0x10];
    void* references[4];
    void* list[2];
};

extern "C" {
void DeleteReference(void* reference, int mode);
void DeleteVector(void* vector, int mode);
void DestroyBase(void* object, int mode);
void DeleteObject(void* object);

inline void DestroyComponent(ComponentState* component)
{
    if (component) {
        DeleteVector(component->list, -1);
        DeleteReference(&component->references[3], -1);
        DeleteReference(&component->references[2], -1);
        DeleteReference(&component->references[1], -1);
        DeleteReference(&component->references[0], -1);
        DestroyBase(component, 0);
    }
}

ComponentState* DeleteComponent(ComponentState* component, int mode)
{
    if (component) {
        DestroyComponent(component);
        if (mode > 0)
            DeleteObject(component);
    }
    return component;
}
}
#endif
