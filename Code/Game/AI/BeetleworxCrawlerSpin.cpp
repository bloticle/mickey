// Retail name getter at .text+0x48490, dispatch table at .data+0x51DC.
// State and callback names describe observed behavior.
struct Event { unsigned short id; };
struct EntityBase { char unknown[8]; };
struct EntityView { char tag; };
struct Entity : EntityBase, EntityView {};
struct Handle { unsigned id; };
struct Actor {
    char unknown[0x28];
    Entity* owner;
    char unknown2C[0x28];
    Handle target;
};
struct EffectSettings { char unknown[12]; const char* effect; };
struct ChildList { Handle* handles; unsigned count; unsigned capacity; };
struct Context { Actor* actor; Event* event; };
struct SpinSettings { char unknown[0x1C]; float motionScale; };
struct Motion;
struct Name { const char* text; };
struct Requirements;

struct BeetleworxCrawlerSpin {
    virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
    virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
    virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
    virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
    virtual void slot70(); virtual void slot74();
    virtual int CheckContext(Context*, void*);
    char unknown04[0x68-4];
    SpinSettings* settings;
    EffectSettings* effects;
    char unknown70[0xB0-0x70];
    ChildList children;
    bool received6F;
    char unknownBD;
    bool started;
    char unknownBF[5];
    Handle effectOwner;
    bool deferred;
};

typedef BeetleworxCrawlerSpin Spin;
extern "C" {
#ifdef RANGE_CrawlerEvents
int CheckSpin(Spin*, Context*);
int BaseCheck(Spin*);
int BaseCanRun(Spin*, Context*, void*);
void ToggleSpin(Spin*, int);
extern const char behaviorStrings[];
const char* Intern(const char*);
void Release(Name*);
int FindRequirement(Requirements*, const Name&);
void AddRequirement(Requirements*, const Name&);

int CanSpin(Spin* self, Context* context) { return CheckSpin(self, context); }
int CheckBaseState(Spin* self) { return BaseCheck(self); }

int HandleSpinEvent(Spin* self, Context* context) {
    switch (context->event->id) {
    case 0x87: ToggleSpin(self, 1); break;
    case 0x88: ToggleSpin(self, 0); break;
    }
    return 0;
}

int CanRun(Spin* self, Context* context, void* argument) {
    return BaseCanRun(self, context, argument) == 0
        ? 0 : self->CheckContext(context, argument);
}

int HandleCompletion(Spin* self, Context* context) {
    if (context->event->id == 0x6F)
        self->received6F = true;
    return 0;
}

void GatherRequirements(Spin*, Requirements* list) {
    Name reach = {Intern(behaviorStrings + 0x4B6D)}; // ReachMostValuedTarget
    if (FindRequirement(list, reach) == -1)
        AddRequirement(list, reach);
    Release(&reach);
}
#endif

#ifdef RANGE_CrawlerPhases
extern const char enterAction[], exitAction[];
extern const float scaleFactor;
void PrepareOwner(EntityView*);
void BaseEnter(Spin*, Context*);
void BaseExit(Spin*, Context*);
void PlayAction(Spin*, const char*, Context*);
Motion* GetMotion(EntityView*);
void SetMotionScale(Motion*, float);
void FinishMotion(Motion*);
void SetEffect(Spin*, int);
void SetDeferred(Spin*, int);

void EnterSpin(Spin* self, Context* context) {
    PrepareOwner(context->actor->owner);
    BaseEnter(self, context);
    PlayAction(self, enterAction, context);
    self->started = true;
    if (Motion* motion = GetMotion(context->actor->owner)) {
        float scale = self->settings->motionScale;
        SetMotionScale(motion, scaleFactor * scale);
    }
}

void ExitSpin(Spin* self, Context* context) {
    if (Motion* motion = GetMotion(context->actor->owner))
        FinishMotion(motion);
    SetEffect(self, 0);
    BaseExit(self, context);
    PlayAction(self, exitAction, context);
    SetDeferred(self, 0);
}
#endif
}

// Unmatched continuation. Context and effect member names are provisional.
#ifdef DRAFT_CrawlerControl
struct World;
struct Collider;
struct ChildIterator { unsigned state[2]; };
struct EffectController;
struct EntityComponents {
    char unknown00[0x18];
    char** components;
    char unknown1C[12];
    char lookup[0x1C];
    unsigned char* indices;
};

extern "C" {
extern World* world;
extern unsigned char effectType;
EntityView* Resolve(World*, const Handle&);
Collider* GetCollider(EntityView*);
const unsigned char& IsActive(Collider*);
ChildIterator BeginChildren(ChildList*);
ChildIterator EndChildren(ChildList*);
const Handle& Current(ChildIterator*);
void Advance(ChildIterator*);
int Different(ChildIterator*, ChildIterator*);
void SetDeferred(Spin*, int);
void ToggleCollider(Collider*, int, const Handle*, int, int, int);
const char* Intern(const char*);
void Release(Name*);
void StartEffect(EntityView*, Name*, int);
void StopEffect(EntityView*, Name*, int);
void* GetLookup(void*);
unsigned char FindTypeIndex(void*, unsigned char);

inline EntityView* Lookup(const Handle& handle) {
    World* registry = world;
    return handle.id == 0 ? 0 : Resolve(registry, handle);
}

__declspec(noinline) Collider* ChildCollider(const Handle& handle) {
    return GetCollider(Lookup(handle));
}

int CheckSpin(Spin* self, Context* context) {
    Handle target = context->actor->target;
    EntityView* entity = Lookup(target);
    return entity == 0 ? 0 : self->CheckContext(context, entity);
}

int FirstChildActive(Spin* self) {
    Collider* first = ChildCollider(self->children.handles[0]);
    return first ? IsActive(first) : 0;
}

void ToggleSpin(Spin* self, int enabled) {
    if (enabled && !FirstChildActive(self)) {
        SetDeferred(self, 1);
        self->deferred = true;
        return;
    }

    ChildIterator it = BeginChildren(&self->children);
    ChildIterator end = EndChildren(&self->children);
    while (Different(&it, &end)) {
        Collider* collider = ChildCollider(Current(&it));
        if (collider) {
            // A deferred start still needs cancellation even if the collider
            // already reports the requested state.
            if ((self->deferred && !enabled) || enabled != IsActive(collider))
                ToggleCollider(collider, 0, &self->effectOwner, 0, 0, 0);
        }
        Advance(&it);
    }
    if (!enabled)
        self->deferred = false;
}

void UpdateEffect(Spin* self, int enabled) {
    if (enabled) {
        Name name = {Intern(self->effects->effect)};
        StartEffect(Lookup(self->effectOwner), &name, 0);
        Release(&name);
    } else {
        Name name = {Intern(self->effects->effect)};
        StopEffect(Lookup(self->effectOwner), &name, 1);
        Release(&name);
    }
}

EffectController* FindEffectController(EntityComponents* entity) {
    unsigned char type = effectType;
    unsigned char index = entity->indices
        ? entity->indices[type]
        : FindTypeIndex(GetLookup(entity->lookup), type);
    if (index == 0xFF)
        return 0;
    char* component = entity->components[index];
    return component ? reinterpret_cast<EffectController*>(component - 0x14) : 0;
}
}
#endif
