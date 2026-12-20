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
    char unknown70[0xA4-0x70];
    SpinSettings* contactSettings;
    char unknownA8[8];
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

// Context and effect member names remain provisional.
#if defined(DRAFT_CrawlerControl) || defined(RANGE_CrawlerTarget) || defined(RANGE_CrawlerHandle) || defined(RANGE_CrawlerEffects) || defined(RANGE_CrawlerDeferred) || defined(RANGE_CrawlerLookup)
struct World;
struct Collider;
#ifdef DRAFT_CrawlerControl
#include "EntityCollision.h"
#endif
struct ChildIterator { unsigned long long cursor; };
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
unsigned long long BeginChildren(ChildList*);
unsigned long long EndChildren(ChildList*);
inline ChildIterator First(ChildList* list) {
    ChildIterator it = {BeginChildren(list)};
    return it;
}
inline ChildIterator Limit(ChildList* list) {
    ChildIterator it = {EndChildren(list)};
    return it;
}
const Handle& Current(ChildIterator*);
void Advance(ChildIterator*);
int Different(ChildIterator*, ChildIterator*);
void SetDeferred(Spin*, int);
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

#ifdef RANGE_CrawlerHandle
__declspec(noinline) Collider* ChildCollider(const Handle* handle) {
    return GetCollider(Lookup(*handle));
}

#else
Collider* ChildCollider(const Handle*);
#endif

#ifdef RANGE_CrawlerTarget
int CheckSpin(Spin* self, Context* context) {
    Handle target = context->actor->target;
    EntityView* entity = Lookup(target);
    return entity == 0 ? 0 : self->CheckContext(context, entity);
}

#endif

#ifdef DRAFT_CrawlerControl
__declspec(noinline) int FirstChildActive(Spin* self) {
    const Handle* handle = self->children.handles;
    Collider* first = ChildCollider(handle);
    return first ? IsActive(first) : 0;
}


void ToggleSpin(Spin* self, int enabled) {
    if (enabled && !FirstChildActive(self)) {
        SetDeferred(self, 1);
        self->deferred = true;
        return;
    }

    ChildIterator it = First(&self->children);
    ChildIterator end = Limit(&self->children);
    while (Different(&it, &end)) {
        Collider* collider = ChildCollider(&Current(&it));
        if (collider) {
            // A deferred start still needs cancellation even if the collider
            // already reports the requested state.
            if ((self->deferred && !enabled) || enabled != IsActive(collider))
                collider->Toggle(0, &self->effectOwner, 0, 0, 0);
        }
        Advance(&it);
    }
    if (!enabled)
        self->deferred = false;
}

// 0x4B95C. The deferred path uses the owner's third basis vector and
// current position. Reacquire both for each child, as in the retail loop.
struct SpinVector { float x, y, z, w; } __attribute__((aligned(16)));
void GetHandlePosition(const Handle&, SpinVector&);
void GetBasisAxis(EntityView*, SpinVector&, unsigned);

void UpdateDeferredContacts(Spin* self) {
    if (!self->deferred)
        return;

    ChildIterator it = First(&self->children);
    ChildIterator end = Limit(&self->children);
    while (Different(&it, &end)) {
        Collider* collider = ChildCollider(&Current(&it));
        if (collider) {
            SpinVector position, forward;
            GetHandlePosition(self->effectOwner, position);
            GetBasisAxis(Lookup(self->effectOwner), forward, 2);
            collider->ApplyContact(1, position, forward,
                                   self->contactSettings->motionScale,
                                   self->effectOwner, 0);
        }
        Advance(&it);
    }
}

// 0x4BA84. The impact record uses parallel type and magnitude arrays.
// The child that originated the impact is excluded from distribution.
struct Impact {
    unsigned unknown00;
    Handle origin;
    Handle source;
    char unknown0C[0x20-0x0C];
    SpinVector direction;
    SpinVector position;
    char unknown40[0xC];
    int* types;
    unsigned short count;
    char unknown52[10];
    float* magnitudes;

    int Find(int type) const {
        for (unsigned short i = 0; i < count; ++i)
            if (types[i] == type)
                return i;
        return -1;
    }
};
extern const float zeroMagnitude;

void DistributeImpact(Spin* self, const Impact& impact) {
    ChildIterator it = First(&self->children);
    ChildIterator end = Limit(&self->children);
    while (Different(&it, &end)) {
        Handle child = Current(&it);
        if (child.id != impact.origin.id) {
            Collider* collider = ChildCollider(&child);
            if (collider) {
                int type = impact.Find(1) != -1;
                int index = impact.Find(type);
                float amount = index == -1 ? zeroMagnitude
                                          : impact.magnitudes[(unsigned short)index];
                collider->ApplyContact(type, impact.position, impact.direction,
                                       amount, impact.source, 0);
            }
        }
        Advance(&it);
    }
}

#endif

#ifdef RANGE_CrawlerEffects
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

#endif

#ifdef RANGE_CrawlerLookup
EffectController* FindEffectController(EntityComponents* entity) {
    unsigned char type = effectType;
    unsigned char index = entity->indices
        ? entity->indices[type]
        : FindTypeIndex(GetLookup(entity->lookup), type);
    if (index == 0xFF)
        return 0;
    char* component = entity->components[index];
    if (component)
        component -= 0x14;
    return reinterpret_cast<EffectController*>(component);
}
#endif

#ifdef RANGE_CrawlerDeferred
struct EffectIterator {
    unsigned long long cursor;
};
struct EffectList;
extern EffectList deferredEffects;
unsigned long long BeginEffects(EffectList*);
unsigned long long EndEffects(EffectList*);
Name* EffectName(EffectIterator*);
void AdvanceEffect(EffectIterator*);
int HasMoreEffects(EffectIterator*, EffectIterator*);

inline EffectIterator EffectBegin() {
    EffectIterator value = {BeginEffects(&deferredEffects)};
    return value;
}
inline EffectIterator EffectEnd() {
    EffectIterator value = {EndEffects(&deferredEffects)};
    return value;
}
void SetDeferred(Spin* self, int enabled) {
    EffectIterator it = EffectBegin();
    EffectIterator end = EffectEnd();
    while (HasMoreEffects(&it, &end)) {
        if (enabled) {
            EntityView* owner = Lookup(self->effectOwner);
            StartEffect(owner, EffectName(&it), 0);
        } else {
            EntityView* owner = Lookup(self->effectOwner);
            StopEffect(owner, EffectName(&it), 1);
        }
        AdvanceEffect(&it);
    }
}
#endif
}
#endif
