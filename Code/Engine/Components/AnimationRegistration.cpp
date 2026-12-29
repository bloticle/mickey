#include "SinglePropertyRegistration.h"

extern "C" {

#ifdef RANGE_RegisterAnimationSyncComponent
struct AnimationSyncComponentRegistration {
    char unknown00[0xCE8];
    Descriptor* first;
    char unknownCEC[0xC];
    Name component;
    char unknownCFC[0xC];
    Name display;
    ComponentId id;
    char token[8];
    bool active;
    char unknownD19[0x3];
    Descriptor* descriptor;
};
extern AnimationSyncComponentRegistration registry;

void RegisterAnimationSyncComponent() {
    REGISTER_SINGLE_PROPERTY(AnimationSyncComponentRegistration, registry,
                             "AnimationSyncComponent", "AnimationSyncComponent",
                           0xC4, 0xEA, 0x9F, 0xBB, 0x20, "Dummy");
}
#endif

#ifdef RANGE_RegisterArsenalComponent
struct ArsenalComponentRegistration {
    char unknown00[0xD20];
    Descriptor* first;
    ComponentId id;
    char unknownD28[0xC];
    Name component;
    char unknownD38[0xC];
    Name display;
    char token[8];
    bool active;
    char unknownD51[0x3];
    Descriptor* descriptor;
};
extern ArsenalComponentRegistration registry;

void RegisterArsenalComponent() {
    REGISTER_SINGLE_PROPERTY(ArsenalComponentRegistration, registry,
                             "Arsenal", "ArsenalComponent",
                           0x3D, 0x61, 0x93, 0x24, 0x20, "ActiveWeapon");
}
#endif
}
