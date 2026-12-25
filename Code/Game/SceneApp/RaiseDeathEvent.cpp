#include "Scripting/ScriptArgs.h"

struct DeathEvent {
    unsigned short type;
    unsigned actor;
    unsigned activator;
    const void* dispatch;
    int deathType;
    unsigned reserved14;
};

extern "C" {
extern int expectedArgs;
extern void* eventManager;
extern const char deathEventTable[];
void SendEvent(void*, DeathEvent*, int);

#ifdef RANGE_Script_RaiseDeathEvent
int Script_RaiseDeathEvent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "RaiseDeathEventScript", expectedArgs);
    Handle actor;
    int deathType;
    PopInt(&args, deathType);
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    if (entity) {
        DeathEvent event;
        event.type = 0x11;
        event.actor = actor.id;
        event.activator = 0;
        event.dispatch = deathEventTable;
        event.reserved14 = 0;
        event.deathType = deathType;
        SendEvent(eventManager, &event, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
