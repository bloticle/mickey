#include "Entities/ActorView.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct TeamView : Unresolved<0x2F4, 0x344, Disableable> {
    virtual int CurrentTeam() = 0;
};
TeamView* GetTeam(EntityView*);

#ifdef RANGE_Script_GetCurrentTeam
int Script_GetCurrentTeam(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "TeamComponent_GetCurrentTeam", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        TeamView* team = GetTeam(entity);
        if (team) {
            PushInt(&args, team->CurrentTeam());
            ReleaseArgs(&args, -1);
            return 1;
        }
    }
    PushInt(&args, 0);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
