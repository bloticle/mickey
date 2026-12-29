#include "BehaviorContext.h"

using namespace AI;

namespace {
struct Timer {
    virtual void Reset(float);
    virtual float Elapsed();
    char unknown04[0xc];
};
typedef __vec2x32float__ Pair;
struct Vector { Pair xy, zw; } __attribute__((aligned(16)));
struct Alarm {
    void* type;
    char unknown04[0x3c];
    Vector position;
    int state;
    float delayMin, delayMax, delay, tolerance, interval;
    Timer wait, cooldown;
};
struct Filter {
    int type;
    char unknown04[0x3c];
} __attribute__((aligned(16)));
struct Query {
    char data[0x50];
} __attribute__((aligned(16)));
struct Iterator { unsigned long long cursor; };
struct ActionArgs {
    unsigned animation, event;
    float limit;
    bool enabled;
    float speed;
    bool wait;
};
struct Treasure {
    virtual void GetFactory() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Shutdown() = 0;
    virtual bool CanRun(Context*) = 0;
    char unknown04[0x34];
    Handle target;
    int state;
    float speed, distance;
};
struct Task;
struct Brain;
struct Controller;
struct MeshRecovery {
    void* type;
    char unknown04[0x3c];
    Timer timer;
    bool found;
    char unknown51[3];
    float location[3];
};
}

extern "C" {
extern char alarmType[], timerType[];
extern const float threshold;
extern const float constants[];
void InitTaskGroup(void*);
void InitTimer(Timer*);
void InitFilter(Filter*);
void FindStimulus(Query*, void*, Filter*);
unsigned long long EndStimulus(void*);
bool Different(Query*, Iterator*);
void* NiNewObject(unsigned, const unsigned&);
Task* InitAction(void*, const ActionArgs&);
void StartTask(void*, Context*, Task*, bool);
Handle FindTreasure(Treasure*, Context*);
Brain* FindBrain(EntityView*);
Timer* GetOffMeshTimer(Brain*);
Controller* FindController(EntityView*);
void SetSpeed(Controller*, float);
void* GetMesh(Brain*);
bool FindLocation(EntityView*, void*, void*, float&);

#ifdef RANGE_InitAlarm
Alarm* InitAlarm(Alarm* self) {
    InitTaskGroup(self);
    self->type = alarmType;
    self->state = 0;
    self->delayMin = constants[0];
    self->delayMax = constants[0];
    self->tolerance = constants[0];
    InitTimer(&self->wait);
    *reinterpret_cast<void**>(&self->wait) = timerType;
    InitTimer(&self->cooldown);
    *reinterpret_cast<void**>(&self->cooldown) = timerType;
    return self;
}
#endif

#ifdef RANGE_CanRespond
bool CanRespond(Alarm* self, Context* context) {
    if (ResolveEntity(context->brain->target)) return false;
    if (self->cooldown.Elapsed() < self->interval) return false;
    void* stimuli = context->brain->stimuli;
    Query query;
    Filter filter;
    InitFilter(&filter);
    filter.type = 2;
    FindStimulus(&query, stimuli, &filter);
    Iterator end = {EndStimulus(stimuli)};
    return Different(&query, &end);
}
#endif

#ifdef RANGE_UpdateTreasure
int UpdateTreasure(Treasure* self, Context* context) {
    const float* values = constants;
    switch (self->state) {
    case 1: {
        ActionArgs args;
        unsigned event = 193;
        args.enabled = false;
        args.speed = values[16];
        args.event = event;
        args.animation = 136;
        args.wait = true;
        args.limit = values[20];
        unsigned tag = 0;
        void* memory = NiNewObject(0x48, tag);
        Task* task = static_cast<Task*>(memory);
        if (memory) task = InitAction(memory, args);
        StartTask(self, context, task, true);
        self->state = 2;
        break;
    }
    case 3:
        return 2;
    }
    return 1;
}
#endif

#ifdef RANGE_OffMesh
bool OffMesh(MeshRecovery*, Context* context) {
    Brain* brain = FindBrain(context->brain->actor);
    if (brain && GetOffMeshTimer(brain)->Elapsed() > threshold) return true;
    return false;
}
#endif

#ifdef RANGE_StopRecovery
void StopRecovery(MeshRecovery*, Context* context) {
    Controller* controller = FindController(context->brain->actor);
    if (controller) SetSpeed(controller, constants[0]);
}
#endif

#ifdef RANGE_FindRecoveryLocation
void FindRecoveryLocation(MeshRecovery* self, EntityView* entity) {
    float distance = constants[0];
    Brain* brain = FindBrain(entity);
    if (!brain) {
        self->found = false;
        return;
    }
    self->found = FindLocation(entity, GetMesh(brain), self->location, distance);
    self->timer.Reset(constants[0]);
}
#endif

struct Hint;
extern char recoveryType[];
Hint* GetHint(EntityView*);
bool HintAvailable(Hint*);
bool IsOpponent(EntityView*, EntityView*);
bool IsBlocked(EntityView*, EntityView*);

#ifdef RANGE_InitRecovery
MeshRecovery* InitRecovery(MeshRecovery* self) {
    InitTaskGroup(self);
    self->type = recoveryType;
    InitTimer(&self->timer);
    *reinterpret_cast<void**>(&self->timer) = timerType;
    self->found = false;
    self->location[0] = constants[0];
    self->location[1] = constants[0];
    self->location[2] = constants[0];
    return self;
}
#endif

#ifdef RANGE_CanSeekTreasure
bool CanSeekTreasure(Treasure* self, Context* context) {
    Handle player = world->player;
    EntityView* entity = ResolveEntity(player);
    bool available = false;
    EntityView* target = ResolveEntity(self->target);
    if (target) {
        Hint* hint = GetHint(target);
        if (hint) available = HintAvailable(hint);
    }
    return !IsOpponent(context->brain->actor, entity) && available;
}
#endif

#ifdef RANGE_CheckTreasure
bool CheckTreasure(Treasure* self, Context* context) {
    bool blocked = true;
    FindTreasure(self, context);
    EntityView* target = ResolveEntity(self->target);
    if (target) blocked = IsBlocked(context->brain->actor, target);
    return self->CanRun(context) && !blocked;
}
#endif
}
