#include "Brain.h"
#include "Scripting/ScriptArgs.h"

struct BlotTentacleThree : Behavior {
    char unknown14[0x28];
    float stayHiddenTime;
    char unknown40[4];
    Handle blocker;
};

extern "C" {
extern int expectedArgs;
BlotTentacleThree* FindBlotTentacleThree(Brain*);

inline int Done(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}

#ifdef RANGE_Script_SetBlotTentacleThreeStayHiddenTime
int Script_SetBlotTentacleThreeStayHiddenTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetBlotTentacleThreeStayHiddenTime", expectedArgs);
    Handle actor;
    float time;
    PopFloat(&args, time);
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    BlotTentacleThree* behavior = FindBlotTentacleThree(brain);
    if (!behavior) return Done(args);
    behavior->stayHiddenTime = time;
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetBlotTentacleThreeBlockerInfo
int Script_SetBlotTentacleThreeBlockerInfo(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetBlotTentacleThreeBlockerInfo", expectedArgs);
    Handle actor, blocker;
    PopHandle(&args, blocker);
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    BlotTentacleThree* behavior = FindBlotTentacleThree(brain);
    if (!behavior) return Done(args);
    World* blockerRegistry = world;
    EntityView* blockerEntity = blocker.id == 0 ? 0 : Resolve(blockerRegistry, blocker);
    if (!blockerEntity) return Done(args);
    behavior->blocker = blocker;
    return Done(args);
}
#endif
}
