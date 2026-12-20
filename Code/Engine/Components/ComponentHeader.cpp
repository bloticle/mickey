#include "Components/ComponentHeader.h"
#include "ReferenceCount.h"

extern "C" {
#if defined(RANGE_ComponentBaseInit) || defined(RANGE_ComponentBaseContext)
extern const char objectDispatch[], baseDispatch[];
extern unsigned liveObjects;
// Neither path reads the extra arguments forwarded by its caller.
#ifdef RANGE_ComponentBaseContext
ComponentHeader* InitWithContext(ComponentHeader* self, Name* category, void*, unsigned, void*) {
#else
ComponentHeader* InitBase(ComponentHeader* self, Name* category, void*, unsigned) {
#endif
    self->dispatch = objectDispatch;
    self->references = 0;
    IncrementReference(liveObjects);
    InitSecondary(&self->secondary);
    self->dispatch = baseDispatch;
    self->secondary.dispatch = baseDispatch + 16;
    self->values = 0;
    self->count = 0;
    self->capacity = 0;
    self->owner = 0;
    unsigned flags = self->flags;
    flags &= ~0xc0;
    flags |= 0x20;
    flags &= ~0x18;
    self->flags = flags;
    RetainName(category);
    self->category = *category;
    self->defaults = 0;
    return self;
}
#endif

#ifdef RANGE_ComponentListenerInit
extern const char listenerDispatch[];
const char** InitListener(const char** self) {
    *self = listenerDispatch;
    return self;
}
#endif

#ifdef RANGE_InitializeHandle
void InitHandle(unsigned* id) {
    *id = 0;
}
#endif

#ifdef RANGE_HealthChannels
extern const float zero;
void InitChannels(float* channels) {
    for (int i = 0; i < 14; ++i)
        channels[i] = zero;
}
#endif

#ifdef RANGE_AudioLinkInit
void InitAudioLink(PropertyArray<void*>* links, unsigned) {
    links->data = 0;
    links->count = 0;
    links->capacity = 0;
}
#endif

#ifdef RANGE_ComponentValuesInit
void InitValues(PropertyArray<PropertyValue*>* values, unsigned) {
    values->data = 0;
    values->count = 0;
    values->capacity = 0;
}
#endif

#ifdef RANGE_ComponentObjectInit
extern const char objectDispatch[];
extern unsigned liveObjects;
ComponentHeader* InitObject(ComponentHeader* self) {
    self->dispatch = objectDispatch;
    self->references = 0;
    IncrementReference(liveObjects);
    return self;
}
#endif
}
