#include "Brain.h"
#include "Scripting/ScriptArgs.h"

struct BeetleworxCannonBehavior : Behavior {};

extern "C" {
extern int expectedArgs;
BeetleworxCannonBehavior* FindBeetleworxCannon(Brain*);
void SetCannonFlee(BeetleworxCannonBehavior*, bool);

inline int Done(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}

#ifdef RANGE_Script_SetCannonFleeEnabled
int Script_SetCannonFleeEnabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetCannonFleeEnabled", expectedArgs);
    Handle actor;
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    BeetleworxCannonBehavior* behavior = FindBeetleworxCannon(brain);
    if (!behavior) return Done(args);
    SetCannonFlee(behavior, enabled);
    return Done(args);
}
#endif
}
