#include "Name.h"

namespace {
struct Event {
    unsigned short kind;
    char unknown02[0xe];
    int action;
};
struct EventContext {
    void* owner;
    Event* event;
};
struct Handler {
    virtual void Destroy(int) = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Begin(void*) = 0;
    virtual void End(void*) = 0;
    virtual void Enter(void*) = 0;
    virtual void Exit(void*) = 0;
    int id;
    int kind;
    int action;
};
struct HandlerList {
    Handler** data;
    unsigned short count, capacity;
    Handler* operator[](unsigned short index) { return data[index]; }
};
struct State {
    const void* table;
    int id;
    int event;
    int action;
    char* owner;
    int phase;
};
struct Attack {
    const void* table;
    char unknown04[0x7c];
    bool active, finished, paused;
    float elapsed, time;
    int mode;
    char data[0x24];
    float duration;
    char tail[8];
};
struct ThrowAttack {
    const void* table;
    char unknown04[0x9c];
    float a, b, c;
    char unknownAC[0x24];
    int mode;
    float timer;
    char unknownD8[8];
    char data[0x30];
};
struct Melee : State {
    char unknown18[0x18];
    Attack attacks[2];
};
}
extern "C" {
extern HandlerList handlers;
extern const char stateTable[], meleeTable[], attackTable[], throwTable[];
extern const float initialValue;
int CountSpawned(const Name&);
State* InitState(State*, char*);
void InitAttack(void*);
void InitAttackData(void*);
Attack* InitMeleeAttack(Attack*);
void ProcessEvent(State*, EventContext*);
void ResetOwner(char*);

#ifdef RANGE_SpawnedBlotlingCount
int SpawnedBlotlingCount() {
    Name key = {Intern("spawned_blotlings")};
    int count = CountSpawned(key);
    ReleaseName(&key);
    return count;
}
#endif

#ifdef RANGE_InitMeleeState
Melee* InitMeleeState(Melee* self, char* owner) {
    InitState(self, owner);
    self->table = meleeTable;
    InitMeleeAttack(&self->attacks[0]);
    InitMeleeAttack(&self->attacks[1]);
    self->id = 8;
    self->event = 0x8056;
    self->action = 0;
    return self;
}
#endif

#ifdef RANGE_MeleeEvent
bool MeleeEvent(State* self, EventContext* context) {
    bool handled = false;
    ProcessEvent(self, context);
    Event* event = context->event;
    if (event->kind == 9) {
        if (event->action == 0x1da) {
            self->phase = 4;
            handled = true;
        }
        if (event->action == 0x7a)
            handled = true;
        if (event->action == 0x7b) {
            self->phase = 7;
            handled = true;
        }
    }
    return handled;
}
#endif

#ifdef RANGE_InitMeleeAttack
Attack* InitMeleeAttack(Attack* self) {
    InitAttack(self);
    self->table = attackTable;
    InitAttackData(self->data);
    self->active = false;
    self->finished = false;
    self->paused = false;
    self->elapsed = initialValue;
    self->time = initialValue;
    self->mode = 0;
    return self;
}
#endif

#ifdef RANGE_StartMeleeAttack
void StartMeleeAttack(Attack* self, int restart) {
    self->active = true;
    self->finished = false;
    self->elapsed = restart ? initialValue : self->duration;
    self->mode = !restart;
}
#endif

#ifdef RANGE_InitThrowAttack
ThrowAttack* InitThrowAttack(ThrowAttack* self) {
    InitAttack(self);
    self->table = throwTable;
    InitAttackData(self->data);
    self->a = initialValue;
    self->c = initialValue;
    self->b = initialValue;
    self->timer = initialValue;
    self->mode = 0;
    return self;
}
#endif

#ifdef RANGE_InitState
State* InitState(State* self, char* owner) {
    self->owner = owner;
    self->table = stateTable;
    return self;
}
#endif

#ifdef RANGE_ResetAttackOwner
bool ResetAttackOwner(State* self) {
    if (self->owner)
        ResetOwner(self->owner + 0x80);
    return true;
}
#endif

#ifdef RANGE_BeginHandlers
void BeginHandlers(void* context) {
    for (int i = 0; i < handlers.count; ++i) {
        Handler* handler = handlers[i];
        if (handler)
            handler->Begin(context);
    }
}
#endif

#ifdef RANGE_EndHandlers
void EndHandlers(void* context) {
    for (int i = 0; i < handlers.count; ++i) {
        Handler* handler = handlers[i];
        if (handler)
            handler->End(context);
        if (handler)
            handler->Destroy(1);
    }
    handlers.count = 0;
}
#endif

#ifdef RANGE_EnterHandlers
void EnterHandlers(void* context) {
    for (int i = 0; i < handlers.count; ++i) {
        Handler* handler = handlers[i];
        if (handler)
            handler->Enter(context);
    }
}
#endif

#ifdef RANGE_ExitHandlers
void ExitHandlers(void* context) {
    for (int i = 0; i < handlers.count; ++i) {
        Handler* handler = handlers[i];
        if (handler)
            handler->Exit(context);
    }
}
#endif

#ifdef RANGE_FindHandlerById
Handler* FindHandlerById(int id) {
    int i;
    Handler* result = 0;
    for (i = 0; i < handlers.count; ++i) {
        Handler* handler = handlers[i];
        if (id == handler->id) {
            result = handler;
            break;
        }
    }
    return result;
}
#endif

#ifdef RANGE_FindHandlerByEvent
Handler* FindHandlerByEvent(Event* event) {
    Handler* result = 0;
    for (int i = 0; i < handlers.count; ++i) {
        Handler* handler = handlers[i];
        if (handler->kind == 9 && event->kind == 9) {
            if (handler->kind == event->kind && handler->action == event->action) {
                result = handler;
                break;
            }
        } else if (handler->kind == event->kind) {
            result = handler;
            break;
        }
    }
    return result;
}
#endif

#ifdef RANGE_RegisterAttackHandler
void InsertHandler(HandlerList*, unsigned, Handler* const&);
bool RegisterAttackHandler(Handler* handler) {
    InsertHandler(&handlers, handlers.count, handler);
    return true;
}
#endif

#ifdef RANGE_QueueThrow
void QueueAttack(void*, const Name&);
void QueueThrow(ThrowAttack* self, const Name& request) {
    Name copy = request;
    QueueAttack(self->data, copy);
}
#endif

#ifdef RANGE_ConfigureThrow
void SetTarget(ThrowAttack*, void*, void*, float, float);
void ConfigureThrow(ThrowAttack* self, void* target, float a, float b, float x, float z, float y) {
    SetTarget(self, target, self->unknownAC + 4, a, b);
    self->a = x;
    self->c = z;
    self->b = y;
}
#endif

struct DirectionalAttack {
    const void* table;
    char unknown04[0x7c];
    float x, y, z;
};
DirectionalAttack* InitDirectionalAttack(DirectionalAttack*);

#ifdef RANGE_InitDirectionalAttack
extern const char directionalTable[];
DirectionalAttack* InitDirectionalAttack(DirectionalAttack* self) {
    InitAttack(self);
    self->table = directionalTable;
    self->x = initialValue;
    self->y = initialValue;
    self->z = initialValue;
    return self;
}
#endif

#ifdef RANGE_InitAttackState1
struct AttackState1 : State {
    char unknown18[8];
    char attack[0x80];
};
extern const char state1Table[];
AttackState1* InitAttackState1(AttackState1* self, char* owner) {
    InitState(self, owner);
    self->table = state1Table;
    InitAttack(self->attack);
    self->id = 1;
    self->event = 0x8050;
    self->action = 0x0;
    return self;
}
#endif

#ifdef RANGE_InitAttackState2
extern const char state2Table[];
State* InitAttackState2(State* self, char* owner) {
    InitState(self, owner);
    self->table = state2Table;
    self->id = 2;
    self->event = 0x9;
    self->action = 0x1c4;
    return self;
}
#endif

#ifdef RANGE_InitAttackState3
extern const char state3Table[];
State* InitAttackState3(State* self, char* owner) {
    InitState(self, owner);
    self->table = state3Table;
    self->id = 3;
    self->event = 0x9;
    self->action = 0x1c2;
    return self;
}
#endif

#ifdef RANGE_InitAttackState4
extern const char state4Table[];
State* InitAttackState4(State* self, char* owner) {
    InitState(self, owner);
    self->table = state4Table;
    self->id = 4;
    self->event = 0x8053;
    self->action = 0x0;
    return self;
}
#endif

#ifdef RANGE_InitAttackState5
struct AttackState5 : State {
    char unknown18[0x28];
    char attack[0x80];
    Attack melee;
};
extern const char state5Table[];
AttackState5* InitAttackState5(AttackState5* self, char* owner) {
    InitState(self, owner);
    self->table = state5Table;
    InitAttack(self->attack);
    InitMeleeAttack(&self->melee);
    self->id = 5;
    self->event = 0x14;
    self->action = 0x0;
    return self;
}
#endif

#ifdef RANGE_InitAttackState6
extern const char state6Table[];
State* InitAttackState6(State* self, char* owner) {
    InitState(self, owner);
    self->table = state6Table;
    self->id = 6;
    self->event = 0x8051;
    self->action = 0x0;
    return self;
}
#endif

#ifdef RANGE_InitAttackState7
extern const char state7Table[];
State* InitAttackState7(State* self, char* owner) {
    InitState(self, owner);
    self->table = state7Table;
    self->id = 7;
    self->event = 0x8054;
    self->action = 0x0;
    return self;
}
#endif

#ifdef RANGE_InitAttackState9
struct AttackState9 : State {
    char unknown18[0x78];
    int count;
    char unknown94[0x1c];
    void* entries;
    unsigned short size, capacity;
    char unknownB8[8];
    DirectionalAttack attack;
};
extern const char state9Table[];
AttackState9* InitAttackState9(AttackState9* self, char* owner) {
    InitState(self, owner);
    self->table = state9Table;
    self->entries = 0;
    self->size = 0;
    self->capacity = 0;
    InitDirectionalAttack(&self->attack);
    self->id = 9;
    self->event = 0x16;
    self->action = 0x0;
    self->phase = 1;
    self->count = 0;
    return self;
}
#endif

#ifdef RANGE_InitAttackState10
struct AttackState10 : State {
    bool unknown18;
    bool ready;
    char unknown1A[6];
    char attack[0x80];
};
extern const char state10Table[];
AttackState10* InitAttackState10(AttackState10* self, char* owner) {
    InitState(self, owner);
    self->table = state10Table;
    InitAttack(self->attack);
    self->id = 10;
    self->event = 0x8052;
    self->action = 0x0;
    self->phase = 1;
    self->ready = false;
    return self;
}
#endif

#ifdef RANGE_MeleeAttackName
struct MeleeSelection : State { int selected; };
const char* MeleeAttackName(MeleeSelection* self) {
    switch (self->selected) {
    case 0: return "Swipe";
    case 1: return "Pound";
    default: return "";
    }
}
#endif

struct AttackEntry { char data[0x40]; };
struct AttackList {
    char unknown00[0x28];
    AttackEntry* entries;
    unsigned short count, capacity;
};


#ifdef RANGE_FindAttackEntry
int FindAttackEntry(AttackList* list, AttackEntry* entry) {
    int result = -1;
    for (int i = 0; i < list->count; ++i) {
        if (&list->entries[(unsigned short)i] == entry) {
            result = i;
            break;
        }
    }
    return result;
}
#endif
}
