#include "BrainCommand.h"

extern "C" {
#ifdef RANGE_Script_ExitCutscene
int Script_ExitCutscene(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "AI_ExitCutscene", expectedArgs, "Wrong number of arguments passed to %s - got %d, expected %d");
    unsigned z = 0;
    Handle actor;
    actor.id = z;
    PopHandle(&args, actor);
    if (!Lookup(actor)) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.target = 0;
    event.action = 12;
    SendEvent(directory, &event, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
