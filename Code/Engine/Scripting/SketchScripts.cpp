#include "Scripting/ScriptContext.h"
#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct SketchChannel {
    unsigned char current, target, start;
    float duration, remaining;
};
struct SketchSettings {
    char unknown[0xF4];
    SketchChannel first, second;
};
struct WatchState { char unknown[0x54]; bool active; };
struct SketchManager { char unknown[0x64]; WatchState* watch; };
struct ChildList;
struct EntityData {
    char unknown00[0xD0];
    unsigned char reserved : 4;
    unsigned char watch : 1;
};
struct Body;
struct BodyList {
    char unknown00[8];
    Body** data;
    int count;
};
struct Collider : Unresolved<0x310, 0x368, ComponentProperties> {
    virtual Body* GetBody(int) = 0;
    char unknown2C[0x30];
    BodyList* bodies;
};
struct PauseState : Unresolved<0x1F0, 0x2F0, NamedComponent> {
    virtual void Refresh() = 0;
    char unknown04[0x1C];
    unsigned char paused : 1;
    unsigned char reserved : 2;
    unsigned char previouslyPaused : 1;
};
struct SketchModifier {
    virtual void Set(float) = 0;
    virtual float Get() = 0;
};
struct Sketch : Unresolved<8, 0x74> {
    virtual float Evaluate(void*, unsigned, bool) = 0;
    char unknown04[0x10];
    unsigned index;
    char unknown18[0x14];
    float values[7];
    char defaults[0x17];
    bool cursorDisabled;
    char unknown60[0x74];
    char cursorRange[0x20];
    void* cursor;
    char unknownF8[0x10];
    SketchModifier* modifier;
    bool ignoreModifier;
};
struct Camera { char unknown[0x48]; float pauseTime; };
struct Actors {
    Handle* data;
    unsigned short count, capacity;
};
struct ActorComponent : Unresolved<0x100, 0x174, ComponentBase> {
    virtual bool AffectedByWatch() = 0;
};
struct Actor : Unresolved<0x100, 0x198, ComponentBase> {
    virtual int ComponentCount() = 0;
    virtual ActorComponent* ComponentAt(int) = 0;
};
struct Pausable : Unresolved<0x1F0, 0x2F8, NamedComponent> {
    virtual void SetPaused(bool) = 0;
    virtual void Pause() = 0;
    virtual bool KeepPaused() = 0;
    unsigned references;
};

struct WatchComponent : Pausable, ActorComponent {};

extern "C" {
extern int expectedArgs;
extern const float normalSpeed, zero, defaultPause;
extern SketchSettings* sketchSettings;
extern SketchManager* sketchManager;
void SetChannel(SketchChannel*, unsigned, float);
void SetWatch(SketchManager*, bool);
void SetWatchState(WatchState*, bool);
void SetTimeScale(World*, float);
float ReadFloat(ScriptArgs*);
__declspec(noinline) void ApplyWatch(EntityView*, bool);
Camera* GetCamera(EntityView*);
void SetPauseTime(Camera*, float);
void GetActors(World*, Actors*);
void ReleaseActors(Actors*);

#ifdef RANGE_SketchChannel
void SetChannel(SketchChannel* channel, unsigned target, float duration) {
    channel->start = channel->current;
    channel->target = target;
    channel->duration = duration;
    channel->remaining = duration;
}
#endif

// REL 0xB293C. The compiler schedules the flag load after the register save.
#ifdef DRAFT_SketchCurrentValue
__declspec(noinline) float CurrentValue(Sketch* sketch) {
    return sketch->ignoreModifier ? sketch->values[sketch->index]
                                  : sketch->values[sketch->index] + sketch->modifier->Get();
}
#endif

#ifdef RANGE_SketchValues
__declspec(noinline) float DefaultValue(Sketch* sketch);
__declspec(noinline) float CurrentValue(Sketch* sketch);
void ResetSketch(Sketch* sketch) {
    float value = DefaultValue(sketch);
    sketch->values[sketch->index] = value;
    sketch->modifier->Set(zero);
}
float DefaultValue(Sketch* sketch) {
    return sketch->Evaluate(sketch->defaults, sketch->index, true);
}
bool AboveDefault(Sketch* sketch) {
    float value = DefaultValue(sketch);
    return CurrentValue(sketch) > value;
}
extern const float cursorMargin;
void UpdateDefault(void*, int, float, int, int, void*, float);
void UpdateSketchCursor(Sketch* sketch) {
    if (!sketch->cursorDisabled) {
        float range = sketch->Evaluate(sketch->cursorRange, sketch->index, true);
        UpdateDefault(sketch->cursor, 1, range, 0, 0, 0, cursorMargin);
    }
}
#endif

#ifdef RANGE_WatchFlag
void ChangeWatchFlag(EntityData* data, bool active) {
    data->watch = active != 0;
}
#endif

#ifdef RANGE_ColliderBody
Body* BodyAt(Collider* collider, int index) {
    BodyList* bodies = collider->bodies;
    if (bodies && bodies->count > index) return bodies->data[index];
    return 0;
}
#endif

#ifdef RANGE_WatchPauseState
void RefreshPause(PauseState* state) { state->Refresh(); }
void SetPaused(PauseState* state, bool paused) { state->paused = paused; }
void SavePause(PauseState* state) { state->previouslyPaused = state->paused; }
#endif
#ifdef RANGE_WatchPreviousPause
unsigned WasPaused(PauseState* state) { return state->previouslyPaused; }
#endif

#ifdef RANGE_WatchState
void SetWatchState(WatchState* state, bool active) { state->active = active; }
#endif
#ifdef RANGE_WatchManager
void SetWatch(SketchManager* manager, bool active) { SetWatchState(manager->watch, active); }
#endif
#ifdef RANGE_WatchCamera
void SetPauseTime(Camera* camera, float value) { camera->pauseTime = value; }
#endif

#ifdef RANGE_WatchChildren
EntityData* GetData(EntityView*);
void ChangeWatchFlag(EntityData*, bool);
void UpdateFlag(EntityData*, bool, void (*)(EntityData*, bool));
ChildList* GetChildren(EntityView*);
JPSGeneralEntity* ChildAt(ChildList*, unsigned);
unsigned CountChildren(ChildList*);

__declspec(noinline) void ApplyWatch(EntityView* entity, bool active) {
    UpdateFlag(GetData(entity), active, ChangeWatchFlag);
    ChildList* children = GetChildren(entity);
    if (!children) return;
    for (unsigned i = 0; i < CountChildren(children); ++i) {
        EntityView* child = ChildAt(children, i);
        if (child) ApplyWatch(child, active);
    }
}
#endif

enum SketchEvent {
    WatchOn = 120, WatchOff, TVOn, TVOff, AnvilOn, AnvilOff, CrushedByAnvil = 0x8023
};

#ifdef RANGE_Script_ActivateWatchSketch
int Script_ActivateWatchSketch(ScriptState* state) {
    ScriptArgs args = {state};
    float duration = ReadFloat(&args);
    float scale = ReadFloat(&args);
    Handle self = context->self;
    World* registry = world;
    EntityView* owner = self.id == 0 ? 0 : Resolve(registry, self);
    if (!owner) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    if (normalSpeed != scale && scale > zero) {
        SetTimeScale(world, scale);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.activator = 0;
        event.type = WatchOn;
        event.instigator = 0;
        SendEvent(directory, &event, 0);
    }
    ApplyWatch(owner, true);
    SetChannel(&sketchSettings->first, 255, duration);
    SetChannel(&sketchSettings->second, 255, duration);
    SetWatch(sketchManager, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

inline EntityView* Player() {
    World* registry = world;
    Handle player = registry->player;
    return player.id == 0 ? 0 : Resolve(registry, player);
}

// REL 0x3B238. The paired velocity operations still differ in register allocation.
#ifdef DRAFT_Script_DeactivateWatchSketch
typedef __vec2x32float__ Pair;
struct Velocity {
    union {
        struct { Pair xy, zw; };
        struct { float x, y, z, w; };
    };
} __attribute__((aligned(16)));

struct Motion : Unresolved<8, 0x48> {
    virtual void SetLinearVelocity(const Velocity&) = 0;
    virtual void SetAngularVelocity(const Velocity&) = 0;
};
struct Body {
    char unknown00[0xE0];
    char motion[0xD0];
    Velocity linear, angular;
};
struct PlayerController;
extern const Pair tolerance;
Collider* GetCollider(EntityView*);
float JPSGeneralEntity_GetRelativeTimeDilationFactor(JPSGeneralEntity*);
void ActivateBody(Body*);
PlayerController* GetPlayerController(EntityView*);
Sketch* FindSketch(PlayerController*, const Name&);
void ResetSketch(Sketch*);

inline bool NearlyEqual(const Velocity& a, const Velocity& b) {
    Velocity difference, epsilon;
    epsilon.xy = epsilon.zw = tolerance;
    difference.xy = a.xy - b.xy;
    difference.zw = a.zw - b.zw;
    difference.x = __fabsf(difference.x);
    difference.y = __fabsf(difference.y);
    difference.z = __fabsf(difference.z);
    difference.w = __fabsf(difference.w);
    unsigned y = difference.y <= epsilon.y ? 4 : 0;
    unsigned x = difference.x <= epsilon.x ? 8 : 0;
    unsigned z = difference.z <= epsilon.z ? 2 : 0;
    unsigned w = difference.w <= epsilon.w ? 1 : 0;
    unsigned mask = (w | y) | (z | x);
    return (mask & 14) == 14;
}

inline void ScaleVelocity(Velocity& out, const Velocity& in, float scale) {
    out.xy = in.xy;
    out.zw = in.zw;
    out.xy = out.xy * (Pair)scale;
    out.zw = out.zw * (Pair)scale;
}

int Script_DeactivateWatchSketch(ScriptState* state) {
    ScriptArgs args = {state};
    float duration = ReadFloat(&args);
    Actors actors;
    actors.data = 0;
    actors.count = 0;
    actors.capacity = 0;
    GetActors(world, &actors);
    unsigned count = actors.count;
    for (unsigned i = 0; i < count; ++i) {
        Handle& handle = actors.data[(unsigned short)i];
        World* registry = world;
        bool empty = handle.id == 0;
        EntityView* entity = empty ? 0 : Resolve(registry, handle);
        if (!entity) continue;
        Collider* collider = GetCollider(entity);
        if (!collider) continue;
        Body* body = collider->GetBody(0);
        if (!body) continue;
        float factor = JPSGeneralEntity_GetRelativeTimeDilationFactor(static_cast<JPSGeneralEntity*>(entity));
        Velocity velocity;
        ScaleVelocity(velocity, body->linear, normalSpeed / factor);
        if (!NearlyEqual(body->linear, velocity)) {
            ActivateBody(body);
            reinterpret_cast<Motion*>(body->motion)->SetLinearVelocity(velocity);
        }
        ScaleVelocity(velocity, body->angular, normalSpeed / factor);
        if (!NearlyEqual(body->angular, velocity)) {
            ActivateBody(body);
            reinterpret_cast<Motion*>(body->motion)->SetAngularVelocity(velocity);
        }
    }
    Handle self = context->self;
    World* registry = world;
    bool empty = self.id == 0;
    ApplyWatch(empty ? 0 : Resolve(registry, self), false);
    SetTimeScale(world, normalSpeed);
    SetChannel(&sketchSettings->first, 0, duration);
    SetChannel(&sketchSettings->second, 0, duration);
    SetWatch(sketchManager, false);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.activator = 0;
    event.type = WatchOff;
    event.instigator = 0;
    SendEvent(directory, &event, 0);
    EntityView* player = Player();
    if (player) {
        PlayerController* controller = GetPlayerController(player);
        if (controller) {
            Name name = {Intern("Sketch_Watch")};
            Sketch* sketch = FindSketch(controller, name);
            ReleaseName(&name);
            if (sketch) ResetSketch(sketch);
        }
    }
    ReleaseActors(&actors);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_PauseWatchSketch
int Script_PauseWatchSketch(ScriptState* state) {
    ScriptArgs args = {state};
    EntityView* player = Player();
    int argc = Count(&args);
    float time = defaultPause;
    if (argc > 1) time = ReadFloat(&args);
    Camera* camera = GetCamera(player);
    if (camera) SetPauseTime(camera, time);

    Actors actors;
    actors.data = 0;
    actors.count = 0;
    actors.capacity = 0;
    GetActors(world, &actors);
    Actor* actor;
    unsigned count = actors.count;
    unsigned i;
    int j;
    for (i = 0; i < count; ++i) {
        Handle& handle = actors.data[(unsigned short)i];
        World* registry = world;
        EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
        actor = reinterpret_cast<Actor*>(entity);
        if (player == entity) continue;
        int components = actor->ComponentCount();
        for (j = 0; j < components; ++j) {
            ActorComponent* component = actor->ComponentAt(j);
            if (!component || !component->AffectedByWatch()) continue;
            Pausable* primary = static_cast<WatchComponent*>(component);
            primary->Pause();
            primary->SetPaused(true);
        }
    }
    ReleaseActors(&actors);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_UnpauseWatchSketch
int Script_UnpauseWatchSketch(ScriptState*) {
    EntityView* player = Player();
    Camera* camera = GetCamera(player);
    if (camera) SetPauseTime(camera, zero);

    Actors actors;
    actors.data = 0;
    actors.count = 0;
    actors.capacity = 0;
    GetActors(world, &actors);
    Actor* actor;
    unsigned count = actors.count;
    unsigned i;
    int j;
    for (i = 0; i < count; ++i) {
        Handle& handle = actors.data[(unsigned short)i];
        World* registry = world;
        EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
        actor = reinterpret_cast<Actor*>(entity);
        if (player == entity) continue;
        int components = actor->ComponentCount();
        for (j = 0; j < components; ++j) {
            ActorComponent* component = actor->ComponentAt(j);
            if (!component || !component->AffectedByWatch()) continue;
            Pausable* primary = static_cast<WatchComponent*>(component);
            if (!primary->KeepPaused()) primary->SetPaused(false);
        }
    }
    ReleaseActors(&actors);
    return 0;
}
#endif

#ifdef RANGE_SketchEvents
inline int FireSketch(SketchEvent type) {
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = type;
    event.instigator = world->player.id;
    SendEvent(directory, &event, 0);
    return 0;
}

int Script_ActivateTVSketch(ScriptState*) { return FireSketch(TVOn); }
int Script_DeactivateTVSketch(ScriptState*) { return FireSketch(TVOff); }
int Script_ActivateAnvilSketch(ScriptState*) { return FireSketch(AnvilOn); }
int Script_DeactivateAnvilSketch(ScriptState*) { return FireSketch(AnvilOff); }
#endif

#ifdef RANGE_Script_RaiseCrushedByAnvilEvent
int Script_RaiseCrushedByAnvilEvent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "RaiseCrushedByAnvilEvent", expectedArgs);
    Handle activator, instigator;
    PopHandle(&args, instigator);
    PopHandle(&args, activator);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = CrushedByAnvil;
    event.instigator = instigator.id;
    event.activator = activator.id;
    SendEvent(directory, &event, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
