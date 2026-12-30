#include "Components/CachedObject.h"

struct OverShoulderCamera {
    const char* primary;
    const char* secondary;
    char unknown08[0x138];
    void* mount;
    CachedObject* offsetFromMountPositionX;
    CachedObject* offsetFromMountPositionY;
    CachedObject* offsetFromMountPositionZ;
    CachedObject* steerThresholdX;
    CachedObject* steerScreenTranslateMultiplier;
    CachedObject* borderX;
    CachedObject* borderY;
    CachedObject* borderPushX;
    CachedObject* borderPushY;
    CachedObject* onScreenStartDelay;
    CachedObject* offScreenStartDelay;
    CachedObject* offScreenStopDelay;
    CachedObject* active;
    CachedObject* dpadActive;
    CachedObject* dpadYawSpeed;
    CachedObject* dpadPitchSpeed;
    CachedObject* analogActive;
    CachedObject* analogYawSpeed;
    CachedObject* analogPitchSpeed;
    CachedObject* lookMaxPitch;
    CachedObject* lookMinPitch;
    CachedObject* lookPitchSlowRange;
    CachedObject* mountMovementSpeedModifier;
    CachedObject* faceCursor;
    CachedObject* faceMickeyForward;
    Name cursor;
    Name onScreen;
    float state[5];
    bool activeSteering;
    char unknown1C5[0x1B];
};
struct CameraLimits {
    char unknown00[8];
    float zero, unknown0C;
    float minimum, maximum;
};

extern "C" {
void ConstructCamera(OverShoulderCamera*);
void DestroyCamera(OverShoulderCamera*,int);
void NiDeleteObject(void*,unsigned);
extern const char cameraTable[];
extern const CameraLimits limits;
extern void* settings;
CachedObject* FindSetting(void*,const char*,const char*,float,float);

inline void Initialize(CachedObject*& slot) {
    CachedObject* value = 0;
    slot = value;
    if (value)
        IncrementReference(value->references);
}

inline void Load(const CameraLimits& constants, CachedObject*& slot, const char* name, const char* fallback) {
    CachedObject* next = FindSetting(settings,name,fallback,constants.minimum,constants.maximum);
    if (slot != next) {
        CachedObject* old = slot;
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        slot = next;
        if (slot)
            IncrementReference(slot->references);
    }
}

#ifdef RANGE_InitOverShoulderCamera
OverShoulderCamera* InitOverShoulderCamera(OverShoulderCamera* self) {
    const CameraLimits& constants = limits;
    ConstructCamera(self);
    self->secondary = cameraTable;
    self->primary = cameraTable + 8;
    CachedObject* initial = 0;
    self->mount = initial;
    self->offsetFromMountPositionX = initial;
    if (initial)
        IncrementReference(initial->references);
    Initialize(self->offsetFromMountPositionY);
    Initialize(self->offsetFromMountPositionZ);
    Initialize(self->steerThresholdX);
    Initialize(self->steerScreenTranslateMultiplier);
    Initialize(self->borderX);
    Initialize(self->borderY);
    Initialize(self->borderPushX);
    Initialize(self->borderPushY);
    Initialize(self->onScreenStartDelay);
    Initialize(self->offScreenStartDelay);
    Initialize(self->offScreenStopDelay);
    Initialize(self->active);
    Initialize(self->dpadActive);
    Initialize(self->dpadYawSpeed);
    Initialize(self->dpadPitchSpeed);
    Initialize(self->analogActive);
    Initialize(self->analogYawSpeed);
    Initialize(self->analogPitchSpeed);
    Initialize(self->lookMaxPitch);
    Initialize(self->lookMinPitch);
    Initialize(self->lookPitchSlowRange);
    Initialize(self->mountMovementSpeedModifier);
    Initialize(self->faceCursor);
    Initialize(self->faceMickeyForward);
    self->cursor.text = Intern("MouseCursor");
    self->onScreen.text = Intern("On Screen");
    self->state[0] = constants.zero;
    self->state[1] = constants.zero;
    self->state[2] = constants.zero;
    self->state[3] = constants.zero;
    self->state[4] = constants.zero;
    self->activeSteering = false;

    Load(constants,self->offsetFromMountPositionX,"OverShoulderCamera_OffsetFromMountPositionX","0");
    Load(constants,self->offsetFromMountPositionY,"OverShoulderCamera_OffsetFromMountPositionY","0");
    Load(constants,self->offsetFromMountPositionZ,"OverShoulderCamera_OffsetFromMountPositionZ","0");
    Load(constants,self->steerThresholdX,"OverShoulderCamera_ScreenSteer_SteerThresholdX","0");
    Load(constants,self->steerScreenTranslateMultiplier,"OverShoulderCamera_ScreenSteer_SteerScreenTranslateMultiplier","1");
    Load(constants,self->borderX,"OverShoulderCamera_ScreenSteer_BorderX","50.0");
    Load(constants,self->borderY,"OverShoulderCamera_ScreenSteer_BorderY","50.0");
    Load(constants,self->borderPushX,"OverShoulderCamera_ScreenSteer_BorderPushX","1.0");
    Load(constants,self->borderPushY,"OverShoulderCamera_ScreenSteer_BorderPushY","1.0");
    Load(constants,self->onScreenStartDelay,"OverShoulderCamera_ScreenSteer_OnScreenStartDelay","10.25");
    Load(constants,self->offScreenStartDelay,"OverShoulderCamera_ScreenSteer_OffScreenStartDelay","10.5");
    Load(constants,self->offScreenStopDelay,"OverShoulderCamera_ScreenSteer_OffScreenStopDelay","0.25");
    Load(constants,self->active,"OverShoulderCamera_ScreenSteer_Active","true");
    Load(constants,self->dpadActive,"OverShoulderCamera_ScreenSteer_DpadActive","true");
    Load(constants,self->dpadYawSpeed,"OverShoulderCamera_ScreenSteer_DpadYawSpeed","1.0");
    Load(constants,self->dpadPitchSpeed,"OverShoulderCamera_ScreenSteer_DpadPitchSpeed","1.0");
    Load(constants,self->analogActive,"OverShoulderCamera_ScreenSteer_AnalogActive","true");
    Load(constants,self->analogYawSpeed,"OverShoulderCamera_ScreenSteer_AnalogYawSpeed","1.0");
    Load(constants,self->analogPitchSpeed,"OverShoulderCamera_ScreenSteer_AnalogPitchSpeed","1.0");
    Load(constants,self->lookMaxPitch,"OverShoulderCamera_ScreenSteer_LookMaxPitch","1.0");
    Load(constants,self->lookMinPitch,"OverShoulderCamera_ScreenSteer_LookMinPitch","-1.0");
    Load(constants,self->lookPitchSlowRange,"OverShoulderCamera_ScreenSteer_LookPitchSlowRange","0.2");
    Load(constants,self->mountMovementSpeedModifier,"OverShoulderCamera_MountMovementSpeedModifier","0.25");
    Load(constants,self->faceCursor,"OverShoulderCamera_FaceCursor","false");
    Load(constants,self->faceMickeyForward,"OverShoulderCamera_FaceMickeyForward","false");
    return self;
}
#endif

#ifdef RANGE_DestroyOverShoulderCamera
OverShoulderCamera* DestroyOverShoulderCamera(OverShoulderCamera* self, int deleting) {
    if (self) {
        if (&self->onScreen)
            ReleaseName(&self->onScreen);
        if (&self->cursor)
            ReleaseName(&self->cursor);
        ReleaseSlot(&self->faceMickeyForward);
        ReleaseSlot(&self->faceCursor);
        ReleaseSlot(&self->mountMovementSpeedModifier);
        ReleaseSlot(&self->lookPitchSlowRange);
        ReleaseSlot(&self->lookMinPitch);
        ReleaseSlot(&self->lookMaxPitch);
        ReleaseSlot(&self->analogPitchSpeed);
        ReleaseSlot(&self->analogYawSpeed);
        ReleaseSlot(&self->analogActive);
        ReleaseSlot(&self->dpadPitchSpeed);
        ReleaseSlot(&self->dpadYawSpeed);
        ReleaseSlot(&self->dpadActive);
        ReleaseSlot(&self->active);
        ReleaseSlot(&self->offScreenStopDelay);
        ReleaseSlot(&self->offScreenStartDelay);
        ReleaseSlot(&self->onScreenStartDelay);
        ReleaseSlot(&self->borderPushY);
        ReleaseSlot(&self->borderPushX);
        ReleaseSlot(&self->borderY);
        ReleaseSlot(&self->borderX);
        ReleaseSlot(&self->steerScreenTranslateMultiplier);
        ReleaseSlot(&self->steerThresholdX);
        ReleaseSlot(&self->offsetFromMountPositionZ);
        ReleaseSlot(&self->offsetFromMountPositionY);
        ReleaseSlot(&self->offsetFromMountPositionX);
        DestroyCamera(self,0);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(OverShoulderCamera));
    }
    return self;
}
#endif
struct CameraMode {
    const char* primary;
    const char* secondary;
    char unknown08[8];
};
struct SideScrollCamera : CameraMode {
    void* first;
    void* second;
    float values[4];
    unsigned unknown28;
    float state[5];
    void* source;
    void* target;
    CachedObject* edge;
    CachedObject* distance;
    CachedObject* lookAhead;
};
struct SplineCamera : CameraMode {
    void* first;
    void* second;
    void* third;
    float values[5];
    bool active;
    float state[5];
    CachedObject* checks;
    CachedObject* steering;
    Name game;
    Name dpadRotation;
    Name rotation;
    float offsets[4];
    CachedObject* yaw;
    CachedObject* pitch;
};

void ConstructCameraMode(CameraMode*);
extern const char sideScrollTable[], splineTable[];

inline void SetName(Name& name, const char* text) {
    if (name.text != text) {
        Name previous = name;
        name.text = Intern(text);
        ReleaseName(&previous);
    }
}

#ifdef RANGE_InitSideScrollCamera
SideScrollCamera* InitSideScrollCamera(SideScrollCamera* self) {
    const CameraLimits& c = limits;
    ConstructCameraMode(self);
    self->secondary = sideScrollTable;
    self->primary = sideScrollTable + 8;
    CachedObject* initial = 0;
    self->first = initial;
    self->second = initial;
    self->values[0] = c.zero;
    self->values[1] = c.zero;
    self->values[2] = c.zero;
    self->values[3] = c.zero;
    self->state[0] = c.zero;
    self->state[1] = c.zero;
    self->state[2] = c.zero;
    self->state[3] = c.zero;
    self->state[4] = c.zero;
    self->source = initial;
    self->target = initial;
    self->edge = initial;
    if (initial)
        IncrementReference(initial->references);
    Initialize(self->distance);
    Initialize(self->lookAhead);
    Load(c,self->edge,"SideScrollCamera_SecondaryTarget_EdgePercentage","0.75");
    Load(c,self->distance,"SideScrollCamera_Defaults_Distance","5.0");
    Load(c,self->lookAhead,"SideScrollCamera_Defaults_LookAheadSpeed","0.01");
    return self;
}
#endif

#ifdef RANGE_InitSplineCamera
SplineCamera* InitSplineCamera(SplineCamera* self) {
    const CameraLimits& c = limits;
    ConstructCameraMode(self);
    self->secondary = splineTable;
    self->primary = splineTable + 8;
    CachedObject* initial = 0;
    self->first = initial;
    self->second = initial;
    self->third = initial;
    self->values[0] = c.zero;
    self->values[1] = c.zero;
    self->values[2] = c.zero;
    self->values[3] = c.zero;
    self->values[4] = c.zero;
    self->active = false;
    self->state[0] = c.zero;
    self->state[1] = c.zero;
    self->state[2] = c.zero;
    self->state[3] = c.zero;
    self->state[4] = c.zero;
    self->checks = initial;
    if (initial)
        IncrementReference(initial->references);
    Initialize(self->steering);
    self->game.text = emptyName;
    self->dpadRotation.text = emptyName;
    self->rotation.text = emptyName;
    self->offsets[0] = c.zero;
    self->offsets[1] = c.zero;
    self->offsets[2] = c.zero;
    self->offsets[3] = c.zero;
    Initialize(self->yaw);
    Initialize(self->pitch);
    Load(c,self->checks,"SplineCamera_SubSegmentChecks","0");
    Load(c,self->steering,"FreeCamera_Input_DpadSteering","false");
    SetName(self->game,"MainGame");
    const char* rotation = "Rotation";
    SetName(self->rotation,rotation);
    const char* dpadRotation = "DpadRotation";
    SetName(self->dpadRotation,dpadRotation);
    Load(c,self->yaw,"SplineCamera_YawRestriction","0.2");
    Load(c,self->pitch,"SplineCamera_PitchRestriction","0.2");
    return self;
}
#endif

#ifdef RANGE_NotifyShoulderCamera
struct CameraEvent {
    unsigned short id;
    void* source;
    void* target;
    const char* type;
};
void UpdateCamera(OverShoulderCamera*);
extern const char eventType[];
extern void* eventSystem;
void SendEvent(void*,CameraEvent*,int);
void NotifyShoulderCamera(OverShoulderCamera* self) {
    UpdateCamera(self);
    CameraEvent event;
    event.type = eventType;
    event.source = 0;
    event.target = 0;
    event.id = 0xAA;
    SendEvent(eventSystem,&event,0);
}
#endif
}
