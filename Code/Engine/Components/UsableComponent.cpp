#include "Entities/ActorView.h"
#include "Entities/ChildList.h"
#include "Scripting/ScriptContext.h"

struct UsableController : Disableable { virtual bool Disabled() = 0; };
struct UsableSubscriber { const void* table; };
struct UsableState {
    char unknown00[0x28];
    JPSGeneralEntity* owner;
    char unknown2C[0xC];
};
struct Usable : UsableState, UsableSubscriber {
    Name effect;
    bool active;
    ComponentProperties* Properties() {
        return reinterpret_cast<ComponentProperties*>(unknown00 + 0xC);
    }
    UsableController* Controller() {
        return reinterpret_cast<UsableController*>(unknown00 + 0xC);
    }
};
struct UsableProperties {
    PropertyDescriptor* radius;
    PropertyDescriptor* offset;
    PropertyDescriptor* once;
};
struct EffectConfig {
    char unknown00[0xC];
    const char* text;
};
struct QuestManager;
struct Motion;

extern "C" {
extern EffectConfig *questEffect, *defaultEffect;
extern UsableProperties usableProperties;
extern QuestManager* quests;
extern const float fadeTime, zero;
void UsableShowEffect(Usable*);
void UsableHideEffect(Usable*);
bool UsableOnce(Usable*);
ReturnedName UsableEffectName(Usable*);
bool SetEffectTime(const Name&, EntityView*, float);
void DestroyEffect(EntityView*, const Name&, bool);
void RemoveComponent(ComponentProperties*);
void RemoveUsable(Usable*);
void InitComponent(ComponentProperties*, EntityView*, void*, void*);
void RegisterUsable(Usable*);
void Subscribe(EntityDirectory*, const ScriptEvent&, UsableSubscriber*);
Motion* GetMotion(EntityView*);
void SetMotionEnabled(Motion*, bool);
void ApplyTime(Motion*, const float&);
bool IsQuestTarget(QuestManager*, const Handle&);

#ifdef RANGE_UsableRemove
void UsableRemove(Usable* self) {
    UsableHideEffect(self);
    RemoveComponent(self->Properties());
    RemoveUsable(self);
}
#endif

#ifdef RANGE_UsableInitialize
void UsableInitialize(Usable* self, EntityView* entity, void* errors, void* assets) {
    InitComponent(self->Properties(), entity, errors, assets);
    RegisterUsable(self);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = 0x92;
    Handle handle = HandleFor(self->owner);
    event.instigator = handle.id;
    Subscribe(directory, event, self);
    event.type = 0x93;
    Subscribe(directory, event, self);
    event.type = 0x94;
    Subscribe(directory, event, self);
}
#endif

#ifdef RANGE_SetEffectTime
bool SetEffectTime(const Name& effect, EntityView* owner, float time) {
    ChildList* children = GetChildren(owner);
    if (children) {
        EntityView* child = FindChild(children, effect);
        if (child) {
            Motion* motion = GetMotion(child);
            if (motion) {
                SetMotionEnabled(motion, true);
                ApplyTime(motion, time);
                return true;
            }
        }
    }
    return false;
}
#endif

#ifdef RANGE_UsableHideEffect
void UsableHideEffect(Usable* self) {
    if (self->effect.text != emptyName) {
        if (!SetEffectTime(self->effect, self->owner, fadeTime))
            DestroyEffect(self->owner, self->effect, true);
        Name empty = {emptyName};
        CopyInternedName(&self->effect, empty);
        ReleaseName(&empty);

        Handle owner = HandleFor(self->owner);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 0x97;
        event.instigator = owner.id;
        event.activator = 0;
        SendEvent(directory, &event, 0);
    }
}
#endif

#ifdef RANGE_UsableHasEffect
bool UsableHasEffect(Usable* self) {
    return self->effect.text != emptyName;
}
#endif

#ifdef RANGE_UsableOnce
bool UsableOnce(Usable* self) {
    bool once = false;
    self->Properties()->ReadBool(&usableProperties.once->fields[0], reinterpret_cast<PropertyByte*>(&once), 0);
    return once;
}
#endif

#ifdef RANGE_UsableSetActive
void UsableSetActive(Usable* self, bool active) {
    self->active = active;
    if (self->effect.text != emptyName) {
        ReturnedName wanted = UsableEffectName(self);
        bool changed = self->effect.text != wanted.text;
        ReleaseName(&wanted);
        if (changed) {
            UsableHideEffect(self);
            UsableShowEffect(self);
        }
    }
}
#endif

#ifdef RANGE_UsableUse
bool UsableUse(Usable* self, EntityView* actor) {
    if (self->Controller()->Disabled())
        return false;
    if (self->owner) {
        Handle owner = HandleFor(self->owner);
        Handle user = HandleFor(actor);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 14;
        event.instigator = owner.id;
        event.activator = user.id;
        SendEvent(directory, &event, 0);
    }
    if (UsableOnce(self))
        self->Controller()->SetDisabled(true);
    return true;
}
#endif

}
