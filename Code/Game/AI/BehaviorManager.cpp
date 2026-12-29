#include "Entities/EntityLookup.h"
#include "Name.h"

namespace {
struct RefCounted { virtual void AddRef() = 0; int refs; };
struct Actor : RefCounted, EntityView {};
struct BrainOwner {
    char unknown00[0x28];
    Actor* actor;
    char unknown2c[0x2c];
    bool reevaluate;
};
struct Context { BrainOwner* brain; };
struct Tick { Context context; float delta; };
struct Event;
struct Notification { BrainOwner* brain; Event* event; };
struct Events { char storage[0x20]; };
struct Task {
    virtual void Destroy(int) = 0;
    virtual void Enter(Context*) = 0;
    virtual void Exit(Context*) = 0;
    virtual int Update(Tick*) = 0;
    virtual ReturnedName GetName() = 0;
    virtual void Notify(Notification*) = 0;
    unsigned status;
    Events events;
};
struct Behavior;
typedef Behavior* (*Factory)();
struct Behavior {
    virtual Factory GetFactory() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Shutdown(Context*) = 0;
    virtual bool CanRun(Context*) = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual ReturnedName GetName() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Configure(void*) = 0;
    virtual void Destroy(int) = 0;
    virtual int Requirement(BrainOwner*) = 0;
    virtual void UpdateBackground(Tick*) = 0;
    virtual void Unknown4C() = 0;
    virtual void Exit(Context*) = 0;
    virtual int Update(Tick*) = 0;
    virtual void OnTaskFinished(Tick*) = 0;
    virtual bool OnEvent(Notification*) = 0;
    virtual bool OnAnyEvent(Notification*) = 0;
    Task* current;
    unsigned lastStatus;
    int phase;
    float delay;
    bool background;
    char unknown15[3];
    Events events;
};
struct BehaviorList {
    Behavior** items;
    unsigned short count, capacity;
    Behavior* Get(unsigned short i) const { return items[i]; }
};
struct Manager {
    float delay;
    BehaviorList behaviors;
    Behavior* active;
    bool updating, unknown11, clearing;
};
struct Registration { Registration* next; const char* name; Factory factory; };
struct Registry { unsigned unknown00, count; Registration** buckets; };
struct Completion {
    unsigned short type;
    unsigned actor, sender;
    void* dispatchTable;
    Name name;
};
struct EntityDirectory;
}

extern "C" {
extern const float zero;
extern Registry* registry;
extern char behaviorType[], completionType[];
extern const char emptyText[];
int strcmp(const char*, const char*);
const char* Intern(const char*);
void DestroyName(Name*, int);
void AssignInternedName(Name*, const Name&);
void ReleaseEvents(Events*, int);
void NiDeleteObject(void*, unsigned);
int GetTaskStatus(Task*);
bool AcceptEvent(Events*, Actor*, Event*);
void NotifyTask(Task*, Notification*);
int UpdateBehavior(Behavior*, Tick*);
void Reevaluate(Manager*, BrainOwner*);
Factory FindFactory(Registry*, const Name&);
void Insert(BehaviorList*, unsigned short, Behavior* const&);
Actor* GetActor(const Context*);
BrainOwner* GetOwner(const Context*);
void InitContext(Context*, BrainOwner*);
const Handle& InitHandle(Handle*, unsigned);
World* GetWorld();
void ActorHandle(Handle*, World*, EntityView*);
Completion* InitCompletion(Completion*, const Handle&, const Handle&);
EntityDirectory* GetDirectory();
void SendEvent(EntityDirectory*, Completion*, int);
void DestroyCompletion(Completion*, int);

#ifdef RANGE_NotifyTask
void NotifyTask(Task* self, Notification* notification) {
    if (AcceptEvent(&self->events, notification->brain->actor, notification->event))
        self->Notify(notification);
}
#endif

#ifdef RANGE_DestroyBehavior
Behavior* DestroyBehavior(Behavior* self, int destroy) {
    if (self) {
        *reinterpret_cast<void**>(self) = behaviorType;
        if (self->current) {
            if (self->current) self->current->Destroy(1);
            self->current = 0;
        }
        ReleaseEvents(&self->events, -1);
        if (destroy > 0) NiDeleteObject(self, sizeof(Behavior));
    }
    return self;
}
#endif

inline void ExitTask(Behavior* self, BrainOwner* brain) {
    Context context = {brain};
    self->current->Exit(&context);
    if (self->current) self->current->Destroy(1);
    self->current = 0;
}

inline void EnterTask(Task* task, BrainOwner* brain) {
    Context start = {brain};
    task->Enter(&start);
}

#ifdef RANGE_StartTask
void StartTask(Behavior* self, Context* context, Task* task, bool wait) {
    if (self->current) {
        self->lastStatus = GetTaskStatus(self->current);
        ExitTask(self, context->brain);
    }
    self->current = task;
    EnterTask(task, context->brain);
    if (wait) self->phase = 1;
}
#endif

#ifdef RANGE_UpdateBehavior
int UpdateBehavior(Behavior* self, Tick* tick) {
    int done = 1;
    if (self->current) {
        float delta = tick->delta;
        Tick update = {tick->context.brain, delta};
        done = self->current->Update(&update);
        if (done == 1) {
            self->lastStatus = GetTaskStatus(self->current);
            self->OnTaskFinished(tick);
            ExitTask(self, tick->context.brain);
        }
    }
    switch (self->phase) {
    case 1:
        if (done == 1)
            self->phase = 0;
        else
            return 1;
    case 0:
        if (self->delay <= zero)
            return self->Update(tick);
        self->delay -= tick->delta;
        return 1;
    }
    return 2;
}
#endif

#ifdef RANGE_InitManager
Manager* InitManager(Manager* self) {
    self->delay = zero;
    self->behaviors.items = 0;
    self->behaviors.count = 0;
    self->behaviors.capacity = 0;
    self->active = 0;
    self->updating = false;
    self->unknown11 = false;
    self->clearing = false;
    return self;
}
#endif

#ifdef RANGE_NotifyBehaviors
void NotifyBehaviors(Manager* self, BrainOwner* brain, Event* event) {
    Notification message = {brain, event};
    bool changed = false;
    Behavior* active = self->active;
    if (active) {
        if (active->current) {
            Notification copy = {brain, event};
            NotifyTask(active->current, &copy);
        }
        changed = AcceptEvent(&active->events, message.brain->actor, message.event)
            ? active->OnEvent(&message) : false;
    }
    for (int i = 0; i < self->behaviors.count; ++i) {
        Behavior* behavior = self->behaviors.Get(i);
        bool handled = AcceptEvent(&behavior->events, message.brain->actor, message.event)
            ? behavior->OnAnyEvent(&message) : false;
        changed = changed || handled;
    }
    if (changed) Reevaluate(self, brain);
}
#endif

#ifdef RANGE_AddBehavior
void AddBehavior(Manager* self, BrainOwner* brain, const Name& name, bool first, bool second) {
    Behavior* behavior = 0;
    Factory factory = FindFactory(registry, name);
    if (factory) behavior = factory();
    if (behavior) {
        if (behavior->Requirement(brain)) {
            if (!second) {
                if (behavior) behavior->Destroy(1);
                return;
            }
            if (!first) {
                if (behavior) behavior->Destroy(1);
                return;
            }
        }
        Insert(&self->behaviors, self->behaviors.count, behavior);
    }
}
#endif

#ifdef RANGE_ConfigureBehaviors
void ConfigureBehaviors(Manager* self, void* config) {
    for (int i = 0; i < self->behaviors.count; ++i)
        self->behaviors.Get(i)->Configure(config);
}
#endif

#ifdef RANGE_InitCompletion
Completion* InitCompletion(Completion* self, const Handle& actor, const Handle& sender) {
    self->type = 130;
    self->actor = actor.id;
    self->sender = sender.id;
    self->dispatchTable = completionType;
    self->name.text = Intern(emptyText);
    return self;
}
#endif

inline void FinishBehavior(Manager* self, Context* context) {
    Behavior* active = self->active;
    self->active = 0;
    if (active->current) {
        Context exit;
        InitContext(&exit, GetOwner(context));
        active->current->Exit(&exit);
        if (active->current) active->current->Destroy(1);
        active->current = 0;
    }
    active->Exit(context);
    EntityView* actor = GetActor(context);
    Handle handle(Handle::ForWrite);
    Handle sender(Handle::ForWrite);
    const Handle& source = InitHandle(&sender, 0);
    ActorHandle(&handle, GetWorld(), actor);
    Completion event;
    InitCompletion(&event, handle, source);
    ReturnedName name = active->GetName();
    AssignInternedName(&event.name, name);
    DestroyName(&name, -1);
    SendEvent(GetDirectory(), &event, 0);
    DestroyCompletion(&event, -1);
}

#ifdef RANGE_ClearManager
void ClearManager(Manager* self, BrainOwner* brain) {
    self->clearing = true;
    Context context = {brain};
    if (self->active) FinishBehavior(self, &context);
    for (int i = 0; i < self->behaviors.count; ++i) {
        Context shutdown = {brain};
        self->behaviors.Get(i)->Shutdown(&shutdown);
        if (self->behaviors.Get(i)) self->behaviors.Get(i)->Destroy(1);
    }
    self->behaviors.count = 0;
    self->clearing = false;
}
#endif

struct Listener {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void OnBegin(Context*) = 0;
    virtual void OnEnd(Context*) = 0;
};
struct Listeners { void* type; char list[1]; };
struct Iterator { unsigned long long cursor; };
unsigned long long Begin(void*);
unsigned long long End(void*);
Listener** Current(Iterator*);
void Advance(Iterator*);
int Different(Iterator*, Iterator*);

inline Iterator First(void* list) {
    Iterator it = {Begin(list)};
    return it;
}
inline Iterator Limit(void* list) {
    Iterator it = {End(list)};
    return it;
}

#ifdef RANGE_NotifyBegin
void NotifyBegin(Listeners* self, BrainOwner* owner) {
    Iterator it = First(self->list);
    Iterator end = Limit(self->list);
    while (Different(&it, &end)) {
        Context context = {owner};
        (*Current(&it))->OnBegin(&context);
        Advance(&it);
    }
}
#endif

#ifdef RANGE_NotifyEnd
void NotifyEnd(Listeners* self, BrainOwner* owner) {
    Iterator it = First(self->list);
    Iterator end = Limit(self->list);
    while (Different(&it, &end)) {
        Context context = {owner};
        (*Current(&it))->OnEnd(&context);
        Advance(&it);
    }
}
#endif

struct Output;
void AppendName(Output*, const Name&);
void AppendText(Output*, const char*);

#ifdef RANGE_DescribeBehavior
void DescribeBehavior(Behavior* self, Output* output) {
    ReturnedName behavior = self->GetName();
    AppendName(output, behavior);
    ReleaseName(&behavior);
    if (self->current) {
        AppendText(output, " ACTION: ");
        ReturnedName task = self->current->GetName();
        AppendName(output, task);
        ReleaseName(&task);
    }
}
#endif
}
