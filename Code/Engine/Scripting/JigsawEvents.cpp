#include "Scripting/EventArgs.h"

extern "C" {
extern int expectedArgs;

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

#ifdef RANGE_Script_JigsawStateChangedEvent_Position
int Script_JigsawStateChangedEvent_Position(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "JigsawStateChangedEvent_Position");
    const void* pointer;
    PopPointer(&args, pointer);
    const JigsawEvent* event = static_cast<const JigsawEvent*>(pointer);
    PushVector(&args, event->position);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_JigsawStateChangedEvent_AmmoType
int Script_JigsawStateChangedEvent_AmmoType(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "JigsawStateChangedEvent_AmmoType");
    const void* pointer;
    PopPointer(&args, pointer);
    const JigsawEvent* event = static_cast<const JigsawEvent*>(pointer);
    PushInt(&args, event->ammoType);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
