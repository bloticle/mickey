#include "Entities/ActorView.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
Disableable* GetFollower(EntityView*);
bool HasPath(Disableable*);

#ifdef RANGE_Script_SplineFollower_SetDisabled
int Script_SplineFollower_SetDisabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SplineFollower_SetDisabled", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool disabled;
    PopBool(&args, disabled);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Disableable* follower = GetFollower(entity);
    if (follower) follower->SetDisabled(disabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SplineFollower_HasSplinePath
int Script_SplineFollower_HasSplinePath(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SplineFollower_HasSplinePath", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    bool found = false;
    Disableable* follower = GetFollower(entity);
    if (follower && HasPath(follower)) found = true;
    PushBool(&args, found);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

struct SplineKnot : PropertyWriter {};
SplineKnot* GetKnot(EntityView*);
Handle NextKnot(SplineKnot*);

#ifdef RANGE_Script_SplineKnotComponent_GetNextSplineKnot
int Script_SplineKnotComponent_GetNextSplineKnot(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SKC_GetNextSplineKnot", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    Handle target;
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        SplineKnot* knot = GetKnot(entity);
        if (knot) target = NextKnot(knot);
    }
    PushHandle(&args, target);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

void ClearDeadEndFlag(Disableable*);
void ClearStopPosition(Disableable*);
void TeleportToKnot(Disableable*, EntityView*);
struct KnotProperties {
    PropertyDescriptor* unknown[6];
    PropertyDescriptor* branchProbability;
};
extern KnotProperties knotProperties;

#ifdef RANGE_Script_SplineFollower_ClearDeadEndFlag
int Script_SplineFollower_ClearDeadEndFlag(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SplineFollower_ClearDeadEndFlag", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Disableable* follower = GetFollower(entity);
    if (!follower) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    ClearDeadEndFlag(follower);
    PushBool(&args, true);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SplineFollower_ClearStopPosition
int Script_SplineFollower_ClearStopPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SplineFollower_ClearStopPosition", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Disableable* follower = GetFollower(entity);
    if (!follower) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    ClearStopPosition(follower);
    PushBool(&args, true);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SplineFollower_TeleportToKnot
int Script_SplineFollower_TeleportToKnot(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SplineFollower_TeleportToKnot", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner, destination;
    PopHandle(&args, destination);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    EntityView* knot = ResolveEntity(destination);
    if (!knot) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Disableable* follower = GetFollower(entity);
    if (follower) TeleportToKnot(follower, knot);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SplineKnotComponent_SetBranchProbability
int Script_SplineKnotComponent_SetBranchProbability(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SKC_SetBranchProbability", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    float probability;
    PopFloat(&args, probability);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        PropertyWriter* knot = GetKnot(entity);
        if (knot) knot->WriteFloat(&knotProperties.branchProbability->fields[0], probability, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
