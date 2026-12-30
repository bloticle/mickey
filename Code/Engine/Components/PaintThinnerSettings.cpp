#include "CachedObject.h"

struct CounterRegistry {
    char unknown00[0xA10];
    PropertyDescriptor* properties[12];
    char unknownA40[12];
    Name component;
    char unknownA50[12];
    Name display;
    char unknownA60[0x50];
    CachedSetting thinner[3];
    CachedSetting paint[3];
    CachedSetting thinnerInvulnerable[3];
    CachedSetting paintInvulnerable[3];
    CachedSetting resist[3];
};

extern "C" {
extern CounterRegistry registry;
void SetField(Name*,const char*);

inline void ClearName(Name& name) {
    if (name.text) {
        Name old = name;
        name.text = Intern(0);
        ReleaseName(&old);
    }
}

#ifdef RANGE_ReleaseCounterSettings
void ReleaseCounterSettings() {
    CounterRegistry& r = registry;
    PropertyDescriptor* descriptor;
    PropertyDescriptor** descriptors = r.properties;
    for (int i = 0; i < 12; ++i) {
        descriptor = descriptors[i];
        SetField(&descriptor->fields[0],0);
        SetField(&descriptor->fields[1],0);
        SetField(&descriptor->fields[2],0);
        SetField(&descriptor->fields[3],0);
        if (descriptor)
            descriptor->Destroy(1);
    }
    ClearName(r.display);
    ClearName(r.component);
    ClearChannelGroup(r.thinner);
    ClearChannelGroup(r.paint);
    ClearChannelGroup(r.thinnerInvulnerable);
    ClearChannelGroup(r.paintInvulnerable);
    ClearChannelGroup(r.resist);
}
#endif
}
