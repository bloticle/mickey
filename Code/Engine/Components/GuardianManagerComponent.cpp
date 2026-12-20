// Partial source. Unmatched methods are isolated at the end of this file.
#if !(defined(DRAFT_GuardianTarget))
#include "GuardianManagerComponent.h"

#ifdef RANGE_GuardianHintPriority
#pragma fp_contract on
#pragma use_lmw_stmw off
extern "C" {
extern World* world;
extern const float minPriority, zero;
extern Property* hintProperties[];
void BeginHints(Iterator*);
Hint* NextHint(Iterator*);
int IsValidHint(GuardianManager*,Entity*);
float Distance(Entity*,Entity*);
void Retain(const Name&);
void Release(Name&);
EntityHandle MakeHandle(World*, Entity*);
}
inline EntityHandle ToHandle(World* manager, Entity* target) {
    if (!target) return EntityHandle();
    return MakeHandle(manager,target);
}
extern "C" EntityHandle GetHighestPriorityHint(GuardianManager* self) {
    float best = minPriority;
    Entity* selected = 0;
    Iterator it;
    BeginHints(&it);
    Hint* hint = NextHint(&it);
    Entity* owner = self->owner;
    const Name& source = hintProperties[4]->name;
    Retain(source);
    Name property = source;
    while (hint) {
        Entity* target = hint->owner;
        if (IsValidHint(self,target)) {
            float distance = Distance(owner,target);
            float priority = zero;
            hint->properties.GetFloat(property,priority,0);
            priority -= distance * self->traits->dropoff;
            if (priority > best && !hint->properties.IsDisabled()) {
                best = priority;
                selected = target;
            }
        }
        hint = NextHint(&it);
    }
    EntityHandle result = ToHandle(world,selected);
    Release(property);
    return result;
}
#endif

extern "C" {
extern World* world;
Entity* Resolve(World*, const EntityHandle&);
Hint* GetHint(Entity*);
int Unleash(GuardianManager*, const EntityHandle&, const EntityHandle&, int);
__declspec(noinline) int GetIndexOfFirstIdleGuardian(GuardianManager*);

// Each block corresponds to a separate range in the retail module.

#ifdef RANGE_GuardianManagerComponent
void GetPosition(Entity*, Position&);
EntityHandle GetNearestEnemyAI(GuardianManager*, const Position&);

void GuardianManager_UnleashGuardians(GuardianManager* self) {
    __declspec(align(16)) Position origin;
    GetPosition(self->owner, origin);
    for (int i = 0; i < self->count; ++i) {
        EntityHandle target = GetNearestEnemyAI(self, origin);
        Unleash(self, self->guardians[(unsigned short)i], target, 1);
    }
}

void GuardianManager_UnleashOneGuardian(GuardianManager* self) {
    int index = GetIndexOfFirstIdleGuardian(self);
    if (index != -1) {
        __declspec(align(16)) Position origin;
        GetPosition(self->owner, origin);
        EntityHandle target = GetNearestEnemyAI(self, origin);
        Unleash(self, self->guardians[(unsigned short)index], target, 1);
    }
}
#endif

#ifdef RANGE_GuardianManagerHint
int Hint_GetType(Hint*);
EntityHandle Hint_GetGuardian(Hint*);

int GuardianManager_IsValidHint(GuardianManager* self, Entity* entity) {
    if (!entity) return 0;
    Hint* hint = GetHint(entity);
    int type = Hint_GetType(hint);
    if (self->type != type && type != 50) return 0;
    EntityHandle guardian = Hint_GetGuardian(hint);
    World* manager = world;
    if (!guardian.id ? 0 : Resolve(manager, guardian)) return 0;
    return 1;
}
#endif

#ifdef RANGE_GuardianManagerRemove
void RemoveGuardian(GuardianManager*, EntityHandle, int);
void GuardianManager_RemoveGuardians(GuardianManager* self, int count) {
    for (int i = 0; i < count; ++i)
        RemoveGuardian(self,self->guardians[0],1);
}
#endif

#ifdef RANGE_GuardianManagerVisibility
extern const char guardianStrings[];
void PlayGuardianAudio(const char*, Entity*, int, int);
void SetHidden(Entity*, int);

void GuardianManager_SetGuardiansVisible(GuardianManager* self, int visible) {
    World* manager = world;
    EntityHandle player = manager->player;
    Entity* owner = !player.id ? 0 : Resolve(manager,player);
    if (owner) {
        if (visible)
            PlayGuardianAudio(guardianStrings + 0x6F32,owner,0,0);
        else
            PlayGuardianAudio(guardianStrings + 0x6F43,owner,0,0);
    }
    int hidden = !visible;
    for (int i=0; i<self->count; ++i) {
        const EntityHandle& guardian = self->guardians[(unsigned short)i];
        World* current = world;
        SetHidden(!guardian.id ? 0 : Resolve(current,guardian), hidden);
    }
}
#endif

#ifdef RANGE_GuardianManagerPending
struct Event {
    unsigned short type;
    unsigned guardian;
    unsigned flags;
    const void* dispatch;
    unsigned char state;
};
extern const char eventBase[], guardianEvent[];
extern void* eventManager;
void Dispatch(void*, const Event&, int);
void Hint_Assign(Hint*, EntityHandle);

inline Entity* Lookup(const EntityHandle& h) {
    World* manager = world;
    return !h.id ? 0 : Resolve(manager,h);
}
void GuardianManager_ActivatePendingHint(GuardianManager* self) {
    if (Lookup(self->pendingGuardian) && Lookup(self->pendingHint) &&
        Unleash(self, self->pendingGuardian, self->pendingHint, 0)) {
        Hint* hint = GetHint(Lookup(self->pendingHint));
        Hint_Assign(hint,self->pendingGuardian);
        Event event;
        event.dispatch = eventBase;
        event.type = 0x801b;
        event.guardian = self->pendingGuardian.id;
        event.flags = 0;
        event.dispatch = guardianEvent;
        event.state = 0;
        Dispatch(eventManager,event,0);
        self->pendingHint.id = 0;
        self->pendingGuardian.id = 0;
    }
}
#endif

#ifdef RANGE_GuardianManagerIdle
GuardianController* GetGuardianController(Entity*);
int IsIdle(GuardianController*);

int GetIndexOfFirstIdleGuardian(GuardianManager* self) {
    for (int i = 0; i < self->count; ++i) {
        const EntityHandle& guardian = self->guardians[(unsigned short)i];
        World* manager = world;
        Entity* entity = !guardian.id ? 0 : Resolve(manager, guardian);
        GuardianController* controller = GetGuardianController(entity);
        if (controller && IsIdle(controller)) return i;
    }
    return -1;
}
#endif
}

#elif defined(DRAFT_GuardianTarget)

// Unmatched. Excluded from retail builds and progress totals.
// REL .text 0x8576C. The camera target gets the first opportunity.
#pragma abi_frame_align_16 off
#pragma use_lmw_stmw off
struct Entity { virtual void AddReference() = 0; };
struct RefObject { virtual void DeleteThis() = 0; unsigned refs; };
struct Owner : RefObject, Entity {};
struct EntityHandle {
    unsigned id;
    EntityHandle() : id(0) {}
    EntityHandle(const EntityHandle& h) : id(h.id) {}
};
struct Traits { char unknown[0x1c]; float seekRange; };
struct GuardianManager { char unknown[0xa4]; Traits* traits; };
struct CameraPass;
struct Camera { char unknown[0x7c]; CameraPass* pass; };
struct World;
struct Enemy { char unknown[0x28]; Owner* owner; };
struct Iterator { unsigned data[2]; };
typedef __vec2x32float__ Pair;
struct Position { Pair xy, zw; };
extern "C" {
extern World* world;
extern Camera* camera;
extern const float maximumDistanceSquared;
EntityHandle GetCameraTarget(CameraPass*, int);
Entity* Resolve(World*,const EntityHandle&);
EntityHandle MakeHandle(World*,Entity*);
int IsValidTarget(GuardianManager*,Entity*);
void BeginEnemies(Iterator*);
Enemy* NextEnemy(Iterator*);
void GetEnemyPosition(Entity*, Position&);
}
inline EntityHandle ToHandle(World* manager, Entity* target) {
    if (!target) return EntityHandle();
    return MakeHandle(manager,target);
}
inline float DistanceSquared(const Position& origin, const Position& position) {
    union Delta {
        Position vector;
        float component[4];
    };
    __declspec(align(16)) Delta delta;
    delta.vector.xy = origin.xy - position.xy;
    delta.vector.zw = origin.zw - position.zw;
    delta.vector.xy = delta.vector.xy * delta.vector.xy;
    float z = delta.component[2];
    return __fmadds(z, z, delta.component[0]) + delta.component[1];
}

extern "C" EntityHandle GetNearestEnemyAI(GuardianManager* self, const Position& origin) {
    EntityHandle preferred = GetCameraTarget(camera->pass,0);
    World* manager = world;
    Entity* selected = preferred.id ? Resolve(manager, preferred) : 0;
    if (IsValidTarget(self,selected)) return preferred;
    float limit = self->traits->seekRange * self->traits->seekRange;
    float best = maximumDistanceSquared;
    EntityHandle nearest;
    Iterator it;
    BeginEnemies(&it);
    for (Enemy* enemy = NextEnemy(&it); enemy; enemy = NextEnemy(&it)) {
        Entity* target = enemy->owner;
        if (!IsValidTarget(self,target)) continue;
        __declspec(align(16)) Position position;
        GetEnemyPosition(target,position);
        float distance = DistanceSquared(origin,position);
        if (distance < limit && distance < best) {
            nearest = ToHandle(world,target);
            best = distance;
        }
    }
    return nearest;
}

#endif
