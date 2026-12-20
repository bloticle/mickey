// Retail registrations pair each name with its creation callback.
// The caller receives the secondary interface at a class-specific offset into the object.
// The allocation tag type and constructor signatures are provisional.
extern "C" void* Allocate(unsigned size, const unsigned* allocationTag);

#define COMPONENT_FACTORY(Type, Size, Offset)                                       \
    extern "C" void* Construct##Type(void* storage);                         \
    extern "C" void* Create##Type() {                                        \
        unsigned allocationTag = 0;                                         \
        void* object = Allocate(Size, &allocationTag);                        \
        if (object) object = Construct##Type(object);                         \
        if (object) object = static_cast<char*>(object) + Offset;                  \
        return object;                                                       \
    }

#ifdef Factory_MoodComponent
COMPONENT_FACTORY(MoodComponent, 0x48, 0x8) // registration 0xC83C8
#endif

#ifdef Factory_TrackingComponent
COMPONENT_FACTORY(TrackingComponent, 0x44, 0x14) // registration 0xC82B0
COMPONENT_FACTORY(Cursor3DComponent, 0x140, 0x8) // registration 0xC8278
#endif

#ifdef Factory_JPSGeneralEntity
COMPONENT_FACTORY(JPSGeneralEntity, 0x48, 0x8) // registration 0x200F28
#endif

#ifdef Factory_BeamComponent
COMPONENT_FACTORY(BeamComponent, 0x70, 0x8) // registration 0x200C8C
COMPONENT_FACTORY(PatrolNodeComponent, 0x38, 0x8) // registration 0x200C54
COMPONENT_FACTORY(StatusComponent, 0x34, 0x8) // registration 0x200C1C
#endif

#ifdef Factory_ShadowComponent
COMPONENT_FACTORY(ShadowComponent, 0x5C, 0x8) // registration 0x200BAC
COMPONENT_FACTORY(JPSLightReceiverComponent, 0x2C, 0x8) // registration 0x200B74
#endif

#ifdef Factory_ConversationComponent
COMPONENT_FACTORY(ConversationComponent, 0x40, 0x8) // registration 0x200B04
#endif

#ifdef Factory_RadialEffectComponent
COMPONENT_FACTORY(RadialEffectComponent, 0x44, 0x8) // registration 0x200A94
#endif

#ifdef Factory_R3MTEffectsComponent
COMPONENT_FACTORY(R3MTEffectsComponent, 0x3C, 0x8) // registration 0x2009B4
COMPONENT_FACTORY(DecalComponent, 0x38, 0x8) // registration 0x20097C
COMPONENT_FACTORY(JPSCameraComponent, 0x70, 0x8) // registration 0x200944
#endif

#ifdef Factory_SkyboxComponent
COMPONENT_FACTORY(SkyboxComponent, 0x6C, 0x8) // registration 0x20082C
#endif

#ifdef Factory_ProjectileComponent
COMPONENT_FACTORY(ProjectileComponent, 0x150, 0x8) // registration 0x20043C
#endif

#ifdef Factory_SplineTrackerComponent
COMPONENT_FACTORY(SplineTrackerComponent, 0x3C, 0x8) // registration 0x2002B4
#endif

#ifdef Factory_PathVolumeComponent
COMPONENT_FACTORY(PathVolumeComponent, 0x30, 0x8) // registration 0x2001D4
COMPONENT_FACTORY(SeedPointComponent, 0x30, 0x8) // registration 0x20019C
COMPONENT_FACTORY(RenderProxyComponent, 0x30, 0x8) // registration 0x200164
COMPONENT_FACTORY(PressurePlateComponent, 0x68, 0x8) // registration 0x20012C
COMPONENT_FACTORY(PhysicsStimulusComponent, 0x58, 0x8) // registration 0x2000F4
COMPONENT_FACTORY(PaintThinnerCounterComponent, 0xAC, 0x8) // registration 0x2000BC
COMPONENT_FACTORY(ExplodeComponent, 0x3C, 0x8) // registration 0x200084
COMPONENT_FACTORY(UsableComponent, 0x44, 0x14) // registration 0x20004C
COMPONENT_FACTORY(AIHintComponent, 0x2C, 0x8) // registration 0x200014
COMPONENT_FACTORY(ArsenalComponent, 0x30, 0x8) // registration 0x1FFFDC
COMPONENT_FACTORY(LogicTimerComponent, 0x34, 0x8) // registration 0x1FFFA4
COMPONENT_FACTORY(LogicCaseComponent, 0x38, 0x8) // registration 0x1FFF6C
COMPONENT_FACTORY(LogicCounterComponent, 0x2C, 0x8) // registration 0x1FFF34
COMPONENT_FACTORY(LogicRelayComponent, 0x2C, 0x8) // registration 0x1FFEFC
COMPONENT_FACTORY(LogicBranchListenerComponent, 0x30, 0x8) // registration 0x1FFEC4
COMPONENT_FACTORY(LogicBranchComponent, 0x2C, 0x8) // registration 0x1FFE8C
COMPONENT_FACTORY(LogicCompareComponent, 0x2C, 0x8) // registration 0x1FFE54
COMPONENT_FACTORY(LifetimeComponent, 0x54, 0x8) // registration 0x1FFE1C
COMPONENT_FACTORY(TemplateSpawnerComponent, 0x78, 0x8) // registration 0x1FFDE4
#endif

#ifdef Factory_AIPathDatabaseComponent
COMPONENT_FACTORY(AIPathDatabaseComponent, 0x30, 0x8) // registration 0x1FFD3C
#endif

#ifdef Factory_PhysicsJigsawComponent
COMPONENT_FACTORY(PhysicsJigsawComponent, 0x90, 0x14) // registration 0x1FFAD4
#endif
