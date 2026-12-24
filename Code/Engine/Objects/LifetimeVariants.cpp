// Constructors, destructors and copy steps of small engine objects. Each body differs
// from its siblings in the number of inlined base layers or in the member it handles.
// Class names are not known.
#include "ReferenceCount.h"

extern "C" {
void FreeObject(void* object);
void DestroyBase(void* object, int release);
}

// An empty derived destructor only leaves its null test behind.
template <int Layers> struct Layer {
    static inline void Destroy(void* object)
    {
        if (object)
            Layer<Layers - 1>::Destroy(object);
    }
};
template <> struct Layer<0> {
    static inline void Destroy(void* object) { DestroyBase(object, 0); }
};

extern "C" {
#ifdef DESTROY_LAYERS
void DestroyBase(void* object, int release);

void* DestroyLayers(void* object, int release)
{
    if (object) {
        Layer<LAYERS>::Destroy((char*)object + MEMBER_OFFSET);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef DESTROY_OWNED_CHILD
struct Object {
    int unknown0;
    const void* dispatch;
    int unknown8;
    void* child;
};
extern const void* const ObjectDispatch[];
void DestroyChild(void* child, int release);
void DestroyBase(void* object, int release);

Object* DestroyOwnedChild(Object* object, int release)
{
    if (object) {
        object->dispatch = ObjectDispatch;
        DestroyChild(object->child, 1);
        Layer<4>::Destroy(object);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef DESTROY_MEMBER_AND_BASE
void DestroyMember(void* member, int release);
void DestroyBase(void* object, int release);

inline void DestroyParts(void* object)
{
    if (object) {
        DestroyMember((char*)object + MEMBER_OFFSET, -1);
        DestroyBase(object, 0);
    }
}

void* DestroyMemberAndBase(void* object, int release)
{
    if (object) {
        DestroyParts(object);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef DELETE_SIZED
void DestroyBase(void* object, int release);
void NiDeleteObject(void* object, unsigned bytes);

void* DeleteSized(void* object, int release)
{
    if (object) {
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, 8);
    }
    return object;
}
#endif

#ifdef CONSTRUCT_DISPATCHED
struct Object {
    char base[0xC];
    const void* dispatch;
    const void* secondDispatch;
};
extern const char ObjectDispatch[];
void ConstructBase(Object* object);

Object* ConstructDispatched(Object* object)
{
    ConstructBase(object);
    object->dispatch = ObjectDispatch;
#ifdef SECOND_DISPATCH
    object->secondDispatch = ObjectDispatch + SECOND_DISPATCH;
#endif
    return object;
}
#endif

#ifdef CONSTRUCT_WITH_MEMBER
struct Object {
    const void* dispatch;
    int unknown4[2];
    int member;
};
extern const void* const ObjectDispatch[];
void ConstructBase(Object* object, void* first);
void ConstructMember(int* member, void* second);

Object* ConstructWithMember(Object* object, void* first, void* second)
{
    ConstructBase(object, first);
    object->dispatch = ObjectDispatch;
    ConstructMember(&object->member, second);
    return object;
}
#endif

#ifdef CONSTRUCT_AND_CLEAR
struct Object {
    int base[4];
    int member;
};
void ConstructBase(Object* object);

Object* ConstructAndClear(Object* object)
{
    ConstructBase(object);
    object->member = 0;
    return object;
}
#endif

#ifdef FORWARD_TO_MEMBER_AND_RETURN
void InitializeMember(void* member);

void* ForwardToMemberAndReturn(void* object)
{
    InitializeMember((char*)object + 4);
    return object;
}
#endif

#ifdef CONSTRUCT_WITH_NULL_REFERENCE
struct Object {
    const void* dispatch;
    int unknown4[8];
    ReferenceSlot reference;
};
extern const void* const ObjectDispatch[];
void ConstructBase(Object* object);

inline void Assign(ReferenceSlot* slot, ReferenceTarget* target)
{
    slot->target = target;
    if (slot->target)
        IncrementReference(slot->target->references);
}

Object* ConstructWithNullReference(Object* object)
{
    ConstructBase(object);
    object->dispatch = ObjectDispatch;
    Assign(&object->reference, 0);
    return object;
}
#endif

#ifdef COPY_THREE_HANDLES
struct Handle {
    void* target;
};
void RetainHandle(const Handle* handle);

Handle* CopyThreeHandles(Handle* destination, const Handle* source)
{
    RetainHandle(&source[0]);
    destination[0].target = source[0].target;
    RetainHandle(&source[1]);
    destination[1].target = source[1].target;
    RetainHandle(&source[2]);
    destination[2].target = source[2].target;
    return destination;
}
#endif
}
