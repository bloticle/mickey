#include "Scripting/ScriptContext.h"

extern "C" {
extern int expectedArgs;
void PushFloat(ScriptArgs*, float);
void PopVector(ScriptArgs*, ScriptVector&);
void GetBasisAxis(EntityView*, ScriptVector*, int);
float HeadingToTarget(EntityView*, EntityView*);
float HeadingToPosition(EntityView*, const ScriptVector&);
double atan2(double, double);

#ifdef RANGE_Script_GetHeadingToTarget
int Script_GetHeadingToTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Call_GetHeadingToTarget", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner, target;
    PopHandle(&args, target);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    EntityView* other = ResolveEntity(target);
    if (!entity || !other) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PushFloat(&args, HeadingToTarget(entity, other));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetHeadingToPosition
int Script_GetHeadingToPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Call_GetHeadingToPosition", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    ScriptVector position;
    PopVector(&args, position);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PushFloat(&args, HeadingToPosition(entity, position));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetHeading
int Script_GetHeading(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Call_GetHeading", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        ScriptVector direction;
        GetBasisAxis(entity, &direction, 2);
        float z = direction.z;
        float x = direction.x;
        PushFloat(&args, atan2(x, z));
        ReleaseArgs(&args, -1);
        return 1;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
