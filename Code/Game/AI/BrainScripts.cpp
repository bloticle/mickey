#include "Components/ComponentProperties.h"
#include "Scripting/ScriptArgs.h"
#include "Brain.h"

extern "C" {
extern int expectedArgs;

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

Brain* GetBrain(EntityView*);
bool IsInCutscene(Brain*);
void BarkFound(const Handle&, const Handle&);
void BarkHit(const Handle&, const Handle&);
void ReadFloat(Brain*, const Name&, const Name&, float&, const char*);
void ReadInt(Brain*, const Name&, const Name&, int&, const char*);
void ReadString(Brain*, const Name&, const Name&, const char*&, const char*);
void PushFloat(ScriptArgs*, float);
void PushString(ScriptArgs*, const char*);

inline EntityView* PopActor(ScriptArgs& args, Handle& actor) {
    PopHandle(&args, actor);
    World* registry = world;
    return actor.id == 0 ? 0 : Resolve(registry, actor);
}

inline int MissingValue(ScriptArgs& args) {
    PushInt(&args, 0);
    ReleaseArgs(&args, -1);
    return 1;
}

inline int Done(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}

#ifdef RANGE_Script_AI_ClearTarget
int Script_AI_ClearTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AI_ClearTarget");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    if (Brain* brain = FindBrain(entity)) ClearTarget(brain);
    return Done(args);
}
#endif

#ifdef RANGE_Script_AI_SetPermanentTarget
int Script_AI_SetPermanentTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AI_SetPermanentTarget");
    Handle actor, target;
    PopHandle(&args, target);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    World* registry = world;
    if (!(target.id == 0 ? 0 : Resolve(registry, target))) return Done(args);
    if (Brain* brain = FindBrain(entity)) SetPermanentTarget(brain, target);
    return Done(args);
}
#endif

#ifdef RANGE_Script_AI_SetSeeThroughDynamic
int Script_AI_SetSeeThroughDynamic(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AI_SetSeeThroughDynamic");
    Handle actor;
    bool enabled;
    PopBool(&args, enabled);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    if (Brain* brain = FindBrain(entity))
        SetSightMask(brain, enabled ? 0x600001 : 0x600003);
    return Done(args);
}
#endif

#ifdef RANGE_Script_IsInCutscene
int Script_IsInCutscene(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_IsInCutscene");
    Handle actor;
    Brain* brain = GetBrain(PopActor(args, actor));
    if (!brain) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    PushBool(&args, IsInCutscene(brain));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_Bark_CharacterFound
int Script_Bark_CharacterFound(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Bark_CharacterFound");
    Handle actor, other;
    PopHandle(&args, other);
    PopHandle(&args, actor);
    Handle speaker(Handle::ForWrite);
    Handle target = other;
    speaker = actor;
    BarkFound(speaker, target);
    return Done(args);
}
#endif

#ifdef RANGE_Script_Bark_CharacterHit
int Script_Bark_CharacterHit(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Bark_CharacterHit");
    Handle actor, other;
    PopHandle(&args, other);
    PopHandle(&args, actor);
    Handle speaker(Handle::ForWrite);
    Handle target = other;
    speaker = actor;
    BarkHit(speaker, target);
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetTarget
int Script_AIBB_GetTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetTarget");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushHandle(&args, brain->blackboard.target);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetTarget
int Script_AIBB_SetTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetTarget");
    Handle actor;
    Handle value;
    PopHandle(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.target = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetReevaluateRequired
int Script_AIBB_GetReevaluateRequired(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetReevaluateRequired");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushBool(&args, brain->blackboard.reevaluateRequired);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetReevaluateRequired
int Script_AIBB_SetReevaluateRequired(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetReevaluateRequired");
    Handle actor;
    bool value;
    PopBool(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.reevaluateRequired = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetRecentlyAttacked
int Script_AIBB_GetRecentlyAttacked(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetRecentlyAttacked");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushBool(&args, brain->blackboard.recentlyAttacked);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetRecentlyAttacked
int Script_AIBB_SetRecentlyAttacked(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetRecentlyAttacked");
    Handle actor;
    bool value;
    PopBool(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.recentlyAttacked = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetTargetHint
int Script_AIBB_GetTargetHint(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetTargetHint");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushHandle(&args, brain->blackboard.targetHint);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetTargetHint
int Script_AIBB_SetTargetHint(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetTargetHint");
    Handle actor;
    Handle value;
    PopHandle(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.targetHint = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetRepellent
int Script_AIBB_GetRepellent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetRepellent");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushHandle(&args, brain->blackboard.repellent);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetRepellent
int Script_AIBB_SetRepellent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetRepellent");
    Handle actor;
    Handle value;
    PopHandle(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.repellent = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetAttraction
int Script_AIBB_GetAttraction(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetAttraction");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushHandle(&args, brain->blackboard.attraction);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetAttraction
int Script_AIBB_SetAttraction(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetAttraction");
    Handle actor;
    Handle value;
    PopHandle(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.attraction = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetStun
int Script_AIBB_GetStun(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetStun");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushHandle(&args, brain->blackboard.stun);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetStun
int Script_AIBB_SetStun(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetStun");
    Handle actor;
    Handle value;
    PopHandle(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.stun = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetCanSeePlayer
int Script_AIBB_GetCanSeePlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetCanSeePlayer");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushBool(&args, brain->blackboard.canSeePlayer);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetCanSeePlayer
int Script_AIBB_SetCanSeePlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetCanSeePlayer");
    Handle actor;
    bool value;
    PopBool(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.canSeePlayer = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetMostValuedTarget
int Script_AIBB_GetMostValuedTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetMostValuedTarget");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushHandle(&args, brain->blackboard.mostValuedTarget);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetMostValuedTarget
int Script_AIBB_SetMostValuedTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetMostValuedTarget");
    Handle actor;
    Handle value;
    PopHandle(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.mostValuedTarget = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetCanReachMostValuedTarget
int Script_AIBB_GetCanReachMostValuedTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetCanReachMostValuedTarget");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushBool(&args, brain->blackboard.canReachMostValuedTarget);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetCanReachMostValuedTarget
int Script_AIBB_SetCanReachMostValuedTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetCanReachMostValuedTarget");
    Handle actor;
    bool value;
    PopBool(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.canReachMostValuedTarget = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetLastAttackedTime
int Script_AIBB_GetLastAttackedTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetLastAttackedTime");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushFloat(&args, brain->blackboard.lastAttackedTime);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetLastAttackedTime
int Script_AIBB_SetLastAttackedTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetLastAttackedTime");
    Handle actor;
    float value;
    PopFloat(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.lastAttackedTime = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetKamikazeChaseStarted
int Script_AIBB_GetKamikazeChaseStarted(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetKamikazeChaseStarted");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushFloat(&args, brain->blackboard.kamikazeChaseStarted);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetKamikazeChaseStarted
int Script_AIBB_SetKamikazeChaseStarted(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetKamikazeChaseStarted");
    Handle actor;
    float value;
    PopFloat(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.kamikazeChaseStarted = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetHasChaseStarted
int Script_AIBB_GetHasChaseStarted(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetHasChaseStarted");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushFloat(&args, brain->blackboard.hasChaseStarted);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetHasChaseStarted
int Script_AIBB_SetHasChaseStarted(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetHasChaseStarted");
    Handle actor;
    float value;
    PopFloat(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.hasChaseStarted = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AIBB_GetHasScaredPlayer
int Script_AIBB_GetHasScaredPlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBB_GetHasScaredPlayer");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (!entity) return MissingValue(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return MissingValue(args);
    PushBool(&args, brain->blackboard.hasScaredPlayer);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBB_SetHasScaredPlayer
int Script_AIBB_SetHasScaredPlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "AIBB_SetHasScaredPlayer");
    Handle actor;
    bool value;
    PopBool(&args, value);
    EntityView* entity = PopActor(args, actor);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    brain->blackboard.hasScaredPlayer = value;
    return Done(args);
}
#endif

#ifdef RANGE_Script_AI_GetBehaviorAttribute_Float
int Script_AI_GetBehaviorAttribute_Float(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "AI_GetBehaviorAttribute_Float");
    Handle actor;
    Name behavior = {emptyName}, attribute = {emptyName};
    PopName(&args, attribute);
    PopName(&args, behavior);
    EntityView* entity = PopActor(args, actor);
    if (!entity) {
        PushInt(&args, 0);
        ReleaseName(&attribute);
        ReleaseName(&behavior);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Brain* brain = FindBrain(entity);
    if (!brain) {
        PushInt(&args, 0);
        ReleaseName(&attribute);
        ReleaseName(&behavior);
        ReleaseArgs(&args, -1);
        return 1;
    }
    float value;
    RetainName(&attribute);
    Name copy = attribute;
    ReadFloat(brain, behavior, copy, value, "0");
    ReleaseName(&copy);
    PushFloat(&args, value);
    ReleaseName(&attribute);
    ReleaseName(&behavior);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AI_GetBehaviorAttribute_String
int Script_AI_GetBehaviorAttribute_String(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "AI_GetBehaviorAttribute_String");
    Handle actor;
    Name behavior = {emptyName}, attribute = {emptyName};
    PopName(&args, attribute);
    PopName(&args, behavior);
    EntityView* entity = PopActor(args, actor);
    if (!entity) {
        PushInt(&args, 0);
        ReleaseName(&attribute);
        ReleaseName(&behavior);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Brain* brain = FindBrain(entity);
    if (!brain) {
        PushInt(&args, 0);
        ReleaseName(&attribute);
        ReleaseName(&behavior);
        ReleaseArgs(&args, -1);
        return 1;
    }
    const char* value;
    RetainName(&attribute);
    Name copy = attribute;
    ReadString(brain, behavior, copy, value, "");
    ReleaseName(&copy);
    PushString(&args, value);
    ReleaseName(&attribute);
    ReleaseName(&behavior);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AI_GetBehaviorAttribute_Int
int Script_AI_GetBehaviorAttribute_Int(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "AI_GetBehaviorAttribute_Int");
    Handle actor;
    Name behavior = {emptyName}, attribute = {emptyName};
    PopName(&args, attribute);
    PopName(&args, behavior);
    EntityView* entity = PopActor(args, actor);
    if (!entity) {
        PushInt(&args, 0);
        ReleaseName(&attribute);
        ReleaseName(&behavior);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Brain* brain = FindBrain(entity);
    if (!brain) {
        PushInt(&args, 0);
        ReleaseName(&attribute);
        ReleaseName(&behavior);
        ReleaseArgs(&args, -1);
        return 1;
    }
    int value;
    RetainName(&attribute);
    Name copy = attribute;
    ReadInt(brain, behavior, copy, value, "0");
    ReleaseName(&copy);
    PushInt(&args, value);
    ReleaseName(&attribute);
    ReleaseName(&behavior);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

struct LookProperties {
    PropertyDescriptor* unknown[3];
    PropertyDescriptor* radius;
};
extern LookProperties lookProperties;
PropertyWriter* GetLookController(EntityView*);

#ifdef RANGE_Script_AI_SetLookAtRadius
int Script_AI_SetLookAtRadius(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "BasicAIControllerComponent::AI_SetLookAtRadius", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    float radius;
    PopFloat(&args, radius);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PropertyWriter* controller = GetLookController(entity);
    if (controller) controller->WriteFloat(&lookProperties.radius->fields[0], radius, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
