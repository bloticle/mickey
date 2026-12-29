#include "Entities/ActorView.h"
#include "Scripting/ScriptContext.h"

struct AttractProperties {
    PropertyDescriptor* priority;
    PropertyDescriptor* repels;
    PropertyDescriptor* radius;
    PropertyDescriptor* buffer;
    PropertyDescriptor* preferredPosition;
    PropertyDescriptor* startDisabled;
};
struct AttractRepel {
    char unknown00[0x28];
    JPSGeneralEntity* owner;
    char unknown2C[0xC];
    PropertyArray<Handle> stationary;

    ComponentProperties* Properties() {
        return reinterpret_cast<ComponentProperties*>(reinterpret_cast<char*>(this) + 12);
    }
};
extern "C" {
extern AttractProperties properties;
extern const float zero, targetThreshold;
bool HasMovement(EntityView*);
void GetMovementPosition(EntityView*, ScriptVector*);
bool StaticValidatePosition(const ScriptVector&, float);
void InsertHandle(PropertyArray<Handle>*, unsigned short, const Handle&);
bool FindNearestAttractionToEntity(JPSGeneralEntity*, JPSGeneralEntity*&, int&);
extern int expectedArgs;

struct AttractionSwitch : Unresolved<0x1F0, 0x2F0, NamedComponent> {
    virtual void SetDisabled(PropertyByte) = 0;
};
struct ErrorInterface;
struct AssetManager;
void InitComponent(ComponentProperties*, EntityView*, ErrorInterface*, AssetManager*);
void Register(AttractRepel*);

#ifdef RANGE_AttractInitialize
void InitializeAttraction(AttractRepel* self, EntityView* owner, ErrorInterface* errors, AssetManager* assets) {
    InitComponent(self->Properties(), owner, errors, assets);
    PropertyByte disabled = 0;
    self->Properties()->ReadBool(&properties.startDisabled->fields[0], &disabled, 0);
    reinterpret_cast<AttractionSwitch*>(self->Properties())->SetDisabled(disabled);
    Register(self);
}
#endif

#ifdef RANGE_AttractValidate
bool StaticValidateTarget(EntityView* actor, EntityView* target) {
    if (!HasMovement(actor)) return false;
    float threshold = targetThreshold;
    ScriptVector position;
    GetMovementPosition(target, &position);
    return StaticValidatePosition(position, threshold);
}
#endif

#ifdef RANGE_AttractRepels
PropertyByte IsRepellent(AttractRepel* self) {
    PropertyByte value = 0;
    self->Properties()->ReadBool(&properties.repels->fields[0], &value, 0);
    return value;
}
#endif

#ifdef RANGE_AttractProperties
float GetRadius(AttractRepel* self) {
    float value = zero;
    self->Properties()->ReadFloat(&properties.radius->fields[0], &value, 0);
    return value;
}

int GetPriority(AttractRepel* self) {
    int value = 0;
    self->Properties()->ReadInt(&properties.priority->fields[0], &value, 0);
    return value;
}

int GetPreferredPosition(AttractRepel* self) {
    int value = 0;
    self->Properties()->ReadInt(&properties.preferredPosition->fields[0], &value, 0);
    return value;
}
#endif

#ifdef RANGE_AttractStationary
void AddStationaryAttractee(AttractRepel* self, const Handle& target) {
    InsertHandle(&self->stationary, self->stationary.count, target);
}

inline int IndexOf(PropertyArray<Handle>& handles, const Handle& target, unsigned count) {
    for (unsigned short i = 0; i < count; ++i) {
        unsigned id = handles.data[i].id;
        if (id == target.id) return i;
    }
    return -1;
}

void RemoveStationaryAttractee(AttractRepel* self, const Handle& target) {
    unsigned count = self->stationary.count;
    int found = IndexOf(self->stationary, target, count);
    if (found >= 0) {
        unsigned index = (unsigned short)found;
        unsigned short last = self->stationary.count - 1;
        self->stationary.count = last;
        if (index != last) self->stationary.data[(unsigned short)index] = self->stationary.data[last];
    }
}
#endif

#ifdef RANGE_Script_FindNearestAttraction
int Script_FindNearestAttraction(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "AttractRepelComponent_FindNearestAttraction", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    JPSGeneralEntity* target = 0;
    int priority = 0;
    if (FindNearestAttractionToEntity(static_cast<JPSGeneralEntity*>(entity), target, priority)) {
        Handle result = HandleFor(target);
        PushHandle(&args, result);
        PushInt(&args, priority);
        ReleaseArgs(&args, -1);
        return 2;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
