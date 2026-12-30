#include "Name.h"

extern "C" {
struct TaskManager;
extern TaskManager* taskManager;
void AddDependency(TaskManager*, int, const Name&, const Name&);

#define RegisterPair(first, second) do { \
    before = first; \
    after = second; \
    for (phase = 0; phase <= 5; ++phase) { \
        Name from = {Intern(before)}; \
        Name to = {Intern(after)}; \
        AddDependency(taskManager, phase, from, to); \
        ReleaseName(&to); \
        ReleaseName(&from); \
    } \
} while (0)

#define LinkUpdates(first, second) do { \
    int phase; \
    const char *before, *after; \
    RegisterPair(first, second); \
} while (0)

#ifdef RANGE_RegisterUpdateDependencies
void RegisterUpdateDependencies() {
    // The first dependency has a different local declaration order in the Wii build.
    {
        const char *before, *after;
        int phase;
        RegisterPair("AnimationComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    }

    LinkUpdates("PhysicsRigidBodyCharacterComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");

    LinkUpdates("PhysicsRigidBodyPhantomShapeComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");

    LinkUpdates("AnimationComponentGB::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");

    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "BasicPlayerControllerComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "BasicAIControllerComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "RadialEffectComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "PhysicsJigsawComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("BasicMotionControllerComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");

    LinkUpdates("JPSCameraComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");

    LinkUpdates("JPSSceneGraphComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("JPSSceneGraphComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");

    LinkUpdates("LODComponent::TaskManager_UpdateCallback", "BasicMotionControllerComponent::TaskManager_UpdateCallback");

    LinkUpdates("ParticleSystemControllerComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("ParticleSystemControllerComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("ParticleSystemControllerComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("ParticleSystemControllerComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");

    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");

    LinkUpdates("AnimationComponent::TaskManager_GeneratePose", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("AnimationComponent::TaskManager_UpdateTransforms", "AnimationComponent::TaskManager_GeneratePose");

    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("PhysicsJigsawComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");

    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "PhysicsJigsawComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "PhysicsPhantomComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("PlayerPickupComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");

    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "PhysicsJigsawComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("PressurePlateComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");

    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "PhysicsJigsawComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("ProjectileComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");

    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "PhysicsPhantomComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("PuddleComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");

    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");
    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("RotatorComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");

    LinkUpdates("ShooterComponent::TaskManager_UpdateCallback", "TemplateSpawnerComponent::TaskManager_UpdateCallback");

    LinkUpdates("SplineFollowerComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("SplineFollowerComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("SplineFollowerComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("SplineFollowerComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");

    LinkUpdates("TriggerPlaneComponent::TaskManager_UpdateCallback", "TriggerVolumeComponent::TaskManager_UpdateCallback");

    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "PhysicsRigidBodyDynamicComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "PhysicsJigsawComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateTransforms");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "PhysicsPhantomComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("TriggerVolumeComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");

    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "JPSSceneGraphComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "AnimationComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "AnimationComponentGB::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "JPSCameraComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "ParentComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "JPSTransformationComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "PhysicsPhantomComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "RotatorComponent::TaskManager_UpdateCallback");
    LinkUpdates("WeaponComponent::TaskManager_UpdateCallback", "SplineFollowerComponent::TaskManager_UpdateCallback");

    LinkUpdates("MickeyPlayerControllerComponent::TaskManager_UpdateCallback", "BasicPlayerControllerComponent::TaskManager_UpdateCallback");

    LinkUpdates("MickeyPlayerMotionControllerComponent::TaskManager_UpdateCallback", "MickeyPlayerControllerComponent::TaskManager_UpdateCallback");
    LinkUpdates("MickeyPlayerMotionControllerComponent::TaskManager_UpdateCallback", "BasicMotionControllerComponent::TaskManager_UpdateCallback");

    LinkUpdates("OutlinableHealthComponent::TaskManager_UpdateCallback", "HealthComponent::TaskManager_UpdateCallback");
}
#endif
}
