#include "Scripting/ScriptArgs.h"
#include "Components/Dispatch.h"

struct MotionBase : Unresolved<8, 0xC0> {};
struct MotionProperties : Unresolved<0xC0, 0x180, MotionBase> {};
struct MotionMethods : Unresolved<0x180, 0x240, MotionProperties> {};
struct RateReader : Unresolved<0x240, 0x270, MotionMethods> {
    virtual int ReadRate(const Name&, float&, int) = 0;
};
struct Motion : Unresolved<0x274, 0x348, RateReader> {
    virtual void FallFromAir() = 0;
    virtual void Unknown34C() = 0;
    virtual void KillAIAndRescuePlayer(EntityView*) = 0;

    char unknown04[0x20E];
    bool jumpBoost, moveBackwards;
    unsigned input, pendingInput;
    char unknown21C[0x134];
    float firstRate, secondRate;
};
struct RateProperty { unsigned unknown; Name name; };
struct TurnProperties {
    char unknown[0x54];
    RateProperty *first, *second;
};
struct Position { float x, y, z, w; } __attribute__((aligned(16)));
struct Landing { char unknown[16]; float velocity; };
struct Setting { char unknown[28]; float value; };

extern "C" {
extern int expectedArgs;
extern const float minimum, maximum, fullTurn;
extern TurnProperties motionGlobals;
extern void* settings;

Motion* GetMotion(EntityView*);
void PopPointer(ScriptArgs*, const void*&);
void PopVector(ScriptArgs*, Position&);
void SetExternalVelocity(Motion*, const Position&, float);
Setting* GetSetting(void*, const char*, const char*, float, float);
void SetMotionState(Motion*, int, int);
void DriveMotionWithPhysics(Motion*);
void AllowJumpBoost(Motion*, bool);
void AllowMoveBackwards(Motion*, bool);
void EndHindrance(Motion*);
void SetOverrideTurnRate(Motion*, float);
void ResetOverrideTurnRate(Motion*);

#ifdef RANGE_MotionFlags
int fn_1_30A61C() { return 0; }
void AllowJumpBoost(Motion* motion, bool allowed) { motion->jumpBoost = allowed; }
void AllowMoveBackwards(Motion* motion, bool allowed) { motion->moveBackwards = allowed; }
bool CanMoveBackwards(Motion* motion) { return motion->moveBackwards; }
void fn_1_30A63C() {}
void fn_1_30A640() {}
#endif

#ifdef RANGE_MotionDrive
void DriveMotionWithPhysics(Motion* motion) {
    SetMotionState(motion, 11, 0);
}
#endif

#ifdef RANGE_MotionTurnRates
void ResetOverrideTurnRate(Motion* motion) {
    motion->ReadRate(motionGlobals.first->name, motion->firstRate, 0);
    motion->firstRate *= fullTurn;
    motion->ReadRate(motionGlobals.second->name, motion->secondRate, 0);
    motion->secondRate *= fullTurn;
}

__declspec(noinline) void SetFirstRate(Motion* motion, float rate) { motion->firstRate = rate; }
__declspec(noinline) void SetSecondRate(Motion* motion, float rate) { motion->secondRate = rate; }

void SetOverrideTurnRate(Motion* motion, float rate) {
    SetFirstRate(motion, rate);
    SetSecondRate(motion, rate);
}
#endif

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

inline EntityView* PopActor(ScriptArgs& args, Handle& actor) {
    PopHandle(&args, actor);
    World* registry = world;
    return actor.id == 0 ? 0 : Resolve(registry, actor);
}

#ifdef RANGE_Script_SetExternalVelocity
int Script_SetExternalVelocity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "Script_SetExternalVelocity");
    Position velocity;
    EntityView* actor;
    float duration;
    PopFloat(&args, duration);
    PopVector(&args, velocity);
    PopEntityPointer(&args, actor);
    if (Motion* motion = GetMotion(actor))
        SetExternalVelocity(motion, velocity, duration);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_LandEvent_HighVelocity
int Script_LandEvent_HighVelocity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "LandEvent_HighVelocity");
    const void* pointer;
    PopPointer(&args, pointer);
    const Landing* landing = static_cast<const Landing*>(pointer);
    float threshold = GetSetting(settings, "AIHardLandSpeed", "-8.0", minimum, maximum)->value;
    PushBool(&args, landing->velocity <= threshold);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_FallFromAir
int Script_FallFromAir(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_FallFromAir");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (Motion* motion = GetMotion(entity))
        motion->FallFromAir();
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DriveMotionWithPhysics
int Script_DriveMotionWithPhysics(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_DriveMotionWithPhysics");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (Motion* motion = GetMotion(entity))
        DriveMotionWithPhysics(motion);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_KillAIAndRescuePlayer
int Script_KillAIAndRescuePlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_KillAIAndRescuePlayer");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (Motion* motion = GetMotion(entity))
        motion->KillAIAndRescuePlayer(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AllowJumpBoost
int Script_AllowJumpBoost(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_AllowJumpBoost");
    Handle actor;
    bool allowed;
    PopBool(&args, allowed);
    EntityView* entity = PopActor(args, actor);
    if (Motion* motion = GetMotion(entity))
        AllowJumpBoost(motion, allowed);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AllowMoveBackwards
int Script_AllowMoveBackwards(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_AllowMoveBackwards");
    Handle actor;
    bool allowed;
    PopBool(&args, allowed);
    EntityView* entity = PopActor(args, actor);
    if (Motion* motion = GetMotion(entity))
        AllowMoveBackwards(motion, allowed);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EndHindrance
int Script_EndHindrance(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_EndHindrance");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (Motion* motion = GetMotion(entity))
        EndHindrance(motion);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EnableMovementInput
int Script_EnableMovementInput(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_EnableMovementInput");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (entity) {
        if (Motion* motion = GetMotion(entity)) {
            motion->input |= 2;
            motion->pendingInput |= 2;
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DisableMovementInput
int Script_DisableMovementInput(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_DisableMovementInput");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (entity) {
        if (Motion* motion = GetMotion(entity)) {
            motion->input &= ~2u;
            motion->pendingInput &= ~2u;
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetOverrideTurnRate
int Script_SetOverrideTurnRate(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetOverrideTurnRate");
    Handle actor;
    float rate;
    PopFloat(&args, rate);
    EntityView* entity = PopActor(args, actor);
    if (entity) {
        if (Motion* motion = GetMotion(entity))
            SetOverrideTurnRate(motion, rate);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ResetOverrideTurnRate
int Script_ResetOverrideTurnRate(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_ResetOverrideTurnRate");
    Handle actor;
    EntityView* entity = PopActor(args, actor);
    if (entity) {
        if (Motion* motion = GetMotion(entity))
            ResetOverrideTurnRate(motion);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
