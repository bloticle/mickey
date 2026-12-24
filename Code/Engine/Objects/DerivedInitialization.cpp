// Constructors that call a base constructor and then set the dispatch table and new members,
// plus small handle and pointer initializers. The classes are unknown; names describe behaviour only.
#include "Containers/RetainedPointer.h"

extern "C" {
void* NiNewObject(unsigned size, unsigned* flags);
void InitializeMember(void* member);
extern const char Dispatch[];

#ifdef INIT_BUFFERED
struct Object {
    const void* dispatch;
    int unknown4[3];
    void* buffer;
    char unknown14[0x86];
    bool ownsBuffer;
};
void InitializeBase(Object* object, void* argument);
void* InitializeBuffer(void* storage, int capacity, int first, int second);

Object* Initialize(Object* object, void* argument, int shared)
{
    InitializeBase(object, argument);
    object->dispatch = Dispatch;
    object->ownsBuffer = false;
    if (shared == 0) {
        object->ownsBuffer = true;
        unsigned flags = 0x11;
        void* buffer = NiNewObject(0x18, &flags);
        if (buffer != 0)
            buffer = InitializeBuffer(buffer, 0x40, 1, 3);
        object->buffer = buffer;
    }
    return object;
}
#endif

#ifdef CREATE_MULTIPLE_BASES
struct Object {
    const void* dispatch;
    int unknown4;
    const void* interfaceDispatch;
    int unknownC[8];
    const void* memberDispatch;
    int unknown30;
};
extern char FirstArgument[];
extern char SecondArgument[];
void InitializeBase(Object* object, void* first, void* second, int count);

inline Object* Construct(Object* object)
{
    InitializeBase(object, FirstArgument, SecondArgument, 2);
    InitializeMember(&object->memberDispatch);
    object->dispatch = Dispatch;
    object->interfaceDispatch = Dispatch + 0x10;
    object->memberDispatch = Dispatch + 0x318;
    return object;
}

// Returns the interface part of the new object.
void* Create()
{
    unsigned flags = 0;
    Object* object = (Object*)NiNewObject(sizeof(Object), &flags);
    if (object != 0)
        Construct(object);
    const void** result = (const void**)object;
    if (object != 0)
        result = &object->interfaceDispatch;
    return result;
}
#endif

#ifdef INIT_CACHED_GLOBAL
struct Object {
    const void* dispatch;
    char unknown4[0x34];
    int value;
    int state;
};
extern const int defaultValue;
void InitializeBase(Object* object);

Object* Initialize(Object* object)
{
    InitializeBase(object);
    object->dispatch = Dispatch;
    object->value = defaultValue;
    object->state = 0;
    return object;
}
#endif

#ifdef INIT_SECONDARY_DISPATCH
struct Object {
    char unknown0[0xc];
    const void* dispatch;
    const void* secondDispatch;
    char unknown14[0x1c];
    int state;
};
void InitializeBase(Object* object);

Object* Initialize(Object* object)
{
    InitializeBase(object);
    object->dispatch = Dispatch;
    object->secondDispatch = Dispatch + 0x14;
    object->state = 0;
    return object;
}
#endif

#ifdef INIT_THREE_CLEARED
struct Object {
    const void* dispatch;
    char unknown4[0xd4];
    int first;
    int second;
    int third;
};
void InitializeBase(Object* object);

Object* Initialize(Object* object)
{
    InitializeBase(object);
    object->first = 0;
    object->second = 0;
    object->third = 0;
    object->dispatch = Dispatch;
    return object;
}
#endif

#ifdef INIT_TWO_BASES_MEMBER
struct Object {
    const void* dispatch;
    int unknown4;
    const void* interfaceDispatch;
    char unknownC[0x50];
    char member[4];
};
void InitializeBase(Object* object);

Object* Initialize(Object* object)
{
    InitializeBase(object);
    object->dispatch = Dispatch;
    object->interfaceDispatch = Dispatch + 0x48;
    InitializeMember(object->member);
    return object;
}
#endif

#ifdef INIT_FLOAT_MEMBER
struct Object {
    const void* dispatch;
    char unknown4[0x2c];
    float value;
};
extern const float defaultValue;
void InitializeBase(Object* object);

Object* Initialize(Object* object)
{
    InitializeBase(object);
    object->dispatch = Dispatch;
    object->value = defaultValue;
    return object;
}
#endif

#ifdef INIT_WITH_ZEROS
struct Object {
    char unknown0[0xc];
    const void* dispatch;
};
void InitializeBase(Object* object, void* first, void* second, int third, int fourth, int fifth);

Object* Initialize(Object* object, void* first, void* second)
{
    InitializeBase(object, first, second, 0, 0, 0);
    object->dispatch = Dispatch;
    return object;
}
#endif

#ifdef INIT_TWO_DISPATCHES
struct Object {
    const void* dispatch;
    const void* secondDispatch;
    int unknown8[2];
    int first;
    int second;
    bool active;
};
extern const char SecondDispatch[];

Object* Initialize(Object* object)
{
    object->dispatch = Dispatch;
    object->secondDispatch = SecondDispatch;
    object->first = 0;
    object->second = 0;
    object->active = false;
    return object;
}
#endif

#ifdef INIT_SELF
void InitializeWithOwner(void* object, void* owner);

void* Initialize(void* object)
{
    InitializeWithOwner(object, object);
    return object;
}
#endif

#ifdef INIT_GROW_BY
struct Array {
    void* items;
    unsigned capacity;
    unsigned count;
    unsigned growBy;
};

Array* Initialize(Array* array, unsigned, unsigned growBy)
{
    array->items = 0;
    array->capacity = 0;
    array->count = 0;
    array->growBy = growBy;
    if (growBy == 0)
        array->growBy = 1;
    InitializeMember(array);
    return array;
}
#endif

#ifdef INIT_VECTOR_AND_POINTER
struct Vector4 {
    float x, y, z, w;

    Vector4& operator=(const Vector4& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};
struct Object {
    const void* dispatch;
    int unknown4[2];
    Vector4 value;
    RetainedPointer target;
    int state;
};
extern const Vector4 defaultVector;
void InitializeBase(Object* object);

inline void ConstructPointer(RetainedPointer* pointer, RetainedObject* target)
{
    pointer->object = target;
    pointer->Retain();
}

Object* Initialize(Object* object)
{
    InitializeBase(object);
    object->dispatch = Dispatch;
    object->value = defaultVector;
    ConstructPointer(&object->target, 0);
    object->state = 0;
    return object;
}
#endif

#ifdef INIT_BIT_MASK
struct Table {
    int bits;
    int mask;
    char member[4];
};

Table* Initialize(Table* table, int bits)
{
    table->bits = bits;
    table->mask = (1 << bits) - 1;
    InitializeMember(table->member);
    return table;
}
#endif

#ifdef GET_RETAINED_MEMBER
struct Owner {
    int unknown0[2];
    RetainedObject* target;
};

void GetMember(RetainedPointer* result, const Owner* owner)
{
    result->object = owner->target;
    result->Retain();
}
#endif

#ifdef QUERY_VALUE
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Query(int id);
};

void QueryValue(void** result, Source* source)
{
    *result = source->Query(0x12);
}
#endif

#ifdef CREATE_POOLED
struct Heap {
    virtual void Unknown0();
    virtual void* Allocate(int size);
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
struct PooledObject {
    const void* dispatch;
    unsigned short size;
    unsigned short references;
};
MemoryRouter* GetMemoryRouter();

inline PooledObject* AllocatePooled()
{
    PooledObject* object = (PooledObject*)GetMemoryRouter()->heap->Allocate(sizeof(PooledObject));
    object->size = sizeof(PooledObject);
    return object;
}

PooledObject* Create()
{
    PooledObject* object = AllocatePooled();
    if (object != 0) {
        object->references = 1;
        object->dispatch = Dispatch;
    }
    return object;
}
#endif

#ifdef CLEAR_CALLBACK
struct CallbackSlot {
    void (*callback)();
};

void ClearCallback(CallbackSlot* slot)
{
    slot->callback = 0;
    if (slot->callback)
        slot->callback();
}
#endif

#ifdef ASSIGN_HANDLE
struct Handle {
    unsigned id;
};
struct Owner {
    char base[MEMBER_OFFSET];
    Handle handle;
};
void RetainHandle(Handle* handle);
void ReleaseHandle(Handle* handle);

void AssignHandle(Owner* owner, const Handle* handle)
{
    unsigned id = handle->id;
    if (owner->handle.id != id) {
        Handle copy;
        copy.id = id;
        RetainHandle(&copy);
        ReleaseHandle(&owner->handle);
        owner->handle.id = copy.id;
    }
}
#endif

#ifdef COPY_THEN_MEMBER
struct Record {
    char base[0x10];
    char member[4];
};
void CopyBase(Record* target, const Record* source);
void CopyMember(void* target, const void* source);

Record* Copy(Record* target, const Record* source)
{
    CopyBase(target, source);
    CopyMember(target->member, source->member);
    return target;
}
#endif
}
