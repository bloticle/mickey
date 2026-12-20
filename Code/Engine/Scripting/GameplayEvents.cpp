#include "Scripting/EventArgs.h"

extern "C" {
extern int expectedArgs;

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

#ifdef RANGE_Script_BrainEvent_Instigator
int Script_BrainEvent_Instigator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "BrainEvent_Instigator");
    const void* pointer;
    PopPointer(&args, pointer);
    const EventHeader* event = static_cast<const EventHeader*>(pointer);
    Handle copy = event->instigator;
    PushHandle(&args, copy);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_BrainEvent_Message
int Script_BrainEvent_Message(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "BrainEvent_Message");
    const void* pointer;
    PopPointer(&args, pointer);
    const BrainEvent* event = static_cast<const BrainEvent*>(pointer);
    PushInt(&args, event->message);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_BrainEvent_Vector
int Script_BrainEvent_Vector(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "BrainEvent_Vector");
    const void* pointer;
    PopPointer(&args, pointer);
    const BrainEvent* event = static_cast<const BrainEvent*>(pointer);
    PushVector(&args, event->vector);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_BrainEvent_Entity
int Script_BrainEvent_Entity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "BrainEvent_Entity");
    const void* pointer;
    PopPointer(&args, pointer);
    const BrainEvent* event = static_cast<const BrainEvent*>(pointer);
    PushHandle(&args, event->entity);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_TargetSetEvent_NewTarget
int Script_TargetSetEvent_NewTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "TargetSetEvent_NewTarget");
    const void* pointer;
    PopPointer(&args, pointer);
    const TargetSetEvent* event = static_cast<const TargetSetEvent*>(pointer);
    PushHandle(&args, event->newTarget);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_TargetSetEvent_OldTarget
int Script_TargetSetEvent_OldTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "TargetSetEvent_OldTarget");
    const void* pointer;
    PopPointer(&args, pointer);
    const TargetSetEvent* event = static_cast<const TargetSetEvent*>(pointer);
    PushHandle(&args, event->oldTarget);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AIBehaviorExitEvent_BehaviorName
int Script_AIBehaviorExitEvent_BehaviorName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AIBehaviorExitEvent_BehaviorName");
    const void* pointer;
    PopPointer(&args, pointer);
    const StringEvent* event = static_cast<const StringEvent*>(pointer);
    PushString(&args, event->text);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AnimEvent_Type
int Script_AnimEvent_Type(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AnimEvent_Type");
    const void* pointer;
    PopPointer(&args, pointer);
    const IntegerEvent* event = static_cast<const IntegerEvent*>(pointer);
    PushInt(&args, event->value);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AnimGBSequenceEndedName
int Script_AnimGBSequenceEndedName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AnimGBSequenceEnded_SequenceName");
    const void* pointer;
    PopPointer(&args, pointer);
    const StringEvent* event = static_cast<const StringEvent*>(pointer);
    PushString(&args, event->text);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_DamageEvent_Instigator
int Script_DamageEvent_Instigator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "DamageEvent_Instigator");
    const void* pointer;
    PopPointer(&args, pointer);
    const DamageEvent* event = static_cast<const DamageEvent*>(pointer);
    Handle copy = event->stimulus->instigator;
    PushHandle(&args, copy);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_DamageEvent_Source
int Script_DamageEvent_Source(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "DamageEvent_Source");
    const void* pointer;
    PopPointer(&args, pointer);
    const DamageEvent* event = static_cast<const DamageEvent*>(pointer);
    Handle copy = event->stimulus->activator;
    PushHandle(&args, copy);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_DamageEvent_SourceStimulusAlias
int Script_DamageEvent_SourceStimulusAlias(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "DamageEvent_SourceStimulusAlias");
    const void* pointer;
    PopPointer(&args, pointer);
    const DamageEvent* event = static_cast<const DamageEvent*>(pointer);
    PushString(&args, event->stimulus->alias);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_DeathEvent_DeathType
int Script_DeathEvent_DeathType(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "DeathEvent_DeathType");
    const void* pointer;
    PopPointer(&args, pointer);
    const IntegerEvent* event = static_cast<const IntegerEvent*>(pointer);
    PushInt(&args, event->value);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
