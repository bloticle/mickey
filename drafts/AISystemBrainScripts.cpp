#include "Scripting/ScriptArgs.h"

struct TetherVector {
    float x, y, z, w;
} __attribute__((aligned(16)));

extern "C" {
extern int expectedArgs;
void PopVector(ScriptArgs*, TetherVector&);
void PushVector(ScriptArgs*, const TetherVector&);
void GetTetherLoc(TetherVector*, EntityView*);
void SetTetherLoc(EntityView*, const TetherVector*);

#ifdef RANGE_Script_GetTetherLoc
int Script_GetTetherLoc(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "AISystemBrain_GetTetherLoc", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle actor;
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    TetherVector result;
    GetTetherLoc(&result, entity);
    PushVector(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetTetherLoc
int Script_SetTetherLoc(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 2, "AISystemBrain_SetTetherLoc", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle actor;
    TetherVector pos;
    PopVector(&args, pos);
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    SetTetherLoc(entity, &pos);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
