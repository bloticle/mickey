// Short helpers that resolve, copy or drop one handle or counted pointer. Owners are
// not identified, so names describe the operation only.
#include "Containers/RetainedPointer.h"
#include "Objects/UnknownSlots.h"

extern "C" {
struct Name {
    const char* text;
};

#ifdef COPY_GLOBAL_NAME
extern Name GlobalName;
void RetainName(const Name* name);

void CopyGlobalName(Name* out)
{
    RetainName(&GlobalName);
    out->text = GlobalName.text;
}
#endif

#ifdef RESET_GLOBAL_NAME
extern Name GlobalName;
extern const char DefaultText[];
const char* InternText(const char* text);
void ReleaseName(Name* name);

void ResetGlobalName()
{
    if (GlobalName.text != DefaultText) {
        Name previous;
        previous.text = GlobalName.text;
        GlobalName.text = InternText(DefaultText);
        ReleaseName(&previous);
    }
}
#endif

#ifdef SET_GLOBAL_REFERENCE
extern RetainedPointer GlobalReference;

void SetGlobalReference(RetainedObject* target)
{
    if (GlobalReference.object != target) {
        GlobalReference.Release();
        GlobalReference.object = target;
        if (target)
            target->Retain();
    }
}
#endif

#ifdef HAS_TARGET
struct Handle {
    int value;
};
struct Owner {
    int unknown0[15];
    Handle target;
};
extern void* Registry;
void* ResolveTarget(void* registry, const Handle* handle);

inline void* Resolve(void* registry, const Handle& handle)
{
    if (handle.value == 0)
        return 0;
    return ResolveTarget(registry, &handle);
}

int HasTarget(const Owner* owner)
{
    if (Resolve(Registry, owner->target) == 0)
        return 0;
    return 1;
}
#endif

#ifdef NOTIFY_OWNER
struct Primary {
    int unknown0[2];
};
struct Secondary {
    int unknown0;
};
struct Entity : Primary, Secondary {
};
struct Record {
    int unknown0[10];
    Entity* entity;
};
void* FindComponent(Secondary* entity);
#ifdef EVENT
void Notify(void* component, int event);
#else
void Notify(void* component);
#endif

void NotifyOwner(void*, Record* const* record)
{
    void* component = FindComponent((*record)->entity);
    if (component)
#ifdef EVENT
        Notify(component, EVENT);
#else
        Notify(component);
#endif
}
#endif

#ifdef CALL_IF_FOUND
void* Find();
void Apply(void* object);

void CallIfFound()
{
    void* object = Find();
    if (object)
        Apply(object);
}
#endif

#ifdef RELEASE_GLOBAL
struct ModuleState {
    int unknown0[29];
    void* object;
};
extern ModuleState State;
void ReleaseObject(void* object);

void ReleaseGlobal()
{
    if (State.object) {
        ReleaseObject(State.object);
        State.object = 0;
    }
}
#endif

#ifdef DETACH
struct Attachment {
    int unknown0;
    void* owner;
    int unknown8;
    void* target;
};
void DetachTarget(void* owner, void* target);

void Detach(Attachment* attachment)
{
    if (attachment->target) {
        DetachTarget(attachment->owner, attachment->target);
        attachment->target = 0;
    }
}
#endif

#ifdef ASSIGN_MANAGED
struct Manager : UnknownSlots<1> {
    virtual void Retain(int id);
    virtual void Release(int id);
};
struct ManagedId {
    Manager* manager;
    int id;
};

ManagedId* AssignManaged(ManagedId* destination, const ManagedId* source)
{
    if (source->manager)
        source->manager->Retain(source->id);
    if (destination->manager)
        destination->manager->Release(destination->id);
    destination->manager = source->manager;
    destination->id = source->id;
    return destination;
}
#endif

#ifdef ACQUIRE_SHARED
struct SharedObject : UnknownSlots<1> {
    virtual void AddReference();
};
struct LibraryState {
    int unknown0;
    int mutex[1];
};
extern LibraryState* Library;
extern SharedObject* Shared;
void LockMutex(void* mutex);
void UnlockMutex(void* mutex);

SharedObject* AcquireShared()
{
    void* mutex = Library->mutex;
    LockMutex(mutex);
    if (Shared)
        Shared->AddReference();
    SharedObject* result = Shared;
    UnlockMutex(mutex);
    return result;
}
#endif

#ifdef COPY_VIEW_VALUE
struct View {
    int unknown0[20];
    float value;
};
struct Target {
    int unknown0[53];
    float value;
};
View* GetView();

void CopyViewValue(void*, Target* target)
{
    if (target)
        target->value = GetView()->value;
}
#endif

#ifdef ASSIGN_IF_SAME_OWNER
struct Source {
    void* owner;
};
struct Property {
    int unknown0[2];
    int value;
    void* owner;
};
void AssignValue(int* value, const Source* source);

int AssignIfSameOwner(Property* property, const Source* source)
{
    if (source->owner == property->owner) {
        AssignValue(&property->value, source);
        return 1;
    }
    return 0;
}
#endif
}
