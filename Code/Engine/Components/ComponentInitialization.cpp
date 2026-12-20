#include "Components/PropertyStorage.h"
#include "NiSystem/NiMemObject.h"

// The registration factory returns the secondary interface. The other
// creation path passes a context to the base and returns the full object.
struct ComponentHeader {
    const char* dispatch;
    unsigned unknown04;
    const char* secondary;
    char unknown0C[0x20];
};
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
ComponentHeader* InitBase(ComponentHeader*, Name*, void*, unsigned);
ComponentHeader* InitWithContext(ComponentHeader*, Name*, void*, unsigned, void*);
const char** InitListener(const char**);
void InitHandle(unsigned*);

inline void Install(ComponentHeader* self) {
    self->dispatch = componentDispatch;
    self->secondary = componentDispatch + 0x10;
}

inline void InstallListener(ListenerHeader* self) {
    InitListener(&self->listener);
    Install(self);
    self->listener = componentDispatch + 0x318;
}

#if defined(RANGE_CreatePlayerPickup) || defined(RANGE_CreatePlayerPickupWithContext)
enum { BASE_ARGUMENT = 8 };
typedef struct PlayerPickupStorage Component;
struct PlayerPickupStorage : ComponentHeader {
    Flag autoAttracts;
    Number radius, speed;
    Flag shouldBob;
    unsigned link, unknown50, unknown54;
    float elapsed, delay;
    bool pending, attracting;
    float wait, phase, baseline;
    unsigned target;
};
Flag* Construct_PlayerPickupComponent_AutoAttracts(Flag*);
Number* Construct_PlayerPickupComponent_AutoAttractRadius(Number*);
Number* Construct_PlayerPickupComponent_AutoAttractSpeed(Number*);
Flag* Construct_PlayerPickupComponent_ShouldBob(Flag*);
void InitLink(unsigned*, unsigned);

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
void InitChannels(float*);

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
    unsigned link[2];
};
Flag* Construct_AudioControllerComponent_Effect_Enabled(Flag*);
void InitAudioLink(unsigned*, unsigned);

inline void Initialize(Component* self) {
    InstallListener(self);
    self->unknown30 = false;
    self->timer = zero;
    Construct_AudioControllerComponent_Effect_Enabled(&self->effectEnabled);
    InitAudioLink(self->link, 0);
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
#endif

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
}
