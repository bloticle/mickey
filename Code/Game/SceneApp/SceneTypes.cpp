#include "Name.h"
#include "NiSystem/NiMemObject.h"

struct Settings;
struct Services;
struct Registry;
struct Component;
struct Asset;

typedef Component* (*ComponentFactory)();
typedef Asset* (*AssetFactory)(void*);
typedef void (*AssetDestructor)(Asset*);

extern "C" {
extern bool active;
extern Settings* settings;
extern Services* services;

#ifdef INITIALIZE_TYPES
Settings* InitSettings(Settings*);
Services* InitServices(Services*);
Registry* ComponentRegistry();
Registry* AssetRegistry();
void MakeName(Name*, const char*);
void CopyName(Name*, const Name*);
void DestroyName(Name*, int);
void RegisterComponent(Registry*, const Name*, ComponentFactory);
void RegisterAsset(Registry*, const Name*, AssetFactory, AssetDestructor, void*);

void InitEntityTypes();
void InitTypeTable();
void InitParentComponent();
void InitPhysicsRigidBodyComponent();
void InitPhysicsRigidBodyStaticComponent();
void InitPhysicsRigidBodyDynamicComponent();
void InitPhysicsRigidBodyCharacterComponent();
void InitPhysicsRigidBodyPhantomShapeComponent();
void InitPhysicsPhantomComponent();
void InitPhysicsConstraintComponent();
void InitPhysicsConstraintHingedComponent();
void InitPhysicsConstraintBallAndSocketComponent();
void InitPhysicsForceComponent();
void InitPhysicsJigsawComponent();
void InitAnimationComponent();
void InitAnimationComponentGB();
void InitBasicPlayerControllerComponent();
void InitBasicMotionControllerComponent();
void InitBasicAIControllerComponent();
void InitTriggerVolumeComponent();
void InitTriggerPlaneComponent();
void InitTriggerDamageComponent();
void InitAIBrainComponent();
void InitAIPathDatabaseComponent();
void InitScriptComponent();
void InitInputOutputComponent();
void InitTemplateSpawnerComponent();
void InitLifetimeComponent();
void InitLogicCompareComponent();
void InitLogicBranchComponent();
void InitLogicBranchListenerComponent();
void InitLogicRelayComponent();
void InitLogicCounterComponent();
void InitLogicCaseComponent();
void InitLogicTimerComponent();
void InitArsenalComponent();
void InitAIHintComponent();
void InitUsableComponent();
void InitExplodeComponent();
void InitPaintThinnerCounterComponent();
void InitPhysicsStimulusComponent();
void InitPressurePlateComponent();
void InitRenderProxyComponent();
void InitSeedPointComponent();
void InitPathVolumeComponent();
void InitTriggerVolumeProxyComponent();
void InitTriggerPlaneProxyComponent();
void InitSplineFollowerComponent();
void InitSplineTrackerComponent();
void InitSplineKnotComponent();
void InitRotatorComponent();
void InitAmmoRechargeComponent();
void InitHealthComponent();
void InitInventoryComponent();
void InitVendingComponent();
void InitProjectileComponent();
void InitPuddleComponent();
void InitShooterComponent();
void InitPlayerPickupComponent();
void InitCameraControlPointComponent();
void InitTargetableComponent();
void InitLODComponent();
void InitChildComponent();
void InitWeaponComponent();
void InitTeamComponent();
void InitAttractRepelComponent();
void InitStunRadiusComponent();
void InitVulnerabilityComponent();
void InitRenderSceneEffectsComponent();
void InitParticleSystemControllerComponent();
void InitFXComponent();
void InitGameEventsComponent();
void InitAudioControllerComponent();
void InitSkyboxComponent();
void InitJPSSceneGraphComponent();
void InitJPSLightComponent();
void InitJPSTransformationComponent();
void InitJPSPrefabComponent();
void InitJPSCameraComponent();
void InitDecalComponent();
void InitR3MTEffectsComponent();
void InitEntityTrackerComponent();
void InitDynamicallyLitComponent();
void InitAnimationSyncComponent();
void InitRadialEffectComponent();
void InitTurretComponent();
void InitConversationComponent();
void InitJPSLightBakingComponent();
void InitJPSLightReceiverComponent();
void InitShadowComponent();
void InitStimulusReflectComponent();
void InitStatusComponent();
void InitPatrolNodeComponent();
void InitBeamComponent();
void InitNIF();
void InitHKX();
void InitHKXBehavior();
void InitHKXBehaviorData();
void InitKFM();
void InitKF();
void InitLIT();
void InitHKW();
void InitGameServices();

#define COMPONENT_TYPE(Type) extern const char Type##Name[]; Component* Create##Type();
#define ASSET_TYPE(Type) extern Name Type##Name; Asset* Create##Type(void*); void Destroy##Type(Asset*);

COMPONENT_TYPE(PhysicsRigidBodyStaticComponent)
COMPONENT_TYPE(PhysicsRigidBodyDynamicComponent)
COMPONENT_TYPE(PhysicsRigidBodyCharacterComponent)
COMPONENT_TYPE(PhysicsRigidBodyPhantomShapeComponent)
COMPONENT_TYPE(PhysicsPhantomComponent)
COMPONENT_TYPE(PhysicsConstraintComponent)
COMPONENT_TYPE(PhysicsConstraintHingedComponent)
COMPONENT_TYPE(PhysicsConstraintBallAndSocketComponent)
COMPONENT_TYPE(PhysicsForceComponent)
COMPONENT_TYPE(PhysicsJigsawComponent)
COMPONENT_TYPE(ParentComponent)
COMPONENT_TYPE(AnimationComponent)
COMPONENT_TYPE(AnimationComponentGB)
COMPONENT_TYPE(BasicPlayerControllerComponent)
COMPONENT_TYPE(BasicMotionControllerComponent)
COMPONENT_TYPE(BasicAIControllerComponent)
COMPONENT_TYPE(TriggerVolumeComponent)
COMPONENT_TYPE(TriggerPlaneComponent)
COMPONENT_TYPE(TriggerDamageComponent)
COMPONENT_TYPE(AIBrainComponent)
COMPONENT_TYPE(AIPathDatabaseComponent)
COMPONENT_TYPE(ScriptComponent)
COMPONENT_TYPE(InputOutputComponent)
COMPONENT_TYPE(TemplateSpawnerComponent)
COMPONENT_TYPE(LifetimeComponent)
COMPONENT_TYPE(LogicCompareComponent)
COMPONENT_TYPE(LogicBranchComponent)
COMPONENT_TYPE(LogicBranchListenerComponent)
COMPONENT_TYPE(LogicRelayComponent)
COMPONENT_TYPE(LogicCounterComponent)
COMPONENT_TYPE(LogicCaseComponent)
COMPONENT_TYPE(LogicTimerComponent)
COMPONENT_TYPE(ArsenalComponent)
COMPONENT_TYPE(AIHintComponent)
COMPONENT_TYPE(UsableComponent)
COMPONENT_TYPE(ExplodeComponent)
COMPONENT_TYPE(PaintThinnerCounterComponent)
COMPONENT_TYPE(PhysicsStimulusComponent)
COMPONENT_TYPE(PressurePlateComponent)
COMPONENT_TYPE(RenderProxyComponent)
COMPONENT_TYPE(SeedPointComponent)
COMPONENT_TYPE(PathVolumeComponent)
COMPONENT_TYPE(TriggerVolumeProxyComponent)
COMPONENT_TYPE(TriggerPlaneProxyComponent)
COMPONENT_TYPE(SplineFollowerComponent)
COMPONENT_TYPE(SplineTrackerComponent)
COMPONENT_TYPE(SplineKnotComponent)
COMPONENT_TYPE(RotatorComponent)
COMPONENT_TYPE(AmmoRechargeComponent)
COMPONENT_TYPE(HealthComponent)
COMPONENT_TYPE(InventoryComponent)
COMPONENT_TYPE(VendingComponent)
COMPONENT_TYPE(ProjectileComponent)
COMPONENT_TYPE(PuddleComponent)
COMPONENT_TYPE(ShooterComponent)
COMPONENT_TYPE(PlayerPickupComponent)
COMPONENT_TYPE(CameraControlPointComponent)
COMPONENT_TYPE(TargetableComponent)
COMPONENT_TYPE(LODComponent)
COMPONENT_TYPE(ChildComponent)
COMPONENT_TYPE(WeaponComponent)
COMPONENT_TYPE(TeamComponent)
COMPONENT_TYPE(AttractRepelComponent)
COMPONENT_TYPE(StunRadiusComponent)
COMPONENT_TYPE(VulnerabilityComponent)
COMPONENT_TYPE(RenderSceneEffectsComponent)
COMPONENT_TYPE(ParticleSystemControllerComponent)
COMPONENT_TYPE(FXComponent)
COMPONENT_TYPE(GameEventsComponent)
COMPONENT_TYPE(AudioControllerComponent)
COMPONENT_TYPE(SkyboxComponent)
COMPONENT_TYPE(JPSSceneGraphComponent)
COMPONENT_TYPE(JPSLightComponent)
COMPONENT_TYPE(JPSTransformationComponent)
COMPONENT_TYPE(JPSPrefabComponent)
COMPONENT_TYPE(JPSCameraComponent)
COMPONENT_TYPE(DecalComponent)
COMPONENT_TYPE(R3MTEffectsComponent)
COMPONENT_TYPE(EntityTrackerComponent)
COMPONENT_TYPE(DynamicallyLitComponent)
COMPONENT_TYPE(AnimationSyncComponent)
COMPONENT_TYPE(RadialEffectComponent)
COMPONENT_TYPE(TurretComponent)
COMPONENT_TYPE(ConversationComponent)
COMPONENT_TYPE(JPSLightBakingComponent)
COMPONENT_TYPE(JPSLightReceiverComponent)
COMPONENT_TYPE(ShadowComponent)
COMPONENT_TYPE(StimulusReflectComponent)
COMPONENT_TYPE(StatusComponent)
COMPONENT_TYPE(PatrolNodeComponent)
COMPONENT_TYPE(BeamComponent)
ASSET_TYPE(NIF)
ASSET_TYPE(HKX)
ASSET_TYPE(HKXBehavior)
ASSET_TYPE(HKXBehaviorData)
ASSET_TYPE(BehaviorResource)
ASSET_TYPE(KFM)
ASSET_TYPE(KF)
ASSET_TYPE(LIT)
ASSET_TYPE(HKW)
COMPONENT_TYPE(JPSGeneralEntity)

#undef COMPONENT_TYPE
#undef ASSET_TYPE

inline void AddComponent(const char* name, ComponentFactory factory) {
    Registry* registry = ComponentRegistry();
    Name key;
    MakeName(&key, name);
    RegisterComponent(registry, &key, factory);
    DestroyName(&key, -1);
}

inline void AddAsset(const Name& name, AssetFactory create, AssetDestructor destroy) {
    Registry* registry = AssetRegistry();
    Name key;
    CopyName(&key, &name);
    RegisterAsset(registry, &key, create, destroy, 0);
    DestroyName(&key, -1);
}

void StartSceneTypes() {
    if (!active) {
        active = true;
    } else return;

    unsigned settingsHint = 16;
    Settings* config = static_cast<Settings*>(NiNewObject(0x224, &settingsHint));
    if (config) config = InitSettings(config);
    settings = config;
    unsigned servicesHint = 16;
    Services* manager = static_cast<Services*>(NiNewObject(0x64, &servicesHint));
    if (manager) manager = InitServices(manager);
    services = manager;

    InitEntityTypes();
    InitTypeTable();
    InitParentComponent();
    InitPhysicsRigidBodyComponent();
    InitPhysicsRigidBodyStaticComponent();
    InitPhysicsRigidBodyDynamicComponent();
    InitPhysicsRigidBodyCharacterComponent();
    InitPhysicsRigidBodyPhantomShapeComponent();
    InitPhysicsPhantomComponent();
    InitPhysicsConstraintComponent();
    InitPhysicsConstraintHingedComponent();
    InitPhysicsConstraintBallAndSocketComponent();
    InitPhysicsForceComponent();
    InitPhysicsJigsawComponent();
    InitAnimationComponent();
    InitAnimationComponentGB();
    InitBasicPlayerControllerComponent();
    InitBasicMotionControllerComponent();
    InitBasicAIControllerComponent();
    InitTriggerVolumeComponent();
    InitTriggerPlaneComponent();
    InitTriggerDamageComponent();
    InitAIBrainComponent();
    InitAIPathDatabaseComponent();
    InitScriptComponent();
    InitInputOutputComponent();
    InitTemplateSpawnerComponent();
    InitLifetimeComponent();
    InitLogicCompareComponent();
    InitLogicBranchComponent();
    InitLogicBranchListenerComponent();
    InitLogicRelayComponent();
    InitLogicCounterComponent();
    InitLogicCaseComponent();
    InitLogicTimerComponent();
    InitArsenalComponent();
    InitAIHintComponent();
    InitUsableComponent();
    InitExplodeComponent();
    InitPaintThinnerCounterComponent();
    InitPhysicsStimulusComponent();
    InitPressurePlateComponent();
    InitRenderProxyComponent();
    InitSeedPointComponent();
    InitPathVolumeComponent();
    InitTriggerVolumeProxyComponent();
    InitTriggerPlaneProxyComponent();
    InitSplineFollowerComponent();
    InitSplineTrackerComponent();
    InitSplineKnotComponent();
    InitRotatorComponent();
    InitAmmoRechargeComponent();
    InitHealthComponent();
    InitInventoryComponent();
    InitVendingComponent();
    InitProjectileComponent();
    InitPuddleComponent();
    InitShooterComponent();
    InitPlayerPickupComponent();
    InitCameraControlPointComponent();
    InitTargetableComponent();
    InitLODComponent();
    InitChildComponent();
    InitWeaponComponent();
    InitTeamComponent();
    InitAttractRepelComponent();
    InitStunRadiusComponent();
    InitVulnerabilityComponent();
    InitRenderSceneEffectsComponent();
    InitParticleSystemControllerComponent();
    InitFXComponent();
    InitGameEventsComponent();
    InitAudioControllerComponent();
    InitSkyboxComponent();
    InitJPSSceneGraphComponent();
    InitJPSLightComponent();
    InitJPSTransformationComponent();
    InitJPSPrefabComponent();
    InitJPSCameraComponent();
    InitDecalComponent();
    InitR3MTEffectsComponent();
    InitEntityTrackerComponent();
    InitDynamicallyLitComponent();
    InitAnimationSyncComponent();
    InitRadialEffectComponent();
    InitTurretComponent();
    InitConversationComponent();
    InitJPSLightBakingComponent();
    InitJPSLightReceiverComponent();
    InitShadowComponent();
    InitStimulusReflectComponent();
    InitStatusComponent();
    InitPatrolNodeComponent();
    InitBeamComponent();
    InitNIF();
    InitHKX();
    InitHKXBehavior();
    InitHKXBehaviorData();
    InitKFM();
    InitKF();
    InitLIT();
    InitHKW();
    InitGameServices();

    AddComponent(PhysicsRigidBodyStaticComponentName, CreatePhysicsRigidBodyStaticComponent);
    AddComponent(PhysicsRigidBodyDynamicComponentName, CreatePhysicsRigidBodyDynamicComponent);
    AddComponent(PhysicsRigidBodyCharacterComponentName, CreatePhysicsRigidBodyCharacterComponent);
    AddComponent(PhysicsRigidBodyPhantomShapeComponentName, CreatePhysicsRigidBodyPhantomShapeComponent);
    AddComponent(PhysicsPhantomComponentName, CreatePhysicsPhantomComponent);
    AddComponent(PhysicsConstraintComponentName, CreatePhysicsConstraintComponent);
    AddComponent(PhysicsConstraintHingedComponentName, CreatePhysicsConstraintHingedComponent);
    AddComponent(PhysicsConstraintBallAndSocketComponentName, CreatePhysicsConstraintBallAndSocketComponent);
    AddComponent(PhysicsForceComponentName, CreatePhysicsForceComponent);
    AddComponent(PhysicsJigsawComponentName, CreatePhysicsJigsawComponent);
    AddComponent(ParentComponentName, CreateParentComponent);
    AddComponent(AnimationComponentName, CreateAnimationComponent);
    AddComponent(AnimationComponentGBName, CreateAnimationComponentGB);
    AddComponent(BasicPlayerControllerComponentName, CreateBasicPlayerControllerComponent);
    AddComponent(BasicMotionControllerComponentName, CreateBasicMotionControllerComponent);
    AddComponent(BasicAIControllerComponentName, CreateBasicAIControllerComponent);
    AddComponent(TriggerVolumeComponentName, CreateTriggerVolumeComponent);
    AddComponent(TriggerPlaneComponentName, CreateTriggerPlaneComponent);
    AddComponent(TriggerDamageComponentName, CreateTriggerDamageComponent);
    AddComponent(AIBrainComponentName, CreateAIBrainComponent);
    AddComponent(AIPathDatabaseComponentName, CreateAIPathDatabaseComponent);
    AddComponent(ScriptComponentName, CreateScriptComponent);
    AddComponent(InputOutputComponentName, CreateInputOutputComponent);
    AddComponent(TemplateSpawnerComponentName, CreateTemplateSpawnerComponent);
    AddComponent(LifetimeComponentName, CreateLifetimeComponent);
    AddComponent(LogicCompareComponentName, CreateLogicCompareComponent);
    AddComponent(LogicBranchComponentName, CreateLogicBranchComponent);
    AddComponent(LogicBranchListenerComponentName, CreateLogicBranchListenerComponent);
    AddComponent(LogicRelayComponentName, CreateLogicRelayComponent);
    AddComponent(LogicCounterComponentName, CreateLogicCounterComponent);
    AddComponent(LogicCaseComponentName, CreateLogicCaseComponent);
    AddComponent(LogicTimerComponentName, CreateLogicTimerComponent);
    AddComponent(ArsenalComponentName, CreateArsenalComponent);
    AddComponent(AIHintComponentName, CreateAIHintComponent);
    AddComponent(UsableComponentName, CreateUsableComponent);
    AddComponent(ExplodeComponentName, CreateExplodeComponent);
    AddComponent(PaintThinnerCounterComponentName, CreatePaintThinnerCounterComponent);
    AddComponent(PhysicsStimulusComponentName, CreatePhysicsStimulusComponent);
    AddComponent(PressurePlateComponentName, CreatePressurePlateComponent);
    AddComponent(RenderProxyComponentName, CreateRenderProxyComponent);
    AddComponent(SeedPointComponentName, CreateSeedPointComponent);
    AddComponent(PathVolumeComponentName, CreatePathVolumeComponent);
    AddComponent(TriggerVolumeProxyComponentName, CreateTriggerVolumeProxyComponent);
    AddComponent(TriggerPlaneProxyComponentName, CreateTriggerPlaneProxyComponent);
    AddComponent(SplineFollowerComponentName, CreateSplineFollowerComponent);
    AddComponent(SplineTrackerComponentName, CreateSplineTrackerComponent);
    AddComponent(SplineKnotComponentName, CreateSplineKnotComponent);
    AddComponent(RotatorComponentName, CreateRotatorComponent);
    AddComponent(AmmoRechargeComponentName, CreateAmmoRechargeComponent);
    AddComponent(HealthComponentName, CreateHealthComponent);
    AddComponent(InventoryComponentName, CreateInventoryComponent);
    AddComponent(VendingComponentName, CreateVendingComponent);
    AddComponent(ProjectileComponentName, CreateProjectileComponent);
    AddComponent(PuddleComponentName, CreatePuddleComponent);
    AddComponent(ShooterComponentName, CreateShooterComponent);
    AddComponent(PlayerPickupComponentName, CreatePlayerPickupComponent);
    AddComponent(CameraControlPointComponentName, CreateCameraControlPointComponent);
    AddComponent(TargetableComponentName, CreateTargetableComponent);
    AddComponent(LODComponentName, CreateLODComponent);
    AddComponent(ChildComponentName, CreateChildComponent);
    AddComponent(WeaponComponentName, CreateWeaponComponent);
    AddComponent(TeamComponentName, CreateTeamComponent);
    AddComponent(AttractRepelComponentName, CreateAttractRepelComponent);
    AddComponent(StunRadiusComponentName, CreateStunRadiusComponent);
    AddComponent(VulnerabilityComponentName, CreateVulnerabilityComponent);
    AddComponent(RenderSceneEffectsComponentName, CreateRenderSceneEffectsComponent);
    AddComponent(ParticleSystemControllerComponentName, CreateParticleSystemControllerComponent);
    AddComponent(FXComponentName, CreateFXComponent);
    AddComponent(GameEventsComponentName, CreateGameEventsComponent);
    AddComponent(AudioControllerComponentName, CreateAudioControllerComponent);
    AddComponent(SkyboxComponentName, CreateSkyboxComponent);
    AddComponent(JPSSceneGraphComponentName, CreateJPSSceneGraphComponent);
    AddComponent(JPSLightComponentName, CreateJPSLightComponent);
    AddComponent(JPSTransformationComponentName, CreateJPSTransformationComponent);
    AddComponent(JPSPrefabComponentName, CreateJPSPrefabComponent);
    AddComponent(JPSCameraComponentName, CreateJPSCameraComponent);
    AddComponent(DecalComponentName, CreateDecalComponent);
    AddComponent(R3MTEffectsComponentName, CreateR3MTEffectsComponent);
    AddComponent(EntityTrackerComponentName, CreateEntityTrackerComponent);
    AddComponent(DynamicallyLitComponentName, CreateDynamicallyLitComponent);
    AddComponent(AnimationSyncComponentName, CreateAnimationSyncComponent);
    AddComponent(RadialEffectComponentName, CreateRadialEffectComponent);
    AddComponent(TurretComponentName, CreateTurretComponent);
    AddComponent(ConversationComponentName, CreateConversationComponent);
    AddComponent(JPSLightBakingComponentName, CreateJPSLightBakingComponent);
    AddComponent(JPSLightReceiverComponentName, CreateJPSLightReceiverComponent);
    AddComponent(ShadowComponentName, CreateShadowComponent);
    AddComponent(StimulusReflectComponentName, CreateStimulusReflectComponent);
    AddComponent(StatusComponentName, CreateStatusComponent);
    AddComponent(PatrolNodeComponentName, CreatePatrolNodeComponent);
    AddComponent(BeamComponentName, CreateBeamComponent);
    AddAsset(NIFName, CreateNIF, DestroyNIF);
    AddAsset(HKXName, CreateHKX, DestroyHKX);
    AddAsset(HKXBehaviorName, CreateHKXBehavior, DestroyHKXBehavior);
    AddAsset(HKXBehaviorDataName, CreateHKXBehaviorData, DestroyHKXBehaviorData);
    AddAsset(BehaviorResourceName, CreateBehaviorResource, DestroyBehaviorResource);
    AddAsset(KFMName, CreateKFM, DestroyKFM);
    AddAsset(KFName, CreateKF, DestroyKF);
    AddAsset(LITName, CreateLIT, DestroyLIT);
    AddAsset(HKWName, CreateHKW, DestroyHKW);
    AddComponent(JPSGeneralEntityName, CreateJPSGeneralEntity);
}
#endif

#ifdef SHUTDOWN_TYPES
void DestroySettings(Settings*, int);
void DestroyServices(Services*, int);

void ShutdownTypeTable();
void ShutdownPhysicsRigidBodyComponent();
void ShutdownPhysicsRigidBodyStaticComponent();
void ShutdownPhysicsRigidBodyDynamicComponent();
void ShutdownPhysicsRigidBodyCharacterComponent();
void ShutdownPhysicsRigidBodyPhantomShapeComponent();
void ShutdownPhysicsPhantomComponent();
void ShutdownPhysicsConstraintComponent();
void ShutdownPhysicsConstraintHingedComponent();
void ShutdownPhysicsConstraintBallAndSocketComponent();
void ShutdownPhysicsForceComponent();
void ShutdownPhysicsJigsawComponent();
void ShutdownParentComponent();
void ShutdownAnimationComponent();
void ShutdownAnimationComponentGB();
void ShutdownBasicPlayerControllerComponent();
void ShutdownBasicMotionControllerComponent();
void ShutdownBasicAIControllerComponent();
void ShutdownTriggerVolumeComponent();
void ShutdownTriggerPlaneComponent();
void ShutdownTriggerDamageComponent();
void ShutdownAIBrainComponent();
void ShutdownAIPathDatabaseComponent();
void ShutdownScriptComponent();
void ShutdownInputOutputComponent();
void ShutdownTemplateSpawnerComponent();
void ShutdownLifetimeComponent();
void ShutdownLogicCompareComponent();
void ShutdownLogicBranchComponent();
void ShutdownLogicBranchListenerComponent();
void ShutdownLogicRelayComponent();
void ShutdownLogicCounterComponent();
void ShutdownLogicCaseComponent();
void ShutdownLogicTimerComponent();
void ShutdownArsenalComponent();
void ShutdownAIHintComponent();
void ShutdownUsableComponent();
void ShutdownExplodeComponent();
void ShutdownPaintThinnerCounterComponent();
void ShutdownPhysicsStimulusComponent();
void ShutdownPressurePlateComponent();
void ShutdownRenderProxyComponent();
void ShutdownSeedPointComponent();
void ShutdownPathVolumeComponent();
void ShutdownTriggerVolumeProxyComponent();
void ShutdownTriggerPlaneProxyComponent();
void ShutdownSplineFollowerComponent();
void ShutdownSplineTrackerComponent();
void ShutdownSplineKnotComponent();
void ShutdownRotatorComponent();
void ShutdownAmmoRechargeComponent();
void ShutdownHealthComponent();
void ShutdownInventoryComponent();
void ShutdownVendingComponent();
void ShutdownProjectileComponent();
void ShutdownPuddleComponent();
void ShutdownShooterComponent();
void ShutdownPlayerPickupComponent();
void ShutdownCameraControlPointComponent();
void ShutdownTargetableComponent();
void ShutdownLODComponent();
void ShutdownChildComponent();
void ShutdownWeaponComponent();
void ShutdownTeamComponent();
void ShutdownAttractRepelComponent();
void ShutdownStunRadiusComponent();
void ShutdownVulnerabilityComponent();
void ShutdownRenderSceneEffectsComponent();
void ShutdownParticleSystemControllerComponent();
void ShutdownFXComponent();
void ShutdownGameEventsComponent();
void ShutdownAudioControllerComponent();
void ShutdownSkyboxComponent();
void ShutdownJPSSceneGraphComponent();
void ShutdownJPSLightComponent();
void ShutdownJPSTransformationComponent();
void ShutdownJPSPrefabComponent();
void ShutdownJPSCameraComponent();
void ShutdownDecalComponent();
void ShutdownR3MTEffectsComponent();
void ShutdownEntityTrackerComponent();
void ShutdownDynamicallyLitComponent();
void ShutdownAnimationSyncComponent();
void ShutdownRadialEffectComponent();
void ShutdownTurretComponent();
void ShutdownConversationComponent();
void ShutdownJPSLightBakingComponent();
void ShutdownJPSLightReceiverComponent();
void ShutdownShadowComponent();
void ShutdownStimulusReflectComponent();
void ShutdownStatusComponent();
void ShutdownPatrolNodeComponent();
void ShutdownBeamComponent();
void ShutdownNIF();
void ShutdownHKX();
void ShutdownHKXBehavior();
void ShutdownHKXBehaviorData();
void ShutdownKFM();
void ShutdownKF();
void ShutdownLIT();
void ShutdownHKW();
void ShutdownGameServices();
void ShutdownEntityTypes();

inline void DeleteSettings(Settings* config) {
    if (config) {
        if (config) DestroySettings(config, 0);
        NiDeleteObject(config, 0x224);
    }
}

void StopSceneTypes() {
    if (active) {
        active = false;
    } else return;

    ShutdownTypeTable();
    ShutdownPhysicsRigidBodyComponent();
    ShutdownPhysicsRigidBodyStaticComponent();
    ShutdownPhysicsRigidBodyDynamicComponent();
    ShutdownPhysicsRigidBodyCharacterComponent();
    ShutdownPhysicsRigidBodyPhantomShapeComponent();
    ShutdownPhysicsPhantomComponent();
    ShutdownPhysicsConstraintComponent();
    ShutdownPhysicsConstraintHingedComponent();
    ShutdownPhysicsConstraintBallAndSocketComponent();
    ShutdownPhysicsForceComponent();
    ShutdownPhysicsJigsawComponent();
    ShutdownParentComponent();
    ShutdownAnimationComponent();
    ShutdownAnimationComponentGB();
    ShutdownBasicPlayerControllerComponent();
    ShutdownBasicMotionControllerComponent();
    ShutdownBasicAIControllerComponent();
    ShutdownTriggerVolumeComponent();
    ShutdownTriggerPlaneComponent();
    ShutdownTriggerDamageComponent();
    ShutdownAIBrainComponent();
    ShutdownAIPathDatabaseComponent();
    ShutdownScriptComponent();
    ShutdownInputOutputComponent();
    ShutdownTemplateSpawnerComponent();
    ShutdownLifetimeComponent();
    ShutdownLogicCompareComponent();
    ShutdownLogicBranchComponent();
    ShutdownLogicBranchListenerComponent();
    ShutdownLogicRelayComponent();
    ShutdownLogicCounterComponent();
    ShutdownLogicCaseComponent();
    ShutdownLogicTimerComponent();
    ShutdownArsenalComponent();
    ShutdownAIHintComponent();
    ShutdownUsableComponent();
    ShutdownExplodeComponent();
    ShutdownPaintThinnerCounterComponent();
    ShutdownPhysicsStimulusComponent();
    ShutdownPressurePlateComponent();
    ShutdownRenderProxyComponent();
    ShutdownSeedPointComponent();
    ShutdownPathVolumeComponent();
    ShutdownTriggerVolumeProxyComponent();
    ShutdownTriggerPlaneProxyComponent();
    ShutdownSplineFollowerComponent();
    ShutdownSplineTrackerComponent();
    ShutdownSplineKnotComponent();
    ShutdownRotatorComponent();
    ShutdownAmmoRechargeComponent();
    ShutdownHealthComponent();
    ShutdownInventoryComponent();
    ShutdownVendingComponent();
    ShutdownProjectileComponent();
    ShutdownPuddleComponent();
    ShutdownShooterComponent();
    ShutdownPlayerPickupComponent();
    ShutdownCameraControlPointComponent();
    ShutdownTargetableComponent();
    ShutdownLODComponent();
    ShutdownChildComponent();
    ShutdownWeaponComponent();
    ShutdownTeamComponent();
    ShutdownAttractRepelComponent();
    ShutdownStunRadiusComponent();
    ShutdownVulnerabilityComponent();
    ShutdownRenderSceneEffectsComponent();
    ShutdownParticleSystemControllerComponent();
    ShutdownFXComponent();
    ShutdownGameEventsComponent();
    ShutdownAudioControllerComponent();
    ShutdownSkyboxComponent();
    ShutdownJPSSceneGraphComponent();
    ShutdownJPSLightComponent();
    ShutdownJPSTransformationComponent();
    ShutdownJPSPrefabComponent();
    ShutdownJPSCameraComponent();
    ShutdownDecalComponent();
    ShutdownR3MTEffectsComponent();
    ShutdownEntityTrackerComponent();
    ShutdownDynamicallyLitComponent();
    ShutdownAnimationSyncComponent();
    ShutdownRadialEffectComponent();
    ShutdownTurretComponent();
    ShutdownConversationComponent();
    ShutdownJPSLightBakingComponent();
    ShutdownJPSLightReceiverComponent();
    ShutdownShadowComponent();
    ShutdownStimulusReflectComponent();
    ShutdownStatusComponent();
    ShutdownPatrolNodeComponent();
    ShutdownBeamComponent();
    ShutdownNIF();
    ShutdownHKX();
    ShutdownHKXBehavior();
    ShutdownHKXBehaviorData();
    ShutdownKFM();
    ShutdownKF();
    ShutdownLIT();
    ShutdownHKW();
    ShutdownGameServices();
    ShutdownEntityTypes();

    Settings* config = settings;
    if (config) DeleteSettings(config);
    settings = 0;
    if (services) DestroyServices(services, 1);
    services = 0;
}
#endif
}
