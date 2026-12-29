#include "SinglePropertyRegistration.h"

extern "C" {

#ifdef RANGE_RegisterStatusComponent
struct StatusComponentRegistration {
    char unknown00[0x724];
    Descriptor* first;
    char unknown728[0xC];
    Name component;
    char unknown738[0xC];
    Name display;
    ComponentId id;
    char unknown74C[0x4];
    char token[8];
    bool active;
    char unknown759[0x3];
    Descriptor* descriptor;
};
extern StatusComponentRegistration registry;

void RegisterStatusComponent() {
    REGISTER_SINGLE_PROPERTY(StatusComponentRegistration, registry,
                             "Status", "StatusComponent",
                           0x76, 0xC5, 0xD7, 0xE6, 0x20, "Invisible");
}
#endif

#ifdef RANGE_RegisterTriggerPlaneProxyComponent
struct TriggerPlaneProxyComponentRegistration {
    char unknown00[0xB00];
    Name component;
    char unknownB04[0xC];
    Name display;
    char unknownB14[0xC];
    Name size;
    char unknownB24[0xC];
    Name geometry;
    ComponentId id;
    char token[8];
    bool active;
};
extern TriggerPlaneProxyComponentRegistration registry;

void RegisterTriggerPlaneProxyComponent() {
    TriggerPlaneProxyComponentRegistration& r = registry;
    r.active = Register(r.token);
    SetName(r.display,"Trigger Plane Proxy");
    SetName(r.component,"TriggerPlaneProxyComponent");
    SetName(r.size,"Trigger Plane Size");
    SetName(r.geometry,"Trigger Plane Proxy Geometry");
    ComponentId id;
    id.a = 0xE1;
    id.b = 0xDF;
    id.c = 0x46;
    id.d = 0x33;
    r.id.value = id.value;
}
#endif

#ifdef RANGE_RegisterTriggerVolumeProxyComponent
struct TriggerVolumeProxyComponentRegistration {
    char unknown00[0xBDC];
    Name component;
    char unknownBE0[0xC];
    Name display;
    char unknownBF0[0xC];
    Name size;
    char unknownC00[0xC];
    Name geometry;
    ComponentId id;
    char unknownC14[0x4];
    char token[8];
    bool active;
};
extern TriggerVolumeProxyComponentRegistration registry;

void RegisterTriggerVolumeProxyComponent() {
    TriggerVolumeProxyComponentRegistration& r = registry;
    r.active = Register(r.token);
    SetName(r.display,"Trigger Volume Proxy");
    SetName(r.component,"TriggerVolumeProxyComponent");
    SetName(r.size,"Size");
    SetName(r.geometry,"Trigger Proxy Geometry");
    ComponentId id;
    id.a = 0xB0;
    id.b = 0xC5;
    id.c = 0xA6;
    id.d = 0xBD;
    r.id.value = id.value;
}
#endif

#ifdef RANGE_RegisterSkyboxComponent
struct SkyboxComponentRegistration {
    char unknown00[0x534];
    ComponentId id;
    char unknown538[0xC];
    Name component;
    char unknown548[0xC];
    Name display;
    char token[8];
    bool active;
};
extern SkyboxComponentRegistration registry;
extern void* taskManager;
void Task();
void AddTask(void*,void(*)(),int,const Name*);

void RegisterSkyboxComponent() {
    SkyboxComponentRegistration& r = registry;
    r.active = Register(r.token);
    SetName(r.display,"Skybox Component");
    SetName(r.component,"SkyboxComponent");
    ComponentId id;
    id.a = 0x6D;
    id.b = 0xAD;
    id.c = 0x57;
    id.d = 0xD4;
    r.id.value = id.value;
    Name task = {Intern("SkyboxComponent::TaskManager_BuildVisibleSet")};
    AddTask(taskManager,Task,6,&task);
    ReleaseName(&task);
}
#endif
}
