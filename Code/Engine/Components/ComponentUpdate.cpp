#include "Components/ComponentHeader.h"

// Shared views of the primary component dispatch table.
struct SteppingComponent : Unresolved<0x1F0, 0x200, NamedComponent> {
    virtual void Step() = 0;
};
struct ActiveComponent : Unresolved<0x204, 0x2F4, SteppingComponent> {
    virtual int SkipUpdate() = 0;
};

extern "C" {
float JPSGeneralEntity_GetDeltaTime(JPSGeneralEntity*);
float JPSGeneralEntity_GetTime(JPSGeneralEntity*);
extern const float zero;

#ifdef EmptyUpdate
void EmptyUpdate(ComponentHeader*) {}
#endif

#ifdef ForwardUpdate
void ForwardUpdate(SteppingComponent* self) {
    self->Step();
}
#endif

#ifdef RANGE_UpdateWeaponComponent
struct Weapon : ComponentHeader {
    char unknown2C[12];
    float refireTimer;
};

void UpdateWeaponComponent(Weapon* self) {
    if (self->refireTimer > zero)
        self->refireTimer -= JPSGeneralEntity_GetDeltaTime(self->owner);
}
#endif

#ifdef RANGE_UpdateExplodeComponent
struct Explosive : ComponentHeader {
    char unknown2C[8];
    float delay;
    unsigned char pending;
};
void DoExplosion(Explosive*);

void UpdateExplodeComponent(Explosive* self) {
    if (self->pending) {
        // Crossing zero during this frame defers the explosion until the next update.
        if (self->delay <= zero) {
            DoExplosion(self);
            self->pending = 0;
        } else {
            self->delay -= JPSGeneralEntity_GetDeltaTime(self->owner);
        }
    }
}
#endif

#ifdef RANGE_UpdateTurretComponent
struct Turret : ComponentHeader {
    char unknown2C[0x34];
    float readyAt, expiresAt;
    unsigned char ready;
};
extern const float inactive;

void UpdateTurretComponent(Turret* self) {
    float now = JPSGeneralEntity_GetTime(self->owner);
    if (self->readyAt > zero && self->readyAt < now)
        self->ready = 1;
    if (self->expiresAt > zero && self->expiresAt < now)
        self->expiresAt = inactive;
}
#endif

#ifdef RANGE_UpdateLogicTimerComponent
struct LogicTimer : ComponentProperties {
    float remaining;
};
extern PropertyDescriptor* timerProperties[];
void FireTimer(LogicTimer*);
void SetNewInterval(LogicTimer*);

void UpdateLogicTimerComponent(LogicTimer* self) {
    PropertyByte disabled = 0;
    const Name* timerDisabled = &timerProperties[0]->fields[0];
    if (PropertyByte(self->ReadBool(timerDisabled, &disabled, 0)) && !disabled) {
        self->remaining -= JPSGeneralEntity_GetDeltaTime(self->owner);
        if (self->remaining <= zero) {
            FireTimer(self);
            SetNewInterval(self);
        }
    }
}
#endif

#ifdef RANGE_UpdateTemplateSpawnerComponent
int GetNumToSpawn(ActiveComponent*);
void SpawnIndividualObject(ActiveComponent*, InterfaceStorage*);

void UpdateTemplateSpawnerComponent(ActiveComponent* self, InterfaceStorage* parent) {
    if (self->SkipUpdate())
        return;
    int count = GetNumToSpawn(self);
    if (count > 0) {
        for (int i = 0; i < count; ++i) {
            SpawnIndividualObject(self, parent);
            if (self->SkipUpdate())
                break;
        }
    }
}
#endif

#ifdef RANGE_UpdateOutlinableHealthComponent
void StepHealth(ActiveComponent*);
void UpdateOutlinableHealthComponent(ActiveComponent* self) {
    if (!self->SkipUpdate())
        StepHealth(self);
}
#endif

#ifdef RANGE_UpdatePhysicsPhantomComponent
struct PhysicsPhantom : ComponentHeader {
    char unknown2C[0x28];
    unsigned char enabled;
};
void StepPhantom(PhysicsPhantom*);
void UpdatePhysicsPhantomComponent(PhysicsPhantom* self) {
    if (!self->enabled)
        return;
    StepPhantom(self);
}
#endif

#ifdef RANGE_UpdateJPSTransformationComponent
struct Transformation : ComponentHeader {
    char unknown2C[0xF8];
    unsigned char dirty, initialized;
};
void** GetTarget(Transformation*);
void UpdateFirstTransform(Transformation*, int);
void UpdateSecondTransform(Transformation*, int);

void UpdateJPSTransformationComponent(Transformation* self) {
    if (*GetTarget(self)) {
        UpdateFirstTransform(self, !self->initialized);
        UpdateSecondTransform(self, !self->initialized);
        self->initialized = 1;
        self->dirty = 0;
    }
}
#endif

#ifdef RANGE_UpdateJPSSceneGraphComponent
struct SceneObject;
struct SceneController {
    char unknown00[0x58];
    unsigned char active;
};
struct SceneGraph : Unresolved<0x2F8, 0x344, ActiveComponent> {
    virtual int AdvanceTime() = 0;
    char unknown04[0x18];
    JPSGeneralEntity* owner;
    char unknown20[0x10];
    unsigned char flags;
    char unknown31[0x23];
    unsigned char state, previousState;
    char unknown56[6];
    SceneController* controller;
    float elapsed;
    char unknown64[4];
    unsigned char suspended;
};
SceneObject** GetSceneObject(SceneGraph*);
int IsActive(SceneController*);
void UpdateSceneObject(SceneGraph*, float);
void SetSceneFlag(SceneObject*, int);

void UpdateJPSSceneGraphComponent(SceneGraph* self, InterfaceStorage*, float time) {
    SceneObject* object = *GetSceneObject(self);
    if (object)
        self->previousState = self->state;
    if (self->AdvanceTime())
        self->elapsed += JPSGeneralEntity_GetDeltaTime(self->owner);
    SceneController* controller = self->controller;
    if (controller && !(IsActive(controller) ? 1 : controller->active))
        return;
    if (object && !self->suspended)
        UpdateSceneObject(self, time);
    if (self->flags & 8)
        SetSceneFlag(object, (self->flags >> 4) & 1);
}
#endif

#ifdef UpdateConstraintBase
void UpdateConstraintBase(ComponentHeader*);
#ifdef RANGE_UpdatePhysicsConstraintBallAndSocketComponent
void UpdatePhysicsConstraintBallAndSocketComponent(ComponentHeader* self) {
    UpdateConstraintBase(self);
}
#endif
#ifdef RANGE_UpdatePhysicsConstraintHingedComponent
void UpdatePhysicsConstraintHingedComponent(ComponentHeader* self) {
    UpdateConstraintBase(self);
}
#endif
#endif

#ifdef UpdateStimulus
void UpdateStimulus(ComponentHeader*);
void UpdatePhysicsStimulusComponent(ComponentHeader* self) {
    UpdateStimulus(self);
}
#endif

#ifdef UpdateDamageTrigger
void UpdateDamageTrigger(ComponentHeader*);
void UpdateTriggerDamageComponent(ComponentHeader* self) {
    UpdateDamageTrigger(self);
}
#endif
}
