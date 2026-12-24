// Deleting destructors that differ in what they tear down before freeing the object.
// The owning classes are not identified yet, so each shape is described by its behaviour.
#include "NiSystem/NiMemObject.h"
#include "ReferenceCount.h"

extern "C" {
void DestroyBase(void* object, int release);
void DestroyMember(void* member, int release);
void DeleteStorage(void* storage);

#ifdef EMPTY_LEVELS
// Two empty intermediate destructors were inlined, each with its own null test.
static inline void DestroyLevel2(void* object)
{
    if (object != 0)
        DestroyBase(object, 0);
}

static inline void DestroyLevel1(void* object)
{
    if (object != 0)
        DestroyLevel2(object);
}

void* DestroyObject(void* object, int release)
{
    if (object != 0) {
        DestroyLevel1(object);
        if (release > 0)
            DeleteStorage(object);
    }
    return object;
}
#endif

#ifdef MEMBER_THEN_BASE
struct Object {
    char base[0x2c];
    char member[8];
};

Object* DestroyObject(Object* object, int release)
{
    if (object != 0) {
        DestroyMember(object->member, 0);
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, sizeof(Object));
    }
    return object;
}
#endif

#ifdef MEMBER_ONLY
struct Object {
    int unknown0;
    int member;
};
void ReleaseMember(int* member);

Object* DestroyObject(Object* object, int release)
{
    if (object != 0) {
        if (&object->member != 0)
            ReleaseMember(&object->member);
        if (release > 0)
            NiDeleteObject(object, sizeof(Object));
    }
    return object;
}
#endif

#ifdef POINTER_THEN_MEMBER
struct Object {
    void* target;
    int member;
};
void ReleaseTarget(void* target);

Object* DestroyObject(Object* object, int release)
{
    if (object != 0) {
        DestroyMember(&object->member, -1);
        if (object != 0)
            ReleaseTarget(object->target);
        if (release > 0)
            DeleteStorage(object);
    }
    return object;
}
#endif

#ifdef UNREGISTER_THEN_DELETE
struct Primary {
    virtual void Destroy(int release);
    int unknown4;
};
struct Listener {
    virtual void Notify();
};
struct Callback {
    virtual void Call();
};
struct Registry;
struct Object : Primary, Listener, Callback {
    int unknown10;
    Registry* registry;
};
void RemoveListener(Registry* registry, Listener* listener);
void RemoveCallback(Registry* registry, Callback* callback);

void UnregisterAndDelete(Object* self)
{
    RemoveListener(self->registry, self);
    RemoveCallback(self->registry, self);
    if (self != 0)
        self->Destroy(1);
}
#endif

#ifdef DESTROY_TO_GLOBAL_HEAP
struct Heap;
struct Destructible {
    virtual void Destroy(int release);
};
extern Heap* globalHeap;
void HeapFree(Heap* heap, void* storage);

void DestroyAndFree(Destructible* object)
{
    Heap* heap = globalHeap;
    if (object != 0) {
        object->Destroy(-1);
        HeapFree(heap, object);
    }
}
#endif

#ifdef CONSTRUCT_COUNTED
struct CountedObject {
    const void* const* dispatch;
    unsigned references;
};
extern const void* const CountedDispatch[];
extern const void* const ObjectDispatch[];
extern unsigned liveObjects;

static inline CountedObject* ConstructCounted(CountedObject* self)
{
    self->dispatch = CountedDispatch;
    self->references = 0;
    IncrementReference(liveObjects);
    return self;
}

CountedObject* ConstructObject(CountedObject* self)
{
    ConstructCounted(self);
    self->dispatch = ObjectDispatch;
    return self;
}
#endif

#ifdef LATE_MEMBER_THEN_BASE
struct Object {
    char base[0x30];
    char member[4];
};

Object* DestroyObject(Object* object, int release)
{
    if (object != 0) {
        DestroyMember(object->member, -1);
        DestroyBase(object, 0);
        if (release > 0)
            DeleteStorage(object);
    }
    return object;
}
#endif

#ifdef STATIC_OBJECT
extern char staticObject[];
extern char destructorLink[];
void ConstructStatic(void* object);
void* DestroyStatic(void* object, int release);
void __register_global_object(void* object, void* (*destroy)(void*, int), void* link);

void InitializeStatic()
{
    ConstructStatic(staticObject);
    __register_global_object(staticObject, DestroyStatic, destructorLink);
}
#endif

#ifdef TYPE_TEST
struct Type {
    const char* name;
    const Type* base;
};
struct TypedObject {
    virtual const Type* GetType();
};
extern const Type wantedType;

static inline bool IsKindOf(TypedObject* object, const Type* wanted)
{
    for (const Type* type = object->GetType(); type != 0; type = type->base) {
        if (type == wanted)
            return true;
    }
    return false;
}

static inline TypedObject* CastTo(const Type* wanted, TypedObject* object)
{
    if (object == 0)
        return 0;
    return IsKindOf(object, wanted) ? object : 0;
}

bool IsWantedType(void* unused, TypedObject* object)
{
    return CastTo(&wantedType, object) != 0;
}
#endif

#ifdef TWO_MEMBERS
struct Object {
    int first;
    int second;
};
void ReleaseMember(int* member);

Object* DestroyObject(Object* object, int release)
{
    if (object != 0) {
        if (&object->second != 0)
            ReleaseMember(&object->second);
        if (&object->first != 0)
            ReleaseMember(&object->first);
        if (release > 0)
            NiDeleteObject(object, sizeof(Object));
    }
    return object;
}
#endif

#ifdef TAIL_MEMBER_THEN_BASE
struct Object {
    char base[0x44];
    int member;
};
void ReleaseMember(int* member);

Object* DestroyObject(Object* object, int release)
{
    if (object != 0) {
        if (&object->member != 0)
            ReleaseMember(&object->member);
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, sizeof(Object));
    }
    return object;
}
#endif

#ifdef EMPTY_ACTION
struct ActionObject {
    const void* const* dispatch;
    unsigned short size;
    unsigned short references;
    int unknown8;
    void* data;
    int count;
    int capacityAndFlags;
};
extern const void* const ActionDispatch[];

void ConstructEmpty(ActionObject* self)
{
    self->references = 0;
    self->unknown8 = 0;
    self->dispatch = ActionDispatch;
    self->data = 0;
    self->count = 0;
    self->capacityAndFlags = 0x80000000;
}
#endif
}
