#include "Entities/ActorView.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct Emitters;
Emitters* GetEmitters(EntityView*);
void SetEmittersActive(Emitters*, bool, bool);
struct ParentLink;
ParentLink* GetParentLink(EntityView*);
void SetParent(ParentLink*, const Handle&);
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
        if (link) SetParent(link, Handle());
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
}
