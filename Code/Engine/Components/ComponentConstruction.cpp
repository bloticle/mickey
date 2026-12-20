#include "Components/ComponentHeader.h"

// The default and context constructors below have identical bodies on Wii.
// InitObject and InitInterface run before the base table is installed.
extern "C" {
ComponentHeader* InitObject(ComponentHeader*);
InterfaceStorage* InitInterface(InterfaceStorage*);
void InitValues(PropertyArray<PropertyValue*>*, unsigned);
void InitCategory(Name*, const Name*);
extern const char baseDispatch[], componentDispatch[];
extern Name componentType;
extern const float zero;

#if defined(RANGE_DefaultCtor_LogicTimerComponent) || defined(RANGE_ContextCtor_LogicTimerComponent)
struct Component : ComponentHeader {
    float remaining;
    bool alternate;
};
inline void InitializeFields(Component* self) {
    self->remaining = zero;
    self->alternate = true;
}
#elif defined(RANGE_DefaultCtor_ExplodeComponent) || defined(RANGE_ContextCtor_ExplodeComponent)
struct Component : ComponentHeader {
    const char* listener;
    unsigned unknown30;
    float delay;
    unsigned char pending;
};
inline void InitializeFields(Component* self) {
    self->listener = componentDispatch + 0x318;
    self->delay = zero;
    self->pending = 0;
}
#elif defined(RANGE_DefaultCtor_ArsenalComponent) || defined(RANGE_ContextCtor_ArsenalComponent) || \
      defined(RANGE_DefaultCtor_LogicBranchListenerComponent) || defined(RANGE_ContextCtor_LogicBranchListenerComponent)
struct Component : ComponentHeader {
    const char* listener;
};
inline void InitializeFields(Component* self) {
    self->listener = componentDispatch + 0x318;
}
#elif defined(RANGE_DefaultCtor_CameraOverrideComponent) || defined(RANGE_ContextCtor_CameraOverrideComponent)
struct Component : ComponentHeader {
    unsigned state;
};
inline void InitializeFields(Component* self) {
    self->state = 0;
}
#elif defined(RANGE_DefaultCtor_AIPathDatabaseComponent) || defined(RANGE_ContextCtor_AIPathDatabaseComponent) || \
      defined(RANGE_DefaultCtor_PathVolumeComponent) || defined(RANGE_ContextCtor_PathVolumeComponent) || \
      defined(RANGE_DefaultCtor_RenderProxyComponent) || defined(RANGE_ContextCtor_RenderProxyComponent) || \
      defined(RANGE_DefaultCtor_SeedPointComponent) || defined(RANGE_ContextCtor_SeedPointComponent)
struct Component : ComponentHeader {
    unsigned char state;
};
inline void InitializeFields(Component* self) {
    self->state = 0;
}
#elif defined(RANGE_DefaultCtor_LogicCaseComponent) || defined(RANGE_ContextCtor_LogicCaseComponent)
struct Component : ComponentHeader {
    PropertyArray<PropertyByte> cases;
    unsigned next;
};
inline void InitializeFields(Component* self) {
    self->cases.data = 0;
    self->cases.count = 0;
    self->cases.capacity = 0;
    self->next = 0;
}
#elif defined(RANGE_DefaultCtor_DecalComponent) || defined(RANGE_ContextCtor_DecalComponent) || \
      defined(RANGE_DefaultCtor_R3MTEffectsComponent) || defined(RANGE_ContextCtor_R3MTEffectsComponent)
struct Component : ComponentHeader {
    unsigned unknown2C;
    PropertyArray<void*> entries;
#if defined(RANGE_DefaultCtor_R3MTEffectsComponent) || defined(RANGE_ContextCtor_R3MTEffectsComponent)
    unsigned state;
#endif
};
inline void InitializeFields(Component* self) {
    self->entries.data = 0;
    self->entries.count = 0;
    self->entries.capacity = 0;
#if defined(RANGE_DefaultCtor_R3MTEffectsComponent) || defined(RANGE_ContextCtor_R3MTEffectsComponent)
    self->state = 0;
#endif
}
#elif defined(RANGE_DefaultCtor_RadialEffectComponent) || defined(RANGE_ContextCtor_RadialEffectComponent)
struct Component : ComponentHeader {
    PropertyArray<void*> entries[2];
    unsigned state;
    unsigned char active;
};
inline void InitializeFields(Component* self) {
    self->entries[0].data = 0;
    self->entries[0].count = 0;
    self->entries[0].capacity = 0;
    self->entries[1].data = 0;
    self->entries[1].count = 0;
    self->entries[1].capacity = 0;
    self->active = 0;
    self->state = 0;
}
#else
typedef ComponentHeader Component;
inline void InitializeFields(Component*) {}
#endif

Component* ConstructComponent(Component* self) {
    InitObject(self);
    InitInterface(&self->secondary);
    self->dispatch = baseDispatch;
    self->secondary.dispatch = baseDispatch + 0x10;
    InitValues(reinterpret_cast<PropertyArray<PropertyValue*>*>(&self->values), 0);
    self->owner = 0;
    unsigned flags = self->flags;
    flags &= ~0xC0;
    flags |= 0x20;
    flags &= ~0x18;
    self->flags = flags;
    InitCategory(&self->category, &componentType);
    self->defaults = 0;
    self->dispatch = componentDispatch;
    self->secondary.dispatch = componentDispatch + 0x10;
    InitializeFields(self);
    return self;
}
}
