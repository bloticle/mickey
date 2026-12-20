// Controller logic and script commands. Letterbox names have script-wrapper
// evidence. Remaining pass roles, parameter types and class names are provisional.
// EM1 secondary interfaces are eight bytes after their reference-counted bases.
struct LetterboxService {
    virtual void unknown_08() = 0;
    virtual void unknown_0C() = 0;
    virtual void unknown_10() = 0;
    virtual void unknown_14() = 0;
    virtual void unknown_18() = 0;
    virtual void unknown_1C() = 0;
    virtual void unknown_20() = 0;
    virtual void unknown_24() = 0;
    virtual void unknown_28() = 0;
    virtual void unknown_2C() = 0;
    virtual void unknown_30() = 0;
    virtual void unknown_34() = 0;
    virtual void unknown_38() = 0;
    virtual void unknown_3C() = 0;
    virtual void unknown_40() = 0;
    virtual void unknown_44() = 0;
    virtual void unknown_48() = 0;
    virtual void unknown_4C() = 0;
    virtual void unknown_50() = 0;
    virtual void unknown_54() = 0;
    virtual void unknown_58() = 0;
    virtual void unknown_5C() = 0;
    virtual void unknown_60() = 0;
    virtual void unknown_64() = 0;
    virtual void unknown_68() = 0;
    virtual void unknown_6C() = 0;
    virtual void unknown_70() = 0;
    virtual void unknown_74() = 0;
    virtual void unknown_78() = 0;
    virtual void unknown_7C() = 0;
    virtual void unknown_80() = 0;
    virtual void unknown_84() = 0;
    virtual void unknown_88() = 0;
    virtual int BlocksLetterbox() = 0;
};
struct ReferenceBase { virtual void DeleteThis() = 0; unsigned references; };
struct Entity { virtual void AddReference() = 0; };
struct Component { virtual void AddReference() = 0; };
struct TargetComponent : ReferenceBase, Component {};
struct GeneralEntity : ReferenceBase, Entity {
    char unknown0C[12];
    Component** components;
    char unknown1C[12];
    void* componentTypes;
    char unknown2C[24];
    unsigned char* fastLookup;
};
struct Handle {
    unsigned id;
    Handle() : id(0) {}
    Handle(const Handle& h) : id(h.id) {}
};
struct PassHeader { unsigned unknown; };
struct CameraPass : PassHeader {
    virtual void unknown_08() = 0;
    virtual void unknown_0C() = 0;
    virtual void unknown_10() = 0;
    virtual void unknown_14() = 0;
    virtual void unknown_18() = 0;
    virtual void unknown_1C() = 0;
    virtual void unknown_20() = 0;
    virtual void unknown_24() = 0;
    virtual void unknown_28() = 0;
    virtual void unknown_2C() = 0;
    virtual void unknown_30() = 0;
    virtual void unknown_34() = 0;
    virtual void unknown_38() = 0;
    virtual void unknown_3C() = 0;
    virtual int CanRelease() = 0;
    virtual void unknown_44() = 0;
    virtual void Configure(void*) = 0;
    virtual void unknown_4C() = 0;
    virtual void SetHint(float distance, float yaw, float pitch, float offset, float side) = 0;
    virtual void unknown_54() = 0;
    virtual void unknown_58() = 0;
    virtual void unknown_5C() = 0;
    virtual void unknown_60() = 0;
    virtual void unknown_64() = 0;
    virtual void unknown_68() = 0;
    virtual void unknown_6C() = 0;
    virtual void unknown_70() = 0;
    virtual void unknown_74() = 0;
    virtual void unknown_78() = 0;
    virtual void unknown_7C() = 0;
    virtual void unknown_80() = 0;
    virtual void SecondaryTarget(const Handle&, bool) = 0;
    virtual void ReverseTarget(bool, bool) = 0;
    virtual void PivotOption(bool, bool) = 0;
    virtual void PivotValue(float, bool) = 0;
    virtual void PivotLimit(bool, float, bool) = 0;
    virtual void unknown_98() = 0;
    virtual void PivotSnap(bool) = 0;
};

struct World { char reserved[0x68]; Handle player; };
struct PassPool;
struct ShakePool { unsigned char firstByte; };
struct Controller {
    char unknown00[0x7C];
    CameraPass* defaultPass;
    CameraPass* rootPass;
    unsigned unknown84;
    CameraPass* pass;
    CameraPass* alternatePass;
    CameraPass* previousPass;
    CameraPass* gamePass;
    char unknown98[0x70];
    unsigned char allowed;
    char unknown109;
    bool letterbox;
    char unknown10B[0x31];
    ShakePool shakePool; // Only the starting address is known.
    char unknown13D[0xE4];
    bool disabled;
    Handle target;
    Handle savedTarget;
};
#if defined(RANGE_CameraFraming) || defined(RANGE_CameraCutScenes) || defined(RANGE_CameraModes)
#define CAMERA_SCRIPTS
#endif

#if defined(RANGE_CameraShake) || defined(RANGE_CameraShakeSettings)
struct ShakeSettings {
    unsigned unknown;
    float peakTime, exponent, cycles, amplitudeY, amplitudeX;
    float reserved;
    float relativeRate;
};
struct ShakePass : CameraPass {
    char padding[0x80];
    ShakeSettings settings;
};

extern "C" {
void SetPeakTime(ShakeSettings*, float);
void SetExponent(ShakeSettings*, float);
void SetCycles(ShakeSettings*, float);
void SetAmplitudeY(ShakeSettings*, float);
void SetAmplitudeX(ShakeSettings*, float);
#ifdef RANGE_CameraShake
CameraPass* Camera_GetPass(Controller*);
void Camera_SetPass(Controller*, CameraPass*);
void CameraPass_Release(CameraPass*&);
void CameraPass_Begin(CameraPass*);
int Available(ShakePool*);
ShakePass* Acquire(ShakePool*);
void Attach(ShakePass*, CameraPass*, float, int);
ShakePass* AcquireShake(Controller*, ShakePool*);

#pragma dont_inline on
void Shake(Controller* camera, float duration, float rate, float peakTime, float exponent, float amplitudeY, float amplitudeX) {
    ShakePass* pass = AcquireShake(camera, &camera->shakePool);
    SetPeakTime(&pass->settings, peakTime);
    SetExponent(&pass->settings, exponent);
    SetCycles(&pass->settings, duration * rate);
    SetAmplitudeY(&pass->settings, amplitudeY);
    SetAmplitudeX(&pass->settings, amplitudeX);
    Attach(pass, Camera_GetPass(camera), duration, 0);
    CameraPass_Begin(pass);
    Camera_SetPass(camera, pass);
}

ShakePass* AcquireShake(Controller* camera, ShakePool* pool) {
    if (!Available(pool)) {
        for (int attempts = 0; attempts < 256; ++attempts) {
            if (!Camera_GetPass(camera)->CanRelease()) break;
            CameraPass* pass = Camera_GetPass(camera);
            CameraPass_Release(pass);
            Camera_SetPass(camera, pass);
            if (Available(pool) > 0) break;
        }
    }
    return Acquire(pool);
}

extern const float shakeDefaults[];
void DefaultShake(Controller* camera, float duration) {
    // The default preset uses five cycles per second and a peak at 5% of the pass.
    Shake(camera, duration, shakeDefaults[0x2A4 / 4], shakeDefaults[0x2CC / 4],
          shakeDefaults[0x2D0 / 4], shakeDefaults[0xF4 / 4], shakeDefaults[0x2CC / 4]);
}
#else
void SetPeakTime(ShakeSettings* self, float value) { self->peakTime = value; }
void SetExponent(ShakeSettings* self, float value) { self->exponent = value; }
void SetCycles(ShakeSettings* self, float value) { self->cycles = value; }
void SetAmplitudeY(ShakeSettings* self, float value) { self->amplitudeY = value; }
void SetAmplitudeX(ShakeSettings* self, float value) { self->amplitudeX = value; }

#endif
}
#elif !defined(CAMERA_SCRIPTS)
extern "C" {
extern LetterboxService* letterboxService;
extern World* world;
extern unsigned char targetLookup;
int CameraPass_IsActive(CameraPass*);
void Camera_ResetPass(Controller*);
CameraPass* Camera_GetPass(Controller*);
void Target_SetActive(TargetComponent*,int);
Entity* Resolve(World*,const Handle&);
void* LookupTypes(void*);
unsigned char FindIndex(void*, unsigned char);
TargetComponent* Camera_LookupHandle(const Handle&);
TargetComponent* Camera_LookupEntity(Entity*);
TargetComponent* Camera_LookupComponent(GeneralEntity*);


CameraPass* Camera_GetRootPass(Controller*);
void* Player_GetControl(Entity*);
void Player_SetControl(void*, int);
void CameraPass_Begin(CameraPass*);
void CameraPass_End(CameraPass*);
void Camera_SetPass(Controller*, CameraPass*);
void CameraPass_Configure(CameraPass*, void*, void*, void*, void*);

#pragma use_lmw_stmw on
void Camera_StartAlternatePass(Controller* camera, void* a, void* b, void* c, void* d) {
    if (Camera_GetPass(camera) != camera->alternatePass) {
        if (CameraPass_IsActive(camera->pass)) {
            CameraPass_End(camera->pass);
            CameraPass_Begin(camera->gamePass);
            CameraPass_Begin(camera->defaultPass);
            Camera_SetPass(camera, camera->gamePass);
        }
        camera->previousPass = Camera_GetPass(camera);
        CameraPass_Configure(camera->alternatePass, a, b, c, d);
        CameraPass_Begin(camera->alternatePass);
        Camera_SetPass(camera, camera->alternatePass);
    }
}

void Camera_StopAlternatePass(Controller* camera) {
    if (CameraPass_IsActive(camera->alternatePass)) {
        CameraPass_End(camera->alternatePass);
        Camera_SetPass(camera, camera->previousPass);
        camera->previousPass = 0;
    }
}

CameraPass* Camera_GetAlternatePass(Controller* camera) { return camera->alternatePass; }

void Camera_UpdateControl(Controller* camera, int enable) {
    int allowed = 0;
    if ((enable && !Camera_GetRootPass(camera)) ||
        (!enable && Camera_GetRootPass(camera) == camera->rootPass))
        allowed = 1;
    camera->allowed = allowed;
    if (!allowed) {
        World* manager = world;
        Handle player = manager->player;
        void* control = Player_GetControl(!player.id ? 0 : Resolve(manager,player));
        if (control) Player_SetControl(control,0);
    }
}

#pragma dont_inline on
void Camera_ToggleLetterbox(Controller* camera) {
    if (!letterboxService->BlocksLetterbox())
        camera->letterbox = !camera->letterbox;
}

bool Camera_GetLetterbox(const Controller* camera) { return camera->letterbox; }

void Camera_SetLetterbox(Controller* camera, bool enabled) {
    if (enabled != Camera_GetLetterbox(camera))
        Camera_ToggleLetterbox(camera);
}

void Camera_SetEnabled(Controller* camera, int enabled) {
    if (!enabled && CameraPass_IsActive(camera->pass))
        Camera_ResetPass(camera);
    camera->disabled = !enabled;
}

int Camera_IsGamePassActive(Controller* camera) {
    return Camera_GetPass(camera) == camera->gamePass;
}

void Camera_SaveTarget(Controller* camera) {
    camera->savedTarget.id = camera->target.id;
}

void Camera_RestoreTarget(Controller* camera) {
    camera->target.id = camera->savedTarget.id;
    TargetComponent* target = Camera_LookupHandle(camera->savedTarget);
    if (target) Target_SetActive(target,1);
    camera->savedTarget.id = 0;
}

TargetComponent* Camera_LookupHandle(const Handle& handle) {
    World* manager = world;
    return Camera_LookupEntity(!handle.id ? 0 : Resolve(manager,handle));
}

TargetComponent* Camera_LookupEntity(Entity* entity) {
    if (!entity) return 0;
    return Camera_LookupComponent(static_cast<GeneralEntity*>(entity));
}

TargetComponent* Camera_LookupComponent(GeneralEntity* entity) {
    unsigned char id = targetLookup;
    unsigned char index = entity->fastLookup ? entity->fastLookup[id] :
        FindIndex(LookupTypes(&entity->componentTypes),id);
    if (index == 0xff) return 0;
    return static_cast<TargetComponent*>(entity->components[index]);
}

void Camera_SetTarget(Controller* camera, const Handle& handle) { camera->target.id = handle.id; }
#pragma dont_inline off
Handle Camera_GetTarget(const Controller* camera) { return camera->target; }

#pragma dont_inline on
CameraPass* Camera_AcquirePass(Controller*, PassPool*);
int PassPool_Count(PassPool*);
void CameraPass_Release(CameraPass*&);
CameraPass* PassPool_Acquire(PassPool*);

void Camera_SwitchPass(Controller* camera) {
    CameraPass* next = Camera_AcquirePass(camera, reinterpret_cast<PassPool*>(reinterpret_cast<char*>(camera)+0x16C));
    next->Configure(reinterpret_cast<char*>(camera)+0x10);
    CameraPass_Begin(next);
    CameraPass_End(Camera_GetPass(camera));
    Camera_SetPass(camera,next);
}

CameraPass* Camera_AcquirePass(Controller* camera, PassPool* pool) {
    if (!PassPool_Count(pool)) {
        for (int attempts = 0; attempts < 256; ++attempts) {
            if (!Camera_GetPass(camera)->CanRelease()) break;
            CameraPass* pass = Camera_GetPass(camera);
            CameraPass_Release(pass);
            Camera_SetPass(camera,pass);
            if (PassPool_Count(pool) > 0) break;
        }
    }
    return PassPool_Acquire(pool);
}

int Camera_IsRootPassActive(Controller* camera) {
    int result = 0;
    CameraPass* pass = camera->rootPass;
    if (Camera_GetRootPass(camera) == pass && CameraPass_IsActive(pass))
        result = 1;
    return result;
}
}

#else
#include "../../Engine/Scripting/ScriptArgs.h"

// The angle commands cache the base of the shared constant pool.
struct ViewConstants {
    char padding[8];
    float zero;
    float unused;
    float keep;
    char gap[0x2A0];
    float pi;
    char reserved[0x28];
    float halfTurn;
};

struct CameraSubject;
struct CameraPosition { float x, y, z, w; } __attribute__((aligned(16)));

extern "C" {
extern Controller* camera;
// Hint fields use -FLT_MAX to keep a value and FLT_MAX to clear it.
extern const float zoomDuration, zero, keep, clearValue, shortBlend;
extern const ViewConstants angles;
void PushBool(ScriptArgs*, bool);
void PopInt(ScriptArgs*, int&);
void PushHandle(ScriptArgs*, const Handle&);
void PushVector(ScriptArgs*, const CameraPosition&);
void Camera_ToggleLetterbox(Controller*);
bool Camera_GetLetterbox(const Controller*);
void Camera_SetLetterbox(Controller*, bool);
void Camera_SetEnabled(Controller*, int);
void Camera_SaveTarget(Controller*);
void Camera_RestoreTarget(Controller*);
void Camera_SetTarget(Controller*, const Handle&);
Handle Camera_GetTarget(const Controller*);
TargetComponent* Camera_LookupHandle(const Handle&);
void Target_SetActive(TargetComponent*, int);
void Zoom(CameraPass*, int, float);
void EnableOcclusion(CameraPass*, bool);
void DisableOcclusion(CameraPass*, bool);
void StopSpline(Controller*, float);
void StartSpline(Controller*, const Handle&, float, float, bool, float, float, float, float, float, float, int);
void Shake(Controller*, float, float, float, float, float, float);
int Grab(Handle, Handle, int, float, bool);
void Release(Controller*, int, float);
void Restrict(Controller*);
void Unrestrict(Controller*);
void ClearStack(Controller*);
void SetRatio(Controller*, float, float);
void SideScroll(Controller*, float, float, float, float, float, float, float, Handle, Handle, Handle, float, int);
void ClearAttributes(float);
void ResetPass(CameraPass*);
Handle PassSubject(CameraPass*);
CameraSubject* LookupSubject(const Handle&);
CameraSubject* FindSubject(EntityView*);
void ResetSubject(CameraSubject*);
void ApplyDefault(CameraPass*, float, float, float);
void ApplyCombat(CameraPass*, float, float, float);
void ApplyTravel(CameraPass*, float, float, float);
void ResetDefault(CameraPass*);
void ResetCombat(CameraPass*);
void ResetTravel(CameraPass*);
void ReadPosition(World*, CameraPosition&);
void Camera_SwitchPass(Controller*);

inline float Radians(const ViewConstants& angles, float degrees) {
    return angles.pi * degrees / angles.halfTurn;
}

#ifdef RANGE_CameraFraming

extern int ToggleLetterboxArgs;
int ToggleLetterbox(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x826, ToggleLetterboxArgs);
    Camera_ToggleLetterbox(camera);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int GetLetterboxArgs;
int GetLetterbox(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x84D, GetLetterboxArgs);
    PushBool(&args, Camera_GetLetterbox(camera));
    ReleaseArgs(&args, -1);
    return 1;
}

extern int SetLetterboxArgs;
int SetLetterbox(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x871, SetLetterboxArgs);
    bool enabled;
    PopBool(&args, enabled);
    Camera_SetLetterbox(camera, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ZoomToLevelArgs;
int ZoomToLevel(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x895, ZoomToLevelArgs);
    int level;
    PopInt(&args, level);
    Zoom(camera->defaultPass, level, zoomDuration);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraHintArgs;
int SetCameraHint(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 4, scriptNames + 0x8B3, SetCameraHintArgs);
    Handle owner;
    float distance;
    float yaw;
    float pitch;
    PopFloat(&args, pitch);
    PopFloat(&args, yaw);
    PopFloat(&args, distance);
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(distance, Radians(constants, yaw), Radians(constants, pitch), constants.keep, constants.keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraHintDistArgs;
int SetCameraHintDist(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x8D2, SetCameraHintDistArgs);
    Handle owner;
    float distance;
    PopFloat(&args, distance);
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(distance, keep, keep, keep, keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraHintYawArgs;
int SetCameraHintYaw(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x8F5, SetCameraHintYawArgs);
    Handle owner;
    float yaw;
    PopFloat(&args, yaw);
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(constants.keep, Radians(constants, yaw), constants.keep, constants.keep, constants.keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraHintPitchArgs;
int SetCameraHintPitch(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x917, SetCameraHintPitchArgs);
    Handle owner;
    float pitch;
    PopFloat(&args, pitch);
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(constants.keep, constants.keep, Radians(constants, pitch), constants.keep, constants.keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraHintOffsetArgs;
int SetCameraHintOffset(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x93B, SetCameraHintOffsetArgs);
    Handle owner;
    float offset;
    PopFloat(&args, offset);
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(constants.keep, constants.keep, constants.keep, Radians(constants, offset), constants.keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraHintSideArgs;
int SetCameraHintSide(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x960, SetCameraHintSideArgs);
    Handle owner;
    float side;
    PopFloat(&args, side);
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(constants.keep, constants.keep, constants.keep, constants.keep, Radians(constants, side));
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCameraHintAllArgs;
int ClearCameraHintAll(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x983, ClearCameraHintAllArgs);
    Handle owner;
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(clearValue, clearValue, clearValue, clearValue, clearValue);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCameraHintDistArgs;
int ClearCameraHintDist(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x9A7, ClearCameraHintDistArgs);
    Handle owner;
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(clearValue, keep, keep, keep, keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCameraHintYawArgs;
int ClearCameraHintYaw(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x9CC, ClearCameraHintYawArgs);
    Handle owner;
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(keep, clearValue, keep, keep, keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCameraHintPitchArgs;
int ClearCameraHintPitch(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x9F0, ClearCameraHintPitchArgs);
    Handle owner;
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(keep, keep, clearValue, keep, keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCameraHintOffsetArgs;
int ClearCameraHintOffset(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xA16, ClearCameraHintOffsetArgs);
    Handle owner;
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(keep, keep, keep, clearValue, keep);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCameraHintSideArgs;
int ClearCameraHintSide(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xA3D, ClearCameraHintSideArgs);
    Handle owner;
    PopHandle(&args, owner);
    camera->defaultPass->SetHint(keep, keep, keep, keep, clearValue);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ToggleCameraOcclusionArgs;
int ToggleCameraOcclusion(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0xA62, ToggleCameraOcclusionArgs);
    Handle owner;
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, owner);
    if (enabled)
        EnableOcclusion(camera->defaultPass, true);
    else
        DisableOcclusion(camera->defaultPass, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetSecondaryCameraTargetArgs;
int SetSecondaryCameraTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xA8C, SetSecondaryCameraTargetArgs);
    Handle target;
    PopHandle(&args, target);
    CameraPass* pass = camera->defaultPass;
    pass->SecondaryTarget(target, true);
    pass->ReverseTarget(false, true);
    pass->PivotOption(false, true);
    pass->PivotValue(clearValue, true);
    pass->PivotSnap(false);
    pass->PivotLimit(false, clearValue, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetSecondaryCameraTargetReverseArgs;
int SetSecondaryCameraTargetReverse(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xABC, SetSecondaryCameraTargetReverseArgs);
    Handle target;
    PopHandle(&args, target);
    CameraPass* pass = camera->defaultPass;
    pass->SecondaryTarget(target, true);
    pass->ReverseTarget(true, true);
    pass->PivotOption(false, true);
    pass->PivotValue(clearValue, true);
    pass->PivotSnap(false);
    pass->PivotLimit(false, clearValue, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int StartCameraPivotSnapArgs;
int StartCameraPivotSnap(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 5, scriptNames + 0xAF3, StartCameraPivotSnapArgs);
    Handle target;
    float amount;
    float limit;
    bool option;
    bool reverse;
    PopBool(&args, reverse);
    PopBool(&args, option);
    PopFloat(&args, limit);
    PopFloat(&args, amount);
    PopHandle(&args, target);
    CameraPass* pass = camera->defaultPass;
    pass->SecondaryTarget(target, true);
    pass->ReverseTarget(reverse, true);
    pass->PivotOption(option, true);
    pass->PivotValue(amount, true);
    pass->PivotSnap(true);
    if (limit < zero)
        pass->PivotLimit(true, clearValue, true);
    else
        pass->PivotLimit(true, limit, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ReleaseSecondaryCameraTargetArgs;
int ReleaseSecondaryCameraTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xB19, ReleaseSecondaryCameraTargetArgs);
    Handle owner;
    PopHandle(&args, owner);
    CameraPass* pass = camera->defaultPass;
    pass->SecondaryTarget(Handle(), true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int StartCameraSplinePassArgs;
int StartCameraSplinePass(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 7, scriptNames + 0xB4D, StartCameraSplinePassArgs);
    Handle spline;
    float start;
    float end;
    bool option;
    float x;
    float y;
    float z;
    PopFloat(&args, z);
    PopFloat(&args, y);
    PopFloat(&args, x);
    PopBool(&args, option);
    PopFloat(&args, end);
    PopFloat(&args, start);
    PopHandle(&args, spline);
    if (!spline.id)
        StopSpline(camera, zero);
    else
        StartSpline(camera, spline, start, end, option, x, y, z, zero, zero, zero, 0);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ShakeCameraArgs;
int ShakeCamera(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 6, scriptNames + 0xB6E, ShakeCameraArgs);
    float duration;
    float rate;
    float peakTime;
    float exponent;
    float amplitudeY;
    float amplitudeX;
    PopFloat(&args, amplitudeX);
    PopFloat(&args, amplitudeY);
    PopFloat(&args, exponent);
    PopFloat(&args, peakTime);
    PopFloat(&args, rate);
    PopFloat(&args, duration);
    Shake(camera, duration, rate, peakTime, exponent, amplitudeY, amplitudeX);
    ReleaseArgs(&args, -1);
    return 0;
}

void BeginGrab(Controller*, Handle, Handle, int, float, bool, float, float, float, int);

int Grab(Handle owner, Handle target, int mode, float duration, bool nif) {
    BeginGrab(camera, owner, target, mode, duration, nif, zero, zero, zero, 0);
    return 0;
}
#endif

#ifdef RANGE_CameraCutScenes

extern int GrabCameraArgs;
int GrabCamera(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 4, scriptNames + 0xB8B, GrabCameraArgs);
    Handle owner;
    Handle target;
    int mode;
    float duration;
    PopFloat(&args, duration);
    PopInt(&args, mode);
    PopHandle(&args, target);
    PopHandle(&args, owner);
    int result = Grab(owner, target, mode, duration, false);
    ReleaseArgs(&args, -1);
    return result;
}

extern int GrabCameraNifArgs;
int GrabCameraNif(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 4, scriptNames + 0xBA6, GrabCameraNifArgs);
    Handle owner;
    Handle target;
    int mode;
    float duration;
    PopFloat(&args, duration);
    PopInt(&args, mode);
    PopHandle(&args, target);
    PopHandle(&args, owner);
    int result = Grab(owner, target, mode, duration, true);
    ReleaseArgs(&args, -1);
    return result;
}

extern int ReleaseCameraArgs;
int ReleaseCamera(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0xBC4, ReleaseCameraArgs);
    int mode;
    float duration;
    PopFloat(&args, duration);
    PopInt(&args, mode);
    Release(camera, mode, duration);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int RestrictCutSceneInputArgs;
int RestrictCutSceneInput(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xBE2, RestrictCutSceneInputArgs);
    Restrict(camera);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int UnrestrictCutSceneInputArgs;
int UnrestrictCutSceneInput(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xC08, UnrestrictCutSceneInputArgs);
    Unrestrict(camera);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearCutSceneStackArgs;
int ClearCutSceneStack(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xC2D, ClearCutSceneStackArgs);
    ClearStack(camera);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCutSceneCameraRatioArgs;
int SetCutSceneCameraRatio(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0xC59, SetCutSceneCameraRatioArgs);
    float ratio;
    bool instant;
    PopBool(&args, instant);
    PopFloat(&args, ratio);
    SetRatio(camera, ratio, instant ? zero : shortBlend);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int StartCameraSideScrollPassSDArgs;
int StartCameraSideScrollPassSD(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 8, scriptNames + 0xC87, StartCameraSideScrollPassSDArgs);
    Handle owner;
    float a;
    float b;
    float yaw;
    float pitch;
    float x;
    float y;
    float z;
    PopFloat(&args, z);
    PopFloat(&args, y);
    PopFloat(&args, x);
    PopFloat(&args, pitch);
    PopFloat(&args, yaw);
    PopFloat(&args, b);
    PopFloat(&args, a);
    PopHandle(&args, owner);
    yaw = Radians(constants, yaw);
    pitch = Radians(constants, pitch);
    SideScroll(camera, a, b, yaw, pitch, x, y, z, Handle(), Handle(), Handle(), constants.zero, 0);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int StartCameraSideScrollPassArgs;
int StartCameraSideScrollPass(ScriptState* state) {
    const ViewConstants& constants = angles;
    ScriptArgs args = {state};
    CheckCount(args, 7, scriptNames + 0xCB0, StartCameraSideScrollPassArgs);
    float a;
    float b;
    float yaw;
    float pitch;
    float x;
    float y;
    float z;
    PopFloat(&args, z);
    PopFloat(&args, y);
    PopFloat(&args, x);
    PopFloat(&args, pitch);
    PopFloat(&args, yaw);
    PopFloat(&args, b);
    PopFloat(&args, a);
    yaw = Radians(constants, yaw);
    pitch = Radians(constants, pitch);
    SideScroll(camera, a, b, yaw, pitch, x, y, z, Handle(), Handle(), Handle(), constants.zero, 0);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCameraAttributesArgs;
int SetCameraAttributes(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xCD7, SetCameraAttributesArgs);
    Handle target;
    PopHandle(&args, target);
    if (TargetComponent* component = Camera_LookupHandle(target)) {
        Target_SetActive(component, 0);
        Camera_SetTarget(camera, Handle(target));
    } else {
        World* registry = world;
        if (target.id)
            Resolve(registry, target);
    }
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearAllCameraAttributesSDArgs;
int ClearAllCameraAttributesSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xD05, ClearAllCameraAttributesSDArgs);
    Handle owner;
    PopHandle(&args, owner);
    ClearAttributes(zero);
    Camera_SetTarget(camera, Handle());
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearAllCameraAttributesTimedSDArgs;
int ClearAllCameraAttributesTimedSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0xD36, ClearAllCameraAttributesTimedSDArgs);
    Handle owner;
    float duration;
    PopFloat(&args, duration);
    PopHandle(&args, owner);
    ClearAttributes(duration);
    Camera_SetTarget(camera, Handle());
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearAllCameraAttributesArgs;
int ClearAllCameraAttributes(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xD6C, ClearAllCameraAttributesArgs);
    ClearAttributes(zero);
    Camera_SetTarget(camera, Handle());
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ClearAllCameraAttributesTimedArgs;
int ClearAllCameraAttributesTimed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xD9B, ClearAllCameraAttributesTimedArgs);
    float duration;
    PopFloat(&args, duration);
    ClearAttributes(duration);
    Camera_SetTarget(camera, Handle());
    ReleaseArgs(&args, -1);
    return 0;
}

extern int CameraResetArgs;
int CameraReset(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xDCF, CameraResetArgs);
    ClearAttributes(zero);
    ResetPass(camera->defaultPass);
    if (CameraSubject* subject = LookupSubject(PassSubject(camera->defaultPass)))
        ResetSubject(subject);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_CameraModes

CameraSubject* LookupSubject(const Handle& handle) {
    World* registry = world;
    return FindSubject(!handle.id ? 0 : Resolve(registry, handle));
}

extern int CameraResetSDArgs;
int CameraResetSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xDF2, CameraResetSDArgs);
    Handle owner;
    PopHandle(&args, owner);
    ClearAttributes(zero);
    ResetPass(camera->defaultPass);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetDefaultCameraValuesArgs;
int SetDefaultCameraValues(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, scriptNames + 0xE17, SetDefaultCameraValuesArgs);
    float a;
    float b;
    float c;
    PopFloat(&args, c);
    PopFloat(&args, b);
    PopFloat(&args, a);
    ApplyDefault(camera->defaultPass, a, b, c);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ResetDefaultCameraValuesArgs;
int ResetDefaultCameraValues(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xE3F, ResetDefaultCameraValuesArgs);
    ResetDefault(camera->defaultPass);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetCombatCameraValuesArgs;
int SetCombatCameraValues(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, scriptNames + 0xE69, SetCombatCameraValuesArgs);
    float a;
    float b;
    float c;
    PopFloat(&args, c);
    PopFloat(&args, b);
    PopFloat(&args, a);
    ApplyCombat(camera->defaultPass, a, b, c);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ResetCombatCameraValuesArgs;
int ResetCombatCameraValues(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xE90, ResetCombatCameraValuesArgs);
    ResetCombat(camera->defaultPass);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetTravelCameraValuesArgs;
int SetTravelCameraValues(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, scriptNames + 0xEB9, SetTravelCameraValuesArgs);
    float a;
    float b;
    float c;
    PopFloat(&args, c);
    PopFloat(&args, b);
    PopFloat(&args, a);
    ApplyTravel(camera->defaultPass, a, b, c);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ResetTravelCameraValuesArgs;
int ResetTravelCameraValues(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xEE0, ResetTravelCameraValuesArgs);
    ResetTravel(camera->defaultPass);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SetFirstPersonCameraEnabledArgs;
int SetFirstPersonCameraEnabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0xF09, SetFirstPersonCameraEnabledArgs);
    bool enabled;
    PopBool(&args, enabled);
    Camera_SetEnabled(camera, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int SaveCurrentCameraOverrideArgs;
int SaveCurrentCameraOverride(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xF36, SaveCurrentCameraOverrideArgs);
    Camera_SaveTarget(camera);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int GetCurrentCameraOverrideArgs;
int GetCurrentCameraOverride(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xF60, GetCurrentCameraOverrideArgs);
    PushHandle(&args, Camera_GetTarget(camera));
    ReleaseArgs(&args, -1);
    return 1;
}

extern int LoadSavedCameraOverrideArgs;
int LoadSavedCameraOverride(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xF8D, LoadSavedCameraOverrideArgs);
    Camera_RestoreTarget(camera);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int GetCameraPositionArgs;
int GetCameraPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xFB7, GetCameraPositionArgs);
    CameraPosition position;
    ReadPosition(world, position);
    PushVector(&args, position);
    ReleaseArgs(&args, -1);
    return 1;
}

extern int FreezeCameraArgs;
int FreezeCamera(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0xFE0, FreezeCameraArgs);
    Camera_SwitchPass(camera);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
#endif
