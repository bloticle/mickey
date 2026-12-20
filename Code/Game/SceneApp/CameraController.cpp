// SEME4Q REL .text [0xB904, 0xBEF4). Letterbox names have script-wrapper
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
};

struct World { char reserved[0x68]; Handle player; };
struct PassPool;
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
    char unknown10B[0x116];
    bool disabled;
    Handle target;
    Handle savedTarget;
};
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
