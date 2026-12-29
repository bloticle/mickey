#include "Entities/ChildList.h"
#include "Entities/EntityProperties.h"
#include "Components/ShooterComponent.h"
#include "Components/Collider.h"
#include "Scripting/ScriptArgs.h"
#include "Entities/ActorView.h"

struct VisibleActor : Unresolved<0x100, 0x164, ComponentBase> {
    virtual unsigned char IsHidden() = 0;
};
struct Rotator : ComponentProperties {
    char unknown2C[0x20];
    bool reversed;
    char unknown4D;
    bool rotating;
};
struct SplineFollower {
    char unknown00[0x68];
    bool reversed;
    char unknown69[3];
    int progress;
    char unknown70[11];
    bool finished;
};
struct Trigger : Unresolved<0x310, 0x334, ComponentProperties> {
    virtual void Activate(EntityView*) = 0;
};
struct NamedActor : Unresolved<8, 0x20> {
    virtual ReturnedName GetName() = 0;
};
struct Constraint : ComponentProperties {
    char unknown2C[0x10];
    void* first;
    void* second;
};
struct Camera : Unresolved<0x310, 0x340, ComponentProperties> {
    virtual void Control(EntityView*, float) = 0;
    char unknown2C[0x10];
    EntityView* target;
    char unknown40[0x7C];
    Constraint* constraint;
};
struct MotionController : Disableable {
    char unknown04[0x214];
    unsigned flags;
};

extern "C" {
extern int expectedArgs;
MotionController* GetMotion(EntityView*);
void SetVelocity(MotionController*, const PropertyTriple&, bool);
Collider* GetPhysicsMotion(EntityView*);
const bool* GetMotionLock(Collider*);
extern const float radiansPerDegree, zero;
extern PropertyDescriptor* rotatorProperties[];
extern PropertyDescriptor* spawnerProperties[];
extern PropertyDescriptor* cameraProperties[];
Rotator* GetRotator(EntityView*);
SplineFollower* GetFollower(EntityView*);
ComponentProperties* GetSpawner(EntityView*);
void* GetVulnerability(EntityView*);
void SetVulnerability(void*, int, float);
void SetInitialSpeed(SplineFollower*, const float&);
void SetMaxSpeed(Rotator*, const float&);
void RotateTo(Rotator*, float);
int DisableEntity(EntityView*, bool);
void EnableMotion(EntityView*);
void DisableMotion(EntityView*);
void SetMotionDisabled(EntityView*, bool);
int HideEntity(EntityView*, bool);
void SetHidden(EntityView*, bool);
void SetCulled(EntityView*, bool);
void SetTimeScale(World*, float);
void PushFloat(ScriptArgs*, float);
float Distance(EntityView*, EntityView*);
Trigger* GetTrigger(EntityView*);
Trigger* GetAlternateTrigger(EntityView*);
Handle FindEntity(World*, const Name&);
Camera* GetCamera(EntityView*);
ComponentProperties* GetCameraControl(EntityView*);
EntityData* GetData(EntityView*);

inline EntityView* Player() {
    World* registry = world;
    Handle player = registry->player;
    return player.id == 0 ? 0 : Resolve(registry, player);
}

#ifdef RANGE_DisableEntity
int DisableEntity(EntityView* entity, bool disabled) {
    if (!entity) return 0;
    if (entity == Player() && disabled) return 0;
    Actor* actor = reinterpret_cast<Actor*>(entity);
    int count = actor->ComponentCount();
    for (int i = 0; i < count; ++i) {
        ActorComponent* component = actor->ComponentAt(i);
        if (component && component->CanDisable()) {
            Pausable* primary = static_cast<ActorComponentView*>(component);
            primary->SetDisabled(disabled);
        }
    }
    return 0;
}
#endif

#ifdef RANGE_CullHierarchy
__declspec(noinline) void SetCulled(EntityView* entity, bool culled) {
    if (!entity) return;
    ChildList* children = GetChildren(entity);
    if (children) {
        unsigned count = CountChildren(children);
        for (unsigned i = 0; i < count; ++i)
            SetCulled(ChildAt(children, i), culled);
    }
    EntityData* data = GetData(entity);
    if (data) {
        if (culled) data->flags |= 1;
        else data->flags &= ~1;
    }
}
#endif

#ifdef RANGE_HideEntity
int HideEntity(EntityView* entity, bool hide) {
    SetHidden(entity, hide);
    return 0;
}
#endif

#ifdef RANGE_MotionSwitch
__declspec(noinline) void SetMotionDisabled(EntityView*, bool);
void DisableMotion(EntityView* entity) { SetMotionDisabled(entity, true); }
void EnableMotion(EntityView* entity) { SetMotionDisabled(entity, false); }

void* GetSecondaryMotion(EntityView*);
void DisablePhysics(void*, bool);
void DisableSecondary(void*, bool);
void DisablePlayerMotion(MotionController*, bool);
void SetMotionDisabled(EntityView* entity, bool disabled) {
    if (!entity) return;
    void* physics = GetPhysicsMotion(entity);
    if (physics) DisablePhysics(physics, disabled);
    void* secondary = GetSecondaryMotion(entity);
    if (secondary) DisableSecondary(secondary, disabled);
    MotionController* controller = GetMotion(entity);
    if (controller) {
        if (entity == Player()) {
            DisablePlayerMotion(controller, disabled);
            if (!disabled) controller->flags |= 1;
            else controller->flags &= ~1;
        } else {
            controller->SetDisabled(disabled);
        }
    }
}
#endif

inline void CheckArguments(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

#ifdef RANGE_Script_Enable
int Script_Enable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Enable");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    DisableEntity(entity, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_Disable
int Script_Disable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Disable");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    DisableEntity(entity, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EnableMotion
int Script_EnableMotion(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "EnableMotion");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    EnableMotion(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DisableMotion
int Script_DisableMotion(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "DisableMotion");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    DisableMotion(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_Hide
int Script_Hide(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Hide");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    HideEntity(entity, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_Unhide
int Script_Unhide(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Unhide");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    HideEntity(entity, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetAppCulled
int Script_SetAppCulled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "SetAppCulled");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    SetCulled(entity, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ClearAppCulled
int Script_ClearAppCulled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "ClearAppCulled");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    SetCulled(entity, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_IsHidden
int Script_IsHidden(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "IsHidden");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (!entity) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    VisibleActor* actor = reinterpret_cast<VisibleActor*>(entity);
    PushBool(&args, actor->IsHidden() != 0);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetSpeed
int Script_SetSpeed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetSpeed");
    EntityView* entity;
    float speed;
    PopFloat(&args, speed);
    PopEntityPointer(&args, entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetPercentGameSpeed
int Script_SetPercentGameSpeed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "SetPercentGameSpeed");
    float scale;
    PopFloat(&args, scale);
    SetTimeScale(world, scale);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetReversed
int Script_SetReversed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetReversed");
    EntityView* entity;
    bool reversed;
    PopBool(&args, reversed);
    PopEntityPointer(&args, entity);
    if (entity) {
        Rotator* rotator = GetRotator(entity);
        if (rotator) rotator->reversed = reversed;
        SplineFollower* follower = GetFollower(entity);
        if (follower) {
            follower->reversed = reversed;
            follower->progress = 0;
            follower->finished = false;
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetVulnerability
int Script_SetVulnerability(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 3, "SetVulnerability");
    EntityView* entity;
    int type;
    float value;
    PopFloat(&args, value);
    PopInt(&args, type);
    PopEntityPointer(&args, entity);
    if (entity) {
        void* component = GetVulnerability(entity);
        if (component) SetVulnerability(component, type, value);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetSplineFollowerInitialSpeed
int Script_SetSplineFollowerInitialSpeed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetSplineFollowerInitialSpeed");
    EntityView* entity;
    float speed;
    PopFloat(&args, speed);
    PopEntityPointer(&args, entity);
    if (entity) {
        SplineFollower* component = GetFollower(entity);
        if (component) SetInitialSpeed(component, speed);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetRotatorMaxSpeed
int Script_SetRotatorMaxSpeed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetRotatorMaxSpeed");
    EntityView* entity;
    float speed;
    PopFloat(&args, speed);
    PopEntityPointer(&args, entity);
    if (entity) {
        Rotator* component = GetRotator(entity);
        if (component) SetMaxSpeed(component, speed);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetShooterSpeed
int Script_SetShooterSpeed(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetShooterSpeed");
    EntityView* entity;
    float speed;
    PopFloat(&args, speed);
    PopEntityPointer(&args, entity);
    if (entity) {
        ComponentProperties* component = GetShooter(entity);
        if (component) component->WriteFloat(&shooterProperties.speed->fields[0], speed, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetDeliveryMethod
int Script_SetDeliveryMethod(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetDeliveryMethod");
    EntityView* entity;
    int deliveryMethod;
    PopInt(&args, deliveryMethod);
    PopEntityPointer(&args, entity);
    if (entity) {
        ComponentProperties* component = GetShooter(entity);
        if (component) component->WriteInt(&shooterProperties.deliveryMethod->fields[0], deliveryMethod, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetTarget
int Script_SetTarget(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetTarget");
    EntityView* entity;
    EntityView* target;
    PopEntityPointer(&args, target);
    PopEntityPointer(&args, entity);
    if (entity) {
        ComponentProperties* component = GetShooter(entity);
        if (component) component->WriteEntity(&shooterProperties.target->fields[0], target, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetSpawnDelay
int Script_SetSpawnDelay(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "SetSpawnDelay");
    EntityView* entity;
    float delay;
    PopFloat(&args, delay);
    PopEntityPointer(&args, entity);
    if (entity) {
        ComponentProperties* component = GetSpawner(entity);
        if (component) component->WriteFloat(&spawnerProperties[6]->fields[0], delay, 0);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StartRotateToPosition
int Script_StartRotateToPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "StartRotateToPosition");
    EntityView* entity;
    float degrees;
    PopFloat(&args, degrees);
    PopEntityPointer(&args, entity);
    if (entity) {
        Rotator* rotator = GetRotator(entity);
        if (rotator) {
            float angle = degrees;
            rotator->rotating = true;
            float radians = radiansPerDegree * angle;
            rotator->WriteFloat(&rotatorProperties[9]->fields[0], radians, 0);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StopRotateToPosition
int Script_StopRotateToPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "StopRotateToPosition");
    EntityView* entity;
    float degrees;
    PopFloat(&args, degrees);
    PopEntityPointer(&args, entity);
    if (entity) {
        Rotator* rotator = GetRotator(entity);
        if (rotator) {
            rotator->rotating = false;
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_InstantRotateToPosition
int Script_InstantRotateToPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "InstantRotateToPosition");
    EntityView* entity;
    float degrees;
    PopFloat(&args, degrees);
    PopEntityPointer(&args, entity);
    if (entity) {
        Rotator* rotator = GetRotator(entity);
        if (rotator) {
            RotateTo(rotator, radiansPerDegree * degrees);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_Trigger
int Script_Trigger(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Trigger");
    EntityView* entity;
    Name name = {emptyName};
    PopName(&args, name);
    PopEntityPointer(&args, entity);
    if (entity) {
        Trigger* trigger = GetTrigger(entity);
        if (!trigger) trigger = GetAlternateTrigger(entity);
        if (trigger) {
            Handle handle = FindEntity(world, name);
            World* registry = world;
            trigger->Activate(handle.id == 0 ? 0 : Resolve(registry, handle));
        }
    }
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetDistanceBetweenEntities
int Script_GetDistanceBetweenEntities(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Script_GetDistanceBetweenEntities");
    Handle first, second;
    PopHandle(&args, second);
    PopHandle(&args, first);
    Handle from(Handle::ForWrite);
    Handle to = second;
    World* registry = world;
    from = first;
    EntityView* a = from.id == 0 ? 0 : Resolve(registry, from);
    EntityView* b = to.id == 0 ? 0 : Resolve(registry, to);
    PushFloat(&args, Distance(a, b));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_StartCamControl
int Script_StartCamControl(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StartCameraControl");
    EntityView* target;
    PopEntityPointer(&args, target);
    if (target) {
        ReturnedName name = reinterpret_cast<NamedActor*>(target)->GetName();
        World* registry = world;
        Handle handle = registry->player;
        EntityView* player = handle.id == 0 ? 0 : Resolve(registry, handle);
        if (player) {
            Camera* camera = GetCamera(player);
            if (camera) {
                float blend = zero;
                ComponentProperties* control = GetCameraControl(target);
                if (control) control->ReadFloat(&cameraProperties[1]->fields[0], &blend, 0);
                camera->Control(target, blend);
            }
        }
        ReleaseName(&name);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StopCamControl
int Script_StopCamControl(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "StopCameraControl");
    EntityView* target;
    PopEntityPointer(&args, target);
    World* registry = world;
    Handle handle = registry->player;
    EntityView* player = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (player) {
        Camera* camera = GetCamera(player);
        if (camera) {
            float blend = zero;
            if (target) {
                ComponentProperties* control = GetCameraControl(target);
                if (control) control->ReadFloat(&cameraProperties[1]->fields[0], &blend, 0);
            }
            camera->Control(0, blend);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ZeroCharacterVelocity
int Script_ZeroCharacterVelocity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "ZeroCharacterVelocity");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    MotionController* controller = GetMotion(entity);
    if (controller) {
        PropertyTriple velocity = {zero, zero, zero};
        SetVelocity(controller, velocity, true);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

// Retail uses paired negation. Unary minus on Pair crashes this compiler.
#ifdef DRAFT_Script_Reverse
int Script_Reverse(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "Reverse", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (entity) {
        Collider* collider = GetPhysicsMotion(entity);
        if (collider && !*GetMotionLock(collider)) {
            Body* body = collider->GetBody(0);
            if (body) {
                Velocity linear;
                linear.xy = body->linear.xy * (Pair)-1.0f;
                linear.zw = body->linear.zw * (Pair)-1.0f;
                ActivateBody(body);
                reinterpret_cast<Motion*>(body->motion)->SetLinearVelocity(linear);

                Velocity angular;
                angular.xy = body->angular.xy * (Pair)-1.0f;
                angular.zw = body->angular.zw * (Pair)-1.0f;
                ActivateBody(body);
                reinterpret_cast<Motion*>(body->motion)->SetAngularVelocity(angular);
            }
        }
        Rotator* rotator = GetRotator(entity);
        if (rotator) rotator->reversed = !rotator->reversed;
        SplineFollower* follower = GetFollower(entity);
        if (follower) {
            follower->reversed = !follower->reversed;
            follower->progress = 0;
            follower->finished = false;
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

Constraint* GetConstraint(EntityView*);
void SetEndpoints(Constraint*, EntityView*, EntityView*);
EntityView* FirstEndpoint(Constraint*);
EntityView* SecondEndpoint(Constraint*);

#ifdef RANGE_ConstraintEndpoints
EntityView* GetOwner(void*);

EntityView* FirstEndpoint(Constraint* constraint) {
    return GetOwner(constraint->first);
}

EntityView* SecondEndpoint(Constraint* constraint) {
    return GetOwner(constraint->second);
}
#endif

#ifdef RANGE_Script_SetConstraintEntities
int Script_SetConstraintEntities(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 2, "SetConstraintEntities", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    EntityView* owner = 0;
    EntityView* first = 0;
    EntityView* second = 0;
    int count = Count(&args);
    if (count > 2) {
        second = 0;
        PopEntityPointer(&args, second);
    }
    if (count > 1) {
        first = 0;
        PopEntityPointer(&args, first);
    }
    if (count > 0) {
        owner = 0;
        PopEntityPointer(&args, owner);
    }
    Constraint* constraint = GetConstraint(owner);
    if (constraint) SetEndpoints(constraint, first, second);
    EntityView* player = Player();
    if (player && (first == player || second == player)) {
        Camera* camera = GetCamera(player);
        if (camera) camera->constraint = constraint;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetConstraintEntity
int Script_GetConstraintEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "GetConstraintEntity");
    Handle owner, endpoint;
    PopHandle(&args, endpoint);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (entity) {
        Constraint* constraint = GetConstraint(entity);
        if (constraint) {
            registry = world;
            EntityView* current = endpoint.id == 0 ? 0 : Resolve(registry, endpoint);
            EntityView* other = current == FirstEndpoint(constraint)
                              ? SecondEndpoint(constraint) : FirstEndpoint(constraint);
            Handle result = HandleFor(other);
            PushHandle(&args, result);
            ReleaseArgs(&args, -1);
            return 1;
        }
    }
    PushInt(&args, 0);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#if defined(DRAFT_Script_SetPhysicsVelocity) || defined(DRAFT_Script_ApplyAngularImpulse) || defined(DRAFT_Script_ApplyTorque)
// This lookup adjusts the component interface by 20 bytes. The body-list
// lookup in Reverse uses a different view.
struct PhysicsSlotsC0 : Unresolved<8, 0xC0> {};
struct PhysicsSlots180 : Unresolved<0xC0, 0x180, PhysicsSlotsC0> {};
struct PhysicsSlots240 : Unresolved<0x180, 0x240, PhysicsSlots180> {};
struct PhysicsSlots300 : Unresolved<0x240, 0x300, PhysicsSlots240> {};
struct PhysicsController : Unresolved<0x300, 0x39C, PhysicsSlots300> {
    virtual void SetVelocity(const Velocity&) = 0;
    char unknown04[0x24];
    JPSGeneralEntity* owner;
};
PhysicsController* GetPhysicsController(EntityView*);
void ApplyAngularImpulse(PhysicsController*, const Velocity&);
void ApplyTorque(PhysicsController*, const Velocity&, float);
float JPSGeneralEntity_GetDeltaTime(JPSGeneralEntity*);

inline EntityView* ReadPhysicsVector(ScriptArgs& args, Velocity& vector) {
    EntityView* entity;
    float x, y, z;
    PopFloat(&args, z);
    PopFloat(&args, y);
    PopFloat(&args, x);
    PopEntityPointer(&args, entity);
    vector.x = x;
    vector.y = y;
    vector.z = z;
    vector.w = zero;
    return entity;
}
#endif

#ifdef DRAFT_Script_SetPhysicsVelocity
int Script_SetPhysicsVelocity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 4, "SetPhysicsVelocity", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    Velocity velocity;
    EntityView* entity = ReadPhysicsVector(args, velocity);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PhysicsController* controller = GetPhysicsController(entity);
    if (controller)
        controller->SetVelocity(velocity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef DRAFT_Script_ApplyAngularImpulse
int Script_ApplyAngularImpulse(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 4, "ApplyAngularImpulse", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    Velocity impulse;
    EntityView* entity = ReadPhysicsVector(args, impulse);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PhysicsController* controller = GetPhysicsController(entity);
    if (controller)
        ApplyAngularImpulse(controller, impulse);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef DRAFT_Script_ApplyTorque
int Script_ApplyTorque(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 4, "ApplyTorque", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    Velocity torque;
    EntityView* entity = ReadPhysicsVector(args, torque);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PhysicsController* controller = GetPhysicsController(entity);
    if (controller)
        ApplyTorque(controller, torque, JPSGeneralEntity_GetDeltaTime(controller->owner));
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

extern const float zeroScalar;

#ifdef RANGE_Script_GetCamera
int Script_GetCamera(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Call_GetCamera", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        EntityView* target = 0;
        Camera* camera = GetCamera(entity);
        if (camera) target = camera->target;
        PushHandle(&args, HandleFor(target));
        ReleaseArgs(&args, -1);
        return 1;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetPropertyScalar
int Script_GetPropertyScalar(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Call_GetPropertyScalar", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name property = {emptyName};
    PopName(&args, property);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseName(&property);
        ReleaseArgs(&args, -1);
        return 0;
    }
    float value = zeroScalar;
    static_cast<EntityReader*>(entity)->ReadFloat(property, value, 0);
    PushFloat(&args, value);
    ReleaseName(&property);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
