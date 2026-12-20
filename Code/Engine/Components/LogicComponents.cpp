#include "Components/LogicTimer.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/EntityLookup.h"
#include "NiSystem/NiMemObject.h"

struct LogicEvent {
    unsigned short id;
    unsigned target, source;
    const void* dispatch;
};

extern "C" {
extern const char eventTable[];
extern void* eventManager;
void InitializeHandle(unsigned*, World*, EntityView*);
void SendEvent(void*, LogicEvent&, bool);
int RandomInt();
extern const float zero;

#ifdef SendEvent
inline void Emit(ComponentProperties* self, unsigned short id) {
    LogicEvent event;
    event.dispatch = eventTable;
    event.id = 0xB1;
    event.target = 0;
    event.source = 0;
    EntityView* entity = self->owner;
    World* registry = world;
    unsigned handle;
    if (!entity)
        handle = 0;
    else
        InitializeHandle(&handle, registry, entity);
    event.target = handle;
    event.id = id;
    SendEvent(eventManager, event, false);
}
#endif

#define LOGIC_OUTPUT(Name, Id) void Name(ComponentProperties* self) { Emit(self, Id); }
#ifdef RANGE_EmitBranchTrue
LOGIC_OUTPUT(EmitBranchTrue, 76)
#endif
#ifdef RANGE_EmitBranchFalse
LOGIC_OUTPUT(EmitBranchFalse, 77)
#endif
#ifdef RANGE_EmitRelay
LOGIC_OUTPUT(EmitRelay, 78)
#endif
#ifdef RANGE_EmitCounter79
LOGIC_OUTPUT(EmitCounter79, 79)
#endif
#ifdef RANGE_EmitCounter80
LOGIC_OUTPUT(EmitCounter80, 80)
#endif
#ifdef RANGE_EmitAllTrue
LOGIC_OUTPUT(EmitAllTrue, 81)
#endif
#ifdef RANGE_EmitAllFalse
LOGIC_OUTPUT(EmitAllFalse, 82)
#endif
#ifdef RANGE_EmitLess
LOGIC_OUTPUT(EmitLess, 72)
#endif
#ifdef RANGE_EmitEqual
LOGIC_OUTPUT(EmitEqual, 74)
#endif
#ifdef RANGE_EmitNotEqual
LOGIC_OUTPUT(EmitNotEqual, 75)
#endif
#ifdef RANGE_EmitGreater
LOGIC_OUTPUT(EmitGreater, 73)
#endif
#ifdef RANGE_EmitTimer101
LOGIC_OUTPUT(EmitTimer101, 101)
#endif
#ifdef RANGE_EmitTimer102
LOGIC_OUTPUT(EmitTimer102, 102)
#endif
#undef LOGIC_OUTPUT

#ifdef branchValue
extern PropertyDescriptor* branchValue;
inline PropertyByte ReadBranch(ComponentProperties* self) {
    PropertyByte value = 0;
    self->ReadBool(&branchValue->fields[0], &value, 0);
    return value;
}
#endif

#ifdef RANGE_GetBranchValue
int GetBranchValue(ComponentProperties* self) {
    return ReadBranch(self);
}
#endif

#ifdef RANGE_TestBranch
void EmitBranchTrue(ComponentProperties*);
void EmitBranchFalse(ComponentProperties*);
void TestBranch(ComponentProperties* self) {
    if (ReadBranch(self))
        EmitBranchTrue(self);
    else
        EmitBranchFalse(self);
}
#endif

#ifdef RANGE_TestListener
extern PropertyDescriptor* listenerArray;
ComponentProperties* FindBranch(EntityView*);
int GetBranchValue(ComponentProperties*);
void EmitAllTrue(ComponentProperties*);
void EmitAllFalse(ComponentProperties*);

void TestListener(ComponentProperties* self) {
    int found = 0, allTrue = 1, allFalse = 1;
    unsigned count = found;
    self->GetElementCount(&listenerArray->fields[0], &count);
    for (unsigned i = 0; i < count; ++i) {
        EntityView* entity = 0;
        self->ReadEntity(&listenerArray->fields[0], &entity, i);
        if (entity) {
            ComponentProperties* branch = FindBranch(entity);
            if (branch) {
                found = 1;
                int value = GetBranchValue(branch);
                if (value) allFalse = 0;
                if (!value) allTrue = 0;
            }
        }
    }
    if (found && allTrue) EmitAllTrue(self);
    if (found && allFalse) EmitAllFalse(self);
}
#endif

#ifdef RANGE_CompareLogic
extern PropertyDescriptor* comparison[];
void EmitEqual(ComponentProperties*);
void EmitLess(ComponentProperties*);
void EmitGreater(ComponentProperties*);
void EmitNotEqual(ComponentProperties*);

void CompareLogic(ComponentProperties* self) {
    float initial = zero, value = zero;
    self->ReadFloat(&comparison[0]->fields[0], &initial, 0);
    self->ReadFloat(&comparison[1]->fields[0], &value, 0);
    if (value == initial) {
        EmitEqual(self);
    } else if (value < initial) {
        EmitLess(self);
        EmitNotEqual(self);
    } else {
        EmitGreater(self);
        EmitNotEqual(self);
    }
}
#endif

#ifdef RANGE_EmitCase
void EmitCase(ComponentProperties* self, int index) {
    Emit(self, 83 + index);
}
#endif

#ifdef RANGE_PickCaseRandom
struct LogicCase : ComponentProperties {
    PropertyByte* cases;
    unsigned short count;
};
void EmitCase(ComponentProperties*, int);
void PickCaseRandom(LogicCase* self) {
    int count = self->count;
    unsigned short index = RandomInt() % count;
    EmitCase(self, self->cases[index]);
}
#endif

#ifdef RANGE_SetNewInterval
extern const float randomMax;
#pragma fp_contract on
inline float RandomSample() {
    return float(RandomInt()) / randomMax;
}

void SetNewInterval(LogicTimer* self) {
    PropertyByte randomize = 0;
    self->ReadBool(&timerProperties.useRandomInterval->fields[0], &randomize, 0);
    if (randomize) {
        float minimum = zero, maximum = zero;
        self->ReadFloat(&timerProperties.minRandomInterval->fields[0], &minimum, 0);
        self->ReadFloat(&timerProperties.maxRandomInterval->fields[0], &maximum, 0);
        self->remaining = minimum + (maximum - minimum) * RandomSample();
    } else {
        self->ReadFloat(&timerProperties.interval->fields[0], &self->remaining, 0);
    }
}
#endif

#ifdef RANGE_FireTimer
void EmitTimer101(ComponentProperties*);
void EmitTimer102(ComponentProperties*);
void FireTimer(LogicTimer* self) {
    Emit(self, 100);
    if (self->alternate)
        EmitTimer102(self);
    else
        EmitTimer101(self);
    self->alternate = !self->alternate;
}
#endif

void InitComponent(ComponentProperties*);
#ifdef RANGE_InitLogicTimer
void InitLogicTimer(LogicTimer* self) {
    InitComponent(self);
    SetNewInterval(self);
}
#endif
#ifdef InitLogic
void InitLogic(ComponentProperties* self) {
    InitComponent(self);
}
#endif

#define LOGIC_COPY(Type, Size) \
    void* Construct##Type(void*, const ComponentProperties*); \
    void* CopyLogic##Type(ComponentProperties*, const ComponentProperties* source) { \
        unsigned tag = 0; \
        void* copy = NiNewObject(Size, &tag); \
        if (copy) copy = Construct##Type(copy, source); \
        return copy; \
    }
#ifdef RANGE_CopyLogicBranch
LOGIC_COPY(Branch, 0x2C)
#endif
#ifdef RANGE_CopyLogicListener
LOGIC_COPY(Listener, 0x30)
#endif
#ifdef RANGE_CopyLogicCase
LOGIC_COPY(Case, 0x38)
#endif
#ifdef RANGE_CopyLogicCompare
LOGIC_COPY(Compare, 0x2C)
#endif
#ifdef RANGE_CopyLogicCounter
LOGIC_COPY(Counter, 0x2C)
#endif
#ifdef RANGE_CopyLogicRelay
LOGIC_COPY(Relay, 0x2C)
#endif
#ifdef RANGE_CopyLogicTimer
LOGIC_COPY(Timer, 0x34)
#endif
#undef LOGIC_COPY
}
