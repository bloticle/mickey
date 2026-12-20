#include "Brain.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptArgs.h"

struct RobotArm : Behavior {
    char unknown14[0x24];
    int state;
    unsigned enabledAttacks;
    int highestAttack;
    float angles[32];
    float delays[32];
    float cooldowns[32];
    int currentAttack;
    unsigned spotlightStatus;
    bool spotlightDisabled;
    char unknown1CD[3];
    int smashAttack;
    float smashTime;
    Handle smashTarget;
    Handle spotlight;
    int electricAttack;
    bool electricEnabled;
    char unknown1E5[7];
    int idle;
};

struct Skeleton;
extern "C" {
extern const float zero;
extern int expectedArgs;
Skeleton* GetSkeleton(EntityView*);
void SendAnimationEvent(Skeleton*, int);
void SetInt(Skeleton*, int, int);
void UpdateSpotlight(RobotArm*, unsigned, bool);
RobotArm* FindRobotArm(Brain*);
void SetAttackEnabled(RobotArm*, int, bool);
void SetAttackAngle(RobotArm*, int, float);
void SetAttackDelay(RobotArm*, int, float);
void SetAttackCooldown(RobotArm*, int, float);
void RequestSmash(RobotArm*, JPSGeneralEntity*, int, float, Handle);
void RequestElectrocute(RobotArm*, JPSGeneralEntity*, int, bool);
void ChangeIdle(RobotArm*, JPSGeneralEntity*, int);
void SetSpotlight(RobotArm*, JPSGeneralEntity*, Handle);
void SetSpotlightStatus(RobotArm*, JPSGeneralEntity*, unsigned);
void DisableSpotlight(RobotArm*, JPSGeneralEntity*, bool);

#ifdef RANGE_RobotArmAttacks
void SetAttackEnabled(RobotArm* arm, int attack, bool enabled) {
    if (enabled) {
        arm->enabledAttacks |= 1u << attack;
        if (attack > arm->highestAttack) arm->highestAttack = attack;
    } else {
        arm->enabledAttacks &= ~(1u << attack);
    }
}

void SetAttackAngle(RobotArm* arm, int attack, float angle) {
    arm->angles[attack] = angle;
}

void SetAttackDelay(RobotArm* arm, int attack, float delay) {
    arm->delays[attack] = delay;
}

void SetAttackCooldown(RobotArm* arm, int attack, float cooldown) {
    arm->cooldowns[attack] = cooldown;
}
#endif

inline void InterruptAttack(RobotArm* arm, JPSGeneralEntity* owner) {
    if (arm->state == 1) {
        Skeleton* skeleton = GetSkeleton(owner);
        if (skeleton) SendAnimationEvent(skeleton, 0xC1);
    } else if (arm->state == 2) {
        arm->currentAttack = -1;
    }
    arm->timer = zero;
}

#ifdef RANGE_RobotArmRequests
void RequestSmash(RobotArm* arm, JPSGeneralEntity* owner, int attack, float time, Handle target) {
    arm->smashAttack = attack;
    arm->smashTime = time;
    arm->smashTarget = target;
    InterruptAttack(arm, owner);
}

void RequestElectrocute(RobotArm* arm, JPSGeneralEntity* owner, int attack, bool enabled) {
    arm->electricAttack = attack;
    arm->electricEnabled = enabled;
    InterruptAttack(arm, owner);
}

void ChangeIdle(RobotArm* arm, JPSGeneralEntity* owner, int idle) {
    Skeleton* skeleton = GetSkeleton(owner);
    if (skeleton) SetInt(skeleton, 0x17, idle);
    arm->idle = idle;
}
#endif

#ifdef RANGE_RobotArmSpotlight
void SetSpotlight(RobotArm* arm, JPSGeneralEntity*, Handle spotlight) {
    arm->spotlight = spotlight;
}

void SetSpotlightStatus(RobotArm* arm, JPSGeneralEntity*, unsigned status) {
    UpdateSpotlight(arm, status, arm->spotlightDisabled);
}

void DisableSpotlight(RobotArm* arm, JPSGeneralEntity*, bool disabled) {
    UpdateSpotlight(arm, arm->spotlightStatus, disabled);
}
#endif

inline int Done(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}

#ifdef RANGE_Script_SetRobotArmAttackTypeEnabled
int Script_SetRobotArmAttackTypeEnabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetRobotArmAttackTypeEnabled", expectedArgs);
    Handle owner;
    int attack;
    bool enabled;
    PopBool(&args, enabled);
    PopInt(&args, attack);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    if (attack >= 32) return Done(args);
    SetAttackEnabled(arm, attack, enabled);
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetRobotArmAttackTypeAngleInfo
int Script_SetRobotArmAttackTypeAngleInfo(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetRobotArmAttackTypeAngleInfo", expectedArgs);
    Handle owner;
    int attack;
    float angle;
    PopFloat(&args, angle);
    PopInt(&args, attack);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    if (attack >= 32) return Done(args);
    SetAttackAngle(arm, attack, angle);
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetRobotArmAttackTypeDelayInfo
int Script_SetRobotArmAttackTypeDelayInfo(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetRobotArmAttackTypeDelayInfo", expectedArgs);
    Handle owner;
    int attack;
    float delay;
    PopFloat(&args, delay);
    PopInt(&args, attack);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    if (attack >= 32) return Done(args);
    SetAttackDelay(arm, attack, delay);
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetRobotArmAttackTypeCooldownInfo
int Script_SetRobotArmAttackTypeCooldownInfo(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetRobotArmAttackTypeCooldownInfo", expectedArgs);
    Handle owner;
    int attack;
    float cooldown;
    PopFloat(&args, cooldown);
    PopInt(&args, attack);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    if (attack >= 32) return Done(args);
    SetAttackCooldown(arm, attack, cooldown);
    return Done(args);
}
#endif

#ifdef RANGE_Script_RequestRobotArmSmash
int Script_RequestRobotArmSmash(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 4, "RequestRobotArmSmash", expectedArgs);
    Handle owner;
    float time;
    Handle target;
    int attack;
    PopInt(&args, attack);
    PopHandle(&args, target);
    PopFloat(&args, time);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    RequestSmash(arm, static_cast<JPSGeneralEntity*>(entity), attack, time, target);
    return Done(args);
}
#endif

#ifdef RANGE_Script_RequestRobotArmElectrocute
int Script_RequestRobotArmElectrocute(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "RequestRobotArmElectrocute", expectedArgs);
    Handle owner;
    int attack;
    bool enabled;
    PopBool(&args, enabled);
    PopInt(&args, attack);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    RequestElectrocute(arm, static_cast<JPSGeneralEntity*>(entity), attack, enabled);
    return Done(args);
}
#endif

#ifdef RANGE_Script_RequestRobotArmChangeIdle
int Script_RequestRobotArmChangeIdle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "RequestRobotArmChangeIdle", expectedArgs);
    Handle owner;
    int idle;
    PopInt(&args, idle);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    ChangeIdle(arm, static_cast<JPSGeneralEntity*>(entity), idle);
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetRobotArmSpotlightEntity
int Script_SetRobotArmSpotlightEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetRobotArmSpotlightEntity", expectedArgs);
    Handle owner;
    Handle spotlight;
    PopHandle(&args, spotlight);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    registry = world;
    if (!(spotlight.id == 0 ? 0 : Resolve(registry, spotlight))) return Done(args);
    SetSpotlight(arm, static_cast<JPSGeneralEntity*>(entity), spotlight);
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetRobotArmSpotlightStatus
int Script_SetRobotArmSpotlightStatus(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetRobotArmSpotlightStatus", expectedArgs);
    Handle owner;
    int status;
    PopInt(&args, status);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    if (static_cast<unsigned>(status) > 2) return Done(args);
    SetSpotlightStatus(arm, static_cast<JPSGeneralEntity*>(entity), status);
    return Done(args);
}
#endif

#ifdef RANGE_Script_SetRobotArmSpotlightDisabled
int Script_SetRobotArmSpotlightDisabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetRobotArmSpotlightDisabled", expectedArgs);
    Handle owner;
    bool disabled;
    PopBool(&args, disabled);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Brain* brain = FindBrain(entity);
    if (!brain) return Done(args);
    RobotArm* arm = FindRobotArm(brain);
    if (!arm) return Done(args);
    DisableSpotlight(arm, static_cast<JPSGeneralEntity*>(entity), disabled);
    return Done(args);
}
#endif
}
