#include "Components/PropertyStorage.h"

// These are the intermediate and concrete scalar constructors seen in retail
// order. The derived initializer runs before a property installs its own table.
typedef ValueStorage<float> FloatScalar;
typedef ValueStorage<PropertyByte> BoolScalar;
typedef ValueStorage<int> IntScalar;
typedef ValueStorage<unsigned> UnsignedScalar;
typedef ValueStorage<Name> NameScalar;
typedef ValueStorage<JPSGeneralEntity*> EntityScalar;
typedef ValueStorage<void*> ObjectScalar;
typedef ValueStorage<PropertyPair> Point2Scalar;
typedef ValueStorage<PropertyTriple> Point3Scalar;
typedef ValueStorage<PropertyMatrix> MatrixScalar;

#define PROPERTY_CTOR(key, type, init, assign)                     \
    extern const char Table_##key[];                         \
    type* init(type*);                                       \
    type* Construct_##key(type* self) {                      \
        init(self);                                          \
        self->dispatch = Table_##key;                        \
        assign                                               \
        return self;                                         \
    }

#define DERIVE_STORAGE(type, base) PROPERTY_CTOR(Derived##type, type, base, )
#define CONSTRUCT_PROPERTY(key, type) PROPERTY_CTOR(key, type, Construct_Derived##type, )
#define CONSTRUCT_BOOL(key, value) PROPERTY_CTOR(key, BoolScalar, Construct_DerivedBoolScalar, self->data = value;)
#define CONSTRUCT_FLOAT(key, value) PROPERTY_CTOR(key, FloatScalar, Construct_DerivedFloatScalar, self->data = value;)

extern "C" {
// Shared constants remain in the retail read-only section.
extern const float one, five;
extern const float slidingThreshold; // 0.0001
extern const float rotationVelocity; // 6.28
extern const float linearVelocity;   // 2
extern const float stopAcceleration; // 15
extern const float upGravity;        // -30
extern const float maxMoveSpeed;     // 6

#ifdef RANGE_ConstructGuardianManagerComponent_NumIdleGuardians
CONSTRUCT_PROPERTY(GuardianManagerComponent_NumIdleGuardians, IntScalar)
#endif

#ifdef RANGE_ConstructDerivedFloatScalar
DERIVE_STORAGE(FloatScalar, InitFloat)
DERIVE_STORAGE(IntScalar, InitInt)
DERIVE_STORAGE(BoolScalar, InitBool)
#endif

#ifdef RANGE_ConstructDynamicallyLitComponent_Dynamic_Light_Layers
CONSTRUCT_PROPERTY(DynamicallyLitComponent_Dynamic_Light_Layers, IntScalar)
CONSTRUCT_PROPERTY(DynamicallyLitComponent_LinkLightsOnceOnly, BoolScalar)
#endif

#ifdef RANGE_ConstructEntityTrackerComponent_BufferSize
CONSTRUCT_PROPERTY(EntityTrackerComponent_BufferSize, IntScalar)
#endif

#ifdef RANGE_ConstructJPSTransformationComponent_Bone_Scale_Multiplier
CONSTRUCT_PROPERTY(JPSTransformationComponent_Bone_Scale_Multiplier, FloatScalar)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Bone_Attach_Offset, Point3Scalar)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Bone_Attach_Rotate_Mode, IntScalar)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Bone_Attach_Name, NameScalar)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Parent_Entity, EntityScalar)
CONSTRUCT_FLOAT(JPSTransformationComponent_Unnamed_2B7C78, one)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Unnamed_2B7C6C, MatrixScalar)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Unnamed_2B7C60, Point3Scalar)
CONSTRUCT_FLOAT(JPSTransformationComponent_Unnamed_2B7C54, one)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Unnamed_2B7C48, MatrixScalar)
CONSTRUCT_PROPERTY(JPSTransformationComponent_Unnamed_2B7C3C, Point3Scalar)
#endif

#ifdef RANGE_ConstructJPSSceneGraphComponent_Use_Delta_Time
CONSTRUCT_BOOL(JPSSceneGraphComponent_Use_Delta_Time, true)
CONSTRUCT_PROPERTY(JPSSceneGraphComponent_Force_Update, BoolScalar)
CONSTRUCT_PROPERTY(JPSSceneGraphComponent_Scene_Root_Pointer, ObjectScalar)
CONSTRUCT_PROPERTY(JPSSceneGraphComponent_NIF_File_Path, NameScalar)
#endif

#ifdef RANGE_ConstructAudioControllerComponent_Effect_Enabled
CONSTRUCT_PROPERTY(AudioControllerComponent_Effect_Enabled, BoolScalar)
#endif

#ifdef RANGE_ConstructTeamComponent_CurrentTeam
CONSTRUCT_PROPERTY(TeamComponent_CurrentTeam, IntScalar)
#endif

#ifdef RANGE_ConstructLODComponent_LowLODUpdateFrequency
CONSTRUCT_FLOAT(LODComponent_LowLODUpdateFrequency, one)
CONSTRUCT_PROPERTY(LODComponent_High_LOD_Range, FloatScalar)
#endif

#ifdef RANGE_ConstructTargetableComponent_Bone_Target_Name
CONSTRUCT_PROPERTY(TargetableComponent_Bone_Target_Name, NameScalar)
CONSTRUCT_FLOAT(TargetableComponent_Target_Value, one)
#endif

#ifdef RANGE_ConstructPlayerPickupComponent_ShouldBob
CONSTRUCT_BOOL(PlayerPickupComponent_ShouldBob, true)
CONSTRUCT_PROPERTY(PlayerPickupComponent_AutoAttractSpeed, FloatScalar)
CONSTRUCT_PROPERTY(PlayerPickupComponent_AutoAttractRadius, FloatScalar)
CONSTRUCT_PROPERTY(PlayerPickupComponent_AutoAttracts, BoolScalar)
#endif

#ifdef RANGE_ConstructHealthComponent_InfiniteHealth
CONSTRUCT_PROPERTY(HealthComponent_InfiniteHealth, BoolScalar)
CONSTRUCT_PROPERTY(HealthComponent_Health, IntScalar)
#endif

#ifdef RANGE_ConstructRotatorComponent_Acceleration
CONSTRUCT_PROPERTY(RotatorComponent_Acceleration, FloatScalar)
CONSTRUCT_PROPERTY(RotatorComponent_Max_Speed, FloatScalar)
#endif

#ifdef RANGE_ConstructSplineKnotComponent_BranchPathTime
CONSTRUCT_PROPERTY(SplineKnotComponent_BranchPathTime, FloatScalar)
CONSTRUCT_PROPERTY(SplineKnotComponent_MainPathTime, FloatScalar)
CONSTRUCT_PROPERTY(SplineKnotComponent_BranchPathEntity, EntityScalar)
CONSTRUCT_PROPERTY(SplineKnotComponent_NextStopEntity, EntityScalar)
CONSTRUCT_PROPERTY(SplineKnotComponent_OutgoingHandle, Point3Scalar)
CONSTRUCT_PROPERTY(SplineKnotComponent_IncomingHandle, Point3Scalar)
#endif

#ifdef RANGE_ConstructSplineFollowerComponent_EaseInOut
CONSTRUCT_PROPERTY(SplineFollowerComponent_EaseInOut, BoolScalar)
CONSTRUCT_PROPERTY(SplineFollowerComponent_LookAtEntity, EntityScalar)
CONSTRUCT_PROPERTY(SplineFollowerComponent_RotationLimit, FloatScalar)
CONSTRUCT_PROPERTY(SplineFollowerComponent_OrientationType, IntScalar)
CONSTRUCT_PROPERTY(SplineFollowerComponent_InitialHoldTime, FloatScalar)
CONSTRUCT_PROPERTY(SplineFollowerComponent_InitialSpeed, FloatScalar)
#endif

#ifdef RANGE_ConstructAIBrainComponent_Alternate_Target
CONSTRUCT_PROPERTY(AIBrainComponent_Alternate_Target, EntityScalar)
#endif

#ifdef RANGE_ConstructTriggerPlaneComponent_TrackedEntity
CONSTRUCT_PROPERTY(TriggerPlaneComponent_TrackedEntity, EntityScalar)
CONSTRUCT_PROPERTY(TriggerPlaneComponent_Trigger_Plane_Size, Point2Scalar)
#endif

#ifdef RANGE_ConstructTriggerVolumeComponent_Number_Times
CONSTRUCT_PROPERTY(TriggerVolumeComponent_Number_Times, IntScalar)
CONSTRUCT_PROPERTY(TriggerVolumeComponent_Delay, FloatScalar)
#endif

#ifdef RANGE_ConstructBasicMotionControllerComponent_ApplyExternalVelocity
CONSTRUCT_BOOL(BasicMotionControllerComponent_ApplyExternalVelocity, true)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_SpeedToStartAutoSlidingOnLedges, slidingThreshold)
CONSTRUCT_PROPERTY(BasicMotionControllerComponent_Ground_UseFixedSpeeds, BoolScalar)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_InputRotationVelocity, rotationVelocity)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_InputLengthVelocity, one)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_InputLinearVelocity, linearVelocity)
CONSTRUCT_PROPERTY(BasicMotionControllerComponent_InputFilterType, IntScalar)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_MaxRelevantDistanceOffGround, five)
CONSTRUCT_PROPERTY(BasicMotionControllerComponent_Allow_Turn_Rate_Increase, BoolScalar)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_GroundControlAccelStop, stopAcceleration)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_GroundControlAccel, five)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_Character_Gravity_Up, upGravity)
CONSTRUCT_FLOAT(BasicMotionControllerComponent_Max_Move_Speed, maxMoveSpeed)
#endif

#ifdef RANGE_ConstructAnimationComponentGB_Start_Active
CONSTRUCT_PROPERTY(AnimationComponentGB_Start_Active, BoolScalar)
CONSTRUCT_PROPERTY(AnimationComponentGB_Active_Sequence_ID, UnsignedScalar)
#endif

#ifdef RANGE_ConstructUnknown_Unnamed_2B7D14
CONSTRUCT_PROPERTY(Unknown_Unnamed_2B7D14, BoolScalar)
CONSTRUCT_PROPERTY(Unknown_Unnamed_2B7D08, BoolScalar)
#endif

#ifdef RANGE_ConstructParentComponent_Bone_Attach_Offset_Deprecated
CONSTRUCT_PROPERTY(ParentComponent_Bone_Attach_Offset_Deprecated, Point3Scalar)
CONSTRUCT_PROPERTY(ParentComponent_Bone_Attach_Rotate_Mode_Deprecated, IntScalar)
CONSTRUCT_PROPERTY(ParentComponent_Bone_Attach_Name_Deprecated, NameScalar)
CONSTRUCT_PROPERTY(ParentComponent_Parent_Entity_Deprecated, EntityScalar)
#endif

#ifdef RANGE_ConstructPhysicsRigidBodyCharacterComponent_Entity_Height
CONSTRUCT_PROPERTY(PhysicsRigidBodyCharacterComponent_Entity_Height, IntScalar)
#endif

#ifdef RANGE_ConstructPhysicsRigidBodyDynamicComponent_Invulnerable_To_Crushing_Collision
CONSTRUCT_BOOL(PhysicsRigidBodyDynamicComponent_Invulnerable_To_Crushing_Collision, false)
CONSTRUCT_BOOL(PhysicsRigidBodyDynamicComponent_Kill_On_Crushing_Collision, true)
CONSTRUCT_PROPERTY(PhysicsRigidBodyDynamicComponent_Is_Mover, BoolScalar)
#endif

#ifdef RANGE_ConstructDerivedEntityScalar
DERIVE_STORAGE(EntityScalar, InitEntity)
DERIVE_STORAGE(Point3Scalar, InitTriple)
DERIVE_STORAGE(MatrixScalar, InitMatrix)
DERIVE_STORAGE(NameScalar, InitName)
DERIVE_STORAGE(ObjectScalar, InitObject)
DERIVE_STORAGE(UnsignedScalar, InitUnsigned)
DERIVE_STORAGE(Point2Scalar, InitPair)
#endif

#ifdef RANGE_ConstructPhysicsRigidBodyComponent_Use_Parent_Scene
CONSTRUCT_PROPERTY(PhysicsRigidBodyComponent_Use_Parent_Scene, BoolScalar)
CONSTRUCT_PROPERTY(PhysicsRigidBodyComponent_Is_Real, BoolScalar)
CONSTRUCT_PROPERTY(PhysicsRigidBodyComponent_Is_Painted, BoolScalar)
#endif
}
