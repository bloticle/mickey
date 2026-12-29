#include "Entities/ActorView.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct Emitters;
Emitters* GetEmitters(EntityView*);
void SetEmittersActive(Emitters*, bool, bool);
struct ParentLink;
ParentLink* GetParentLink(EntityView*);
void SetParent(ParentLink*, JPSGeneralEntity* const&);
struct PickupActivation : Unresolved<0x2F4, 0x31C, Disableable> {
    virtual void SetPendingActivation(float) = 0;
};
PickupActivation* GetPickup(EntityView*);

#ifdef RANGE_Script_StartEmitters
int Script_StartEmitters(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_StartEmitters", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Emitters* emitters = GetEmitters(entity);
    if (!emitters) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetEmittersActive(emitters, true, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StopEmitters
int Script_StopEmitters(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_StopEmitters", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Emitters* emitters = GetEmitters(entity);
    if (!emitters) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetEmittersActive(emitters, false, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ClearParent
int Script_ClearParent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Call_ClearParent", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (entity) {
        ParentLink* link = GetParentLink(entity);
        if (link) SetParent(link, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_PlayerPickup_SetPendingActivation
int Script_PlayerPickup_SetPendingActivation(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "PlayerPickup_SetPendingActivation", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    float delay;
    PopFloat(&args, delay);
    PopEntityPointer(&args, entity);
    PickupActivation* pickup = GetPickup(entity);
    if (pickup) pickup->SetPendingActivation(delay);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

Handle FindEntity(World*, const Name&);
void SetSpawnRate(EntityView*, const Name&, float);

#ifdef RANGE_Script_SetParentEntity
int Script_SetParentEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Call_SetParentEntity", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle child, parent;
    PopHandle(&args, parent);
    PopHandle(&args, child);
    EntityView* entity = ResolveEntity(child);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    ParentLink* link = GetParentLink(entity);
    if (!link) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetParent(link, static_cast<JPSGeneralEntity*>(ResolveEntity(parent)));
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetParent
int Script_SetParent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Call_SetParent", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    Name parent = {emptyName};
    PopName(&args, parent);
    PopEntityPointer(&args, entity);
    if (entity) {
        ParentLink* link = GetParentLink(entity);
        if (link) {
            Handle target = FindEntity(world, parent);
            SetParent(link, static_cast<JPSGeneralEntity*>(ResolveEntity(target)));
        }
    }
    ReleaseName(&parent);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetEmitterSpawnRate
int Script_SetEmitterSpawnRate(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_SetEmitterSpawnRate", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name emitter = {emptyName};
    float rate;
    PopFloat(&args, rate);
    PopName(&args, emitter);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseName(&emitter);
        ReleaseArgs(&args, -1);
        return 0;
    }
    RetainName(&emitter);
    Name copy = emitter;
    SetSpawnRate(entity, copy, rate);
    ReleaseName(&copy);
    ReleaseName(&emitter);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
