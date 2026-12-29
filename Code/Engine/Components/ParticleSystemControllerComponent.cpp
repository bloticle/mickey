#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct RuntimeType {
    const char* name;
    const RuntimeType* base;
};
struct Object {
    virtual ~Object();
    virtual void DeleteThis();
    virtual const RuntimeType* GetType() const;

    bool IsKindOf(const RuntimeType* type) const {
        for (const RuntimeType* current = GetType(); current; current = current->base)
            if (current == type) return true;
        return false;
    }
};
inline Object* Cast(const RuntimeType* type, Object* object) {
    if (!object) return 0;
    return object->IsKindOf(type) ? object : 0;
}
struct Controller : Unresolved<0x14, 0x4C, Object> {
    virtual void Stop() = 0;
    char unknown04[0x2C];
    Controller* next;
    char unknown34[4];
    Name emitter;
};
struct ParticleSystem : Object {
    char unknown04[8];
    Controller* controllers;
    char unknown10[0x2C4];
    float maxSegmentLength;
};
struct KeyData {
    char unknown00[8];
    unsigned count;
};
struct Interpolator {
    char unknown00[0x10];
    KeyData* data;
};
struct ParticleProperties {
    PropertyDescriptor* startActive;
    PropertyDescriptor* unknown04[6];
    PropertyDescriptor* stopIndividually;
};
struct ParticleController : ComponentProperties {
    char unknown2C[4];
    PropertyArray<ParticleSystem*> systems;
    int pending;
    int removalFrames;
    char unknown40;
    bool removing;
    char unknown42[14];
    float restartMultiplier;
    float restartDelay;
    bool stopIndividually;
    int countdown;
};

inline Name CopyName(Controller* item) {
    Name* source = &item->emitter;
    RetainName(source);
    return *source;
}

extern "C" {
extern ParticleProperties properties;
extern const RuntimeType emitterType, controllerType, systemType;
ParticleController* GetEmitters(EntityView*);
Object* GetRenderNode(EntityView*);
void InitComponent(ParticleController*, EntityView*, void*, void*);
void StopAnimations(Object*);
void SetRemoveWhenDone(ParticleController*, bool);
void SetEmitterActive(ParticleController*, PropertyByte, int);
void ResetAllTimeControllers(ParticleController*);
void CalculateTimeUntilRestart(ParticleController*);
void VisitSystems(Object*, const float&, void (*)(ParticleSystem*, const float&));
Interpolator* GetActiveInterpolator(Controller*);
void ApplySpawnRate(Interpolator*, float);

#ifdef RANGE_EmitterInit
void PrepareEmitters(ParticleController* self, EntityView* owner, void* errors, void* assets) {
    InitComponent(self, owner, errors, assets);
    PropertyByte active = 1;
    self->ReadBool(&properties.startActive->fields[0], &active, 0);
    SetEmitterActive(self, active, 0);
    CalculateTimeUntilRestart(self);
}
#endif

#ifdef RANGE_EmitterActive
void SetEmitterActive(ParticleController* self, PropertyByte active, int pending) {
    Object* root = GetRenderNode(self->owner);
    if (root) {
        if (active) {
            ResetAllTimeControllers(self);
            self->pending = pending;
        } else StopAnimations(root);
    }
}
#endif

#ifdef RANGE_EmitterRemove
void SetRemoveWhenDone(ParticleController* self, bool remove) {
    if (self->removing) return;
    if (remove) {
        if (self->removalFrames > 0) return;
        self->removalFrames = 1;
        Object* root = GetRenderNode(self->owner);
        if (!root) return;
        if (self->stopIndividually) {
            self->countdown = 5;
            for (int i = 0; i < self->systems.count; ++i) {
                ParticleSystem* system = static_cast<ParticleSystem*>(Cast(&systemType, self->systems.data[(unsigned short)i]));
                if (system) {
                    for (Controller* controller = system->controllers; controller; controller = controller->next)
                        if (Cast(&controllerType, controller)) controller->Stop();
                } else StopAnimations(self->systems.data[(unsigned short)i]);
            }
        } else StopAnimations(root);
    } else self->removalFrames = 0;
}
#endif

#ifdef RANGE_EmitterMark
void NotifyMarkForRemoval(ParticleController* self) {
    SetRemoveWhenDone(self, true);
    self->removing = true;
}
#endif

#ifdef RANGE_EmitterRibbon
void SetSegmentLength(ParticleSystem* system, const float& value) {
    system->maxSegmentLength = value;
}
void SetRibbonMaxSegmentLenMultiplier(ParticleController* self, float value) {
    VisitSystems(GetRenderNode(self->owner), value, SetSegmentLength);
}
#endif

#ifdef RANGE_EmitterMultiplier
void SetRandomRestartMultiplier(ParticleController* self, float value) {
    self->restartMultiplier = value;
    CalculateTimeUntilRestart(self);
}
#endif

#ifdef RANGE_EmitterRate
void SetEmitterSpawnRate(EntityView* entity, ReturnedName name, float rate) {
    ParticleController* self = GetEmitters(entity);
    if (!self) return;
    for (int i = 0; i < self->systems.count; ++i) {
        ParticleSystem* system = self->systems.data[(unsigned short)i];
        if (!system) continue;
        for (Controller* item = system->controllers; item; item = item->next) {
            Controller* emitter = static_cast<Controller*>(Cast(&emitterType, item));
            if (!emitter) continue;
            Name current = CopyName(emitter);
            if (current.text != name.text) {
                ReleaseName(&current);
                continue;
            }
            Interpolator* interpolator = GetActiveInterpolator(emitter);
            if (interpolator && !(interpolator->data ? interpolator->data->count : 0))
                ApplySpawnRate(interpolator, rate);
            ReleaseName(&current);
        }
    }
}
#endif

struct OwnerBase : Unresolved<0x0C, 0x100, EntityBase> {};
struct OwnerMethods : Unresolved<0x100, 0x1F0, OwnerBase> {};
struct OwnerProperties : Unresolved<0x1F0, 0x2C4, OwnerMethods> {
    virtual PropertyByte ReadObject(const Name&, Object**, int) = 0;
};
extern Name rootName;
extern const RuntimeType rootType;
extern const float zero;
void* GetUpdateComponent(EntityView*);
void UpdateRoot(Object*, float, bool);
float JPSGeneralEntity_GetTime(JPSGeneralEntity*);
void ResetControllers(Object*);
void StartAnimations(Object*, float);

#ifdef RANGE_EmitterReset
void ResetAllTimeControllers(ParticleController* self) {
    SetRemoveWhenDone(self, false);
    Object* object = 0;
    OwnerProperties* owner = reinterpret_cast<OwnerProperties*>(self->owner);
    if (owner->ReadObject(rootName, &object, 0)) {
        Object* root = Cast(&rootType, object);
        if (root) {
            if (GetUpdateComponent(self->owner)) UpdateRoot(root, zero, true);
            float time = JPSGeneralEntity_GetTime(self->owner);
            ResetControllers(root);
            StartAnimations(root, time);
        }
    }
}
#endif

struct ParticleNode : Object {
    char unknown04[0xAC];
    Object** children;
    unsigned short capacity;
    unsigned short count;
};
extern const RuntimeType particlesType, nodeType;
void InsertSystem(PropertyArray<ParticleSystem*>*, unsigned, ParticleSystem* const&);

#ifdef RANGE_EmitterCollect
void RecursiveCollectParticleSystems(ParticleController* self, Object* object) {
    ParticleSystem* system = static_cast<ParticleSystem*>(Cast(&particlesType, object));
    if (system) {
        InsertSystem(&self->systems, self->systems.count, system);
        PropertyByte stop;
        self->ReadBool(&properties.stopIndividually->fields[0], &stop, 0);
        if (stop && !self->stopIndividually && Cast(&systemType, system))
            self->stopIndividually = true;
        else
            self->stopIndividually = false;
    } else {
        ParticleNode* node = static_cast<ParticleNode*>(Cast(&nodeType, object));
        if (node) {
            for (unsigned i = 0; i < node->count; ++i) {
                Object* child = node->count <= i ? 0 : node->children[i];
                if (child) RecursiveCollectParticleSystems(self, child);
            }
        }
    }
}
#endif
}
