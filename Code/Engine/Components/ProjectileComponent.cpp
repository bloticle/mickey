#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptArgs.h"

typedef __vec2x32float__ Pair;
struct ProjectileVector { Pair xy, zw; } __attribute__((aligned(16)));

struct Body {
    char unknown[0x2A];
    unsigned char mode;
    void SetMode(unsigned value) { mode = value; }
};
struct PhysicsBase : Unresolved<0x100, 0x1E0, ComponentBase> {};
struct PhysicsInterface : Unresolved<0x1E0, 0x2A0, PhysicsBase> {};
struct ProjectilePhysics : Unresolved<0x2A0, 0x368, PhysicsInterface> {
    virtual Body* GetBody(unsigned) = 0;
};

struct Projectile : ComponentProperties {
    char unknown2C[0x18];
    ProjectilePhysics* physics;
    char unknown48[0x20];
    Handle source;
    int mode;
    char unknown70[0x39];
    bool pending;
    bool hasTarget;
    char unknownAB[5];
    Handle target;
    char unknownB4[0xC];
    ProjectileVector end, direction, start;
    float duration;
    char unknownF4[0x4C];
    void (*onFinish)(JPSGeneralEntity*);
    float stimulusScale;
};

struct ProjectileProperties {
    PropertyDescriptor* stimulusTypes;
    PropertyDescriptor* stimulusAmounts;
    PropertyDescriptor* stimulusRadii;
    PropertyDescriptor* stimulusHeights;
    PropertyDescriptor* impactTypes;
};

extern "C" {
extern ProjectileProperties properties;
extern const float zero;
void RemoveEntity(World*, EntityView**);
void InitProjectile(Projectile*, int);
struct SecondaryMotion : ComponentProperties {};
SecondaryMotion* GetSecondaryComponent(EntityView*);
void ApplyMotionValue(SecondaryMotion*, const float&);

#ifdef RANGE_ProjectileFinish
void ProjectileFinish(Projectile* self) {
    JPSGeneralEntity* entity = self->owner;
    if (self->onFinish) {
        self->onFinish(entity);
    } else {
        EntityView* owner = entity;
        if (owner)
            owner->AddReference();
        RemoveEntity(world, &owner);
        if (owner)
            owner->RemoveReference();
    }
}
#endif

#ifdef RANGE_ProjectileStimulus
float ProjectileStimulus(Projectile* self, unsigned index) {
    float amount = zero;
    self->ReadFloat(&properties.stimulusAmounts->fields[0], &amount, index);
    return amount * self->stimulusScale;
}
#endif

#ifdef RANGE_ProjectileSetSource
void ProjectileSetSource(Projectile* self, const Handle& source, int mode) {
    InitProjectile(self, 9);
    self->source = source;
    self->mode = mode;
}
#endif

#ifdef RANGE_ProjectileSetPath
void ProjectileSetPath(Projectile* self, EntityView* entity, const ProjectileVector& start,
                       const ProjectileVector& end, const ProjectileVector& direction, float duration) {
    self->hasTarget = entity != 0;
    self->target = HandleFor(entity);
    self->direction = direction;
    self->start = start;
    self->end = end;
    self->duration = duration;
    self->pending = false;
}
#endif

#ifdef RANGE_ProjectileMotion
void ProjectileMotion(Projectile* self, float value) {
    SecondaryMotion* motion = GetSecondaryComponent(self->owner);
    if (motion)
        ApplyMotionValue(motion, value);
}
#endif

void SetHidden(EntityView*, bool);
void SetEntityActive(EntityView*, bool);

#ifdef RANGE_ProjectileDeactivate
void ProjectileDeactivate(Projectile* self) {
    JPSGeneralEntity* owner = self->owner;
    SetHidden(owner, true);
    SetEntityActive(owner, false);
}
#endif

#ifdef RANGE_ProjectileLaunch
struct BodyState { char unknown[8]; bool active; };
struct Emitters;
struct MotionProperties {
    PropertyDescriptor* unknown[2];
    PropertyDescriptor* scale;
};
extern MotionProperties motionProperties;
void ConfigurePhysics(ProjectilePhysics*, int, int);
void SetVelocity(Projectile*, const ProjectileVector&);
BodyState* GetBodyState(Body*);
Emitters* GetEmitters(EntityView*);
void SetEmitterScale(Emitters*, float);
void ProjectileLaunch(Projectile* self, const ProjectileVector& velocity, bool dynamic) {
    if (dynamic)
        ConfigurePhysics(self->physics, 0, 1);
    else
        self->physics->GetBody(0)->SetMode(6);
    SetVelocity(self, velocity);
    BodyState* state = GetBodyState(self->physics->GetBody(0));
    if (state)
        state->active = true;
    SecondaryMotion* motion = GetSecondaryComponent(self->owner);
    if (motion) {
        Emitters* emitters = GetEmitters(self->owner);
        if (emitters) {
            float scale;
            motion->ReadFloat(&motionProperties.scale->fields[0], &scale, 0);
            SetEmitterScale(emitters, scale);
        }
    }
}
#endif

#ifdef RANGE_ProjectileSyncArrays
void ProjectileSyncArrays(Projectile* self) {
    unsigned count = 0;
    self->GetElementCount(&properties.stimulusTypes->fields[0], &count);

    unsigned amounts = 0;
    self->GetElementCount(&properties.stimulusAmounts->fields[0], &amounts);
    if (amounts > count) {
        PropertyByte changed = 0;
        self->SetElementCount(&properties.stimulusAmounts->fields[0], count, &changed);
    } else if (amounts < count) {
        float last = zero;
        if (amounts)
            self->ReadFloat(&properties.stimulusAmounts->fields[0], &last, amounts - 1);
        for (unsigned i = amounts; i < count; ++i)
            self->WriteFloat(&properties.stimulusAmounts->fields[0], last, i);
    }

    unsigned radii = 0;
    self->GetElementCount(&properties.stimulusRadii->fields[0], &radii);
    if (radii > count) {
        PropertyByte changed = 0;
        self->SetElementCount(&properties.stimulusRadii->fields[0], count, &changed);
    } else if (radii < count) {
        float last = zero;
        if (radii)
            self->ReadFloat(&properties.stimulusRadii->fields[0], &last, radii - 1);
        for (unsigned i = radii; i < count; ++i)
            self->WriteFloat(&properties.stimulusRadii->fields[0], last, i);
    }

    // Retail starts the impact fill loop at the original amount count.
    unsigned impacts = 0;
    self->GetElementCount(&properties.impactTypes->fields[0], &impacts);
    if (impacts > count) {
        PropertyByte changed = 0;
        self->SetElementCount(&properties.impactTypes->fields[0], count, &changed);
    } else if (impacts < count) {
        int last = 0;
        if (impacts)
            self->ReadInt(&properties.impactTypes->fields[0], &last, impacts - 1);
        for (unsigned i = amounts; i < count; ++i)
            self->WriteInt(&properties.impactTypes->fields[0], last, i);
    }
}
#endif
}
