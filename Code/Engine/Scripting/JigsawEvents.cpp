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

struct Jigsaw;
extern const float zero;
Jigsaw* GetJigsaw(EntityView*);
float PreviousPaintedFraction(Jigsaw*);
float CurrentPaintedFraction(Jigsaw*);
void PushFloat(ScriptArgs*, float);

#ifdef RANGE_Script_Jigsaw_GetPercentagePainted
int Script_Jigsaw_GetPercentagePainted(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Jigsaw_GetPercentagePainted", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        PushFloat(&args, zero);
        PushFloat(&args, zero);
        ReleaseArgs(&args, -1);
        return 2;
    }
    Jigsaw* jigsaw = GetJigsaw(entity);
    if (!jigsaw) {
        PushFloat(&args, zero);
        PushFloat(&args, zero);
        ReleaseArgs(&args, -1);
        return 2;
    }
    PushFloat(&args, PreviousPaintedFraction(jigsaw));
    PushFloat(&args, CurrentPaintedFraction(jigsaw));
    ReleaseArgs(&args, -1);
    return 2;
}
#endif
}
