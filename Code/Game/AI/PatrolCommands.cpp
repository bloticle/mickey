#include "BrainCommand.h"

extern "C" {
void* FindPatrol(EntityView*);
void* FindPatrolNode(EntityView*);

#ifdef RANGE_Script_ClearNextPatrolNode
int Script_ClearNextPatrolNode(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "ClearNextPatrolNode", expectedArgs, "Wrong number of arguments passed to %s - got %d, expected %d");
    unsigned z = 0;
    Handle actor;
    actor.id = z;
    PopHandle(&args, actor);
    World* registry = world;
    bool invalid = actor.id == 0;
    EntityView* entity;
    if (invalid) entity = 0;
    else entity = Resolve(registry, actor);
    if (!entity) return Finish(args);
    if (!FindPatrol(entity)) return Finish(args);
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.action = 25;
    event.target = 0;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

#ifdef RANGE_Script_SetNextPatrolNode
int Script_SetNextPatrolNode(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 2, "SetNextPatrolNode", expectedArgs, "Wrong number of arguments passed to %s - got %d, expected %d");
    unsigned z = 0;
    Handle actor, target;
    actor.id = z;
    target.id = z;
    PopHandle(&args, target);
    PopHandle(&args, actor);
    World* registry = world;
    bool invalid = actor.id == 0;
    EntityView* entity;
    if (invalid) entity = 0;
    else entity = Resolve(registry, actor);
    if (!entity) return Finish(args);
    if (!FindPatrol(entity)) return Finish(args);
    EntityView* node = Lookup(target);
    if (!node) return Finish(args);
    if (!FindPatrolNode(node)) return Finish(args);
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.action = 25;
    event.target = target.id;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

#ifdef RANGE_Script_ResumePatrol
int Script_ResumePatrol(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "ResumePatrol", expectedArgs, "Wrong number of arguments passed to %s - got %d, expected %d");
    unsigned z = 0;
    Handle actor;
    actor.id = z;
    PopHandle(&args, actor);
    if (!FindPatrol(Lookup(actor))) return Finish(args);
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.target = 0;
    event.action = 26;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

#ifdef RANGE_Script_ForceKamikaze
int Script_ForceKamikaze(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "Script_ForceKamikaze", expectedArgs, "Wrong number of arguments passed to %s - got %d, expected %d");
    unsigned z = 0;
    Handle actor;
    actor.id = z;
    PopHandle(&args, actor);
    World* registry = world;
    bool invalid = actor.id == 0;
    EntityView* resolved;
    if (invalid) resolved = 0;
    else resolved = Resolve(registry, actor);
    if (!resolved) return Finish(args);
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.target = 0;
    event.action = BrainCommand::Explode;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

}
