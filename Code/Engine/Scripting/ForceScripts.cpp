#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct Forces;
Forces* FindForces(const Handle&);
Forces* GetForces(EntityView*);
void Activate(Forces*);
void Deactivate(Forces*);
void UpdateAffectedEntity(Forces*, EntityView*);

#ifdef RANGE_Script_ActivateForces
int Script_ActivateForces(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptActivateForces", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    Forces* forces = FindForces(owner);
    if (forces) Activate(forces);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DeactivateForces
int Script_DeactivateForces(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptDeactivateForces", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    Forces* forces = FindForces(owner);
    if (forces) Deactivate(forces);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AddAffectedEntity
int Script_AddAffectedEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "ScriptAddAffectedEntity", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner, target;
    PopHandle(&args, target);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    registry = world;
    EntityView* affected = target.id == 0 ? 0 : Resolve(registry, target);
    if (entity) {
        Forces* forces = GetForces(entity);
        if (forces && affected) UpdateAffectedEntity(forces, affected);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_RemoveAffectedEntity
int Script_RemoveAffectedEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "ScriptRemoveAffectedEntity", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner, target;
    PopHandle(&args, target);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    registry = world;
    EntityView* affected = target.id == 0 ? 0 : Resolve(registry, target);
    if (entity) {
        Forces* forces = GetForces(entity);
        if (forces) UpdateAffectedEntity(forces, affected);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
