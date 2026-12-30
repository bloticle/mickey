#include "Components/ComponentHeader.h"
#include "Components/PropertyStorage.h"
#include "NiSystem/NiMemObject.h"
#include "ReferenceCount.h"

typedef ValueStorage<PropertyByte> Flag;
typedef ValueStorage<float> Number;
typedef ValueStorage<PropertyPair> Pair;
typedef ValueStorage<JPSGeneralEntity*> Entity;

struct BodyList {
    void** data;
    unsigned short count, capacity;
};

// Rigid bodies add a physics interface in front of the component base.
struct RigidBody {
    const char* dispatch;
    char unknown04[8];
    ComponentHeader component;
    const char* listener;
    bool enabled;
    Flag first, second, third;
    ReferenceTarget* target;
    void* body;
    bool active, registered;
    unsigned state[3];
    bool unknown70;
    int index;
    bool initialized;
    bool pending, phantomPending, characterPending;
};

struct Trigger : ComponentHeader {
    const char* listener;
    bool enabled;
    ReferenceTarget* target;
    unsigned state[2];
    PropertyArray<void*> objects;
    unsigned unknown48;
    float elapsed;
    bool enter, exit;
    PropertyArray<void*> contacts;
    unsigned flags[3];
    ValueStorage<unsigned> first, second;
};

extern "C" {
extern Name componentType;
extern char baseType[];
extern const char componentDispatch[];
RigidBody* InitBody(RigidBody*, Name*, void*, unsigned);
Trigger* InitTrigger(Trigger*, Name*, void*, unsigned);
void InitBodyList(BodyList*, unsigned);
void InitMover(Flag*);
void InitKillOnCrushing(Flag*);
void InitImmuneToCrushing(Flag*);
void InitEntityHeight(Number*);
void InitPlaneSize(Pair*);
void InitTrackedEntity(Entity*);

#ifdef RANGE_InitTrigger
extern const char baseDispatch[], triggerDispatch[];
extern const char planeDispatch[], targetDispatch[];
extern const float zero;
void InitPrimary(ComponentHeader*);
void InitValues(PropertyValue***, unsigned);
void CopyName(Name*, const Name*);
void InitFirst(ValueStorage<unsigned>*);
void InitSecond(ValueStorage<unsigned>*);

inline void InitializeBase(ComponentHeader* self, const Name* type) {
    InitPrimary(self);
    InitSecondary(reinterpret_cast<InterfaceStorage*>(reinterpret_cast<char*>(self) + 8));
    self->dispatch = baseDispatch;
    self->secondary.dispatch = baseDispatch + 0x10;
    InitValues(&self->values, 0);
    self->owner = 0;
    self->flags = ((self->flags & ~0xC0) | 0x20) & ~0x18;
    CopyName(&self->category, type);
    self->defaults = 0;
}

inline void InitializeTarget(ReferenceTarget*& target) {
    target = 0;
    if (ReferenceTarget* object = target) {
        bool enabled = OSDisableInterrupts() != 0;
        ++object->references;
        OSRestoreInterrupts(enabled);
    }
}

Trigger* InitTrigger(Trigger* self, Name* type, void*, unsigned) {
    InitializeBase(self, type);
    self->dispatch = triggerDispatch;
    self->secondary.dispatch = triggerDispatch + 0x10;
    self->listener = triggerDispatch + 0x318;
    self->enabled = false;
    InitializeTarget(self->target);
    self->state[0] = 0;
    self->state[1] = 0;
    self->objects.data = 0;
    self->objects.count = 0;
    self->objects.capacity = 0;
    self->unknown48 = 0;
    self->elapsed = zero;
    self->enter = true;
    self->exit = true;
    self->contacts.data = 0;
    self->contacts.count = 0;
    self->contacts.capacity = 0;
    self->flags[0] = 0;
    self->flags[1] = 0;
    self->flags[2] = 0x80000000;
    ValueStorage<unsigned>* first = &self->first;
    InitFirst(first);
    first->dispatch = planeDispatch;
    ValueStorage<unsigned>* second = &self->second;
    InitSecond(second);
    second->dispatch = targetDispatch;
    return self;
}
#else
inline void InstallBody(RigidBody* self, unsigned count) {
    InitBody(self, &componentType, baseType, count);
    self->dispatch = componentDispatch;
    self->component.dispatch = componentDispatch + 0x0C;
    self->component.secondary.dispatch = componentDispatch + 0x1C;
    self->listener = componentDispatch + 0x324;
    self->pending = false;
}

inline void InstallTrigger(Trigger* self, unsigned count) {
    InitTrigger(self, &componentType, baseType, count);
    self->dispatch = componentDispatch;
    self->secondary.dispatch = componentDispatch + 0x10;
    self->listener = componentDispatch + 0x318;
}

#if defined(RANGE_StaticBody)
struct Component : RigidBody {
    BodyList bodies;
    int index;
};
inline void Initialize(Component* self) {
    InstallBody(self, 13);
    InitBodyList(&self->bodies, 0);
    self->index = -1;
}
#elif defined(RANGE_DynamicBody)
struct Component : RigidBody {
    Flag mover, killOnCrushing, immuneToCrushing;
    unsigned unknown94;
    char unknown98[0x10];
    bool active;
};
inline void Initialize(Component* self) {
    InstallBody(self, 37);
    InitMover(&self->mover);
    InitKillOnCrushing(&self->killOnCrushing);
    InitImmuneToCrushing(&self->immuneToCrushing);
    self->unknown94 = 0;
    self->active = false;
}
#elif defined(RANGE_CharacterBody)
struct Component : RigidBody {
    char unknown7C[8];
    unsigned state[3];
    Number entityHeight;
};
inline void Initialize(Component* self) {
    InstallBody(self, 21);
    self->characterPending = false;
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    InitEntityHeight(&self->entityHeight);
}
#elif defined(RANGE_PhantomShape)
struct Component : RigidBody {};
inline void Initialize(Component* self) {
    InstallBody(self, 15);
    self->phantomPending = false;
}
#elif defined(RANGE_TriggerDamage)
struct Component : Trigger {
    bool active;
    unsigned handle;
};
inline void Initialize(Component* self) {
    InstallTrigger(self, 12);
    self->active = false;
    InitHandle(&self->handle);
}
#elif defined(RANGE_TriggerPlane)
struct Component : Trigger {
    bool active;
    Pair size;
    Entity tracked;
    unsigned unknown90;
};
inline void Initialize(Component* self) {
    InstallTrigger(self, 9);
    self->active = false;
    InitPlaneSize(&self->size);
    InitTrackedEntity(&self->tracked);
    self->unknown90 = 0;
}
#endif

void* CreateComponent() {
    unsigned tag = 0;
    Component* self = static_cast<Component*>(NiNewObject(sizeof(Component), &tag));
    if (self) Initialize(self);
    void* result = self;
    if (result) {
#if defined(RANGE_TriggerDamage) || defined(RANGE_TriggerPlane)
        result = &self->secondary;
#else
        result = &self->component.secondary;
#endif
    }
    return result;
}
#endif
}
