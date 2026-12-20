// Partial source. Unmatched methods are isolated at the end of this file.
#if !(defined(DRAFT_MantleQuery))
// Partial reconstruction. Input state, jump events, ledge contact and fall damage.
#if defined(RANGE_MickeyPlayerMotionHeights) || defined(RANGE_MickeyPlayerMotionJump) || defined(RANGE_MotionLedge) || defined(RANGE_MotionMantle) || defined(RANGE_MotionAir) \
    || defined(RANGE_MotionSettings) || defined(RANGE_MotionScripts)
#include "MickeyPlayerMotionControllerComponent.h"
#endif

#ifdef RANGE_MotionSettings
extern "C" {
void WriteStompVector(StompSettings*, const Position&);
void WriteStompMultiplier(StompSettings*, float);

void SetStompVector(MotionProperties* self, const Position& vector) {
    if (self->stomp)
        WriteStompVector(self->stomp, vector);
}

void SetStompHeightJumpMultiplier(MotionProperties* self, float multiplier) {
    if (self->stomp)
        WriteStompMultiplier(self->stomp, multiplier);
}
}
#endif

#if defined(RANGE_MotionScripts) || defined(RANGE_MotionRegistration)
struct ScriptState;
typedef int (*ScriptFunction)(ScriptState*);
extern "C" {
extern const char scriptNames[];
int ScriptReturnToLastSolidGround(ScriptState*);
int Script_SetStompHeightJumpMultiplier(ScriptState*);
int MMC_SetLedgeGrabEnabled(ScriptState*);
int MMC_SetWallPushingEnabled(ScriptState*);

#ifdef RANGE_MotionScripts
struct ScriptArgs { ScriptState* state; };
struct Message {
    char unknown[0x22];
    bool full;
    char padding;
    char text[1024];
};
struct World;
extern World* world;
extern int returnCount, stompCount, ledgeCount, wallCount;
int Count(ScriptArgs*);
void InitMessage(Message*, char*, unsigned, const char*);
void AppendString(Message*, const char*);
void AppendInt(Message*, int);
const char* GetMessage(Message*);
void ScriptError(ScriptArgs*, const char*);
void ReleaseMessage(Message*, int);
void PopHandle(ScriptArgs*, Handle&);
void PopBool(ScriptArgs*, bool&);
void PopFloat(ScriptArgs*, float&);
void ReleaseArgs(ScriptArgs*, int);
EntityView* Resolve(World*, const Handle&);
MotionProperties* FindMotion(EntityView*);
void ReturnToLastSolidGround(MotionProperties*);
void SetStompHeightJumpMultiplier(MotionProperties*, float);

inline Message& AddName(Message& message, const char* name) {
    if (message.full)
        return message;
    AppendString(&message, name);
    return message;
}

inline Message& AddNumber(Message& message, const int& value) {
    if (message.full)
        return message;
    AppendInt(&message, value);
    return message;
}

inline void CheckCount(ScriptArgs& args, int count, const char* name, const int& expected) {
    if (Count(&args) != count) {
        Message message;
        InitMessage(&message, message.text, sizeof(message.text), scriptNames + 0x1F9);
        Message& named = AddName(message, name);
        Message& actual = AddNumber(named, Count(&args));
        Message& complete = AddNumber(actual, expected);
        ScriptError(&args, GetMessage(&complete));
        ReleaseMessage(&message, 0);
    }
}

inline EntityView* PopEntity(ScriptArgs& args, Handle& handle) {
    PopHandle(&args, handle);
    World* registry = world;
    return handle.id == 0 ? 0 : Resolve(registry, handle);
}

int ScriptReturnToLastSolidGround(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x7E03, returnCount);
    Handle handle = {0};
    if (MotionProperties* motion = FindMotion(PopEntity(args, handle)))
        ReturnToLastSolidGround(motion);
    ReleaseArgs(&args, -1);
    return 0;
}

int Script_SetStompHeightJumpMultiplier(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x7E21, stompCount);
    Handle handle = {0};
    float multiplier;
    PopFloat(&args, multiplier);
    if (MotionProperties* motion = FindMotion(PopEntity(args, handle)))
        SetStompHeightJumpMultiplier(motion, multiplier);
    ReleaseArgs(&args, -1);
    return 0;
}

int MMC_SetLedgeGrabEnabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x7E45, ledgeCount);
    Handle handle = {0};
    bool enabled;
    PopBool(&args, enabled);
    if (EntityView* entity = PopEntity(args, handle)) {
        if (MotionProperties* motion = FindMotion(entity)) {
            if (enabled)
                motion->ledgeFlags |= 2;
            else
                motion->ledgeFlags &= ~2u;
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}

int MMC_SetWallPushingEnabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x7E5D, wallCount);
    Handle handle = {0};
    bool enabled;
    PopBool(&args, enabled);
    if (EntityView* entity = PopEntity(args, handle)) {
        if (MotionProperties* motion = FindMotion(entity))
            motion->wallPushingEnabled = enabled;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_MotionRegistration
struct Registry { ScriptState* state; };
extern Registry* scripts;
Registry* AllocateRegistry(unsigned);
void InitRegistry(Registry*);
void RegisterFunction(Registry*, const char*, ScriptFunction);

inline Registry* GetRegistry() {
    if (!scripts) {
        Registry* registry = AllocateRegistry(sizeof(Registry));
        if (registry)
            registry->state = 0;
        scripts = registry;
        InitRegistry(scripts);
    }
    return scripts;
}

void RegisterMotionScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x7E77, ScriptReturnToLastSolidGround);
    RegisterFunction(GetRegistry(), scriptNames + 0x7E8F, Script_SetStompHeightJumpMultiplier);
    RegisterFunction(GetRegistry(), scriptNames + 0x7EAC, MMC_SetLedgeGrabEnabled);
    RegisterFunction(GetRegistry(), scriptNames + 0x7EC0, MMC_SetWallPushingEnabled);
}
#endif
}
#endif

#ifdef RANGE_MickeyPlayerMotionHeights
extern "C" {
extern const float stateGrace;
extern const float jumpTolerance;
int PreviousState(MotionProperties*);
int CurrentState(MotionProperties*);
void OnDoubleJumpStop(MotionProperties*);
void GetPosition(EntityView*, Position&);
void BaseMove(MotionProperties*, float, EntityView*, bool, bool);

void Motion_MoveCharacter(MotionProperties* self, float dt, EntityView* entity, bool a, bool b) {
    if (PreviousState(self) == 8 && CurrentState(self) != 8)
        self->stateTimer = stateGrace;

    if (self->doubleJump) {
        float minTime;
        self->ReadFloat(motionProperties[25]->name, minTime, 0);
        if (CurrentState(self) != 1 && CurrentState(self) != 2) {
            OnDoubleJumpStop(self);
        } else if (self->timer.Elapsed() > minTime) {
            Position position;
            GetPosition(self->owner, position);
            if (self->jumpHeight - jumpTolerance > position.y)
                OnDoubleJumpStop(self);
        }
    }
    BaseMove(self, dt, entity, a, b);
}


float Motion_GetNewDoubleJumpHeight(const MotionProperties* motion) {
    float value;
    motion->ReadFloat(motionProperties[4]->name, value, 0);
    float scale = motion->scale;
    return value * scale;
}
float Motion_GetDoubleJumpAddedHeight(const MotionProperties* motion) {
    float value;
    motion->ReadFloat(motionProperties[3]->name, value, 0);
    float scale = motion->scale;
    return value * scale;
}
float Motion_GetStompHeight(const MotionProperties* motion) {
    float value;
    motion->ReadFloat(motionProperties[0]->name, value, 0);
    float scale = motion->scale;
    return value * scale;
}
}
#endif

#ifdef RANGE_MickeyPlayerMotionJump
struct Event {
    unsigned short id;
    unsigned target, source;
    const void* dispatch;
};
extern "C" {
extern const char motionEventTable[];
extern void* eventManager;
extern unsigned entityHandleType;
void InitializeHandle(unsigned*, unsigned, EntityView*);
void SendEvent(void*, Event&, bool);
extern const float zero;
void GetPosition(EntityView*, Position&);
void OnDoubleJumpStart(MotionProperties* self) {
    bool enabled;
    self->ReadBool(motionProperties[24]->name, enabled, 0);
    if (!enabled) {
        Position position;
        GetPosition(self->owner, position);
        self->jumpHeight = position.y;
        self->doubleJump = true;
        Event notice;
        notice.dispatch = motionEventTable;
        notice.target = 0;
        notice.source = 0;
        notice.id = 0xA5;
        SendEvent(eventManager, notice, false);
        self->timer.Reset(zero);
    }
    Event event;
    event.dispatch = motionEventTable;
    event.target = 0;
    event.source = 0;
    event.id = 0x8024;
    EntityView* entity = self->owner;
    unsigned type = entityHandleType;
    unsigned handle;
    if (!entity)
        handle = 0;
    else
        InitializeHandle(&handle, type, entity);
    event.target = handle;
    SendEvent(eventManager, event, false);
}

void OnDoubleJumpStop(MotionProperties* self) {
    self->doubleJump = false;
    Event event;
    event.dispatch = motionEventTable;
    event.target = 0;
    event.source = 0;
    event.id = 0x8025;
    EntityView* entity = self->owner;
    unsigned type = entityHandleType;
    unsigned handle;
    if (!entity)
        handle = 0;
    else
        InitializeHandle(&handle, type, entity);
    event.target = handle;
    SendEvent(eventManager, event, false);
}
}
#endif

#ifdef RANGE_MickeyMotionReset
#include "MickeyMotionAnimation.h"

extern "C" {
extern MotionGlobals motionGlobals;
void NotifyTarget(void*, int);
void SetMotionFlag(Actor*, int);
void FinishReset(Actor*, int);
void ResetMotion(Actor* self, int notify) {
    if (self->eventTarget && notify) NotifyTarget(self->eventTarget, 17);
    self->pending = 0;
    self->state = 0;
    SetMotionFlag(self, 0);
    self->flags |= 1;
    self->play(motionGlobals.motion + 4, self->speed, 0);
    FinishReset(self, notify);
}
}
#endif

// Noncontiguous retail ranges compiled separately until their original unit is known.

#ifdef RANGE_MotionLedge
extern "C" bool Motion_CanLedgeGrabFromState(const void*, int state) {
    if ((state >= 2 && state <= 3) || (state >= 6 && state <= 7) || state == 10 || state == 12)
        return true;
    return false;
}

struct World;
extern "C" {
extern World* world;
extern const unsigned ledgeFilter;
EntityView* Resolve(World*,const Handle&);
void RestoreCollision(EntityView*);
void FilterCollision(EntityView*,EntityView*,unsigned);

inline EntityView* ResolveLedge(const Handle& handle) {
    World* manager = world;
    return !handle.id ? 0 : Resolve(manager, handle);
}
void Motion_SetCollisionWithLedgeGrabEntity(MotionProperties* self, bool enabled) {
    if (ResolveLedge(self->ledge->entity) && self->ledge->body) {
        if (enabled) {
            RestoreCollision(ResolveLedge(self->ledge->entity));
            self->collider->SetLayer(3);
        } else if (static_cast<int>(self->ledge->body->kind) == 5) {
            self->collider->SetLayer(18);
        } else {
            EntityView* other = ResolveLedge(self->ledge->entity);
            FilterCollision(self->owner, other, ledgeFilter);
        }
    }
}
}
#endif

#ifdef RANGE_MotionContacts
// The signed owner displacement follows the hkpCollidable convention.
// The retail comparison against 2 is preserved independently of SDK enums.
struct ContactBody {
    char unknown[0x10];
    signed char ownerOffset;
    char unknown11[7];
    unsigned char broadPhaseType;
};
struct Contact {
    char prefix[0x20];
    ContactBody* body;
    char unknown24[12];
};
struct Contacts { Contact* data; int count; };
struct Collector;
extern "C" {
const Contacts& GetContacts(Collector*);
bool Motion_CheckContacts(Collector* collector) {
    for (int i = 0; i < GetContacts(collector).count; ++i) {
        ContactBody* body = GetContacts(collector).data[i].body;
        char* owner = static_cast<int>(body->broadPhaseType) == 2
            ? reinterpret_cast<char*>(body) + body->ownerOffset : 0;
        if (!owner)
            return false;
    }
    return true;
}
}
#endif

#ifdef RANGE_MotionMantle
struct Rotation { Position axes[3]; };
extern "C" {
void GetPosition(EntityView*,Position&);
void GetRotation(EntityView*,Rotation&);
bool TestMantle(MotionProperties*, const Position&, const Rotation&);
bool Motion_CanMantle(MotionProperties* self) {
    if (!self->ledge)
        return false;
    Rotation rotation;
    Position origin;
    GetPosition(self->owner,origin);
    origin.y += self->ledge->heightOffset;
    GetRotation(self->owner,rotation);
    return TestMantle(self,origin,rotation);
}
}
#endif

#ifdef RANGE_MotionAir
extern "C" {
int GetBodyState(void*);
void BaseFallFromAir(MotionProperties*);
void SetMotionState(MotionProperties*, int, bool);
void NotifyOwner(EntityView*);

void Motion_FallFromAir(MotionProperties* self) {
    if (GetBodyState(self->body) != 1)
        BaseFallFromAir(self);
}

void Motion_EnterAir(MotionProperties* self) {
    SetMotionState(self, 2, true);
    NotifyOwner(self->owner);
}
}
#endif

#ifdef RANGE_MickeyPlayerMotionControllerComponent
struct Prefix { char unknown[8]; };
struct NiEntityInterface { char unknown; };
struct MotionOwner : Prefix, NiEntityInterface {};
struct Health;

extern "C" Health* FindHealth(NiEntityInterface*);
extern "C" void LoseHealth(Health*, int, bool);
struct BasicMotionControllerComponent {
    char unknown00[0x1C];
    MotionOwner* owner;
    void SendFallStim(float amount);
};

struct MickeyPlayerMotionControllerComponent : BasicMotionControllerComponent {
    char unknown20[0x45C-0x20];
    bool wasSliding;
    bool WasSliding() const;
    void SendFallStim(float amount);
};

bool MickeyPlayerMotionControllerComponent::WasSliding() const {
    return wasSliding;
}

void MickeyPlayerMotionControllerComponent::SendFallStim(float amount) {
    Health* health = FindHealth(owner);
    if (health)
        LoseHealth(health, static_cast<int>(amount), false);
    else
        BasicMotionControllerComponent::SendFallStim(amount);
}
#endif

#elif defined(DRAFT_MantleQuery)

// Unmatched. Excluded from retail builds and progress totals.
// REL .text 0x9B7E4..0x9B9FC
struct Position { float x, y, z, w; } __attribute__((aligned(16)));
struct Rotation { Position axes[3]; };
struct Transform { Rotation rotation; Position origin; };
struct Dimensions;
struct Motion {
    char unknown00[0x38];
    Dimensions* dimensions;
    char unknown3C[0x394-0x3C];
    float retryHeight;
    char unknown398[0x428-0x398];
    void* shape;
};
struct QueryOptions {
    bool flags[5];
    void* filter;
};
struct Collector {
    char storage[0x1E0];
    Collector(); // 23EE18
    ~Collector(); // 23EF6C
} __attribute__((aligned(16)));
extern "C" {
float GetForwardExtent(Dimensions*); // 37B218
float GetHeight(Dimensions*); // 37B210
void InitTransform(Transform*, const Rotation&, const Position&); // 745D8
int QueryShape(const Transform&, void*, Collector*, unsigned, int, const QueryOptions&, int, float); // 23E5FC
bool Motion_CheckContacts(Collector*); // 9B73C

bool TestMantle(Motion* self, const Position& origin, const Rotation& rotation) {
    Position forward = rotation.axes[2];
    Position probe = origin;
    float distance = 0.5f * GetForwardExtent(self->dimensions);
    probe.y += 0.5f * GetHeight(self->dimensions) + 0.1f;
    probe.x += forward.x * distance;
    probe.y += forward.y * distance;
    probe.z += forward.z * distance;
    probe.w += forward.w * distance;

    Transform transform;
    InitTransform(&transform, rotation, probe);
    QueryOptions options;
    options.flags[0] = true;
    options.flags[1] = true;
    options.flags[2] = true;
    options.flags[3] = false;
    options.flags[4] = true;
    options.filter = 0;
    Collector contacts;
    const unsigned mask = 0x602003;
    if (!QueryShape(transform, self->shape, &contacts, mask, 0, options, 0, 0.0f))
        return true;
    if (Motion_CheckContacts(&contacts))
        return true;

    probe.y += self->retryHeight;
    transform.origin = probe;
    if (!QueryShape(transform, self->shape, &contacts, mask, 0, options, 0, 0.0f))
        return true;
    if (Motion_CheckContacts(&contacts))
        return true;
    return false;
}
}

#endif
