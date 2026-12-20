#include "Scripting/ScriptArgs.h"
#include "Components/LogicTimer.h"

// These entity interface slots address properties by their registered names.
struct ScriptReader : Unresolved<0x10, 0xA0, EntityView> {
    virtual int ReadBool(const Name*, PropertyByte*, unsigned) = 0;
    virtual int ReadInt(const Name*, int*, unsigned) = 0;
};
struct ScriptEntity : Unresolved<0xA8, 0xDC, ScriptReader> {
    virtual int WriteFloat(const Name*, float, unsigned) = 0;
    virtual int WriteBool(const Name*, bool, unsigned) = 0;
    virtual int WriteInt(const Name*, int, unsigned) = 0;
};

struct ComparisonProperties { PropertyDescriptor *initial, *value; };
struct CounterProperties { PropertyDescriptor *value, *minimum, *maximum; };

extern "C" {
extern int expectedArgs;
extern PropertyDescriptor *branchValue, *relayDisabled;
extern ComparisonProperties comparison;
extern CounterProperties counter;

ComponentProperties* FindBranch(EntityView*);
ComponentProperties* FindListener(EntityView*);
ComponentProperties* FindCase(EntityView*);
ComponentProperties* FindComparison(EntityView*);
ComponentProperties* FindCounter(EntityView*);
ComponentProperties* FindRelay(EntityView*);
LogicTimer* FindTimer(EntityView*);
void TestBranch(ComponentProperties*);
void TestListener(ComponentProperties*);
void TestCase(ComponentProperties*, int);
void PickCaseRandom(ComponentProperties*);
void ShuffleCase(ComponentProperties*);
void CompareLogic(ComponentProperties*);
void EmitCounter79(ComponentProperties*);
void EmitCounter80(ComponentProperties*);
void EmitRelay(ComponentProperties*);

inline ScriptEntity* GetEntity(Handle& handle) {
    World* registry = world;
    return handle.id == 0 ? 0 : static_cast<ScriptEntity*>(Resolve(registry, handle));
}

inline void Toggle(ScriptEntity* entity, PropertyDescriptor*& property) {
    PropertyByte value = 0;
    entity->ReadBool(&property->fields[0], &value, 0);
    entity->WriteBool(&property->fields[0], !value, 0);
}

inline int Finish(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}

inline void CheckArguments(ScriptArgs& args, int count, const char* name) {
    CheckCount(args, count, name, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

// Counter limits are inclusive. The first limit tested depends on the operation.
#ifdef FindCounter
inline void SetMinimum(ScriptEntity* entity, ComponentProperties* component, int value) {
    entity->WriteInt(&counter.value->fields[0], value, 0);
    EmitCounter79(component);
}
inline void SetMaximum(ScriptEntity* entity, ComponentProperties* component, int value) {
    entity->WriteInt(&counter.value->fields[0], value, 0);
    EmitCounter80(component);
}
#endif

#ifdef RANGE_Script_SetBoolValue
int Script_SetBoolValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetBoolValue");
    Handle handle;
    bool input;
    PopBool(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteBool(&branchValue->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_SetBoolValueThenTest
int Script_SetBoolValueThenTest(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetBoolValueThenTest");
    Handle handle;
    bool input;
    PopBool(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteBool(&branchValue->fields[0], input, 0);
        ComponentProperties* component = FindBranch(entity);
        if (!component) return Finish(args);
        TestBranch(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_ToggleBool
int Script_ToggleBool(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_ToggleBool");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        Toggle(entity, branchValue);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_ToggleBoolThenTest
int Script_ToggleBoolThenTest(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_ToggleBoolThenTest");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        Toggle(entity, branchValue);
        ComponentProperties* component = FindBranch(entity);
        if (!component) return Finish(args);
        TestBranch(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_BoolThenTest
int Script_BoolThenTest(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_BoolThenTest");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindBranch(entity);
        if (!component) return Finish(args);
        TestBranch(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_BranchListenerThenTest
int Script_BranchListenerThenTest(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_BranchListenerThenTest");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindListener(entity);
        if (!component) return Finish(args);
        TestListener(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TestCaseValue
int Script_TestCaseValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_TestCaseValue");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCase(entity);
        if (!component) return Finish(args);
        TestCase(component, input);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_PickCaseRandom
int Script_PickCaseRandom(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_PickCaseRandom");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCase(entity);
        if (!component) return Finish(args);
        PickCaseRandom(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_PickCaseRandomShuffle
int Script_PickCaseRandomShuffle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_PickCaseRandomShuffle");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCase(entity);
        if (!component) return Finish(args);
        ShuffleCase(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_SetCompareValue
int Script_SetCompareValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetCompareValue");
    Handle handle;
    float input;
    PopFloat(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteFloat(&comparison.value->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_SetCompareValueThenCompare
int Script_SetCompareValueThenCompare(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetCompareValueThenCompare");
    Handle handle;
    float input;
    PopFloat(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteFloat(&comparison.value->fields[0], input, 0);
        ComponentProperties* component = FindComparison(entity);
        if (!component) return Finish(args);
        CompareLogic(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_SetInitialValue
int Script_SetInitialValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_SetInitialValue");
    Handle handle;
    float input;
    PopFloat(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteFloat(&comparison.initial->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_Compare
int Script_Compare(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_Compare");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindComparison(entity);
        if (!component) return Finish(args);
        CompareLogic(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterAdd
int Script_CounterAdd(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterAdd");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCounter(entity);
        if (!component) return Finish(args);
        int current = 0;
        int minimum = 0, maximum = 0;
        entity->ReadInt(&counter.value->fields[0], &current, 0);
        entity->ReadInt(&counter.minimum->fields[0], &minimum, 0);
        entity->ReadInt(&counter.maximum->fields[0], &maximum, 0);
        if (current + input >= maximum)
            SetMaximum(entity, component, maximum);
        else if (current + input <= minimum)
            SetMinimum(entity, component, minimum);
        else {
            current += input;
            entity->WriteInt(&counter.value->fields[0], current, 0);
        }
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterSubtract
int Script_CounterSubtract(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterSubtract");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCounter(entity);
        if (!component) return Finish(args);
        int current = 0;
        int minimum = 0, maximum = 0;
        entity->ReadInt(&counter.value->fields[0], &current, 0);
        entity->ReadInt(&counter.minimum->fields[0], &minimum, 0);
        entity->ReadInt(&counter.maximum->fields[0], &maximum, 0);
        int result = current - input;
        if (result <= minimum)
            SetMinimum(entity, component, minimum);
        else if (result >= maximum)
            SetMaximum(entity, component, maximum);
        else {
            current = result;
            entity->WriteInt(&counter.value->fields[0], result, 0);
        }
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterMultiply
int Script_CounterMultiply(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterMultiply");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCounter(entity);
        if (!component) return Finish(args);
        int current = 0;
        int minimum = 0, maximum = 0;
        entity->ReadInt(&counter.value->fields[0], &current, 0);
        entity->ReadInt(&counter.minimum->fields[0], &minimum, 0);
        entity->ReadInt(&counter.maximum->fields[0], &maximum, 0);
        if (current * input >= maximum)
            SetMaximum(entity, component, maximum);
        else if (current * input <= minimum)
            SetMinimum(entity, component, minimum);
        else {
            current *= input;
            entity->WriteInt(&counter.value->fields[0], current, 0);
        }
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterDivide
int Script_CounterDivide(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterDivide");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCounter(entity);
        if (!input || !component) return Finish(args);
        int current = 0;
        int minimum = 0, maximum = 0;
        entity->ReadInt(&counter.value->fields[0], &current, 0);
        entity->ReadInt(&counter.minimum->fields[0], &minimum, 0);
        entity->ReadInt(&counter.maximum->fields[0], &maximum, 0);
        if (current / input <= minimum)
            SetMinimum(entity, component, minimum);
        else if (current / input >= maximum)
            SetMaximum(entity, component, maximum);
        else {
            current /= input;
            entity->WriteInt(&counter.value->fields[0], current, 0);
        }
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterSetValue
int Script_CounterSetValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterSetValue");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindCounter(entity);
        if (!component) return Finish(args);
        int current = 0;
        int minimum = 0, maximum = 0;
        entity->ReadInt(&counter.value->fields[0], &current, 0);
        entity->ReadInt(&counter.minimum->fields[0], &minimum, 0);
        entity->ReadInt(&counter.maximum->fields[0], &maximum, 0);
        if (input <= minimum)
            SetMinimum(entity, component, minimum);
        else if (input >= maximum)
            SetMaximum(entity, component, maximum);
        else {
            entity->WriteInt(&counter.value->fields[0], input, 0);
        }
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterSetValueNoFire
int Script_CounterSetValueNoFire(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterSetValueNoFire");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        int minimum = 0, maximum = 0;
        entity->ReadInt(&counter.minimum->fields[0], &minimum, 0);
        entity->ReadInt(&counter.maximum->fields[0], &maximum, 0);
        if (input <= minimum)
            entity->WriteInt(&counter.value->fields[0], minimum, 0);
        else if (input >= maximum)
            entity->WriteInt(&counter.value->fields[0], maximum, 0);
        else {
            entity->WriteInt(&counter.value->fields[0], input, 0);
        }
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterSetMinValue
int Script_CounterSetMinValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterSetMinValue");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteInt(&counter.minimum->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_CounterSetMaxValue
int Script_CounterSetMaxValue(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_CounterSetMaxValue");
    Handle handle;
    int input;
    PopInt(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteInt(&counter.maximum->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_RelayEnable
int Script_RelayEnable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_RelayEnable");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteBool(&relayDisabled->fields[0], 0, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_RelayDisable
int Script_RelayDisable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_RelayDisable");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteBool(&relayDisabled->fields[0], 1, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_RelayToggle
int Script_RelayToggle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_RelayToggle");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        Toggle(entity, relayDisabled);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_RelayTrigger
int Script_RelayTrigger(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_RelayTrigger");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        ComponentProperties* component = FindRelay(entity);
        if (!component) return Finish(args);
        PropertyByte disabled = 0;
        component->ReadBool(&relayDisabled->fields[0], &disabled, 0);
        if (disabled) return Finish(args);
        EmitRelay(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerEnable
int Script_TimerEnable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_TimerEnable");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteBool(&timerProperties.disabled->fields[0], 0, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerDisable
int Script_TimerDisable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_TimerDisable");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteBool(&timerProperties.disabled->fields[0], 1, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerToggle
int Script_TimerToggle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_TimerToggle");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        Toggle(entity, timerProperties.disabled);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerForceFire
int Script_TimerForceFire(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_TimerForceFire");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        LogicTimer* component = FindTimer(entity);
        if (!component) return Finish(args);
        FireTimer(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerReset
int Script_TimerReset(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_TimerReset");
    Handle handle;
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        LogicTimer* component = FindTimer(entity);
        if (component) SetNewInterval(component);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerSetInterval
int Script_TimerSetInterval(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_TimerSetInterval");
    Handle handle;
    float input;
    PopFloat(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteFloat(&timerProperties.interval->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerSetMinRandomInterval
int Script_TimerSetMinRandomInterval(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_TimerSetMinRandomInterval");
    Handle handle;
    float input;
    PopFloat(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteFloat(&timerProperties.minRandomInterval->fields[0], input, 0);
    }
    return Finish(args);
}
#endif

#ifdef RANGE_Script_TimerSetMaxRandomInterval
int Script_TimerSetMaxRandomInterval(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_TimerSetMaxRandomInterval");
    Handle handle;
    float input;
    PopFloat(&args, input);
    PopHandle(&args, handle);
    ScriptEntity* entity = GetEntity(handle);
    if (entity) {
        entity->WriteFloat(&timerProperties.maxRandomInterval->fields[0], input, 0);
    }
    return Finish(args);
}
#endif
}
