#include "Entities/GeneralEntityView.h"
#include "Entities/EntityLookup.h"
#include "Components/ComponentProperties.h"
#include "ReferenceCount.h"

typedef __vec2x32float__ Pair;
struct CameraVector {
    Pair xy, zw;
    void Copy(const CameraVector& v) {
        xy = v.xy;
        zw = v.zw;
    }
} __attribute__((aligned(16)));

struct CameraSetting : ReferenceCounted {
    unsigned references;
    char unknown08[0x10];
    int enabled;
    float value;
};
struct CameraActor : Unresolved<0x1F0,0x2D0,NamedComponent> {
    virtual int WriteFloat(const Name*,float,unsigned) = 0;

    unsigned references;
};
struct Camera {
    const void* dispatch;
    CameraActor* actor;
    float fieldOfView;
    float aspect;
    float nearPlane;
    float farPlane;
    float defaultFov;
    CameraSetting* upsideDown;
};
struct Display : Unresolved<0x08,0x88> {
    virtual float AspectRatio() = 0;
};
extern "C" {
extern Display* display;
extern void* settings;
extern const float zero;
extern const float minimum, maximum;
CameraSetting* FindSetting(void*,const char*,const char*,float,float);
CameraActor* CreateActor(World*,int,const char*,const CameraVector&,int,int,int);
void ApplyCamera(Camera*);

}
template<class T> inline void AssignCameraRef(T*& slot, T* next) {
    T* old = slot;
    if (old != next) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        slot = next;
        if (next)
            IncrementReference(next->references);
    }
}

extern "C" {

#ifdef RANGE_UpsideDown
bool UpsideDown(Camera* self) {
    return self->upsideDown->enabled != 0;
}
#endif

#ifdef RANGE_CreateCamera
void CreateCamera(Camera* self) {
    CameraVector origin;
    origin.xy = (Pair)zero;
    origin.zw = (Pair)zero;
    AssignCameraRef(self->actor,CreateActor(world,0,"DefaultCamera",origin,0,1,0));
    ApplyCamera(self);
}
#endif

inline void SetCameraFloat(Camera* self, const char* key, const float& value) {
    Name name = {Intern(key)};
    self->actor->WriteFloat(&name,value,0);
    ReleaseName(&name);
}

#ifdef RANGE_ApplyCamera
void ApplyCamera(Camera* self) {
    SetCameraFloat(self,"Aspect Ratio",self->aspect);
    SetCameraFloat(self,"Field of View",self->fieldOfView);
    SetCameraFloat(self,"Near Clipping Plane",self->nearPlane);
    SetCameraFloat(self,"Far Clipping Plane",self->farPlane);
}
#endif

#ifdef RANGE_CameraDefaults
void LoadCameraDefaults(Camera* self) {
    self->aspect = display->AspectRatio();
    self->fieldOfView = FindSetting(settings,"CameraFieldOfView","90.0",minimum,maximum)->value;
    self->defaultFov = self->fieldOfView;
    self->nearPlane = FindSetting(settings,"CameraNearClipPlane","4.0",minimum,maximum)->value;
    self->farPlane = FindSetting(settings,"CameraFarClipPlane","90.0",minimum,maximum)->value;
}
#endif
}
