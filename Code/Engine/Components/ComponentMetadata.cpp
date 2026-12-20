#include "Components/PropertyDescriptor.h"

// These methods are shared across registrations. The Wii tables identify
// each ID byte, descriptor array, and any delegation to another component.
extern "C" {
#ifdef GetFastLookupID
extern unsigned char fastLookupID;

unsigned char GetFastLookupID(const ComponentProperties*) {
    return fastLookupID;
}
#endif

#ifdef BasePropertyCount
unsigned BasePropertyCount(const ComponentProperties*);
#endif
#ifdef BaseProperty
PropertyDescriptor* BaseProperty(const ComponentProperties*, unsigned);
#endif

#ifdef GetPropertyDescCount
unsigned GetPropertyDescCount(const ComponentProperties* self) {
#ifdef BasePropertyCount
    return BasePropertyCount(self) + PROPERTY_COUNT;
#else
    return PROPERTY_COUNT;
#endif
}
#endif

#ifdef GetPropertyDescription
extern PropertyDescriptor* descriptions[];

PropertyDescriptor* GetPropertyDescription(const ComponentProperties* self, unsigned index) {
#if defined(LOCAL_FIRST)
    if (index < PROPERTY_COUNT)
        return descriptions[index];
    return BaseProperty(self, index - PROPERTY_COUNT);
#elif defined(BasePropertyCount)
    if (index < BasePropertyCount(self))
        return BaseProperty(self, index);
    return descriptions[index - BasePropertyCount(self)];
#elif defined(BASE_COUNT)
    if (index < BASE_COUNT)
        return BaseProperty(self, index);
    return descriptions[index - BASE_COUNT];
#else
    return descriptions[index];
#endif
}
#endif
}
