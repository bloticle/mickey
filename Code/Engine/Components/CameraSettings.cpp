#include "CachedObject.h"

struct CameraSetting : CachedObject {
    char unknown08[0x14];
    float value;
};
struct CameraSettings {
    Name names[10];
    CachedObject* values[3];
    char unknown34[8];
    Name name;
    char unknown40[0x30];
    char camera[0x60];
};

extern "C" {
void DestroyCamera(void*,int);
void DestroyName(Name*,int);
void DestroyArray(void*,void (*)(Name*,int),unsigned,unsigned);
void NiDeleteObject(void*,unsigned);
extern void* settings;
CameraSetting* Lookup(void*,const Name&);

#ifdef RANGE_DestroyCameraSettings
CameraSettings* DestroyCameraSettings(CameraSettings* self, int deleting) {
    if (self) {
        DestroyCamera(self->camera,-1);
        if (&self->name)
            ReleaseName(&self->name);
        ReleaseSlot(&self->values[2]);
        ReleaseSlot(&self->values[1]);
        ReleaseSlot(&self->values[0]);
        DestroyArray(self,DestroyName,sizeof(Name),10);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(CameraSettings));
    }
    return self;
}
#endif

#ifdef RANGE_GetCameraValue
float GetCameraValue(void*, const Name& name, float fallback) {
    CameraSetting* result = Lookup(settings,name);
    return result ? result->value : fallback;
}
#endif

#ifdef RANGE_GetCameraSetting
void GetCameraSetting(CameraSetting** out, void*, const Name& name, CameraSetting* const& fallback) {
    CameraSetting* result = Lookup(settings,name);
    if (result) {
        *out = result;
        if (result)
            IncrementReference(result->references);
    } else {
        CameraSetting* next = fallback;
        *out = next;
        if (next)
            IncrementReference(next->references);
    }
}
#endif
}
