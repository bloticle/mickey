#include "Scripting/ScriptContext.h"
#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct SketchChannel { char storage[12]; };
struct SketchSettings {
    char unknown[0xF4];
    SketchChannel first, second;
};
struct WatchState { char unknown[0x54]; bool active; };
struct SketchManager { char unknown[0x64]; WatchState* watch; };
struct ChildList;
struct EntityData;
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
    WatchOn = 120, TVOn = 122, TVOff, AnvilOn, AnvilOff, CrushedByAnvil = 0x8023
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
