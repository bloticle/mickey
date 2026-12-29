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
}
