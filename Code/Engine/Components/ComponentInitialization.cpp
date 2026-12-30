#include "Components/PropertyStorage.h"
#include "Components/ComponentHeader.h"
#include "ReferenceCount.h"
#include "NiSystem/NiMemObject.h"

// The registration factory returns the secondary interface. The other
// creation path passes a context to the base and returns the full object.
// The third interface name is provisional. Its dispatch starts at +0x318.
struct ListenerHeader : ComponentHeader {
    const char* listener;
};

typedef ValueStorage<PropertyByte> Flag;
typedef ValueStorage<float> Number;
typedef ValueStorage<int> Integer;
typedef ValueStorage<Name> Text;
typedef ValueStorage<JPSGeneralEntity*> Entity;

extern "C" {
extern Name componentType;
extern char baseType[];
extern const char componentDispatch[];
extern const float zero, one, negativeOne;
inline void Install(ComponentHeader* self) {
    self->dispatch = componentDispatch;
    self->secondary.dispatch = componentDispatch + 0x10;
}

inline void InstallListener(ListenerHeader* self) {
    InitListener(&self->listener);
    Install(self);
    self->listener = componentDispatch + 0x318;
}

#if defined(RANGE_CreateGuardianHint)
// This registration has an additional interface before ComponentHeader.
// The registration at .text+0xC8348 binds it to GuardianHintComponent.
struct Component {
    const char* dispatch;
    unsigned unknown04[2];
    ListenerHeader base;
    unsigned unknown3C;
    unsigned handles[2];
    unsigned state[6];
    float frame[4];
    unsigned unknown70[4];
};
void InitPrefix(void*);
void InitState(void*);
void InitFrame(void*);
void* CreateComponent() {
    unsigned tag = 0;
    Component* self = static_cast<Component*>(NiNewObject(sizeof(Component), &tag));
    if (self) {
        InitPrefix(self);
        InitBase(&self->base, &componentType, baseType, 7);
        InitListener(&self->base.listener);
        self->dispatch = componentDispatch;
        self->base.dispatch = componentDispatch + 0x0C;
        self->base.secondary.dispatch = componentDispatch + 0x1C;
        self->base.listener = componentDispatch + 0x324;
        InitHandle(&self->handles[0]);
        InitHandle(&self->handles[1]);
        InitState(self->state);
        InitFrame(self->frame);
    }
    void* result = self;
    if (result)
        result = static_cast<char*>(result) + 0x14;
    return result;
}
#elif defined(RANGE_CreatePlayerPickup) || defined(RANGE_CreatePlayerPickupWithContext)
enum { BASE_ARGUMENT = 8 };
typedef struct PlayerPickupStorage Component;
struct PlayerPickupStorage : ComponentHeader {
    Flag autoAttracts;
    Number radius, speed;
    Flag shouldBob;
    ReferenceSlot link;
    unsigned unknown50, unknown54;
    float elapsed, delay;
    bool pending, attracting;
    float wait, phase, baseline;
    unsigned target;
};
Flag* Construct_PlayerPickupComponent_AutoAttracts(Flag*);
Number* Construct_PlayerPickupComponent_AutoAttractRadius(Number*);
Number* Construct_PlayerPickupComponent_AutoAttractSpeed(Number*);
Flag* Construct_PlayerPickupComponent_ShouldBob(Flag*);
ReferenceSlot* InitLink(ReferenceSlot*, ReferenceTarget*);

inline void Initialize(Component* self) {
    Install(self);
    Construct_PlayerPickupComponent_AutoAttracts(&self->autoAttracts);
    Construct_PlayerPickupComponent_AutoAttractRadius(&self->radius);
    Construct_PlayerPickupComponent_AutoAttractSpeed(&self->speed);
    Construct_PlayerPickupComponent_ShouldBob(&self->shouldBob);
    InitLink(&self->link, 0);
    self->unknown50 = 0;
    self->unknown54 = 0;
    self->elapsed = zero;
    self->delay = zero;
    self->pending = false;
    self->attracting = false;
    self->wait = zero;
    self->phase = zero;
    self->baseline = zero;
    InitHandle(&self->target);
}

#elif defined(RANGE_CreateHealth) || defined(RANGE_CreateHealthWithContext)
enum { BASE_ARGUMENT = 11 };
typedef struct HealthStorage Component;
struct HealthStorage : ListenerHeader {
    unsigned char flags, state;
    Integer health;
    Flag infiniteHealth;
    float currentHealth;
    float channels[14];
    unsigned handle;
};
Integer* Construct_HealthComponent_Health(Integer*);
Flag* Construct_HealthComponent_InfiniteHealth(Flag*);

inline void Initialize(Component* self) {
    InstallListener(self);
    self->flags = 0;
    self->state = 0;
    Construct_HealthComponent_Health(&self->health);
    Construct_HealthComponent_InfiniteHealth(&self->infiniteHealth);
    self->currentHealth = zero;
    InitChannels(self->channels);
    InitHandle(&self->handle);
}

#elif defined(RANGE_CreateTargetable) || defined(RANGE_CreateTargetableWithContext)
enum { BASE_ARGUMENT = 3 };
typedef struct TargetableStorage Component;
struct TargetableStorage : ComponentHeader {
    unsigned unknown2C;
    Number targetValue;
    Text bone;
    bool enabled;
    unsigned unknown44;
};
Number* Construct_TargetableComponent_Target_Value(Number*);
Text* Construct_TargetableComponent_Bone_Target_Name(Text*);

inline void Initialize(Component* self) {
    Install(self);
    Construct_TargetableComponent_Target_Value(&self->targetValue);
    Construct_TargetableComponent_Bone_Target_Name(&self->bone);
    self->enabled = true;
    self->unknown44 = 0;
}

#elif defined(RANGE_CreateLOD) || defined(RANGE_CreateLODWithContext)
enum { BASE_ARGUMENT = 2 };
typedef struct LODStorage Component;
struct LODStorage : ListenerHeader {
    bool unknown30;
    Number highRange, lowUpdateFrequency;
    float lastUpdate;
    char state[16];
    bool unknown58, unknown59;
    char unknown5A[6];
};
Number* Construct_LODComponent_High_LOD_Range(Number*);
Number* Construct_LODComponent_LowLODUpdateFrequency(Number*);
void InitState(void*);

inline void Initialize(Component* self) {
    InstallListener(self);
    self->unknown30 = false;
    Construct_LODComponent_High_LOD_Range(&self->highRange);
    Construct_LODComponent_LowLODUpdateFrequency(&self->lowUpdateFrequency);
    self->lastUpdate = negativeOne;
    InitState(self->state);
    self->unknown58 = true;
    self->unknown59 = true;
}

#elif defined(RANGE_CreateRotator) || defined(RANGE_CreateRotatorWithContext)
enum { BASE_ARGUMENT = 12 };
typedef struct RotatorStorage Component;
struct RotatorStorage : ListenerHeader {
    unsigned unknown30;
    Number maxSpeed, acceleration;
    float scale;
    unsigned unknown48;
    bool flags[4];
    float speed;
    unsigned unknown54;
};
Number* Construct_RotatorComponent_Max_Speed(Number*);
Number* Construct_RotatorComponent_Acceleration(Number*);

inline void Initialize(Component* self) {
    InstallListener(self);
    Construct_RotatorComponent_Max_Speed(&self->maxSpeed);
    Construct_RotatorComponent_Acceleration(&self->acceleration);
    self->scale = one;
    self->flags[0] = false;
    self->flags[1] = false;
    self->flags[2] = false;
    self->flags[3] = false;
    self->speed = zero;
    self->unknown54 = 0;
}

#elif defined(RANGE_CreateAudioController) || defined(RANGE_CreateAudioControllerWithContext)
enum { BASE_ARGUMENT = 9 };
typedef struct AudioControllerStorage Component;
struct AudioControllerStorage : ListenerHeader {
    bool unknown30;
    float timer;
    Flag effectEnabled;
    char unknown40[16];
    PropertyArray<void*> link;
};
Flag* Construct_AudioControllerComponent_Effect_Enabled(Flag*);

inline void Initialize(Component* self) {
    InstallListener(self);
    self->unknown30 = false;
    self->timer = zero;
    Construct_AudioControllerComponent_Effect_Enabled(&self->effectEnabled);
    InitAudioLink(&self->link, 0);
}

#elif defined(RANGE_CreateSplineFollower) || defined(RANGE_CreateSplineFollowerWithContext)
enum { BASE_ARGUMENT = 12 };
typedef struct SplineFollowerStorage Component;
struct SplineFollowerStorage : ComponentHeader {
    unsigned unknown2C;
    Number initialSpeed, holdTime;
    Integer orientation;
    Number rotationLimit;
    Entity lookAt;
    Flag ease;
    unsigned unknown60;
    float time;
    bool unknown68;
    unsigned links[3];
    bool flags[4];
    char unknown7C[12];
    unsigned state[3];
    char unknown94[12];
    char frames[3][16];
};
Number* Construct_SplineFollowerComponent_InitialSpeed(Number*);
Number* Construct_SplineFollowerComponent_InitialHoldTime(Number*);
Integer* Construct_SplineFollowerComponent_OrientationType(Integer*);
Number* Construct_SplineFollowerComponent_RotationLimit(Number*);
Entity* Construct_SplineFollowerComponent_LookAtEntity(Entity*);
Flag* Construct_SplineFollowerComponent_EaseInOut(Flag*);
void InitFrame(void*);

inline void Initialize(Component* self) {
    Install(self);
    Construct_SplineFollowerComponent_InitialSpeed(&self->initialSpeed);
    Construct_SplineFollowerComponent_InitialHoldTime(&self->holdTime);
    Construct_SplineFollowerComponent_OrientationType(&self->orientation);
    Construct_SplineFollowerComponent_RotationLimit(&self->rotationLimit);
    Construct_SplineFollowerComponent_LookAtEntity(&self->lookAt);
    Construct_SplineFollowerComponent_EaseInOut(&self->ease);
    self->unknown60 = 0;
    self->time = zero;
    self->unknown68 = false;
    self->links[0] = 0;
    self->links[1] = 0;
    self->links[2] = 0;
    self->flags[0] = false;
    self->flags[1] = false;
    self->flags[2] = false;
    self->flags[3] = false;
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    InitFrame(self->frames[0]);
    InitFrame(self->frames[1]);
    InitFrame(self->frames[2]);
}

#elif defined(RANGE_CreateStimulusReflect) || defined(RANGE_CreateStimulusReflectWithContext)
enum { BASE_ARGUMENT = 17 };
struct Component : ListenerHeader {
    unsigned state[4];
    PropertyArray<void*> sources, targets;
    unsigned handle, unknown54;
};
void InitState(void*);
void InitSources(void*, unsigned);
void InitTargets(void*, unsigned);
inline void Initialize(Component* self) {
    InstallListener(self);
    InitState(self->state);
    InitSources(&self->sources, 0);
    InitTargets(&self->targets, 0);
    InitHandle(&self->handle);
}

#elif defined(RANGE_CreateTurret) || defined(RANGE_CreateTurretWithContext)
enum { BASE_ARGUMENT = 10 };
struct Component : ListenerHeader {
    bool active;
    char unknown31[15];
    float frame[4];
    unsigned handles[3];
    char unknown5C[16];
    unsigned state[5];
    float targetFrame[4];
};
void InitFrame(void*);
void InitState(void*);
inline void Initialize(Component* self) {
    InstallListener(self);
    self->active = false;
    InitFrame(self->frame);
    InitHandle(&self->handles[0]);
    InitHandle(&self->handles[1]);
    InitHandle(&self->handles[2]);
    InitState(self->state);
    InitFrame(self->targetFrame);
}

#elif defined(RANGE_CreateGameEvents) || defined(RANGE_CreateGameEventsWithContext)
enum { BASE_ARGUMENT = 12 };
struct Component : ListenerHeader {
    unsigned unknown30;
    PropertyArray<void*> events;
    bool pending, unknown3D, enabled;
    unsigned index;
    PropertyArray<void*> listeners;
    unsigned handle;
    bool flags[2];
};
void InitEvents(void*, unsigned);
void InitListeners(void*, unsigned);
inline void Initialize(Component* self) {
    InstallListener(self);
    InitEvents(&self->events, 0);
    self->pending = false;
    self->enabled = true;
    self->index = 0;
    InitListeners(&self->listeners, 0);
    InitHandle(&self->handle);
    self->flags[0] = false;
    self->flags[1] = false;
}

#elif defined(RANGE_CreateWeapon) || defined(RANGE_CreateWeaponWithContext)
enum { BASE_ARGUMENT = 17 };
struct Component : ListenerHeader {
    bool unknown30, active;
    unsigned handle;
    float time;
};
inline void Initialize(Component* self) {
    InstallListener(self);
    self->active = false;
    InitHandle(&self->handle);
    self->time = zero;
}

#elif defined(RANGE_CreateChild) || defined(RANGE_CreateChildWithContext)
enum { BASE_ARGUMENT = 3 };
struct Component : ComponentHeader {
    bool active;
    PropertyArray<void*> links;
    unsigned unknown38;
};
void InitLinks(void*, unsigned);
inline void Initialize(Component* self) {
    Install(self);
    self->active = false;
    InitLinks(&self->links, 0);
    self->unknown38 = 0;
}

#elif defined(RANGE_CreateCameraControlPoint) || defined(RANGE_CreateCameraControlPointWithContext)
enum { BASE_ARGUMENT = 2 };
struct Component : ComponentHeader {
    bool active;
    float position[3];
    bool flags[2];
    float frame[4];
    unsigned unknown50;
    float values[2];
    unsigned unknown5C;
};
void InitFrame(void*);
inline void Initialize(Component* self) {
    Install(self);
    self->active = false;
    self->position[0] = zero;
    self->position[1] = zero;
    self->position[2] = zero;
    self->flags[0] = false;
    self->flags[1] = false;
    InitFrame(self->frame);
    self->unknown50 = 0;
    self->values[0] = zero;
    self->values[1] = zero;
}

#elif defined(RANGE_CreateShooter) || defined(RANGE_CreateShooterWithContext)
enum { BASE_ARGUMENT = 12 };
struct Component : ComponentHeader {
    bool active;
    unsigned unknown30, unknown34;
    bool flags[3];
    PropertyArray<void*> link;
    char unknown44[12];
    float frame[4];
    bool unknown60;
    char unknown61[15];
    float targetFrame[4];
};
void InitFrame(void*);
inline void Initialize(Component* self) {
    Install(self);
    self->active = false;
    self->unknown30 = 0;
    self->unknown34 = 0;
    self->flags[0] = false;
    self->flags[1] = false;
    self->flags[2] = false;
    InitAudioLink(&self->link, 0);
    InitFrame(self->frame);
    self->unknown60 = false;
    InitFrame(self->targetFrame);
}

#elif defined(RANGE_CreatePhysicsConstraint) || defined(RANGE_CreatePhysicsConstraintWithContext)
enum { BASE_ARGUMENT = 6 };
struct Component : ComponentHeader {
    unsigned state[8];
    unsigned endpoints[2];
};
void InitEndpoint(unsigned*);
inline void Initialize(Component* self) {
    Install(self);
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    self->state[3] = 0;
    self->state[4] = 0;
    self->state[5] = 0;
    self->state[6] = 0;
    self->state[7] = 0;
    InitEndpoint(&self->endpoints[0]);
    InitEndpoint(&self->endpoints[1]);
}

#elif defined(RANGE_CreatePhysicsPhantom) || defined(RANGE_CreatePhysicsPhantomWithContext)
enum { BASE_ARGUMENT = 5 };
struct Component : ComponentHeader {
    bool active;
    unsigned state[3];
    unsigned endpoints[2];
    float vector[3];
    unsigned unknown50;
    bool unknown54;
};
void InitEndpoint(unsigned*);
void InitVector(void*);
inline void Initialize(Component* self) {
    Install(self);
    self->active = false;
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    InitEndpoint(&self->endpoints[0]);
    InitEndpoint(&self->endpoints[1]);
    InitVector(self->vector);
    self->unknown50 = 0;
    self->unknown54 = false;
}
#endif

#ifndef RANGE_CreateGuardianHint
#ifdef CreateWithContext
Component* CreateWithContext(void* factory, void* context) {
    unsigned tag = 0;
    Component* self = static_cast<Component*>(NiNewObject(sizeof(Component), &tag));
    if (self) {
        InitWithContext(self, &componentType, baseType, BASE_ARGUMENT, context);
        Initialize(self);
    }
    return self;
}
#else
void* CreateComponent() {
    unsigned tag = 0;
    Component* self = static_cast<Component*>(NiNewObject(sizeof(Component), &tag));
    if (self) {
        InitBase(self, &componentType, baseType, BASE_ARGUMENT);
        Initialize(self);
    }
    void* result = self;
    if (result)
        result = static_cast<char*>(result) + 8;
    return result;
}
#endif
#endif
}
