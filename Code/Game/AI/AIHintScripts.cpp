#include "Scripting/ScriptContext.h"

extern "C" {
extern int expectedArgs;
struct AIHint;
AIHint* GetHint(EntityView*);
void EnableHint(AIHint*, bool);
Handle ClosestHint(int, const ScriptVector&);
void PopVector(ScriptArgs*, ScriptVector&);

#ifdef RANGE_Script_AIHintEnable
int Script_AIHintEnable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AIHintEnable", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    AIHint* hint = GetHint(entity);
    if (hint) EnableHint(hint, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AIHintGetClosest
int Script_AIHintGetClosest(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AIHintGetClosest", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    int type;
    ScriptVector position;
    PopVector(&args, position);
    PopInt(&args, type);
    PushHandle(&args, ClosestHint(type, position));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

int HintType(AIHint*);
Handle EntityOfInterest(AIHint*);
void UseHint(AIHint*, const Handle&);

#ifdef RANGE_Script_AIHintIsType
int Script_AIHintIsType(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AIHintIsType", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    int type;
    PopInt(&args, type);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        AIHint* hint = GetHint(entity);
        if (hint) {
            PushBool(&args, HintType(hint) == type);
            ReleaseArgs(&args, -1);
            return 1;
        }
    }
    PushBool(&args, false);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIHintGetEntityOfInterest
int Script_AIHintGetEntityOfInterest(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_AIHintGetEntityOfInterest", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    Handle target;
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        AIHint* hint = GetHint(entity);
        if (hint) target = EntityOfInterest(hint);
    }
    PushHandle(&args, target);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIHintUsed
int Script_AIHintUsed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AIHintUsed", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle user, owner;
    PopHandle(&args, owner);
    PopHandle(&args, user);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        AIHint* hint = GetHint(entity);
        if (hint) UseHint(hint, user);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
