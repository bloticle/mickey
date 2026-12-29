#include "Scripting/ScriptArgs.h"
#include "Components/PaintThinnerCounterComponent.h"

extern "C" {
extern int expectedArgs;
extern const float zero;
void PushFloat(ScriptArgs*, float);
PaintThinnerCounterComponent* GetCounterComponent(EntityView*);
PaintThinnerCounterComponent* FindCounter(EntityView*);

inline EntityView* PopCounterOwner(ScriptArgs& args, Handle& owner) {
    PopHandle(&args, owner);
    World* registry = world;
    return owner.id == 0 ? 0 : Resolve(registry, owner);
}

#ifdef RANGE_Script_PaintThinnerCounterReset
int Script_PaintThinnerCounterReset(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptPaintThinnerCounterReset", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopCounterOwner(args, owner);
    if (entity) {
        PaintThinnerCounterComponent* counter = GetCounterComponent(entity);
        if (counter) {
            counter->ResetCounter();
            counter->ResetStatus();
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_PaintThinnerCounter_GetPaintedPercentage
int Script_PaintThinnerCounter_GetPaintedPercentage(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptGetPaintedPercentage", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopCounterOwner(args, owner);
    float result = zero;
    if (entity) {
        PaintThinnerCounterComponent* counter = FindCounter(entity);
        if (counter) result = counter->GetPaintedPercentage();
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_PaintThinnerCounter_GetThinnedPercentage
int Script_PaintThinnerCounter_GetThinnedPercentage(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptGetThinnedPercentage", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopCounterOwner(args, owner);
    float result = zero;
    if (entity) {
        PaintThinnerCounterComponent* counter = FindCounter(entity);
        if (counter) result = counter->GetThinnedPercentage();
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_PaintThinnerCounter_GetStatus
int Script_PaintThinnerCounter_GetStatus(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptGetStatus", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopCounterOwner(args, owner);
    PaintThinnerCounterComponent* counter = FindCounter(entity);
    if (!counter) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PushInt(&args, counter->GetSelfStatus());
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
