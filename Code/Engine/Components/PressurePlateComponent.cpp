#include "Entities/ActorView.h"
#include "Entities/EntityLookup.h"
#include "ReferenceCount.h"

struct ParentLink;
struct PhysicsBody;
struct TriggerListener;
struct TriggerComponent;
struct TriggerBase : ReferenceCounted {
    unsigned references;
};
struct Trigger : TriggerBase, EntityView {};
struct PressurePlate : PropertyWriter {
    virtual void UnknownState() = 0;
    virtual void SetDisabled(unsigned char) = 0;
    char unknown04[0x18];
    JPSGeneralEntity* owner;
    char unknown20[0xC];
    char unknown2C[0x24];
    float weight;
    char unknown54[4];
    Trigger* trigger;
    TriggerListener* listener;
    PhysicsBody* physics;
    ParentLink* transform;
};

struct ContactBody {
    char unknown00[0xE0];
    char motion[8];
    unsigned char kind;
};
struct ContactEntity : Unresolved<0x10, 0x9C, EntityView> {
    virtual int ReadFloat(const Name*, float*, unsigned) = 0;
};
struct PlateProperties {
    PropertyDescriptor* weightRequirement;
    PropertyDescriptor* descentRate;
    PropertyDescriptor* climbRate;
    PropertyDescriptor* playerOnly;
    PropertyDescriptor* startsDisabled;
};

extern "C" {
extern const float epsilon, zero;
extern PlateProperties plateProperties;
extern PropertyDescriptor* mass;
ParentLink* GetParentLink(EntityView*);
JPSGeneralEntity** GetTarget(ParentLink*);
PressurePlate* GetPlate(EntityView*);
ContactEntity* GetContactEntity(ContactBody*);
float GetMass(const void*);
PhysicsBody* GetPhysics(EntityView*);
void AddWeight(PressurePlate*, float);
void RemoveWeight(PressurePlate*, float);
void BaseRemove(PressurePlate*);
void RemoveTrigger(PressurePlate*);
TriggerComponent* GetTriggerComponent(EntityView*);
void DetachListener(TriggerComponent*, TriggerListener*);
void DeleteListener(TriggerListener*);
void RemoveEntity(World*, EntityView**);
void ConfigurePhysics(PhysicsBody*, int, int);
void PreparePhysics(PhysicsBody*);
void CreateTrigger(PressurePlate*);
void RegisterTrigger(World*, Trigger**, EntityView*);
const PropertyTriple& GetTranslate(ParentLink*);
void SetTranslate(ParentLink*, const PropertyTriple&);

#ifdef RANGE_PlateRemove
void RemovePlate(PressurePlate* self) {
    BaseRemove(self);
    RemoveTrigger(self);
    self->physics = 0;
    self->transform = 0;
}
#endif

#ifdef RANGE_PlateRemoveTrigger
inline void SetTrigger(PressurePlate* self, Trigger* trigger) {
    Trigger* old = self->trigger;
    if (old != trigger) {
        if (old && DecrementReference(old->references) == 0)
            old->DeleteThis();
        Trigger* target = trigger;
        self->trigger = target;
        if (target)
            IncrementReference(target->references);
    }
}
void RemoveTrigger(PressurePlate* self) {
    if (self->listener) {
        if (self->trigger) {
            TriggerComponent* component = GetTriggerComponent(self->trigger);
            if (component)
                DetachListener(component, self->listener);
        }
        DeleteListener(self->listener);
        self->listener = 0;
    }
    if (self->trigger) {
        EntityView* entity = self->trigger;
        if (entity)
            entity->AddReference();
        RemoveEntity(world, &entity);
        if (entity)
            entity->RemoveReference();
        SetTrigger(self, 0);
    }
}
#endif

#ifdef RANGE_PlateInitialize
void InitializePlate(PressurePlate* self) {
    PropertyByte disabled = 0;
    self->ReadBool(&plateProperties.startsDisabled->fields[0], &disabled, 0);
    self->SetDisabled(disabled);
    self->transform = GetParentLink(self->owner);
    self->physics = GetPhysics(self->owner);
    ConfigurePhysics(self->physics, 0, 0);
    PreparePhysics(self->physics);
    CreateTrigger(self);
    Trigger* trigger = self->trigger;
    if (trigger) {
        bool enabled = OSDisableInterrupts() != 0;
        ++trigger->references;
        OSRestoreInterrupts(enabled);
    }
    RegisterTrigger(world, &trigger, self->owner);
    if (trigger) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned remaining = --trigger->references;
        OSRestoreInterrupts(enabled);
        if (!remaining)
            trigger->DeleteThis();
    }
}
#endif

#ifdef RANGE_PlateMove
void MovePlate(PressurePlate* self, float delta) {
    const PropertyTriple& current = GetTranslate(self->transform);
    PropertyTriple next;
    next.x = current.x;
    next.y = current.y;
    next.z = current.z;
    next.y += delta;
    SetTranslate(self->transform, next);
}
#endif

#ifdef RANGE_PlateWeight
void AddWeight(PressurePlate* self, float amount) {
    self->weight += amount;
}

void RemoveWeight(PressurePlate* self, float amount) {
    self->weight -= amount;
    if ((float)__fabs(self->weight) <= epsilon)
        self->weight = zero;
}
#endif

#ifdef RANGE_PlateContacts
void PlateEnter(TriggerListener*, JPSGeneralEntity* trigger, ContactBody* body) {
    JPSGeneralEntity* parent;
    PressurePlate* plate;
    ContactEntity* entity;
    ParentLink* link = GetParentLink(trigger);
    if (!link)
        return;
    parent = *GetTarget(link);
    if (!parent)
        return;
    plate = GetPlate(parent);
    if (!plate)
        return;
    entity = GetContactEntity(body);
    if (entity == static_cast<EntityView*>(parent))
        return;
    float amount = GetMass(body->motion);
    if ((int)body->kind == 4 && GetPhysics(entity))
        entity->ReadFloat(&mass->fields[0], &amount, 0);
    AddWeight(plate, amount);
}

void PlateLeave(TriggerListener*, JPSGeneralEntity* trigger, ContactBody* body) {
    JPSGeneralEntity* parent;
    PressurePlate* plate;
    ContactEntity* entity;
    ParentLink* link = GetParentLink(trigger);
    if (!link)
        return;
    parent = *GetTarget(link);
    if (!parent)
        return;
    plate = GetPlate(parent);
    if (!plate)
        return;
    entity = GetContactEntity(body);
    if (entity == static_cast<EntityView*>(parent))
        return;
    float amount = GetMass(body->motion);
    if ((int)body->kind == 4 && GetPhysics(entity))
        entity->ReadFloat(&mass->fields[0], &amount, 0);
    RemoveWeight(plate, amount);
}

#endif

#ifdef RANGE_PlateRequirements
struct Requirements;
extern const Name rootName, triggerName;
int FindRequirement(Requirements*, const Name&);
void AddRequirement(Requirements*, const Name&);

void PlateRequirements(PressurePlate*, Requirements* requirements) {
    if (FindRequirement(requirements, rootName) == -1)
        AddRequirement(requirements, rootName);
    if (FindRequirement(requirements, triggerName) == -1)
        AddRequirement(requirements, triggerName);
}
#endif

#ifdef RANGE_PlateParent
struct NamedEntity : Unresolved<0x1F0, 0x228, NamedComponent> {
    virtual ReturnedName GetName() = 0;
};
struct ErrorReporter : Unresolved<8, 0x10> {
    virtual void Report(const Name&, const Name&, const Name&, const Name&) = 0;
};
struct ReporterWorld {
    char unknown00[0x94];
    ErrorReporter* errors;
};
bool AllowedToTakeRuntimeParentEntity(ParentLink*, JPSGeneralEntity*);
void SetParent(ParentLink*, JPSGeneralEntity* const&);

void ParentPlateTrigger(PressurePlate* self) {
    ParentLink* link = GetParentLink(self->trigger);
    if (!AllowedToTakeRuntimeParentEntity(link, self->owner)) {
        Name message = {Intern("Pressure Plate - Trigger entity not allowed to take this entity as a parent")};
        Name reason = {Intern("Missing component?")};
        ReturnedName plate = reinterpret_cast<NamedEntity*>(self->owner)->GetName();
        ReturnedName trigger = reinterpret_cast<NamedEntity*>(self->trigger)->GetName();
        reinterpret_cast<ReporterWorld*>(world)->errors->Report(message, reason, plate, trigger);
        ReleaseName(&trigger);
        ReleaseName(&plate);
        ReleaseName(&reason);
        ReleaseName(&message);
    } else {
        JPSGeneralEntity* owner = self->owner;
        SetParent(link, owner);
    }
}
#endif
}
