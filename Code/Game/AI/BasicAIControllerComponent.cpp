#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

namespace {
struct MotionState : Unresolved<8, 0x1c> {
    virtual void Stop() = 0;
};
struct AIController : Unresolved<0x2ec, 0x2f4, PropertyWriter> {
    virtual bool IsDisabled() = 0;
    char unknown04[0x18];
    JPSGeneralEntity* owner;
    char unknown20[0xc];
    void* driver;
    PropertyTriple direction;
    float unknown3c;
    MotionState* motion;
    float speedRatio;
};
struct Vector { float x, y, z, w; } __attribute__((aligned(16)));
enum ControllerProperty {
    DesiredMoveSpeed, DesiredVerticalSpeed, LookAtEntity, LookAtRadius,
    StartDisabled, AllowBounce, InitialPatrolNode, PatrolSpeed, PatrolAnimVariant,
    SmoothPatrolPath, ShouldFacePlayer
};
}

extern "C" {
extern PropertyDescriptor* properties[];
extern Name maxMoveSpeed;
extern const float zero, negativeOne;
extern void* aiManager;
void RemoveMotion(void*, MotionState*);
void ToPoint(const Vector&, PropertyTriple&);
void SetDirection(AIController*, const PropertyTriple&);
void SetDirectionVector(AIController*, const Vector&);
void GetBasisAxis(EntityView*, Vector&, int);
void SetMoveSpeed(AIController*, float);
void SetVerticalSpeed(AIController*, float);
void RefreshSpeed(AIController*);
PropertyInterface* GetMotionController(EntityView*);
void UpdateDriver(void*, const PropertyTriple&, float, float);

#ifdef RANGE_DetachMotion
void DetachMotion(AIController* controller) {
    if (controller->motion) {
        RemoveMotion(aiManager, controller->motion);
        controller->motion->Stop();
    }
}
#endif

#ifdef RANGE_SetDirectionVector
void SetDirectionVector(AIController* controller, const Vector& vector) {
    PropertyTriple direction;
    ToPoint(vector, direction);
    SetDirection(controller, direction);
}
#endif

#ifdef RANGE_SetMoveSpeed
void SetMoveSpeed(AIController* controller, float speed) {
    if (controller->IsDisabled()) return;
    controller->WriteFloat(&properties[DesiredMoveSpeed]->fields[0], speed, 0);
    RefreshSpeed(controller);
}
#endif

#ifdef RANGE_SetVerticalSpeed
void SetVerticalSpeed(AIController* controller, float speed) {
    if (controller->IsDisabled()) return;
    controller->WriteFloat(&properties[DesiredVerticalSpeed]->fields[0], speed, 0);
    RefreshSpeed(controller);
}
#endif

#ifdef RANGE_ResetControllerSpeed
void ResetControllerSpeed(AIController* controller) {
    SetMoveSpeed(controller, zero);
    SetVerticalSpeed(controller, zero);
}
#endif

#ifdef RANGE_FaceOwnerDirection
void FaceOwnerDirection(AIController* controller) {
    Vector forward;
    GetBasisAxis(controller->owner, forward, 2);
    SetDirectionVector(controller, forward);
}
#endif

#ifdef RANGE_GetInitialPatrolNode
JPSGeneralEntity* GetInitialPatrolNode(AIController* controller) {
    EntityView* node = 0;
    controller->ReadEntity(&properties[InitialPatrolNode]->fields[0], &node, 0);
    return static_cast<JPSGeneralEntity*>(node);
}
#endif

#ifdef RANGE_GetPatrolSpeed
float GetPatrolSpeed(AIController* controller) {
    float speed = zero;
    controller->ReadFloat(&properties[PatrolSpeed]->fields[0], &speed, 0);
    return speed;
}
#endif

#ifdef RANGE_GetPatrolAnimation
int GetPatrolAnimation(AIController* controller) {
    int variant = 0;
    controller->ReadInt(&properties[PatrolAnimVariant]->fields[0], &variant, 0);
    return variant;
}
#endif

#ifdef RANGE_GetShouldFacePlayer
PropertyByte GetShouldFacePlayer(AIController* controller) {
    PropertyByte face = 0;
    controller->ReadBool(&properties[ShouldFacePlayer]->fields[0], &face, 0);
    return face;
}
#endif

#ifdef RANGE_RefreshSpeed
void RefreshSpeed(AIController* controller) {
    PropertyInterface* motion = GetMotionController(controller->owner);
    float maximum = zero;
    if (motion)
        motion->ReadFloat(&maxMoveSpeed, &maximum, 0);
    float desired = zero;
    controller->ReadFloat(&properties[DesiredMoveSpeed]->fields[0], &desired, 0);
    float limit = maximum;
    double ratio = zero;
    if (limit > zero)
        ratio = desired / limit;
    controller->speedRatio = (float)ratio * negativeOne;
    UpdateDriver(controller->driver, controller->direction, zero, controller->speedRatio);
}
#endif
}
