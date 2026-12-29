#include "BehaviorContext.h"
#include "Name.h"

using namespace AI;

namespace {
struct Task {
    virtual void Destroy(int) = 0;
    virtual void Enter(Context*) = 0;
    virtual void Exit(Context*) = 0;
    virtual int Update(Context*) = 0;
    virtual ReturnedName GetName() = 0;
};
struct Chase {
    virtual void GetFactory() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Shutdown() = 0;
    virtual bool CanRun(Context*) = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual ReturnedName GetName() = 0;
    Task* current;
    int taskStatus;
    char unknown0c[0x2c];
    Handle target;
    int state;
    char unknown40[0x40];
    char lock[0x10];
};
struct Event {
    unsigned short type;
    char unknown02[0xe];
    int action, reason;
    char unknown18[0x34];
    int* keys;
    unsigned short count;
    char unknown52[0xa];
    float* values;
    int Find(int key) const {
        unsigned size = count;
        unsigned short i;
        int required = key;
        for (i = 0; i < size; ++i)
            if (required == keys[i]) return i;
        return -1;
    }
    int Find(int key, unsigned size) const {
        unsigned short i;
        int required = key;
        for (i = 0; i < size; ++i)
            if (required == keys[i]) return i;
        return -1;
    }
};
struct Notification { BrainOwner* brain; Event* event; };
struct Timer {
    virtual void Reset(float);
    virtual float Elapsed();
};
struct CombatConfig { char unknown00[0x18]; int abortOnHit; };
struct Combat {
    char unknown00[0x38];
    int state;
    char unknown3c[4];
    Timer timer;
    char unknown44[0x2c];
    CombatConfig* config;
    char unknown74[0x15];
    bool pending;
    unsigned target;
};
struct Transition { char unknown00[0x40]; unsigned target; };
struct Death {
    void* type;
    char unknown04[0x34];
    bool dead, pending;
    int state;
    unsigned target;
};
struct Stun { char unknown00[0x50]; Timer timer; };
struct Explode { char unknown00[0x38]; int state; bool triggered; };
struct Treasure { void* type; char unknown04[0x34]; unsigned target; int state; };
struct Output;
}

extern "C" {
extern const float zero, stunDuration, triggerThreshold;
extern char deathType[], treasureType[];
void AppendName(Output*, const Name&);
void AppendText(Output*, const char*);
void InitTaskGroup(void*);
void Listen(void*, BrainOwner*, unsigned short, int);
unsigned GetTarget(EntityView*);
int ChooseCombatState(Combat*, Context*);

inline float EventValue(const Event* event, int key) {
    int index = event->Find(key);
    return index == -1 ? zero : event->values[(unsigned short)index];
}

#ifdef RANGE_DescribeChase
void DescribeChase(Chase* self, Output* output) {
    ReturnedName name = self->GetName();
    AppendName(output, name);
    ReleaseName(&name);
    switch (self->state) {
    case 0: AppendText(output, "_Startup"); break;
    case 1: AppendText(output, "_StartLongRange"); break;
    case 2: AppendText(output, "_ContinueLongRange"); break;
    case 3: AppendText(output, "_StartMoveToLock"); break;
    case 4: AppendText(output, "_MovingToLock"); break;
    case 5: AppendText(output, "_HoldingAtLock"); break;
    case 6: AppendText(output, "_Abort"); break;
    default: AppendText(output, "_Default"); break;
    }
    if (self->current) {
        AppendText(output, " ACTION: ");
        ReturnedName task = self->current->GetName();
        AppendName(output, task);
        ReleaseName(&task);
    }
}
#endif

#ifdef RANGE_CacheCombatTarget
void CacheCombatTarget(Combat* self, Context* context) {
    if (self != context->brain->active)
        self->target = GetTarget(context->brain->actor);
}
#endif

#ifdef RANGE_BeginCombat
void BeginCombat(Combat* self, Context* context) {
    self->state = ChooseCombatState(self, context);
    self->timer.Reset(zero);
    self->pending = false;
}
#endif

#ifdef RANGE_OnCombatHit
bool OnCombatHit(Combat* self, Notification* message) {
    Event* event = message->event;
    switch (event->type) {
    case 15: {
        bool hit = EventValue(event, 3) > zero;
        if (!hit) hit = EventValue(event, 1) > zero;
        if (!hit) hit = EventValue(event, 0) > zero;
        if (hit && self->state >= 3 && self->state <= 5 && self->config->abortOnHit) {
            self->state = 6;
            return true;
        }
        break;
    }
    }
    return false;
}
#endif

#ifdef RANGE_CacheTransitionTarget
void CacheTransitionTarget(Transition* self, Context* context) {
    if (self != context->brain->active)
        self->target = GetTarget(context->brain->actor);
}
#endif

#ifdef RANGE_InitDeath
Death* InitDeath(Death* self) {
    InitTaskGroup(self);
    self->type = deathType;
    self->dead = false;
    self->pending = false;
    self->state = 0;
    self->target = 0;
    return self;
}
#endif

#ifdef RANGE_ListenForDeath
void ListenForDeath(Death* self, Context* context) {
    Listen(self, context->brain, 53, 0);
    Listen(self, context->brain, 41, 0);
    Listen(self, context->brain, 42, 0);
    Listen(self, context->brain, 9, 0);
    Listen(self, context->brain, 117, 0);
    Listen(self, context->brain, 16, 0);
    Listen(self, context->brain, 114, 0);
    Listen(self, context->brain, 0x8023, 0);
}
#endif

#ifdef RANGE_OnStun
bool OnStun(Stun* self, Notification* message) {
    Event* event = message->event;
    if (event->type == 15 && event->Find(14) != -1) {
        self->timer.Reset(zero);
        return true;
    }
    return false;
}
#endif

#ifdef RANGE_IsStunned
bool IsStunned(Stun* self) {
    bool expired = self->timer.Elapsed() > stunDuration;
    return !expired;
}
#endif

#ifdef RANGE_ListenForExplosion
void ListenForExplosion(Explode* self, Context* context) {
    Listen(self, context->brain, 117, 0);
    Listen(self, context->brain, 12, 0);
    Listen(self, context->brain, 15, 0);
}
#endif

#ifdef RANGE_OnExplosionEvent
bool OnExplosionEvent(Explode* self, Notification* message) {
    bool hasValue;
    if (self->state != 0) return false;
    Event* event = message->event;
    switch (event->type) {
    case 12:
        switch (event->action) {
        case 4:
            self->state = 1;
            self->triggered = true;
            break;
        case 5:
            self->state = 2;
            self->triggered = true;
        }
        break;
    case 117:
        if (event->reason == 2) {
            self->state = 1;
            self->triggered = true;
        }
        break;
    case 15: {
        unsigned size = event->count;
        hasValue = event->Find(5, size) != -1;
        float value = zero;
        if (hasValue) {
            int index = event->Find(5, size);
            value = index == -1 ? zero : event->values[(unsigned short)index];
        }
        bool trigger = hasValue && value >= triggerThreshold;
        if (trigger) {
            self->state = 1;
            self->triggered = true;
        }
    }
    }
    return self->triggered;
}
#endif

#ifdef RANGE_InitTreasure
Treasure* InitTreasure(Treasure* self) {
    InitTaskGroup(self);
    self->type = treasureType;
    self->target = 0;
    self->state = 0;
    return self;
}
#endif

struct TaskNames;
struct Locks;
struct PathNodes { void* data; unsigned short count, capacity; };
struct Movement {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Unknown3C() = 0;
    virtual void Stop() = 0;
};
struct Activity;
extern Locks* locks;
int FindName(TaskNames*, const Name&);
void AddName(TaskNames*, const Name&);
void ReleaseLock(Locks*, Actor*, void*);
void StopChasing(Locks*, Actor*);
Movement* GetMovement(EntityView*);
void SetPath(Movement*, int, PathNodes*);
void ClearMovement(Movement*);
void FreeNodes(void*, void*);
Activity* FindActivity(EntityView*);
void SetActivity(Activity*, bool);
bool HasMovement(EntityView*);
void FinishDeath(Death*, BrainOwner*);

#ifdef RANGE_AddChaseTask
void AddChaseTask(Chase*, TaskNames* names) {
    Name name = {Intern("ReachMostValuedTarget")};
    if (FindName(names, name) == -1)
        AddName(names, name);
    ReleaseName(&name);
}
#endif

#ifdef RANGE_ValidateChase
bool ValidateChase(Chase* self, Context* context) {
    EntityView* target = ResolveEntity(self->target);
    if (context->brain->target.id != self->target.id || !target)
        return false;
    return true;
}
#endif

#ifdef RANGE_EndChase
void EndChase(Chase*, Context* context) {
    StopChasing(locks, context->brain->actor);
    Movement* movement = GetMovement(context->brain->actor);
    PathNodes nodes;
    nodes.data = 0;
    nodes.count = 0;
    nodes.capacity = 0;
    SetPath(movement, 0, &nodes);
    ClearMovement(movement);
    if (nodes.data) {
        nodes.count = 0;
        unsigned allocator;
        FreeNodes(&allocator, nodes.data);
        nodes.data = 0;
    }
    nodes.capacity = 0;
}
#endif

#ifdef RANGE_ChaseTaskEnded
void ChaseTaskEnded(Chase* self, Context* context) {
    if (self->taskStatus == 2) {
        if (self->state == 4) {
            ReleaseLock(locks, context->brain->actor, self->lock);
            self->state = 6;
        } else if (self->state == 3) {
            ReleaseLock(locks, context->brain->actor, self->lock);
        }
    }
}
#endif

#ifdef RANGE_ResetDeath
void ResetDeath(Death* self, Context* context) {
    Actor* actor = context->brain->actor;
    Activity* activity = FindActivity(actor);
    if (activity) SetActivity(activity, true);
    if (HasMovement(actor)) GetMovement(actor)->Stop();
    self->pending = false;
    self->state = 0;
    FinishDeath(self, context->brain);
}
#endif
}
