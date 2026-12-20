#include "Components/ComponentHeader.h"

// Secondary-interface entries adjust the object and tail-call the concrete
// implementation. Name getters also forward the caller's result storage.
inline ComponentHeader* Owner(InterfaceStorage* interface) {
    char* address = reinterpret_cast<char*>(interface);
    return reinterpret_cast<ComponentHeader*>(address - 8);
}

struct PropertyNameSet;
struct RenderingContext;
struct ErrorInterface;
struct AssetManager;

#define FORWARD(owner, method) ROUTE_##method(owner##_Via##method, owner##_##method)
#define ROUTE0(via, target, R) \
    R target(ComponentHeader*); \
    R via(InterfaceStorage* self) { return target(Owner(self)); }
#define ROUTE1(via, target, R, A) \
    R target(ComponentHeader*, A); \
    R via(InterfaceStorage* self, A a) { return target(Owner(self), a); }
#define ROUTE2(via, target, R, A, B) \
    R target(ComponentHeader*, A, B); \
    R via(InterfaceStorage* self, A a, B b) { return target(Owner(self), a, b); }
#define ROUTE3(via, target, R, A, B, C) \
    R target(ComponentHeader*, A, B, C); \
    R via(InterfaceStorage* self, A a, B b, C c) { return target(Owner(self), a, b, c); }

#define NAME_RESULT(via, target) \
    Name* target(Name*, ComponentHeader*); \
    Name* via(Name* out, InterfaceStorage* self) { return target(out, Owner(self)); }

#define ROUTE_Destroy(v,t) ROUTE1(v,t,ComponentHeader*,int)
#define ROUTE_AddReference(v,t) ROUTE0(v,t,void)
#define ROUTE_RemoveReference(v,t) ROUTE0(v,t,void)
#define ROUTE_GetClassName(v,t) NAME_RESULT(v,t)
#define ROUTE_GetName(v,t) NAME_RESULT(v,t)
#define ROUTE_SetName(v,t) ROUTE1(v,t,int,const Name*)
#define ROUTE_GetTemplateID(v,t) ROUTE0(v,t,unsigned)
#define ROUTE_SetTemplateID(v,t) ROUTE1(v,t,int,const unsigned*)
// Initialize precedes Update on Wii. The parameter types are provisional.
#define ROUTE_Initialize(v,t) ROUTE3(v,t,void,InterfaceStorage*,ErrorInterface*,AssetManager*)
#define ROUTE_Update(via, target) \
    void target(ComponentHeader*, InterfaceStorage*, float, ErrorInterface*, AssetManager*); \
    void via(InterfaceStorage* self, InterfaceStorage* parent, float time, ErrorInterface* errors, AssetManager* assets) { \
        target(Owner(self), parent, time, errors, assets); \
    }
#define ROUTE_BuildVisibleSet(v,t) ROUTE2(v,t,void,RenderingContext*,ErrorInterface*)
#define ROUTE_GetPropertyNames(v,t) ROUTE1(v,t,void,PropertyNameSet*)
#define ROUTE_CanResetProperty(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_ResetProperty(v,t) ROUTE1(v,t,int,const Name*)
#define ROUTE_MakePropertyUnique(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_SupportsAddition(v,t) ROUTE0(v,t,int)
#define ROUTE_AddProperty(via, target) \
    int target(ComponentHeader*, const Name*, const Name*, const Name*, const Name*, const Name*); \
    int via(InterfaceStorage* self, const Name* name, const Name* display, const Name* primitive, \
            const Name* semantic, const Name* description) { \
        return target(Owner(self), name, display, primitive, semantic, description); \
    }
#define ROUTE_MakeCollection(v,t) ROUTE2(v,t,int,const Name*,bool)
#define ROUTE_RemoveProperty(v,t) ROUTE1(v,t,int,const Name*)
#define ROUTE_GetDisplayName(v,t) ROUTE2(v,t,int,const Name*,Name*)
#define ROUTE_SetDisplayName(v,t) ROUTE2(v,t,int,const Name*,const Name*)
#define ROUTE_GetPrimitiveType(v,t) ROUTE2(v,t,int,const Name*,Name*)
#define ROUTE_SetPrimitiveType(v,t) ROUTE2(v,t,int,const Name*,const Name*)
#define ROUTE_GetSemanticType(v,t) ROUTE2(v,t,int,const Name*,Name*)
#define ROUTE_SetSemanticType(v,t) ROUTE2(v,t,int,const Name*,const Name*)
#define ROUTE_GetDescription(v,t) ROUTE2(v,t,int,const Name*,Name*)
#define ROUTE_SetDescription(v,t) ROUTE2(v,t,int,const Name*,const Name*)
#define ROUTE_GetCategory(v,t) ROUTE2(v,t,int,const Name*,Name*)
#define ROUTE_IsPropertyReadOnly(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_IsPropertyUnique(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_IsPropertySerializable(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_IsPropertyInheritable(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_IsExternalAssetPath(v,t) ROUTE3(v,t,int,const Name*,unsigned,PropertyByte*)
#define ROUTE_GetElementCount(v,t) ROUTE2(v,t,int,const Name*,unsigned*)
#define ROUTE_SetElementCount(v,t) ROUTE3(v,t,int,const Name*,unsigned,PropertyByte*)
#define ROUTE_IsCollection(v,t) ROUTE2(v,t,int,const Name*,PropertyByte*)
#define ROUTE_ReadFloat(v,t) ROUTE3(v,t,int,const Name*,float*,unsigned)
#define ROUTE_ReadBool(v,t) ROUTE3(v,t,int,const Name*,PropertyByte*,unsigned)
#define ROUTE_ReadInt(v,t) ROUTE3(v,t,int,const Name*,int*,unsigned)
#define ROUTE_ReadUnsigned(v,t) ROUTE3(v,t,int,const Name*,unsigned*,unsigned)
#define ROUTE_ReadShort(v,t) ROUTE3(v,t,int,const Name*,short*,unsigned)
#define ROUTE_ReadUShort(v,t) ROUTE3(v,t,int,const Name*,PropertyUShort*,unsigned)
#define ROUTE_ReadName(v,t) ROUTE3(v,t,int,const Name*,Name*,unsigned)
#define ROUTE_ReadPoint2(v,t) ROUTE3(v,t,int,const Name*,PropertyPair*,unsigned)
#define ROUTE_ReadPoint3(v,t) ROUTE3(v,t,int,const Name*,PropertyTriple*,unsigned)
#define ROUTE_ReadRotation(v,t) ROUTE3(v,t,int,const Name*,PropertyQuad*,unsigned)
#define ROUTE_ReadMatrix(v,t) ROUTE3(v,t,int,const Name*,PropertyMatrix*,unsigned)
#define ROUTE_ReadColor(v,t) ROUTE3(v,t,int,const Name*,PropertyTriple*,unsigned)
#define ROUTE_ReadColorA(v,t) ROUTE3(v,t,int,const Name*,PropertyQuad*,unsigned)
#define ROUTE_ReadObject(v,t) ROUTE3(v,t,int,const Name*,unsigned*,unsigned)
#define ROUTE_ReadEntity(v,t) ROUTE3(v,t,int,const Name*,EntityView**,unsigned)
#define ROUTE_WriteFloat(v,t) ROUTE3(v,t,int,const Name*,float,unsigned)
#define ROUTE_WriteBool(v,t) ROUTE3(v,t,int,const Name*,PropertyByte,unsigned)
#define ROUTE_WriteInt(v,t) ROUTE3(v,t,int,const Name*,int,unsigned)
#define ROUTE_WriteUnsigned(v,t) ROUTE3(v,t,int,const Name*,unsigned,unsigned)
// Keep the full register value here. Retail does not sign-extend it again.
#define ROUTE_WriteShort(v,t) ROUTE3(v,t,int,const Name*,int,unsigned)
#define ROUTE_WriteUShort(v,t) ROUTE3(v,t,int,const Name*,PropertyUShort,unsigned)
#define ROUTE_WriteName(v,t) ROUTE3(v,t,int,const Name*,const Name*,unsigned)
#define ROUTE_WritePoint2(v,t) ROUTE3(v,t,int,const Name*,const PropertyPair*,unsigned)
#define ROUTE_WritePoint3(v,t) ROUTE3(v,t,int,const Name*,const PropertyTriple*,unsigned)
#define ROUTE_WriteRotation(v,t) ROUTE3(v,t,int,const Name*,const PropertyQuad*,unsigned)
#define ROUTE_WriteMatrix(v,t) ROUTE3(v,t,int,const Name*,const PropertyMatrix*,unsigned)
#define ROUTE_WriteColor(v,t) ROUTE3(v,t,int,const Name*,const PropertyTriple*,unsigned)
#define ROUTE_WriteColorA(v,t) ROUTE3(v,t,int,const Name*,const PropertyQuad*,unsigned)
#define ROUTE_WriteObject(v,t) ROUTE3(v,t,int,const Name*,unsigned,unsigned)
#define ROUTE_WriteEntity(v,t) ROUTE3(v,t,int,const Name*,EntityView*,unsigned)
#define ROUTE_ReadPointer(v,t) ROUTE3(v,t,int,const Name*,void**,unsigned)
#define ROUTE_WritePointer(v,t) ROUTE3(v,t,int,const Name*,const void*,unsigned)

extern "C" {

#ifdef Forward_GuardianManagerComponent_GetPropertyNames
FORWARD(GuardianManagerComponent, GetPropertyNames)
FORWARD(GuardianManagerComponent, Update)
FORWARD(GuardianManagerComponent, Initialize)
FORWARD(GuardianManagerComponent, GetClassName)
FORWARD(GuardianManagerComponent, Destroy)
#endif

#ifdef Forward_MickeyPlayerControllerComponent_GetPropertyNames
FORWARD(MickeyPlayerControllerComponent, GetPropertyNames)
FORWARD(MickeyPlayerControllerComponent, Update)
FORWARD(MickeyPlayerControllerComponent, Initialize)
FORWARD(MickeyPlayerControllerComponent, GetClassName)
FORWARD(MickeyPlayerControllerComponent, Destroy)
#endif

#ifdef Forward_Cursor3DComponent_GetPropertyNames
FORWARD(Cursor3DComponent, GetPropertyNames)
FORWARD(Cursor3DComponent, Update)
FORWARD(Cursor3DComponent, Initialize)
FORWARD(Cursor3DComponent, GetClassName)
FORWARD(Cursor3DComponent, Destroy)
#endif

#ifdef Forward_CameraOverrideComponent_GetPropertyNames
FORWARD(CameraOverrideComponent, GetPropertyNames)
FORWARD(CameraOverrideComponent, Update)
FORWARD(CameraOverrideComponent, Initialize)
FORWARD(CameraOverrideComponent, GetClassName)
FORWARD(CameraOverrideComponent, Destroy)
#endif

#ifdef Forward_MickeyPlayerMotionControllerComponent_GetPropertyNames
FORWARD(MickeyPlayerMotionControllerComponent, GetPropertyNames)
FORWARD(MickeyPlayerMotionControllerComponent, Update)
FORWARD(MickeyPlayerMotionControllerComponent, Initialize)
FORWARD(MickeyPlayerMotionControllerComponent, GetClassName)
FORWARD(MickeyPlayerMotionControllerComponent, Destroy)
#endif

#ifdef Forward_OutlinableHealthComponent_GetPropertyNames
FORWARD(OutlinableHealthComponent, GetPropertyNames)
FORWARD(OutlinableHealthComponent, Update)
FORWARD(OutlinableHealthComponent, Initialize)
FORWARD(OutlinableHealthComponent, GetClassName)
FORWARD(OutlinableHealthComponent, Destroy)
#endif

#ifdef Forward_DeathRewardComponent_GetPropertyNames
FORWARD(DeathRewardComponent, GetPropertyNames)
FORWARD(DeathRewardComponent, Initialize)
FORWARD(DeathRewardComponent, GetClassName)
FORWARD(DeathRewardComponent, Destroy)
#endif

#ifdef Forward_StimulusSpawnerComponent_GetPropertyNames
FORWARD(StimulusSpawnerComponent, GetPropertyNames)
FORWARD(StimulusSpawnerComponent, Initialize)
FORWARD(StimulusSpawnerComponent, GetClassName)
FORWARD(StimulusSpawnerComponent, Destroy)
#endif

#ifdef Forward_GuardianControllerComponent_GetPropertyNames
FORWARD(GuardianControllerComponent, GetPropertyNames)
FORWARD(GuardianControllerComponent, Update)
FORWARD(GuardianControllerComponent, Initialize)
FORWARD(GuardianControllerComponent, GetClassName)
FORWARD(GuardianControllerComponent, Destroy)
#endif

#ifdef Forward_MoodComponent_GetPropertyNames
FORWARD(MoodComponent, GetPropertyNames)
FORWARD(MoodComponent, Update)
FORWARD(MoodComponent, Initialize)
FORWARD(MoodComponent, GetClassName)
FORWARD(MoodComponent, Destroy)
#endif

#ifdef Forward_ComponentBase_WriteFloat
FORWARD(ComponentBase, WriteFloat)
FORWARD(ComponentBase, WriteBool)
FORWARD(ComponentBase, WriteInt)
FORWARD(ComponentBase, WriteUnsigned)
FORWARD(ComponentBase, WriteShort)
FORWARD(ComponentBase, WriteUShort)
FORWARD(ComponentBase, WriteName)
FORWARD(ComponentBase, WritePoint2)
FORWARD(ComponentBase, WritePoint3)
FORWARD(ComponentBase, WriteRotation)
FORWARD(ComponentBase, WriteMatrix)
FORWARD(ComponentBase, WriteColor)
FORWARD(ComponentBase, WriteColorA)
FORWARD(ComponentBase, WriteObject)
FORWARD(ComponentBase, WriteEntity)
FORWARD(ComponentBase, WritePointer)
FORWARD(ComponentBase, ReadFloat)
FORWARD(ComponentBase, ReadBool)
FORWARD(ComponentBase, ReadInt)
FORWARD(ComponentBase, ReadUnsigned)
FORWARD(ComponentBase, ReadShort)
FORWARD(ComponentBase, ReadUShort)
FORWARD(ComponentBase, ReadName)
FORWARD(ComponentBase, ReadPoint2)
FORWARD(ComponentBase, ReadPoint3)
FORWARD(ComponentBase, ReadRotation)
FORWARD(ComponentBase, ReadMatrix)
FORWARD(ComponentBase, ReadColor)
FORWARD(ComponentBase, ReadColorA)
FORWARD(ComponentBase, ReadObject)
FORWARD(ComponentBase, ReadEntity)
FORWARD(ComponentBase, ReadPointer)
FORWARD(ComponentBase, IsCollection)
FORWARD(ComponentBase, SetElementCount)
FORWARD(ComponentBase, GetElementCount)
FORWARD(ComponentBase, IsExternalAssetPath)
FORWARD(ComponentBase, IsPropertyInheritable)
FORWARD(ComponentBase, IsPropertySerializable)
FORWARD(ComponentBase, IsPropertyUnique)
FORWARD(ComponentBase, IsPropertyReadOnly)
FORWARD(ComponentBase, GetCategory)
FORWARD(ComponentBase, SetDescription)
FORWARD(ComponentBase, GetDescription)
FORWARD(ComponentBase, SetSemanticType)
FORWARD(ComponentBase, GetSemanticType)
FORWARD(ComponentBase, SetPrimitiveType)
FORWARD(ComponentBase, GetPrimitiveType)
FORWARD(ComponentBase, SetDisplayName)
FORWARD(ComponentBase, GetDisplayName)
FORWARD(ComponentBase, RemoveProperty)
FORWARD(ComponentBase, MakeCollection)
FORWARD(ComponentBase, AddProperty)
FORWARD(ComponentBase, SupportsAddition)
FORWARD(ComponentBase, MakePropertyUnique)
FORWARD(ComponentBase, ResetProperty)
FORWARD(ComponentBase, CanResetProperty)
FORWARD(BoneScalerComponent, GetPropertyNames)
FORWARD(ComponentBase, BuildVisibleSet)
FORWARD(ComponentBase, Update)
FORWARD(BoneScalerComponent, Initialize)
FORWARD(ComponentBase, SetName)
FORWARD(ComponentBase, GetName)
FORWARD(ComponentBase, SetTemplateID)
FORWARD(ComponentBase, GetTemplateID)
FORWARD(BoneScalerComponent, GetClassName)
FORWARD(ComponentBase, RemoveReference)
FORWARD(ComponentBase, AddReference)
FORWARD(BoneScalerComponent, Destroy)
#endif

#ifdef Forward_ComponentBase_GetPropertyNames
FORWARD(ComponentBase, GetPropertyNames)
FORWARD(ComponentBase, Initialize)
FORWARD(ComponentBase, GetClassName)
FORWARD(ComponentBase, Destroy)
#endif

#ifdef Forward_AnimationComponentGB_ReadUnsigned
FORWARD(AnimationComponentGB, ReadUnsigned)
FORWARD(AnimationComponentGB, ReadName)
FORWARD(AnimationComponentGB, GetElementCount)
FORWARD(AnimationComponentGB, IsPropertySerializable)
FORWARD(AnimationComponentGB, GetPropertyNames)
FORWARD(AnimationComponentGB, BuildVisibleSet)
FORWARD(AnimationComponentGB, Update)
FORWARD(AnimationComponentGB, Initialize)
FORWARD(AnimationComponentGB, GetClassName)
FORWARD(AnimationComponentGB, Destroy)
#endif

#ifdef Forward_ArsenalComponent_GetPropertyNames
FORWARD(ArsenalComponent, GetPropertyNames)
FORWARD(ArsenalComponent, Initialize)
FORWARD(ArsenalComponent, GetClassName)
FORWARD(ArsenalComponent, Destroy)
#endif

#ifdef Forward_BasicAIControllerComponent_GetPropertyNames
FORWARD(BasicAIControllerComponent, GetPropertyNames)
FORWARD(BasicAIControllerComponent, Update)
FORWARD(BasicAIControllerComponent, GetClassName)
FORWARD(BasicAIControllerComponent, Destroy)
#endif

#ifdef Forward_BasicPlayerControllerComponent_GetPropertyNames
FORWARD(BasicPlayerControllerComponent, GetPropertyNames)
FORWARD(BasicPlayerControllerComponent, Update)
FORWARD(BasicPlayerControllerComponent, Initialize)
FORWARD(BasicPlayerControllerComponent, GetClassName)
FORWARD(BasicPlayerControllerComponent, Destroy)
#endif

#ifdef Forward_HealthComponent_GetPropertyNames
FORWARD(HealthComponent, GetPropertyNames)
FORWARD(HealthComponent, Update)
FORWARD(HealthComponent, Initialize)
FORWARD(HealthComponent, GetClassName)
FORWARD(HealthComponent, Destroy)
#endif

#ifdef Forward_AIHintComponent_GetPropertyNames
FORWARD(AIHintComponent, GetPropertyNames)
FORWARD(AIHintComponent, Initialize)
FORWARD(AIHintComponent, GetClassName)
FORWARD(AIHintComponent, Destroy)
#endif

#ifdef Forward_AIPathDatabaseComponent_GetPropertyNames
FORWARD(AIPathDatabaseComponent, GetPropertyNames)
FORWARD(AIPathDatabaseComponent, BuildVisibleSet)
FORWARD(AIPathDatabaseComponent, GetClassName)
FORWARD(AIPathDatabaseComponent, Destroy)
#endif

#ifdef Forward_AmmoRechargeComponent_GetPropertyNames
FORWARD(AmmoRechargeComponent, GetPropertyNames)
FORWARD(AmmoRechargeComponent, Update)
FORWARD(AmmoRechargeComponent, Initialize)
FORWARD(AmmoRechargeComponent, GetClassName)
FORWARD(AmmoRechargeComponent, Destroy)
#endif

#ifdef Forward_GameEventsComponent_GetPropertyNames
FORWARD(GameEventsComponent, GetPropertyNames)
FORWARD(GameEventsComponent, Update)
FORWARD(GameEventsComponent, Initialize)
FORWARD(GameEventsComponent, GetClassName)
FORWARD(GameEventsComponent, Destroy)
#endif

#ifdef Forward_ConversationComponent_GetPropertyNames
FORWARD(ConversationComponent, GetPropertyNames)
FORWARD(ConversationComponent, Update)
FORWARD(ConversationComponent, Initialize)
FORWARD(ConversationComponent, GetClassName)
FORWARD(ConversationComponent, Destroy)
#endif

#ifdef Forward_FXComponent_GetPropertyNames
FORWARD(FXComponent, GetPropertyNames)
FORWARD(FXComponent, GetClassName)
FORWARD(FXComponent, Destroy)
#endif

#ifdef Forward_DecalComponent_GetPropertyNames
FORWARD(DecalComponent, GetPropertyNames)
FORWARD(DecalComponent, Initialize)
FORWARD(DecalComponent, GetClassName)
FORWARD(DecalComponent, Destroy)
#endif

#ifdef Forward_InputOutputComponent_GetPropertyNames
FORWARD(InputOutputComponent, GetPropertyNames)
FORWARD(InputOutputComponent, Initialize)
FORWARD(InputOutputComponent, GetClassName)
FORWARD(InputOutputComponent, Destroy)
#endif

#ifdef Forward_AnimationSyncComponent_GetPropertyNames
FORWARD(AnimationSyncComponent, GetPropertyNames)
FORWARD(AnimationSyncComponent, Update)
FORWARD(AnimationSyncComponent, Initialize)
FORWARD(AnimationSyncComponent, GetClassName)
FORWARD(AnimationSyncComponent, Destroy)
#endif

#ifdef Forward_ChildComponent_GetPropertyNames
FORWARD(ChildComponent, GetPropertyNames)
FORWARD(ChildComponent, Initialize)
FORWARD(ChildComponent, GetClassName)
FORWARD(ChildComponent, Destroy)
#endif

#ifdef Forward_AudioControllerComponent_GetPropertyNames
FORWARD(AudioControllerComponent, GetPropertyNames)
FORWARD(AudioControllerComponent, Update)
FORWARD(AudioControllerComponent, Initialize)
FORWARD(AudioControllerComponent, GetClassName)
FORWARD(AudioControllerComponent, Destroy)
#endif

#ifdef Forward_BasicMotionControllerComponent_GetPropertyNames
FORWARD(BasicMotionControllerComponent, GetPropertyNames)
FORWARD(BasicMotionControllerComponent, Update)
FORWARD(BasicMotionControllerComponent, Initialize)
FORWARD(BasicMotionControllerComponent, GetClassName)
FORWARD(BasicMotionControllerComponent, Destroy)
#endif

#ifdef Forward_BeamComponent_IsPropertySerializable
FORWARD(BeamComponent, IsPropertySerializable)
FORWARD(BeamComponent, GetPropertyNames)
FORWARD(BeamComponent, BuildVisibleSet)
FORWARD(BeamComponent, Update)
FORWARD(BeamComponent, Initialize)
FORWARD(BeamComponent, GetClassName)
FORWARD(BeamComponent, Destroy)
#endif

#ifdef Forward_CameraControlPointComponent_GetPropertyNames
FORWARD(CameraControlPointComponent, GetPropertyNames)
FORWARD(CameraControlPointComponent, Update)
FORWARD(CameraControlPointComponent, GetClassName)
FORWARD(CameraControlPointComponent, Destroy)
#endif

#ifdef Forward_EntityTrackerComponent_GetPropertyNames
FORWARD(EntityTrackerComponent, GetPropertyNames)
FORWARD(EntityTrackerComponent, Update)
FORWARD(EntityTrackerComponent, Initialize)
FORWARD(EntityTrackerComponent, GetClassName)
FORWARD(EntityTrackerComponent, Destroy)
#endif

#ifdef Forward_ExplodeComponent_GetPropertyNames
FORWARD(ExplodeComponent, GetPropertyNames)
FORWARD(ExplodeComponent, Update)
FORWARD(ExplodeComponent, Initialize)
FORWARD(ExplodeComponent, GetClassName)
FORWARD(ExplodeComponent, Destroy)
#endif

#ifdef Forward_InventoryComponent_GetPropertyNames
FORWARD(InventoryComponent, GetPropertyNames)
FORWARD(InventoryComponent, Initialize)
FORWARD(InventoryComponent, GetClassName)
FORWARD(InventoryComponent, Destroy)
#endif

#ifdef Forward_PhysicsPhantomComponent_GetPropertyNames
FORWARD(PhysicsPhantomComponent, GetPropertyNames)
FORWARD(PhysicsPhantomComponent, BuildVisibleSet)
FORWARD(PhysicsPhantomComponent, Update)
FORWARD(PhysicsPhantomComponent, Initialize)
FORWARD(PhysicsPhantomComponent, GetClassName)
FORWARD(PhysicsPhantomComponent, Destroy)
#endif

#ifdef Forward_PlayerPickupComponent_GetPropertyNames
FORWARD(PlayerPickupComponent, GetPropertyNames)
FORWARD(PlayerPickupComponent, Update)
FORWARD(PlayerPickupComponent, GetClassName)
FORWARD(PlayerPickupComponent, Destroy)
#endif

#ifdef Forward_JPSTransformationComponent_CanResetProperty
FORWARD(JPSTransformationComponent, CanResetProperty)
FORWARD(JPSTransformationComponent, GetPropertyNames)
FORWARD(JPSTransformationComponent, Update)
FORWARD(JPSTransformationComponent, Initialize)
FORWARD(JPSTransformationComponent, GetClassName)
FORWARD(JPSTransformationComponent, Destroy)
#endif

#ifdef Forward_LODComponent_GetPropertyNames
FORWARD(LODComponent, GetPropertyNames)
FORWARD(LODComponent, Update)
FORWARD(LODComponent, Initialize)
FORWARD(LODComponent, GetClassName)
FORWARD(LODComponent, Destroy)
#endif

#ifdef Forward_JPSSceneGraphComponent_2D3CC_Destroy
FORWARD(JPSSceneGraphComponent_2D3CC, Destroy)
#endif

#ifdef Forward_JPSSceneGraphComponent_2D080_IsPropertyReadOnly
FORWARD(JPSSceneGraphComponent_2D080, IsPropertyReadOnly)
FORWARD(JPSSceneGraphComponent_2D080, GetPropertyNames)
FORWARD(JPSSceneGraphComponent_2D080, Initialize)
FORWARD(JPSSceneGraphComponent_2D080, GetClassName)
FORWARD(JPSSceneGraphComponent_2D080, Destroy)
#endif

#ifdef Forward_JPSCameraComponent_IsPropertySerializable
FORWARD(JPSCameraComponent, IsPropertySerializable)
FORWARD(JPSCameraComponent, IsPropertyReadOnly)
FORWARD(JPSCameraComponent, GetPropertyNames)
FORWARD(JPSCameraComponent, BuildVisibleSet)
FORWARD(JPSCameraComponent, Update)
FORWARD(JPSCameraComponent, Initialize)
FORWARD(JPSCameraComponent, GetClassName)
FORWARD(JPSCameraComponent, Destroy)
#endif

#ifdef Forward_JPSLightComponent_IsPropertyReadOnly
FORWARD(JPSLightComponent, IsPropertyReadOnly)
FORWARD(JPSLightComponent, GetPropertyNames)
FORWARD(JPSLightComponent, BuildVisibleSet)
FORWARD(JPSLightComponent, Update)
FORWARD(JPSLightComponent, Initialize)
FORWARD(JPSLightComponent, SetName)
FORWARD(JPSLightComponent, GetName)
FORWARD(JPSLightComponent, SetTemplateID)
FORWARD(JPSLightComponent, GetClassName)
FORWARD(JPSLightComponent, RemoveReference)
FORWARD(JPSLightComponent, AddReference)
FORWARD(JPSLightComponent, Destroy)
#endif

#ifdef Forward_JPSLightReceiverComponent_GetPropertyNames
FORWARD(JPSLightReceiverComponent, GetPropertyNames)
FORWARD(JPSLightReceiverComponent, GetClassName)
FORWARD(JPSLightReceiverComponent, Destroy)
#endif

#ifdef Forward_JPSPrefabComponent_IsPropertyReadOnly
FORWARD(JPSPrefabComponent, IsPropertyReadOnly)
FORWARD(JPSPrefabComponent, GetPropertyNames)
FORWARD(JPSPrefabComponent, Update)
FORWARD(JPSPrefabComponent, Initialize)
FORWARD(JPSPrefabComponent, GetClassName)
FORWARD(JPSPrefabComponent, Destroy)
#endif

#ifdef Forward_LifetimeComponent_GetPropertyNames
FORWARD(LifetimeComponent, GetPropertyNames)
FORWARD(LifetimeComponent, Update)
FORWARD(LifetimeComponent, GetClassName)
FORWARD(LifetimeComponent, Destroy)
#endif

#ifdef Forward_LogicBranchComponent_GetPropertyNames
FORWARD(LogicBranchComponent, GetPropertyNames)
FORWARD(LogicBranchComponent, Initialize)
FORWARD(LogicBranchComponent, GetClassName)
FORWARD(LogicBranchComponent, Destroy)
#endif

#ifdef Forward_LogicBranchListenerComponent_GetPropertyNames
FORWARD(LogicBranchListenerComponent, GetPropertyNames)
FORWARD(LogicBranchListenerComponent, Initialize)
FORWARD(LogicBranchListenerComponent, GetClassName)
FORWARD(LogicBranchListenerComponent, Destroy)
#endif

#ifdef Forward_LogicCaseComponent_GetPropertyNames
FORWARD(LogicCaseComponent, GetPropertyNames)
FORWARD(LogicCaseComponent, Initialize)
FORWARD(LogicCaseComponent, GetClassName)
FORWARD(LogicCaseComponent, Destroy)
#endif

#ifdef Forward_LogicCompareComponent_GetPropertyNames
FORWARD(LogicCompareComponent, GetPropertyNames)
FORWARD(LogicCompareComponent, Initialize)
FORWARD(LogicCompareComponent, GetClassName)
FORWARD(LogicCompareComponent, Destroy)
#endif

#ifdef Forward_LogicCounterComponent_GetPropertyNames
FORWARD(LogicCounterComponent, GetPropertyNames)
FORWARD(LogicCounterComponent, Initialize)
FORWARD(LogicCounterComponent, GetClassName)
FORWARD(LogicCounterComponent, Destroy)
#endif

#ifdef Forward_LogicRelayComponent_GetPropertyNames
FORWARD(LogicRelayComponent, GetPropertyNames)
FORWARD(LogicRelayComponent, Initialize)
FORWARD(LogicRelayComponent, GetClassName)
FORWARD(LogicRelayComponent, Destroy)
#endif

#ifdef Forward_LogicTimerComponent_GetPropertyNames
FORWARD(LogicTimerComponent, GetPropertyNames)
FORWARD(LogicTimerComponent, Update)
FORWARD(LogicTimerComponent, Initialize)
FORWARD(LogicTimerComponent, GetClassName)
FORWARD(LogicTimerComponent, Destroy)
#endif

#ifdef Forward_PaintThinnerCounterComponent_GetPropertyNames
FORWARD(PaintThinnerCounterComponent, GetPropertyNames)
FORWARD(PaintThinnerCounterComponent, Update)
FORWARD(PaintThinnerCounterComponent, Initialize)
FORWARD(PaintThinnerCounterComponent, GetClassName)
FORWARD(PaintThinnerCounterComponent, Destroy)
#endif

#ifdef Forward_ParentComponent_GetPropertyNames
FORWARD(ParentComponent, GetPropertyNames)
FORWARD(ParentComponent, Update)
FORWARD(ParentComponent, Initialize)
FORWARD(ParentComponent, GetClassName)
FORWARD(ParentComponent, Destroy)
#endif

#ifdef Forward_ParticleSystemControllerComponent_GetPropertyNames
FORWARD(ParticleSystemControllerComponent, GetPropertyNames)
FORWARD(ParticleSystemControllerComponent, Update)
FORWARD(ParticleSystemControllerComponent, Initialize)
FORWARD(ParticleSystemControllerComponent, GetClassName)
FORWARD(ParticleSystemControllerComponent, Destroy)
#endif

#ifdef Forward_PathVolumeComponent_GetPropertyNames
FORWARD(PathVolumeComponent, GetPropertyNames)
FORWARD(PathVolumeComponent, GetClassName)
FORWARD(PathVolumeComponent, Destroy)
#endif

#ifdef Forward_PatrolNodeComponent_GetPropertyNames
FORWARD(PatrolNodeComponent, GetPropertyNames)
FORWARD(PatrolNodeComponent, Initialize)
FORWARD(PatrolNodeComponent, GetClassName)
FORWARD(PatrolNodeComponent, Destroy)
#endif

#ifdef Forward_PhysicsConstraintComponent_Update
FORWARD(PhysicsConstraintComponent, Update)
FORWARD(PhysicsConstraintComponent, GetClassName)
FORWARD(PhysicsConstraintComponent, Destroy)
#endif

#ifdef Forward_PhysicsConstraintBallAndSocketComponent_GetPropertyNames
FORWARD(PhysicsConstraintBallAndSocketComponent, GetPropertyNames)
FORWARD(PhysicsConstraintBallAndSocketComponent, Update)
FORWARD(PhysicsConstraintBallAndSocketComponent, GetClassName)
FORWARD(PhysicsConstraintBallAndSocketComponent, Destroy)
#endif

#ifdef Forward_PhysicsConstraintHingedComponent_GetPropertyNames
FORWARD(PhysicsConstraintHingedComponent, GetPropertyNames)
FORWARD(PhysicsConstraintHingedComponent, Update)
FORWARD(PhysicsConstraintHingedComponent, Initialize)
FORWARD(PhysicsConstraintHingedComponent, GetClassName)
FORWARD(PhysicsConstraintHingedComponent, Destroy)
#endif

#ifdef Forward_PhysicsForceComponent_GetPropertyNames
FORWARD(PhysicsForceComponent, GetPropertyNames)
FORWARD(PhysicsForceComponent, Update)
FORWARD(PhysicsForceComponent, Initialize)
FORWARD(PhysicsForceComponent, GetClassName)
FORWARD(PhysicsForceComponent, Destroy)
#endif

#ifdef Forward_ProjectileComponent_GetPropertyNames
FORWARD(ProjectileComponent, GetPropertyNames)
FORWARD(ProjectileComponent, Update)
FORWARD(ProjectileComponent, Initialize)
FORWARD(ProjectileComponent, GetClassName)
FORWARD(ProjectileComponent, Destroy)
#endif

#ifdef Forward_PhysicsStimulusComponent_GetPropertyNames
FORWARD(PhysicsStimulusComponent, GetPropertyNames)
FORWARD(PhysicsStimulusComponent, Update)
FORWARD(PhysicsStimulusComponent, Initialize)
FORWARD(PhysicsStimulusComponent, GetClassName)
FORWARD(PhysicsStimulusComponent, Destroy)
#endif

#ifdef Forward_PressurePlateComponent_GetPropertyNames
FORWARD(PressurePlateComponent, GetPropertyNames)
FORWARD(PressurePlateComponent, Update)
FORWARD(PressurePlateComponent, GetClassName)
FORWARD(PressurePlateComponent, Destroy)
#endif

#ifdef Forward_R3MTEffectsComponent_IsPropertyReadOnly
FORWARD(R3MTEffectsComponent, IsPropertyReadOnly)
FORWARD(R3MTEffectsComponent, GetPropertyNames)
FORWARD(R3MTEffectsComponent, Initialize)
FORWARD(R3MTEffectsComponent, GetClassName)
FORWARD(R3MTEffectsComponent, Destroy)
#endif

#ifdef Forward_RadialEffectComponent_GetPropertyNames
FORWARD(RadialEffectComponent, GetPropertyNames)
FORWARD(RadialEffectComponent, Update)
FORWARD(RadialEffectComponent, Initialize)
FORWARD(RadialEffectComponent, GetClassName)
FORWARD(RadialEffectComponent, Destroy)
#endif

#ifdef Forward_RenderProxyComponent_GetPropertyNames
FORWARD(RenderProxyComponent, GetPropertyNames)
FORWARD(RenderProxyComponent, Initialize)
FORWARD(RenderProxyComponent, GetClassName)
FORWARD(RenderProxyComponent, Destroy)
#endif

#ifdef Forward_RenderSceneEffectsComponent_GetPropertyNames
FORWARD(RenderSceneEffectsComponent, GetPropertyNames)
FORWARD(RenderSceneEffectsComponent, Initialize)
FORWARD(RenderSceneEffectsComponent, GetClassName)
FORWARD(RenderSceneEffectsComponent, Destroy)
#endif

#ifdef Forward_RotatorComponent_GetPropertyNames
FORWARD(RotatorComponent, GetPropertyNames)
FORWARD(RotatorComponent, Update)
FORWARD(RotatorComponent, GetClassName)
FORWARD(RotatorComponent, Destroy)
#endif

#ifdef Forward_ScriptComponent_GetPropertyNames
FORWARD(ScriptComponent, GetPropertyNames)
FORWARD(ScriptComponent, Initialize)
FORWARD(ScriptComponent, GetClassName)
FORWARD(ScriptComponent, Destroy)
#endif

#ifdef Forward_SeedPointComponent_GetPropertyNames
FORWARD(SeedPointComponent, GetPropertyNames)
FORWARD(SeedPointComponent, GetClassName)
FORWARD(SeedPointComponent, Destroy)
#endif

#ifdef Forward_ShadowComponent_GetPropertyNames
FORWARD(ShadowComponent, GetPropertyNames)
FORWARD(ShadowComponent, BuildVisibleSet)
FORWARD(ShadowComponent, Initialize)
FORWARD(ShadowComponent, GetClassName)
FORWARD(ShadowComponent, Destroy)
#endif

#ifdef Forward_ShooterComponent_GetPropertyNames
FORWARD(ShooterComponent, GetPropertyNames)
FORWARD(ShooterComponent, Update)
FORWARD(ShooterComponent, Initialize)
FORWARD(ShooterComponent, GetClassName)
FORWARD(ShooterComponent, Destroy)
#endif

#ifdef Forward_TemplateSpawnerComponent_GetPropertyNames
FORWARD(TemplateSpawnerComponent, GetPropertyNames)
FORWARD(TemplateSpawnerComponent, Update)
FORWARD(TemplateSpawnerComponent, GetClassName)
FORWARD(TemplateSpawnerComponent, Destroy)
#endif

#ifdef Forward_SplineFollowerComponent_GetPropertyNames
FORWARD(SplineFollowerComponent, GetPropertyNames)
FORWARD(SplineFollowerComponent, Update)
FORWARD(SplineFollowerComponent, Initialize)
FORWARD(SplineFollowerComponent, GetClassName)
FORWARD(SplineFollowerComponent, Destroy)
#endif

#ifdef Forward_SkyboxComponent_BuildVisibleSet
FORWARD(SkyboxComponent, BuildVisibleSet)
FORWARD(SkyboxComponent, Update)
FORWARD(SkyboxComponent, Initialize)
FORWARD(SkyboxComponent, GetClassName)
FORWARD(SkyboxComponent, Destroy)
#endif

#ifdef Forward_SplineKnotComponent_GetPropertyNames
FORWARD(SplineKnotComponent, GetPropertyNames)
FORWARD(SplineKnotComponent, BuildVisibleSet)
FORWARD(SplineKnotComponent, Update)
FORWARD(SplineKnotComponent, Initialize)
FORWARD(SplineKnotComponent, GetClassName)
FORWARD(SplineKnotComponent, Destroy)
#endif

#ifdef Forward_SplineTrackerComponent_GetPropertyNames
FORWARD(SplineTrackerComponent, GetPropertyNames)
FORWARD(SplineTrackerComponent, Update)
FORWARD(SplineTrackerComponent, Initialize)
FORWARD(SplineTrackerComponent, GetClassName)
FORWARD(SplineTrackerComponent, Destroy)
#endif

#ifdef Forward_StatusComponent_GetPropertyNames
FORWARD(StatusComponent, GetPropertyNames)
FORWARD(StatusComponent, Update)
FORWARD(StatusComponent, Initialize)
FORWARD(StatusComponent, GetClassName)
FORWARD(StatusComponent, Destroy)
#endif

#ifdef Forward_StimulusReflectComponent_GetPropertyNames
FORWARD(StimulusReflectComponent, GetPropertyNames)
FORWARD(StimulusReflectComponent, Update)
FORWARD(StimulusReflectComponent, Initialize)
FORWARD(StimulusReflectComponent, GetClassName)
FORWARD(StimulusReflectComponent, Destroy)
#endif

#ifdef Forward_TargetableComponent_GetPropertyNames
FORWARD(TargetableComponent, GetPropertyNames)
FORWARD(TargetableComponent, Initialize)
FORWARD(TargetableComponent, GetClassName)
FORWARD(TargetableComponent, Destroy)
#endif

#ifdef Forward_TriggerVolumeComponent_GetPropertyNames
FORWARD(TriggerVolumeComponent, GetPropertyNames)
FORWARD(TriggerVolumeComponent, Initialize)
FORWARD(TriggerVolumeComponent, GetClassName)
FORWARD(TriggerVolumeComponent, Destroy)
#endif

#ifdef Forward_TriggerDamageComponent_GetPropertyNames
FORWARD(TriggerDamageComponent, GetPropertyNames)
FORWARD(TriggerDamageComponent, Update)
FORWARD(TriggerDamageComponent, Initialize)
FORWARD(TriggerDamageComponent, GetClassName)
FORWARD(TriggerDamageComponent, Destroy)
#endif

#ifdef Forward_WeaponComponent_GetPropertyNames
FORWARD(WeaponComponent, GetPropertyNames)
FORWARD(WeaponComponent, Update)
FORWARD(WeaponComponent, Initialize)
FORWARD(WeaponComponent, GetClassName)
FORWARD(WeaponComponent, Destroy)
#endif

#ifdef Forward_TriggerPlaneComponent_GetPropertyNames
FORWARD(TriggerPlaneComponent, GetPropertyNames)
FORWARD(TriggerPlaneComponent, BuildVisibleSet)
FORWARD(TriggerPlaneComponent, Update)
FORWARD(TriggerPlaneComponent, Initialize)
FORWARD(TriggerPlaneComponent, GetClassName)
FORWARD(TriggerPlaneComponent, Destroy)
#endif

#ifdef Forward_TriggerPlaneProxyComponent_Update
FORWARD(TriggerPlaneProxyComponent, Update)
FORWARD(TriggerPlaneProxyComponent, GetClassName)
FORWARD(TriggerPlaneProxyComponent, Destroy)
#endif

#ifdef Forward_TriggerVolumeProxyComponent_Update
FORWARD(TriggerVolumeProxyComponent, Update)
FORWARD(TriggerVolumeProxyComponent, GetClassName)
FORWARD(TriggerVolumeProxyComponent, Destroy)
#endif

#ifdef Forward_TurretComponent_GetPropertyNames
FORWARD(TurretComponent, GetPropertyNames)
FORWARD(TurretComponent, Update)
FORWARD(TurretComponent, Initialize)
FORWARD(TurretComponent, GetClassName)
FORWARD(TurretComponent, Destroy)
#endif

#ifdef Forward_VendingComponent_GetPropertyNames
FORWARD(VendingComponent, GetPropertyNames)
FORWARD(VendingComponent, Initialize)
FORWARD(VendingComponent, GetClassName)
FORWARD(VendingComponent, Destroy)
#endif

#ifdef Forward_AnimationComponent_GetPropertyNames
FORWARD(AnimationComponent, GetPropertyNames)
FORWARD(AnimationComponent, BuildVisibleSet)
FORWARD(AnimationComponent, Update)
FORWARD(AnimationComponent, Initialize)
#endif

#ifdef Forward_AnimationComponent_GetClassName
FORWARD(AnimationComponent, GetClassName)
FORWARD(AnimationComponent, Destroy)
#endif
}
