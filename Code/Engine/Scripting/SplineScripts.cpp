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

struct SplineKnot;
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
}
