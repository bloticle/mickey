#include "Scripting/ScriptArgs.h"
#include "Components/Dispatch.h"
#include "Entities/GeneralEntityView.h"

#include "Animation/AnimationEvents.h"

struct AnimationEvent { int index; void* payload; };
struct EventHeader { unsigned short type; };
struct BehaviorContext;
struct VariableMap { char unknown[0x14]; char indices[1]; };
union Variable { int integer; float number; };
struct Values { char unknown[8]; Variable* slots; };
struct BehaviorGraph : Unresolved<8, 0x20> {
    virtual void Trigger(BehaviorContext*, const AnimationEvent&) = 0;

    char unknown04[0x4C];
    VariableMap* variables;
    char unknown54[4];
    Values* values;
};
struct Skeleton {
    char unknown00[0x1C];
    JPSGeneralEntity* owner;
    char unknown20[0x68];
    BehaviorGraph* graph;
    char unknown8C[12];
    BehaviorContext* context;
};

extern "C" {
extern int expectedArgs;
extern const float zero;
extern Name eventNames[EventCount];
Skeleton* GetSkeleton(EntityView*);
int FindIndex(void*, int, int);
void NotifyEvent(Skeleton*, EntityView*, int, int, int);
void SetFloat(Skeleton*, int, float);
void SetInt(Skeleton*, int, int);
int GetInt(const Skeleton*, int);
void BaseHandleEvent(Skeleton*, EventHeader*);
void PushString(ScriptArgs*, const char*);
ReturnedName EventName(unsigned);

#ifdef RANGE_AnimationCleanup
struct Buffer { void* data; unsigned short size, capacity; };
extern Name names[8];
extern Buffer buffers[8];
void* DestroyName(void*, int);
void* DestroyBuffer(void*, int);
void DestroyArray(void*, void* (*)(void*, int), unsigned, unsigned);

void ReleaseEventNames() { DestroyArray(eventNames, DestroyName, sizeof(Name), EventCount); }
void ReleaseNames() { DestroyArray(names, DestroyName, sizeof(Name), 8); }
void ReleaseBuffers() { DestroyArray(buffers, DestroyBuffer, sizeof(Buffer), 8); }
#endif

#ifdef RANGE_AnimationEventName
ReturnedName EventName(unsigned index) {
    if (index > EventCount - 1)
        return ReturnedName(Intern("INVALID_EVENT"));
    Name& entry = eventNames[index];
    RetainName(&entry);
    return ReturnedName(entry.text);
}
#endif

#ifdef RANGE_AnimationMood
void HandleMoodEvent(Skeleton* skeleton, EventHeader* event) {
    switch (event->type) {
    case 0x92:
        SetInt(skeleton, MoodType, 1);
        break;
    case 0x93:
        SetInt(skeleton, MoodType, 0);
        break;
    }
    BaseHandleEvent(skeleton, event);
}
#endif

#ifdef RANGE_AnimationTrigger
void SendAnimationEvent(Skeleton* skeleton, int index) {
    BehaviorGraph* graph = skeleton->graph;
    if (graph) {
        AnimationEvent event;
        event.index = index;
        event.payload = 0;
        graph->Trigger(skeleton->context, event);
        NotifyEvent(skeleton, skeleton->owner, index, 0, 0);
    }
}
#endif

inline int ResolveIndex(VariableMap* map, int index) {
    if (index < 0) return index;
    return FindIndex(map->indices, index + 1, -1);
}

#ifdef RANGE_AnimationWrite
struct Directory;
struct VariableChange {
    unsigned short type;
    unsigned actor;
    unsigned activator;
    const void* dispatch;
    enum Kind { Boolean, Integer, Float };
    int kind;
    int index;
    union { bool flag; int integer; float number; };
};
extern const char changeTable[];
extern Directory* directory;
void SendEvent(Directory*, VariableChange*, int);

inline void InitChange(VariableChange& event, unsigned actor, VariableChange::Kind kind, int index) {
    unsigned empty = 0;
    event.type = 11;
    event.actor = actor;
    event.activator = empty;
    event.dispatch = changeTable;
    event.kind = kind;
    event.index = index;
}

inline void WriteFloatSlot(Variable* slot, float value) {
    Variable bits;
    bits.number = value;
    slot->integer = bits.integer;
}

void SetFloat(Skeleton* skeleton, int index, float value) {
    if (value != value) value = zero;
    BehaviorGraph* graph = skeleton->graph;
    if (!graph) return;
    if (!graph->variables) return;
    int slot = ResolveIndex(graph->variables, index);
    if (slot >= 0) {
        WriteFloatSlot(&skeleton->graph->values->slots[slot], value);
    }
    VariableChange event;
    InitChange(event, HandleFor(skeleton->owner).id, VariableChange::Float, index);
    event.number = value;
    SendEvent(directory, &event, 0);
}

void SetBool(Skeleton* skeleton, int index, bool value) {
    BehaviorGraph* graph = skeleton->graph;
    if (!graph) return;
    if (!graph->variables) return;
    int slot = ResolveIndex(graph->variables, index);
    if (slot >= 0) skeleton->graph->values->slots[slot].integer = value;
    VariableChange event;
    InitChange(event, HandleFor(skeleton->owner).id, VariableChange::Boolean, index);
    event.flag = value;
    SendEvent(directory, &event, 0);
}

void SetInt(Skeleton* skeleton, int index, int value) {
    BehaviorGraph* graph = skeleton->graph;
    if (!graph) return;
    if (!graph->variables) return;
    int slot = ResolveIndex(graph->variables, index);
    if (slot >= 0) skeleton->graph->values->slots[slot].integer = value;
    VariableChange event;
    InitChange(event, HandleFor(skeleton->owner).id, VariableChange::Integer, index);
    event.integer = value;
    SendEvent(directory, &event, 0);
}
#endif

#ifdef RANGE_AnimationRead
float GetFloat(const Skeleton* skeleton, int index) {
    BehaviorGraph* graph = skeleton->graph;
    if (graph && graph->variables) {
        int slot = ResolveIndex(graph->variables, index);
        if (slot >= 0) return skeleton->graph->values->slots[slot].number;
    }
    return zero;
}

int GetInt(const Skeleton* skeleton, int index) {
    BehaviorGraph* graph = skeleton->graph;
    if (graph && graph->variables) {
        int slot = ResolveIndex(graph->variables, index);
        if (slot >= 0) return skeleton->graph->values->slots[slot].integer;
    }
    return 0;
}
#endif

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

inline EntityView* PopActor(ScriptArgs& args, Handle& actor) {
    PopHandle(&args, actor);
    World* registry = world;
    return actor.id == 0 ? 0 : Resolve(registry, actor);
}

inline int Finish(ScriptArgs& args, int results) {
    ReleaseArgs(&args, -1);
    return results;
}

#ifdef RANGE_Script_AnimEvent
int Script_AnimEvent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_AnimEvent");
    Handle actor;
    int index;
    PopInt(&args, index);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Finish(args, 0);
    Skeleton* skeleton = GetSkeleton(entity);
    if (!skeleton) return Finish(args, 0);
    SendAnimationEvent(skeleton, index);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_AnimVarFloat
int Script_AnimVarFloat(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "Script_AnimVarFloat");
    Handle actor;
    int index;
    float value;
    PopFloat(&args, value);
    PopInt(&args, index);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Finish(args, 0);
    Skeleton* skeleton = GetSkeleton(entity);
    if (!skeleton) return Finish(args, 0);
    SetFloat(skeleton, index, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_AnimVarInt
int Script_AnimVarInt(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "Script_AnimVarInt");
    Handle actor;
    int index;
    int value;
    PopInt(&args, value);
    PopInt(&args, index);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Finish(args, 0);
    Skeleton* skeleton = GetSkeleton(entity);
    if (!skeleton) return Finish(args, 0);
    SetInt(skeleton, index, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_AnimVarIntGet
int Script_AnimVarIntGet(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_AnimVarIntGet");
    Handle actor;
    int index;
    PopInt(&args, index);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Finish(args, 0);
    Skeleton* skeleton = GetSkeleton(entity);
    if (!skeleton) return Finish(args, 0);
    PushInt(&args, GetInt(skeleton, index));
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_AnimGetEventString
int Script_AnimGetEventString(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_AnimGetEventString");
    int event;
    PopInt(&args, event);
    ReturnedName name = EventName(event);
    PushString(&args, name.text);
    ReleaseName(&name);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_SetNPCMood
int Script_SetNPCMood(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetNPCMood");
    Handle actor;
    int index;
    PopInt(&args, index);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Finish(args, 0);
    Skeleton* skeleton = GetSkeleton(entity);
    if (!skeleton) return Finish(args, 0);
    SetInt(skeleton, MoodType, index);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetNPCState
int Script_SetNPCState(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetNPCState");
    Handle actor;
    int index;
    PopInt(&args, index);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Finish(args, 0);
    Skeleton* skeleton = GetSkeleton(entity);
    if (!skeleton) return Finish(args, 0);
    SetInt(skeleton, NPCState, index);
    return Finish(args, 0);
}
#endif

struct IdleState {
    char unknown[0x94];
    bool idle;
};
IdleState* GetIdleState(EntityView*);
void SetIdle(IdleState*, bool);

#ifdef RANGE_Script_AnimGBGetIdle
int Script_AnimGBGetIdle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetIdle", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    IdleState* animation = GetIdleState(entity);
    if (animation) {
        PushBool(&args, animation->idle);
        ReleaseArgs(&args, -1);
        return 1;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AnimGBSetIdle
int Script_AnimGBSetIdle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_SetIdle", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool idle;
    PopBool(&args, idle);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    IdleState* animation = GetIdleState(entity);
    if (animation) SetIdle(animation, idle);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
