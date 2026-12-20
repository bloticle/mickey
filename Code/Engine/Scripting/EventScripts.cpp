#include "Scripting/EventArgs.h"

extern "C" {
extern int expectedArgs;

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

#ifdef RANGE_Script_MotionStateEvent_Instigator
int Script_MotionStateEvent_Instigator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "MotionStateEvent_Instigator");
    const void* pointer;
    PopPointer(&args, pointer);
    const EventHeader* event = static_cast<const EventHeader*>(pointer);
    PushHandle(&args, Handle(event->instigator));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_MotionStateEvent_State
int Script_MotionStateEvent_State(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "MotionStateEvent_State");
    const void* pointer;
    PopPointer(&args, pointer);
    const IntegerEvent* event = static_cast<const IntegerEvent*>(pointer);
    PushInt(&args, event->value);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_Event_Instigator
int Script_Event_Instigator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetEventInstigator");
    const void* pointer;
    PopPointer(&args, pointer);
    const EventHeader* event = static_cast<const EventHeader*>(pointer);
    PushHandle(&args, Handle(event->instigator));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_Event_Activator
int Script_Event_Activator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetEventActivator");
    const void* pointer;
    PopPointer(&args, pointer);
    const EventHeader* event = static_cast<const EventHeader*>(pointer);
    PushHandle(&args, Handle(event->activator));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_BaseEvent_Type
int Script_BaseEvent_Type(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "BaseEvent_Type");
    const void* pointer;
    PopPointer(&args, pointer);
    const EventHeader* event = static_cast<const EventHeader*>(pointer);
    PushInt(&args, event->type);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_Instigator
int Script_StimulusEvent_Instigator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StimulusEvent_Instigator");
    const void* pointer;
    PopPointer(&args, pointer);
    const EventHeader* event = static_cast<const EventHeader*>(pointer);
    PushHandle(&args, Handle(event->instigator));
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_Source
int Script_StimulusEvent_Source(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StimulusEvent_Source");
    const void* pointer;
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    PushHandle(&args, Handle(event->activator));
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_Direction
int Script_StimulusEvent_Direction(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StimulusEvent_Direction");
    const void* pointer;
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    PushVector(&args, event->direction);
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_DirectHit
int Script_StimulusEvent_DirectHit(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StimulusEvent_DirectHit");
    const void* pointer;
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    PushBool(&args, event->directHit);
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_SourceStimulusAlias
int Script_StimulusEvent_SourceStimulusAlias(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StimulusEvent_SourceStimulusAlias");
    const void* pointer;
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    PushString(&args, event->alias);
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_Center
int Script_StimulusEvent_Center(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StimulusEvent_Center");
    const void* pointer;
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    PushVector(&args, event->center);
    return 1;
}
#endif

extern const float noAmount;
void PushFloat(ScriptArgs*, float);

#ifdef RANGE_Script_StimulusEvent_EffectiveAmount
int Script_StimulusEvent_EffectiveAmount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "StimulusEvent_EffectiveAmount");
    const void* pointer;
    int type;
    PopInt(&args, type);
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    int index = event->FindType(type);
    PushFloat(&args, index == -1 ? noAmount : event->effectiveAmounts[(unsigned short)index]);
    return 1;
}
#endif

#ifdef RANGE_Script_StimulusEvent_HasStimulusType
int Script_StimulusEvent_HasStimulusType(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "StimulusEvent_HasStimulusType");
    const void* pointer;
    int type;
    PopInt(&args, type);
    PopPointer(&args, pointer);
    const Stimulus* event = static_cast<const Stimulus*>(pointer);
    int index = event->FindType(type);
    PushBool(&args, index != -1);
    return 1;
}
#endif
}
