#include "Components/ComponentProperties.h"

extern "C" {

#ifdef RANGE_SceneReadOnly
extern Name sceneReadOnly;
int SceneReadOnly(ComponentProperties* self, const Name* name, unsigned char* out) {
    if (name->text == sceneReadOnly.text) {
        *out = 1;
        return 1;
    }
    return DefaultReadOnly(self, name, out);
}
#endif

#ifdef RANGE_SceneSerializable
extern PropertyDescriptor* sceneProperties[];
int BaseSerializable(ComponentProperties*, const Name*, unsigned char*);
int SceneSerializable(ComponentProperties* self, Name* name, unsigned char* out) {
    if (name->text == sceneProperties[1]->fields[0].text) {
        *out = 0;
        return 1;
    }
    return BaseSerializable(self, name, out);
}
#endif

#ifdef RANGE_PrefabReadOnly
int PrefabReadOnly(ComponentProperties* self, Name* name, unsigned char* out) {
    return DefaultReadOnly(self, name, out);
}
#endif

#ifdef RANGE_LightReadOnly
extern PropertyDescriptor* sceneProperties[];
int SceneReadOnly(ComponentProperties*, const Name*, unsigned char*);
int LightReadOnly(ComponentProperties* self, Name* name, unsigned char* out) {
    if (name->text == sceneProperties[2]->fields[0].text ||
        name->text == sceneProperties[0]->fields[0].text ||
        name->text == sceneProperties[1]->fields[0].text)
        *out = 1;
    else
        return SceneReadOnly(self, name, out);
    return 1;
}
#endif

#ifdef RANGE_CameraReadOnly
extern Name cameraTransient;
int SceneSerializable(ComponentProperties*, const Name*, unsigned char*);
extern Name cameraNames[];
int CameraReadOnly(ComponentProperties* self, const Name* name, unsigned char* out) {
    if (name->text == cameraNames[0x1E8 / sizeof(Name)].text ||
        name->text == cameraNames[0x1A8 / sizeof(Name)].text ||
        name->text == cameraNames[0x1B8 / sizeof(Name)].text ||
        name->text == cameraNames[0x1C8 / sizeof(Name)].text ||
        name->text == cameraNames[0x1D8 / sizeof(Name)].text ||
        name->text == cameraNames[0x1F8 / sizeof(Name)].text ||
        name->text == cameraNames[0x198 / sizeof(Name)].text ||
        name->text == cameraNames[0x218 / sizeof(Name)].text) {
        *out = 0;
        return 1;
    }
    if (name->text == cameraNames[0x208 / sizeof(Name)].text) {
        *out = 1;
        return 1;
    }
    if (DefaultReadOnly(self, name, out)) {
        *out = 1;
        return 1;
    }
    return 0;
}

int CameraSerializable(ComponentProperties* self, Name* name, unsigned char* out) {
    if (name->text == cameraTransient.text)
        *out = 0;
    else
        return SceneSerializable(self, name, out);
    return 1;
}
#endif

#ifdef RANGE_EffectsReadOnly
int EffectIndex(const Name*);
unsigned char EffectReadOnly(ComponentProperties*, int);
int EffectsReadOnly(ComponentProperties* self, Name* name, unsigned char* out) {
    int index = EffectIndex(name);
    if (index < 21) {
        *out = EffectReadOnly(self, index);
        return 1;
    }
    return DefaultReadOnly(self, name, out);
}
#endif
}
