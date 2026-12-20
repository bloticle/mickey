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
extern Name sceneRootPointer;
int SceneSerializable(ComponentProperties*, const Name*, unsigned char*);
// The camera initializer at .text+0x346420 interns these names at 16-byte intervals.
struct CameraPropertyNames {
    char preceding[0x198];
    Name fieldOfView;
    char unknown19C[12];
    Name nearClippingPlane;
    char unknown1AC[12];
    Name farClippingPlane;
    char unknown1BC[12];
    Name orthographic;
    char unknown1CC[12];
    Name playerCamera;
    char unknown1DC[12];
    Name aspectRatio;
    char unknown1EC[12];
    Name orthographicFrustumWidth;
    char unknown1FC[12];
    Name sceneRootPointer;
    char unknown20C[12];
    Name inheritDefaultCameraProperties;
};
extern CameraPropertyNames cameraNames;

int CameraReadOnly(ComponentProperties* self, const Name* name, unsigned char* out) {
    if (name->text == cameraNames.aspectRatio.text ||
        name->text == cameraNames.nearClippingPlane.text ||
        name->text == cameraNames.farClippingPlane.text ||
        name->text == cameraNames.orthographic.text ||
        name->text == cameraNames.playerCamera.text ||
        name->text == cameraNames.orthographicFrustumWidth.text ||
        name->text == cameraNames.fieldOfView.text ||
        name->text == cameraNames.inheritDefaultCameraProperties.text) {
        *out = 0;
        return 1;
    }
    if (name->text == cameraNames.sceneRootPointer.text) {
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
    if (name->text == sceneRootPointer.text)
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
