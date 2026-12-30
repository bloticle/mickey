# Retail section inventory

Counts cover linked source ranges in the mixed build. The REL exception index remains unrecovered. Offsets and addresses are hexadecimal. BSS occupies no file bytes.

**3,174,249 of 14,124,120 file bytes** are attributed to linked source (22.4740%). Both binaries still depend on retail objects.

| Target | Recovered | Remaining |
|---|---:|---:|
| sys/main.dol | 942,033 | 6,376,463 |
| files/MickeyF213923.213924.rel | 2,232,216 | 4,573,408 |

## DOL initialized data

The audit checks both linker response files for extracted objects in source ranges. For the sections below it compares relocation-free compiler output with retail at the split address. It excludes trailing linker padding and counts relocated interface tables separately.

| Section | Directly matched bytes |
|---|---:|
| `.data` | 4,013 |
| `.rodata` | 66,627 |
| `.sdata` | 93 |
| `.sdata2` | 1,832 |

## Zero-initialized storage

The DOL startup table lists three regions cleared at boot. Its outer span also contains alignment gaps and initialized `.sdata2`. The REL loader allocates its own BSS at runtime, so the REL address is a section offset. The object column excludes split padding. None of this storage contributes to file progress.

| Target | Section | Address or offset | Alignment | Bytes | Source object bytes | Remaining |
|---|---|---:|---:|---:|---:|---:|
| DOL | `.sbss` | 0x806FD1E0 | 32 | 2,420 | 308 | 2,112 |
| DOL | `.sbss2` | 0x806FF480 | 32 | 16 | 0 | 16 |
| DOL | `.bss` | 0x806FF4C0 | 64 | 862,616 | 25,768 | 836,848 |
| REL | `.bss` | +0x00000000 | 32 | 461,836 | 3,132 | 458,704 |

Named source files account for 1,585,156 REL code bytes. Another 290,384 bytes come from shared implementations whose class identities are unresolved.

## Unidentified REL classes

| Source | Code bytes |
|---|---:|
| Other destructor groups | 147,688 |
| [RegisteredFactories.cpp](src/unidentified/RegisteredFactories.cpp) | 66,880 |
| [ObjectCleanup.cpp](src/unidentified/destructors/ObjectCleanup.cpp) | 49,112 |
| [MemberCleanup.cpp](src/unidentified/destructors/MemberCleanup.cpp) | 20,944 |
| [ObjectConstruction.cpp](src/unidentified/ObjectConstruction.cpp) | 5,760 |

## Named REL source ranges

| Source | Code bytes |
|---|---:|
| [HashTable.cpp](Code/Engine/Containers/HashTable.cpp) | 140,740 |
| [Array.cpp](Code/Engine/Containers/Array.cpp) | 80,072 |
| [ScriptRegistry.cpp](Code/Engine/Scripting/ScriptRegistry.cpp) | 67,340 |
| [PropertyNames.cpp](Code/Engine/Components/PropertyNames.cpp) | 37,228 |
| [ComponentIdentity.cpp](Code/Engine/Components/ComponentIdentity.cpp) | 30,704 |
| [EnemySettings.cpp](Code/Game/AI/EnemySettings.cpp) | 30,192 |
| [Kaim_ClassRegistration.cpp](Code/ThirdParty/Kynapse/Kaim_ClassRegistration.cpp) | 24,032 |
| [BehaviorSettings.cpp](Code/Game/AI/BehaviorSettings.cpp) | 23,788 |
| [RegisteredTypeName.cpp](Code/Engine/RegisteredTypeName.cpp) | 22,792 |
| [ArrayProperty.cpp](Code/Engine/Components/ArrayProperty.cpp) | 21,064 |
| [CameraController.cpp](Code/Game/SceneApp/CameraController.cpp) | 18,240 |
| [ComponentProperties.cpp](Code/Engine/Components/ComponentProperties.cpp) | 16,968 |
| [BlotlingSettings.cpp](Code/Game/AI/BlotlingSettings.cpp) | 14,936 |
| [BrainScripts.cpp](Code/Game/AI/BrainScripts.cpp) | 14,912 |
| [LogicScripts.cpp](Code/Engine/Scripting/LogicScripts.cpp) | 13,684 |
| [lparser.c](Code/Engine/Scripting/Lua/lparser.c) | 12,968 |
| [NamedEntrySort.cpp](Code/Engine/Containers/NamedEntrySort.cpp) | 12,720 |
| [FloatFactories.cpp](Code/Engine/Components/FloatFactories.cpp) | 12,204 |
| [TaskDependencies.cpp](Code/Game/SceneApp/TaskDependencies.cpp) | 12,060 |
| [ObjectMultiMemberDtor.cpp](Code/ThirdParty/Gamebryo/ObjectMultiMemberDtor.cpp) | 11,752 |
| [EntityScripts.cpp](Code/Engine/Scripting/EntityScripts.cpp) | 10,924 |
| [PropertyBindings.cpp](Code/Engine/Components/PropertyBindings.cpp) | 10,920 |
| [WorldScripts.cpp](Code/Engine/Scripting/WorldScripts.cpp) | 10,368 |
| [AnimationComponent.cpp](Code/Engine/Animation/AnimationComponent.cpp) | 10,312 |
| [AnimationNames.cpp](Code/Engine/Animation/AnimationNames.cpp) | 10,192 |
| [SceneScripts.cpp](Code/Game/SceneApp/SceneScripts.cpp) | 9,976 |
| [lvm_full.cpp](Code/Engine/Scripting/Lua/lvm_full.cpp) | 9,652 |
| [OverShoulderCamera.cpp](Code/Engine/Components/OverShoulderCamera.cpp) | 9,632 |
| [LinkedTrivial_REL.cpp](Code/AutoRecovered/LinkedTrivial_REL.cpp) | 9,336 |
| [SightSettings.cpp](Code/Game/AI/SightSettings.cpp) | 9,112 |
| [ClassRegistration.cpp](Code/ThirdParty/Kynapse/ClassRegistration.cpp) | 9,064 |
| [BehaviorDestruction.cpp](Code/Game/AI/BehaviorDestruction.cpp) | 8,924 |
| [GuardianSettings.cpp](Code/Game/AI/GuardianSettings.cpp) | 8,412 |
| [PointerMap.cpp](Code/Engine/Containers/PointerMap.cpp) | 8,380 |
| [lapi.cpp](Code/Engine/Scripting/Lua/lapi.cpp) | 8,252 |
| [FrontEndMenus.cpp](Code/Game/SceneApp/FrontEndMenus.cpp) | 8,164 |
| [lcode.c](Code/Engine/Scripting/Lua/lcode.c) | 8,004 |
| [lstr_rest.cpp](Code/Engine/Scripting/Lua/lstr_rest.cpp) | 7,828 |
| [HashQuery.cpp](Code/Engine/Containers/HashQuery.cpp) | 7,660 |
| [JPSGeneralEntity.cpp](Code/Engine/Entities/JPSGeneralEntity.cpp) | 7,496 |
| [llex.c](Code/Engine/Scripting/Lua/llex.c) | 7,496 |
| [ScalarProperty.cpp](Code/Engine/Components/ScalarProperty.cpp) | 7,404 |
| [NamedObjectLookup.cpp](Code/Engine/NamedObjectLookup.cpp) | 7,320 |
| [GameMenus.cpp](Code/Game/SceneApp/GameMenus.cpp) | 7,304 |
| [ScreenEffects.cpp](Code/Game/SceneApp/ScreenEffects.cpp) | 7,168 |
| [PropertyDefaults.cpp](Code/Engine/Components/PropertyDefaults.cpp) | 7,088 |
| [InputNames.cpp](Code/Engine/Input/InputNames.cpp) | 7,076 |
| [PropertyScripts.cpp](Code/Engine/Scripting/PropertyScripts.cpp) | 7,016 |
| [ObjectLifetime.cpp](Code/Engine/Objects/ObjectLifetime.cpp) | 7,008 |
| [ObjectArray.cpp](Code/Engine/Containers/ObjectArray.cpp) | 6,956 |
| [SceneTypes.cpp](Code/Game/SceneApp/SceneTypes.cpp) | 6,900 |
| [ComponentConstruction.cpp](Code/Engine/Components/ComponentConstruction.cpp) | 6,872 |
| [ObjectExtendedDtor.cpp](Code/ThirdParty/Gamebryo/ObjectExtendedDtor.cpp) | 6,860 |
| [ComponentInitialization.cpp](Code/Engine/Components/ComponentInitialization.cpp) | 6,568 |
| [ClassFactoryRegister.cpp](Code/ThirdParty/Kynapse/ClassFactoryRegister.cpp) | 6,368 |
| [RelAccessors.cpp](Code/AutoRecovered/RelAccessors.cpp) | 6,364 |
| [AdjusterThunk.cpp](Code/Engine/Objects/AdjusterThunk.cpp) | 6,296 |
| [WeaponComponent.cpp](Code/Engine/Components/WeaponComponent.cpp) | 6,140 |
| [MickeyPlayerControllerComponent.cpp](Code/Engine/Components/MickeyPlayerControllerComponent.cpp) | 6,112 |
| [HashTableInsert.cpp](Code/Engine/Containers/HashTableInsert.cpp) | 6,020 |
| [NodePoolGrow.cpp](Code/Engine/Containers/NodePoolGrow.cpp) | 6,000 |
| [liolib.cpp](Code/Engine/Scripting/Lua/liolib.cpp) | 5,892 |
| [lbaselib.cpp](Code/Engine/Scripting/Lua/lbaselib.cpp) | 5,668 |
| [PropertyConstruction.cpp](Code/Engine/Components/PropertyConstruction.cpp) | 5,476 |
| [ltable.c](Code/Engine/Scripting/Lua/ltable.c) | 5,440 |
| [ComponentFactories.cpp](Code/Engine/Components/ComponentFactories.cpp) | 5,396 |
| [RetainedList.cpp](Code/Engine/Containers/RetainedList.cpp) | 5,328 |
| [ObjectRefPtrDtor.cpp](Code/ThirdParty/Gamebryo/ObjectRefPtrDtor.cpp) | 5,120 |
| [RobotArmGeneralBehavior.cpp](Code/Game/AI/RobotArmGeneralBehavior.cpp) | 5,044 |
| [NodePoolDestructor.cpp](Code/Engine/Containers/NodePoolDestructor.cpp) | 5,016 |
| [lauxlib.cpp](Code/Engine/Scripting/Lua/lauxlib.cpp) | 4,964 |
| [PlayerScore.cpp](Code/Game/SceneApp/PlayerScore.cpp) | 4,916 |
| [AnimationScripts.cpp](Code/Engine/Animation/AnimationScripts.cpp) | 4,900 |
| [InputManager.cpp](Code/Engine/Input/InputManager.cpp) | 4,784 |
| [LocatedMapAccess.cpp](Code/Engine/Containers/LocatedMapAccess.cpp) | 4,692 |
| [loadlib.c](Code/Engine/Scripting/Lua/loadlib.c) | 4,600 |
| [ComponentFactoryCreate.cpp](Code/Engine/Objects/ComponentFactoryCreate.cpp) | 4,572 |
| [ldebug_rest.cpp](Code/Engine/Scripting/Lua/ldebug_rest.cpp) | 4,568 |
| [NavigationSettings.cpp](Code/Game/AI/NavigationSettings.cpp) | 4,556 |
| [CountdownTimer.cpp](Code/Game/SceneApp/CountdownTimer.cpp) | 4,348 |
| [SceneSettings.cpp](Code/Game/SceneApp/SceneSettings.cpp) | 4,340 |
| [DescriptorAccessors.cpp](Code/Engine/Components/DescriptorAccessors.cpp) | 4,304 |
| [ConversationSequence.cpp](Code/Engine/Scripting/ConversationSequence.cpp) | 4,276 |
| [ldblib.cpp](Code/Engine/Scripting/Lua/ldblib.cpp) | 4,276 |
| [MotionScripts.cpp](Code/Engine/Components/MotionScripts.cpp) | 4,216 |
| [TriggerComponent.cpp](Code/Engine/Components/TriggerComponent.cpp) | 4,216 |
| [lundump.cpp](Code/Engine/Scripting/Lua/lundump.cpp) | 4,092 |
| [MickeyPlayerMotionControllerComponent.cpp](Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) | 4,012 |
| [Brush.cpp](Code/Game/SceneApp/Brush.cpp) | 3,984 |
| [SteeringParameters.cpp](Code/Game/AI/SteeringParameters.cpp) | 3,960 |
| [InterfaceForwarding.cpp](Code/Engine/Components/InterfaceForwarding.cpp) | 3,896 |
| [SceneComponentFactories.cpp](Code/Engine/Components/SceneComponentFactories.cpp) | 3,840 |
| [GameplayEvents.cpp](Code/Engine/Scripting/GameplayEvents.cpp) | 3,824 |
| [ArrayReallocate.cpp](Code/Engine/Containers/ArrayReallocate.cpp) | 3,756 |
| [AudioPlaybackScripts.cpp](Code/Engine/Scripting/AudioPlaybackScripts.cpp) | 3,728 |
| [ComponentMetadata.cpp](Code/Engine/Components/ComponentMetadata.cpp) | 3,716 |
| [AssetHandlers.cpp](Code/Game/SceneApp/AssetHandlers.cpp) | 3,676 |
| [EventScripts.cpp](Code/Engine/Scripting/EventScripts.cpp) | 3,600 |
| [JPSComponentTemplate.cpp](Code/Engine/Components/JPSComponentTemplate.cpp) | 3,524 |
| [InventoryScripts.cpp](Code/Engine/Scripting/InventoryScripts.cpp) | 3,496 |
| [GameState.cpp](Code/Game/SceneApp/GameState.cpp) | 3,488 |
| [PooledObjectDelete.cpp](Code/Engine/Memory/PooledObjectDelete.cpp) | 3,476 |
| [ldo_rest.c](Code/Engine/Scripting/Lua/ldo_rest.c) | 3,464 |
| [Hud.cpp](Code/Game/SceneApp/Hud.cpp) | 3,460 |
| [lgc_rest.cpp](Code/Engine/Scripting/Lua/lgc_rest.cpp) | 3,448 |
| [RegisteredFactories.cpp](Code/Engine/Objects/RegisteredFactories.cpp) | 3,424 |
| [LogicComponents.cpp](Code/Engine/Components/LogicComponents.cpp) | 3,416 |
| [ObjectLifetime.cpp](Code/Engine/ObjectLifetime.cpp) | 3,396 |
| [lstr_pat.cpp](Code/Engine/Scripting/Lua/lstr_pat.cpp) | 3,336 |
| [CameraPass.cpp](Code/Game/SceneApp/CameraPass.cpp) | 3,328 |
| [DescriptorMethods.cpp](Code/Engine/Components/DescriptorMethods.cpp) | 3,308 |
| [PostProcessPass.cpp](Code/Engine/Components/PostProcessPass.cpp) | 3,308 |
| [ShooterComponent.cpp](Code/Engine/Components/ShooterComponent.cpp) | 3,276 |
| [GameStateScripts.cpp](Code/Game/SceneApp/GameStateScripts.cpp) | 3,264 |
| [GrowableArrayReserve.cpp](Code/Engine/Containers/GrowableArrayReserve.cpp) | 3,240 |
| [RepeatedHelpers.cpp](Code/Engine/RepeatedHelpers.cpp) | 3,232 |
| [RegisteredObjectList.cpp](Code/Engine/Containers/RegisteredObjectList.cpp) | 3,220 |
| [RenderScripts.cpp](Code/Engine/Scripting/RenderScripts.cpp) | 3,180 |
| [InventoryComponent.cpp](Code/Engine/Components/InventoryComponent.cpp) | 3,120 |
| [ContainerDestructors.cpp](Code/Engine/Containers/ContainerDestructors.cpp) | 3,096 |
| [MovieVariables.cpp](Code/Game/SceneApp/MovieVariables.cpp) | 3,044 |
| [MovementQueries.cpp](Code/Game/AI/MovementQueries.cpp) | 3,028 |
| [InventoryUpdates.cpp](Code/Engine/Components/InventoryUpdates.cpp) | 3,016 |
| [OwnedObjectArray.cpp](Code/Engine/Containers/OwnedObjectArray.cpp) | 2,952 |
| [CollectByType.cpp](Code/Engine/Objects/CollectByType.cpp) | 2,928 |
| [CombatEvents.cpp](Code/Game/AI/CombatEvents.cpp) | 2,916 |
| [RetainedArray.cpp](Code/Engine/Containers/RetainedArray.cpp) | 2,916 |
| [SplineFollowerComponent.cpp](Code/Engine/Components/SplineFollowerComponent.cpp) | 2,896 |
| [GrowableArray.cpp](Code/Engine/Containers/GrowableArray.cpp) | 2,848 |
| [HealthScripts.cpp](Code/Engine/Scripting/HealthScripts.cpp) | 2,832 |
| [SmallQueries.cpp](Code/Engine/Objects/SmallQueries.cpp) | 2,828 |
| [ChainedMap.cpp](Code/Engine/Containers/ChainedMap.cpp) | 2,800 |
| [BeetleworxCrawlerSpin.cpp](Code/Game/AI/BeetleworxCrawlerSpin.cpp) | 2,796 |
| [VulnerabilityComponent.cpp](Code/Engine/Components/VulnerabilityComponent.cpp) | 2,748 |
| [TreeLookup.cpp](Code/Engine/Containers/TreeLookup.cpp) | 2,744 |
| [AttackStates.cpp](Code/Game/AI/AttackStates.cpp) | 2,740 |
| [ArsenalComponent.cpp](Code/Engine/Components/ArsenalComponent.cpp) | 2,732 |
| [ConversationManager.cpp](Code/Engine/Scripting/ConversationManager.cpp) | 2,728 |
| [PhysicsRigidBodyComponent.cpp](Code/Engine/Components/PhysicsRigidBodyComponent.cpp) | 2,704 |
| [Controller.cpp](Code/Engine/Input/Controller.cpp) | 2,692 |
| [SplineScripts.cpp](Code/Engine/Scripting/SplineScripts.cpp) | 2,684 |
| [GameClock.cpp](Code/Engine/GameClock.cpp) | 2,680 |
| [BufferRelease.cpp](Code/Engine/Containers/BufferRelease.cpp) | 2,672 |
| [ParticleSystemController.cpp](Code/Engine/Components/ParticleSystemController.cpp) | 2,672 |
| [BehaviorManager.cpp](Code/Game/AI/BehaviorManager.cpp) | 2,644 |
| [SketchScripts.cpp](Code/Engine/Scripting/SketchScripts.cpp) | 2,596 |
| [DeletingDestructors.cpp](Code/Engine/Objects/DeletingDestructors.cpp) | 2,588 |
| [InputQueries.cpp](Code/Engine/Input/InputQueries.cpp) | 2,572 |
| [EntityEffectScripts.cpp](Code/Engine/Scripting/EntityEffectScripts.cpp) | 2,568 |
| [SceneTraversal.cpp](Code/Engine/Scene/SceneTraversal.cpp) | 2,544 |
| [MemberDestructors.cpp](Code/Engine/NiSystem/MemberDestructors.cpp) | 2,496 |
| [CreateManager.cpp](Code/Engine/Objects/CreateManager.cpp) | 2,484 |
| [OrderedTree.cpp](Code/Engine/Containers/OrderedTree.cpp) | 2,480 |
| [Objectives.cpp](Code/Game/SceneApp/Objectives.cpp) | 2,472 |
| [SharedLinkArray.cpp](Code/Engine/Containers/SharedLinkArray.cpp) | 2,440 |
| [WrapperFunctions.cpp](Code/Engine/Containers/WrapperFunctions.cpp) | 2,440 |
| [ChildComponent.cpp](Code/Engine/Components/ChildComponent.cpp) | 2,432 |
| [ReferenceCount.cpp](Code/Engine/ReferenceCount.cpp) | 2,400 |
| [VectorStorage.cpp](Code/Engine/Containers/VectorStorage.cpp) | 2,396 |
| [PoolPreallocate.cpp](Code/Engine/Objects/PoolPreallocate.cpp) | 2,380 |
| [NameTableDestructor.cpp](Code/Engine/Containers/NameTableDestructor.cpp) | 2,280 |
| [loslib.c](Code/Engine/Scripting/Lua/loslib.c) | 2,276 |
| [ScriptArgs.cpp](Code/Engine/Scripting/ScriptArgs.cpp) | 2,244 |
| [ltablib.cpp](Code/Engine/Scripting/Lua/ltablib.cpp) | 2,240 |
| [EnvironmentScripts.cpp](Code/Engine/Scripting/EnvironmentScripts.cpp) | 2,236 |
| [HandleArray.cpp](Code/Engine/Entities/HandleArray.cpp) | 2,232 |
| [AnimationSequences.cpp](Code/Engine/Animation/AnimationSequences.cpp) | 2,228 |
| [DestructorShapes.cpp](Code/Engine/NiSystem/DestructorShapes.cpp) | 2,224 |
| [SimpleDeletingDtor.cpp](Code/Engine/Common/SimpleDeletingDtor.cpp) | 2,212 |
| [HomeButtonMenu.cpp](Code/Game/SceneApp/HomeButtonMenu.cpp) | 2,204 |
| [JPSTransformationComponent.cpp](Code/Engine/Components/JPSTransformationComponent.cpp) | 2,184 |
| [HandleDispatch.cpp](Code/Engine/Entities/HandleDispatch.cpp) | 2,160 |
| [RetainedPushBack.cpp](Code/Engine/Containers/RetainedPushBack.cpp) | 2,160 |
| [GlobalDataManager.cpp](Code/Game/SceneApp/GlobalDataManager.cpp) | 2,116 |
| [PaintThinnerScripts.cpp](Code/Engine/Scripting/PaintThinnerScripts.cpp) | 2,116 |
| [AttackBehavior.cpp](Code/Game/AI/AttackBehavior.cpp) | 2,108 |
| [AnimationPose.cpp](Code/Engine/Animation/AnimationPose.cpp) | 2,104 |
| [SharedNodePool.cpp](Code/Engine/Containers/SharedNodePool.cpp) | 2,100 |
| [FixedStringSetters.cpp](Code/Engine/Objects/FixedStringSetters.cpp) | 2,072 |
| [ParticleSystemControllerComponent.cpp](Code/Engine/Components/ParticleSystemControllerComponent.cpp) | 2,072 |
| [MenuEffects.cpp](Code/Game/SceneApp/MenuEffects.cpp) | 2,068 |
| [StringMapSet.cpp](Code/Engine/Containers/StringMapSet.cpp) | 2,064 |
| [ConversationComponent.cpp](Code/Engine/Components/ConversationComponent.cpp) | 2,064 |
| [PaintThinnerSettings.cpp](Code/Engine/Components/PaintThinnerSettings.cpp) | 2,048 |
| [ldo.cpp](Code/Engine/Scripting/Lua/ldo.cpp) | 2,044 |
| [EngineAllocation.cpp](Code/Engine/Containers/EngineAllocation.cpp) | 2,040 |
| [lgc.cpp](Code/Engine/Scripting/Lua/lgc.cpp) | 1,988 |
| [SmallHelpers.cpp](Code/Engine/Containers/SmallHelpers.cpp) | 1,976 |
| [PropertyValue.cpp](Code/Engine/Components/PropertyValue.cpp) | 1,968 |
| [PatrolCommands.cpp](Code/Game/AI/PatrolCommands.cpp) | 1,948 |
| [VendingComponent.cpp](Code/Engine/Components/VendingComponent.cpp) | 1,948 |
| [lmathlib.cpp](Code/Engine/Scripting/Lua/lmathlib.cpp) | 1,944 |
| [NiTArraySetAtGrow.cpp](Code/Engine/Common/NiTArraySetAtGrow.cpp) | 1,920 |
| [TeamComponent.cpp](Code/Engine/Components/TeamComponent.cpp) | 1,896 |
| [SplineKnotComponent.cpp](Code/Engine/Components/SplineKnotComponent.cpp) | 1,876 |
| [SinglePropertyCleanup.cpp](Code/Engine/Components/SinglePropertyCleanup.cpp) | 1,872 |
| [ObjectDeletingDtor.cpp](Code/ThirdParty/Havok/ObjectDeletingDtor.cpp) | 1,860 |
| [PressurePlateComponent.cpp](Code/Engine/Components/PressurePlateComponent.cpp) | 1,848 |
| [ReferenceVector.cpp](Code/Engine/Containers/ReferenceVector.cpp) | 1,836 |
| [lstrlib.cpp](Code/Engine/Scripting/Lua/lstrlib.cpp) | 1,800 |
| [LogicRegistration.cpp](Code/Engine/Components/LogicRegistration.cpp) | 1,796 |
| [ProjectileComponent.cpp](Code/Engine/Components/ProjectileComponent.cpp) | 1,784 |
| [PaintThinnerCounterComponent.cpp](Code/Engine/Components/PaintThinnerCounterComponent.cpp) | 1,764 |
| [ComponentScripts.cpp](Code/Engine/Scripting/ComponentScripts.cpp) | 1,752 |
| [GuardianManagerComponent.cpp](Code/Engine/Components/GuardianManagerComponent.cpp) | 1,732 |
| [Collectibles.cpp](Code/Game/SceneApp/Collectibles.cpp) | 1,732 |
| [BrainMovement.cpp](Code/Game/AI/BrainMovement.cpp) | 1,724 |
| [SystemMessages.cpp](Code/Game/SceneApp/SystemMessages.cpp) | 1,724 |
| [SmallArrayMethods.cpp](Code/Engine/Containers/SmallArrayMethods.cpp) | 1,720 |
| [AIHintScripts.cpp](Code/Game/AI/AIHintScripts.cpp) | 1,712 |
| [HashTableLookup.cpp](Code/Engine/Containers/HashTableLookup.cpp) | 1,708 |
| [TypedObjectCreate.cpp](Code/Engine/TypedObjectCreate.cpp) | 1,704 |
| [PropertyStorage.cpp](Code/Engine/Components/PropertyStorage.cpp) | 1,692 |
| [PooledListDestructor.cpp](Code/Engine/Containers/PooledListDestructor.cpp) | 1,680 |
| [SmallHelpers.cpp](Code/Engine/SmallHelpers.cpp) | 1,680 |
| [NumberedNameList.cpp](Code/Engine/Components/NumberedNameList.cpp) | 1,680 |
| [AudioComponent.cpp](Code/Engine/Components/AudioComponent.cpp) | 1,656 |
| [ArrayHelpers.cpp](Code/Engine/Containers/ArrayHelpers.cpp) | 1,640 |
| [BehaviorLookup.cpp](Code/Game/AI/BehaviorLookup.cpp) | 1,628 |
| [SmallMethods.cpp](Code/Engine/SmallMethods.cpp) | 1,568 |
| [RepeatedMethods.cpp](Code/Engine/RepeatedMethods.cpp) | 1,544 |
| [HashBytes.cpp](Code/Engine/HashBytes.cpp) | 1,488 |
| [BoneScaleComponent.cpp](Code/Engine/Components/BoneScaleComponent.cpp) | 1,484 |
| [AlarmResponse.cpp](Code/Game/AI/AlarmResponse.cpp) | 1,468 |
| [Name.cpp](Code/Engine/Name.cpp) | 1,440 |
| [ResourceArray.cpp](Code/Engine/Containers/ResourceArray.cpp) | 1,440 |
| [AISystemScripts.cpp](Code/Game/AI/AISystemScripts.cpp) | 1,428 |
| [SceneModel.cpp](Code/Game/SceneApp/SceneModel.cpp) | 1,420 |
| [ObjectCreateFactory.cpp](Code/ThirdParty/Gamebryo/ObjectCreateFactory.cpp) | 1,416 |
| [QuestGiverScripts.cpp](Code/Game/SceneApp/QuestGiverScripts.cpp) | 1,408 |
| [PoolAcquire.cpp](Code/Engine/Objects/PoolAcquire.cpp) | 1,400 |
| [PaintThinnerCounterScripts.cpp](Code/Engine/Scripting/PaintThinnerCounterScripts.cpp) | 1,396 |
| [RigidBodyScripts.cpp](Code/Engine/Scripting/RigidBodyScripts.cpp) | 1,396 |
| [PhysicsFactories.cpp](Code/Engine/Components/PhysicsFactories.cpp) | 1,384 |
| [ForwardThunk.cpp](Code/Engine/Objects/ForwardThunk.cpp) | 1,372 |
| [AmmoRechargeComponent.cpp](Code/Engine/Components/AmmoRechargeComponent.cpp) | 1,360 |
| [ArrayReset.cpp](Code/Engine/Containers/ArrayReset.cpp) | 1,344 |
| [SizedDestructors.cpp](Code/Engine/Objects/SizedDestructors.cpp) | 1,344 |
| [PointerArray.cpp](Code/Engine/Containers/PointerArray.cpp) | 1,336 |
| [ForceScripts.cpp](Code/Engine/Scripting/ForceScripts.cpp) | 1,336 |
| [CloneEvent.cpp](Code/Engine/Events/CloneEvent.cpp) | 1,332 |
| [SmallQueries.cpp](Code/Engine/SmallQueries.cpp) | 1,316 |
| [TableOperations.cpp](Code/Engine/Containers/TableOperations.cpp) | 1,300 |
| [TextDictionary.cpp](Code/Engine/Localization/TextDictionary.cpp) | 1,296 |
| [UsableComponent.cpp](Code/Engine/Components/UsableComponent.cpp) | 1,288 |
| [CallHelpers.cpp](Code/Engine/CallHelpers.cpp) | 1,276 |
| [ObjectOperations.cpp](Code/Engine/ObjectOperations.cpp) | 1,276 |
| [ComponentTeardown.cpp](Code/Engine/Components/ComponentTeardown.cpp) | 1,260 |
| [SharedLinkList.cpp](Code/Engine/Containers/SharedLinkList.cpp) | 1,260 |
| [ObjectRelease.cpp](Code/Engine/ObjectRelease.cpp) | 1,252 |
| [MovieRuntime.cpp](Code/Game/SceneApp/MovieRuntime.cpp) | 1,236 |
| [PairArrayGrow.cpp](Code/Engine/Containers/PairArrayGrow.cpp) | 1,232 |
| [AddAdjusterThunk.cpp](Code/Engine/Objects/AddAdjusterThunk.cpp) | 1,224 |
| [ComponentUpdate.cpp](Code/Engine/Components/ComponentUpdate.cpp) | 1,220 |
| [ReferenceItems.cpp](Code/Engine/Containers/ReferenceItems.cpp) | 1,192 |
| [AttractRepelComponent.cpp](Code/Engine/Components/AttractRepelComponent.cpp) | 1,176 |
| [StatusRegistration.cpp](Code/Engine/Components/StatusRegistration.cpp) | 1,168 |
| [EntityCollision.cpp](Code/Engine/Entities/EntityCollision.cpp) | 1,164 |
| [lauxlib_loadfile.c](Code/Engine/Scripting/Lua/lauxlib_loadfile.c) | 1,156 |
| [DerivedInitialization.cpp](Code/Engine/Objects/DerivedInitialization.cpp) | 1,152 |
| [MixedHelpers.cpp](Code/Engine/MixedHelpers.cpp) | 1,152 |
| [BasicAIControllerComponent.cpp](Code/Game/AI/BasicAIControllerComponent.cpp) | 1,148 |
| [ClearU16Array.cpp](Code/Engine/Common/ClearU16Array.cpp) | 1,144 |
| [TransformScripts.cpp](Code/Engine/Scripting/TransformScripts.cpp) | 1,144 |
| [GlobalNameReset.cpp](Code/Engine/GlobalNameReset.cpp) | 1,140 |
| [JPSEntityTemplate.cpp](Code/Engine/Components/JPSEntityTemplate.cpp) | 1,140 |
| [lobject_part2.c](Code/Engine/Scripting/Lua/lobject_part2.c) | 1,140 |
| [TypedArrayInsert.cpp](Code/Engine/Containers/TypedArrayInsert.cpp) | 1,120 |
| [MovementTasks.cpp](Code/Game/AI/MovementTasks.cpp) | 1,112 |
| [AdjusterArg2Thunk.cpp](Code/Engine/Objects/AdjusterArg2Thunk.cpp) | 1,096 |
| [PropertyAccess.cpp](Code/Engine/Components/PropertyAccess.cpp) | 1,096 |
| [HandleHelpers.cpp](Code/Engine/HandleHelpers.cpp) | 1,084 |
| [ReferenceInit.cpp](Code/Engine/ReferenceInit.cpp) | 1,080 |
| [GetViewerStrings.cpp](Code/Engine/Objects/GetViewerStrings.cpp) | 1,080 |
| [HealthUpdate.cpp](Code/Engine/Components/HealthUpdate.cpp) | 1,072 |
| [HUDInitialization.cpp](Code/Game/SceneApp/HUDInitialization.cpp) | 1,068 |
| [ForwardingCalls.cpp](Code/Engine/NiSystem/ForwardingCalls.cpp) | 1,056 |
| [TemplateSpawnerScripts.cpp](Code/Engine/Scripting/TemplateSpawnerScripts.cpp) | 1,056 |
| [LargerHelpers.cpp](Code/Engine/Objects/LargerHelpers.cpp) | 1,052 |
| [BehaviorEntries.cpp](Code/Game/AI/BehaviorEntries.cpp) | 1,052 |
| [AttackActions.cpp](Code/Game/AI/AttackActions.cpp) | 1,028 |
| [lfunc.cpp](Code/Engine/Scripting/Lua/lfunc.cpp) | 1,024 |
| [lstate.cpp](Code/Engine/Scripting/Lua/lstate.cpp) | 1,016 |
| [TreeRelease.cpp](Code/Engine/Containers/TreeRelease.cpp) | 980 |
| [JPSLightComponent.cpp](Code/Engine/Components/JPSLightComponent.cpp) | 980 |
| [ObjectDeletingDtor.cpp](Code/ThirdParty/Gamebryo/ObjectDeletingDtor.cpp) | 972 |
| [JigsawEvents.cpp](Code/Engine/Scripting/JigsawEvents.cpp) | 972 |
| [DropdownCounter.cpp](Code/Game/SceneApp/DropdownCounter.cpp) | 968 |
| [VirtualFloatGetter.cpp](Code/Engine/Components/VirtualFloatGetter.cpp) | 960 |
| [LifetimeVariants.cpp](Code/Engine/Objects/LifetimeVariants.cpp) | 956 |
| [FlaggedArrayDestructor.cpp](Code/Engine/Containers/FlaggedArrayDestructor.cpp) | 940 |
| [ArrayClearDealloc.cpp](Code/ThirdParty/Havok/ArrayClearDealloc.cpp) | 928 |
| [ManagedFactories.cpp](Code/Engine/Objects/ManagedFactories.cpp) | 928 |
| [HashErase.cpp](Code/Engine/Containers/HashErase.cpp) | 920 |
| [CallWithByteFlag.cpp](Code/Engine/Objects/CallWithByteFlag.cpp) | 912 |
| [SequenceScripts.cpp](Code/Engine/Scripting/SequenceScripts.cpp) | 900 |
| [EntityTransform.cpp](Code/Engine/Entities/EntityTransform.cpp) | 900 |
| [PhysicsJigsawComponent.cpp](Code/Engine/Components/PhysicsJigsawComponent.cpp) | 900 |
| [NamedLinkMapInsert.cpp](Code/Engine/Containers/NamedLinkMapInsert.cpp) | 896 |
| [BlotTentacleThreeBehavior.cpp](Code/Game/AI/BlotTentacleThreeBehavior.cpp) | 888 |
| [FindSafePlace.cpp](Code/Game/AI/FindSafePlace.cpp) | 888 |
| [HealthValues.cpp](Code/Engine/Components/HealthValues.cpp) | 880 |
| [AssetRegistry.cpp](Code/Game/SceneApp/AssetRegistry.cpp) | 872 |
| [ObjectFactoryCreate.cpp](Code/ThirdParty/Gamebryo/ObjectFactoryCreate.cpp) | 868 |
| [ScriptValueOwner.cpp](Code/Engine/ScriptValueOwner.cpp) | 868 |
| [ArrayReserve.cpp](Code/Engine/Containers/ArrayReserve.cpp) | 864 |
| [ChildEntityScripts.cpp](Code/Engine/Scripting/ChildEntityScripts.cpp) | 852 |
| [lstring.cpp](Code/Engine/Scripting/Lua/lstring.cpp) | 852 |
| [ReferenceSetters.cpp](Code/Engine/ReferenceSetters.cpp) | 840 |
| [StreamArrays.cpp](Code/Engine/Streams/StreamArrays.cpp) | 840 |
| [SplineTrackerComponent.cpp](Code/Engine/Components/SplineTrackerComponent.cpp) | 836 |
| [HealthComponent.cpp](Code/Engine/Components/HealthComponent.cpp) | 824 |
| [FlyCamera.cpp](Code/Game/SceneApp/FlyCamera.cpp) | 816 |
| [lstrlib_match.c](Code/Engine/Scripting/Lua/lstrlib_match.c) | 816 |
| [HeapBackedArray.cpp](Code/Engine/Memory/HeapBackedArray.cpp) | 812 |
| [SkipToNeedle.cpp](Code/Engine/Common/SkipToNeedle.cpp) | 800 |
| [MotionControllerFactory.cpp](Code/Engine/Components/MotionControllerFactory.cpp) | 796 |
| [NameLowerBound.cpp](Code/Engine/Containers/NameLowerBound.cpp) | 792 |
| [StateRequestEvent.cpp](Code/Engine/Components/StateRequestEvent.cpp) | 784 |
| [Archive.cpp](Code/Engine/Archive.cpp) | 784 |
| [TeamScripts.cpp](Code/Engine/Scripting/TeamScripts.cpp) | 776 |
| [lstrlib_match_class.c](Code/Engine/Scripting/Lua/lstrlib_match_class.c) | 772 |
| [Camera.cpp](Code/Game/SceneApp/Camera.cpp) | 768 |
| [MovieLifecycle.cpp](Code/Game/SceneApp/MovieLifecycle.cpp) | 768 |
| [ValidateEntityHandle.cpp](Code/Engine/Entities/ValidateEntityHandle.cpp) | 768 |
| [AnimationRegistration.cpp](Code/Engine/Components/AnimationRegistration.cpp) | 768 |
| [DynamicCastFloatSetter.cpp](Code/Engine/Components/DynamicCastFloatSetter.cpp) | 768 |
| [ValueReader.cpp](Code/Game/SceneApp/ValueReader.cpp) | 748 |
| [ConstructNodeObj.cpp](Code/Engine/Common/ConstructNodeObj.cpp) | 732 |
| [MemberTeardown.cpp](Code/Engine/Objects/MemberTeardown.cpp) | 728 |
| [Language.cpp](Code/Engine/Localization/Language.cpp) | 724 |
| [ObjectClone.cpp](Code/ThirdParty/Gamebryo/ObjectClone.cpp) | 720 |
| [MemberSteps.cpp](Code/Engine/Objects/MemberSteps.cpp) | 700 |
| [TypeQueries.cpp](Code/Engine/TypeQueries.cpp) | 700 |
| [Chain.cpp](Code/Engine/Components/Chain.cpp) | 700 |
| [RendererSettings.cpp](Code/Game/SceneApp/RendererSettings.cpp) | 696 |
| [ElementLoops.cpp](Code/Engine/Containers/ElementLoops.cpp) | 692 |
| [SharedLinkSetAt.cpp](Code/Engine/Containers/SharedLinkSetAt.cpp) | 688 |
| [VirtualIntPropGetter.cpp](Code/Engine/Components/VirtualIntPropGetter.cpp) | 680 |
| [DualArrayVirtualDispatch.cpp](Code/ThirdParty/Kynapse/DualArrayVirtualDispatch.cpp) | 672 |
| [PairMemberDeletingDtor.cpp](Code/ThirdParty/Scaleform/PairMemberDeletingDtor.cpp) | 660 |
| [PairSet.cpp](Code/Engine/Containers/PairSet.cpp) | 656 |
| [ArrayReserve12.cpp](Code/Engine/Containers/ArrayReserve12.cpp) | 648 |
| [CameraSettings.cpp](Code/Engine/Components/CameraSettings.cpp) | 648 |
| [ComponentHeader.cpp](Code/Engine/Components/ComponentHeader.cpp) | 644 |
| [CameraGroundPlane.cpp](Code/Engine/Components/CameraGroundPlane.cpp) | 640 |
| [ldebug.cpp](Code/Engine/Scripting/Lua/ldebug.cpp) | 632 |
| [PooledPair.cpp](Code/Engine/Objects/PooledPair.cpp) | 632 |
| [PointerArrayReserve.cpp](Code/Engine/Containers/PointerArrayReserve.cpp) | 624 |
| [DualEventRegister.cpp](Code/Engine/Events/DualEventRegister.cpp) | 616 |
| [VirtualWordGetter.cpp](Code/Engine/Components/VirtualWordGetter.cpp) | 616 |
| [ObjectSteps.cpp](Code/Engine/Objects/ObjectSteps.cpp) | 616 |
| [LinkedPairDestructor.cpp](Code/Engine/LinkedPairDestructor.cpp) | 600 |
| [RetainedAssign.cpp](Code/Engine/Containers/RetainedAssign.cpp) | 588 |
| [ltablib_iter.c](Code/Engine/Scripting/Lua/ltablib_iter.c) | 588 |
| [StringMapSetEntry.cpp](Code/Engine/Containers/StringMapSetEntry.cpp) | 584 |
| [PointerArrayAddFirstEmpty.cpp](Code/Engine/Containers/PointerArrayAddFirstEmpty.cpp) | 564 |
| [FourWordEqual.cpp](Code/Engine/FourWordEqual.cpp) | 560 |
| [PhysicsPhantomComponent.cpp](Code/Engine/Components/PhysicsPhantomComponent.cpp) | 560 |
| [IndexedPairLookup.cpp](Code/Engine/IndexedPairLookup.cpp) | 552 |
| [GroundPlane.cpp](Code/Game/SceneApp/GroundPlane.cpp) | 552 |
| [ForwardArg2ToArg1.cpp](Code/Engine/Objects/ForwardArg2ToArg1.cpp) | 544 |
| [PlayerPickupComponent.cpp](Code/Engine/Components/PlayerPickupComponent.cpp) | 520 |
| [VtableZeroInit8C10.cpp](Code/Engine/Objects/VtableZeroInit8C10.cpp) | 512 |
| [RetainedListAddHead.cpp](Code/Engine/Containers/RetainedListAddHead.cpp) | 504 |
| [DispatchNodeEvent.cpp](Code/Engine/Common/DispatchNodeEvent.cpp) | 504 |
| [LookupAndCall.cpp](Code/Engine/Common/LookupAndCall.cpp) | 496 |
| [GlobalRegistration.cpp](Code/Engine/Objects/GlobalRegistration.cpp) | 496 |
| [StartupGlobals.cpp](Code/Engine/StartupGlobals.cpp) | 488 |
| [ObjectExtendedDeletingDtor.cpp](Code/ThirdParty/Havok/ObjectExtendedDeletingDtor.cpp) | 488 |
| [IsUnderscoreName.cpp](Code/Engine/Common/IsUnderscoreName.cpp) | 480 |
| [CheckAllNamedChildren.cpp](Code/Engine/Common/CheckAllNamedChildren.cpp) | 480 |
| [AnimationComponentGB.cpp](Code/Engine/Components/AnimationComponentGB.cpp) | 476 |
| [lfunc_gaps.c](Code/Engine/Scripting/Lua/lfunc_gaps.c) | 468 |
| [EventManagerHelpers.cpp](Code/Engine/Events/EventManagerHelpers.cpp) | 464 |
| [ThunkSub8Forward.cpp](Code/Engine/Common/ThunkSub8Forward.cpp) | 456 |
| [NameLength.cpp](Code/Engine/NameLength.cpp) | 448 |
| [lstrlib_case.c](Code/Engine/Scripting/Lua/lstrlib_case.c) | 448 |
| [ReleaseRetainedArray.cpp](Code/Engine/Common/ReleaseRetainedArray.cpp) | 444 |
| [MenuMemory.cpp](Code/Game/SceneApp/MenuMemory.cpp) | 440 |
| [BrainControl.cpp](Code/Game/AI/BrainControl.cpp) | 436 |
| [NullCheckedAdjusterThunk.cpp](Code/Engine/Objects/NullCheckedAdjusterThunk.cpp) | 432 |
| [DisplayLevelScore.cpp](Code/Game/SceneApp/DisplayLevelScore.cpp) | 428 |
| [BucketMapInit.cpp](Code/Engine/Containers/BucketMapInit.cpp) | 420 |
| [lzio.cpp](Code/Engine/Scripting/Lua/lzio.cpp) | 420 |
| [TwoNameDeletingDtor.cpp](Code/Engine/Objects/TwoNameDeletingDtor.cpp) | 416 |
| [BeetleworxCannonScripts.cpp](Code/Game/AI/BeetleworxCannonScripts.cpp) | 408 |
| [ReferenceAssign.cpp](Code/Engine/ReferenceAssign.cpp) | 408 |
| [ObjectStreaming.cpp](Code/ThirdParty/Gamebryo/ObjectStreaming.cpp) | 408 |
| [CountedObjectDestructor.cpp](Code/Engine/CountedObjectDestructor.cpp) | 408 |
| [RetainedMapSetEntry.cpp](Code/Engine/Containers/RetainedMapSetEntry.cpp) | 408 |
| [SetUnlockedExtra.cpp](Code/Game/SceneApp/SetUnlockedExtra.cpp) | 404 |
| [GlobalWordGetter.cpp](Code/Engine/Objects/GlobalWordGetter.cpp) | 384 |
| [RaiseDeathEvent.cpp](Code/Game/SceneApp/RaiseDeathEvent.cpp) | 380 |
| [CallIndirectArg1.cpp](Code/Engine/Common/CallIndirectArg1.cpp) | 380 |
| [MemberConstructors.cpp](Code/Engine/Objects/MemberConstructors.cpp) | 376 |
| [ConditionalLinks.cpp](Code/Engine/Objects/ConditionalLinks.cpp) | 372 |
| [lbaselib_open.c](Code/Engine/Scripting/Lua/lbaselib_open.c) | 372 |
| [ldebug_gaps.c](Code/Engine/Scripting/Lua/ldebug_gaps.c) | 364 |
| [lmem.cpp](Code/Engine/Scripting/Lua/lmem.cpp) | 364 |
| [DerefWordsEqual.cpp](Code/Engine/Common/DerefWordsEqual.cpp) | 360 |
| [ObjectFactories.cpp](Code/Engine/Objects/ObjectFactories.cpp) | 360 |
| [FMVSubtitles.cpp](Code/Game/SceneApp/FMVSubtitles.cpp) | 360 |
| [ObjectReuse.cpp](Code/Engine/ObjectReuse.cpp) | 356 |
| [ClearAndDeallocateHkArray8.cpp](Code/Engine/Common/ClearAndDeallocateHkArray8.cpp) | 348 |
| [LoadGate.cpp](Code/Engine/Objects/LoadGate.cpp) | 340 |
| [StreamedLoad.cpp](Code/Engine/StreamedLoad.cpp) | 336 |
| [DamageReaction.cpp](Code/Game/AI/DamageReaction.cpp) | 328 |
| [CameraGroundPlane.cpp](Code/Game/SceneApp/CameraGroundPlane.cpp) | 324 |
| [Cursor3DComponent.cpp](Code/Engine/Components/Cursor3DComponent.cpp) | 324 |
| [lobject.cpp](Code/Engine/Scripting/Lua/lobject.cpp) | 308 |
| [ObjectDestructors.cpp](Code/Engine/Containers/ObjectDestructors.cpp) | 304 |
| [Kaim_4171B0.cpp](Code/ThirdParty/Kynapse/Kaim_4171B0.cpp) | 304 |
| [NameCopy.cpp](Code/Engine/NameCopy.cpp) | 300 |
| [ForwardArg1ToArg0.cpp](Code/Engine/Objects/ForwardArg1ToArg0.cpp) | 296 |
| [EntityLookup.cpp](Code/Engine/Entities/EntityLookup.cpp) | 292 |
| [VirtualTailCall.cpp](Code/Engine/Objects/VirtualTailCall.cpp) | 288 |
| [DerivedForwarding.cpp](Code/Engine/Objects/DerivedForwarding.cpp) | 288 |
| [ComponentControl.cpp](Code/Engine/Components/ComponentControl.cpp) | 284 |
| [RuntimeType.cpp](Code/Engine/RuntimeType.cpp) | 280 |
| [lobject_str2d.c](Code/Engine/Scripting/Lua/lobject_str2d.c) | 276 |
| [ForwardMemberThunk.cpp](Code/Engine/Objects/ForwardMemberThunk.cpp) | 272 |
| [ProjectileEvent.cpp](Code/Engine/Components/ProjectileEvent.cpp) | 272 |
| [GlobalFloatGetter.cpp](Code/Engine/Objects/GlobalFloatGetter.cpp) | 264 |
| [PathTraversal.cpp](Code/Game/AI/PathTraversal.cpp) | 264 |
| [ForwardAfterPrep.cpp](Code/Engine/Common/ForwardAfterPrep.cpp) | 264 |
| [PointerPushBack.cpp](Code/Engine/Containers/PointerPushBack.cpp) | 256 |
| [NameStorage.cpp](Code/Engine/Text/NameStorage.cpp) | 252 |
| [StartsWithPrefix.cpp](Code/Engine/Common/StartsWithPrefix.cpp) | 252 |
| [GlobalArrayWordGetter.cpp](Code/Engine/Common/GlobalArrayWordGetter.cpp) | 240 |
| [PickupCollection.cpp](Code/Engine/Components/PickupCollection.cpp) | 236 |
| [GlobalByteGetter.cpp](Code/Engine/Objects/GlobalByteGetter.cpp) | 228 |
| [SetFieldAddress.cpp](Code/Engine/Objects/SetFieldAddress.cpp) | 224 |
| [ArrayMemberDeletingDtor.cpp](Code/ThirdParty/Gamebryo/ArrayMemberDeletingDtor.cpp) | 224 |
| [EventCancel.cpp](Code/Engine/Events/EventCancel.cpp) | 224 |
| [ProcessCloneSinglePtr.cpp](Code/ThirdParty/Gamebryo/ProcessCloneSinglePtr.cpp) | 220 |
| [NullCheckedAdjusterArg2To1.cpp](Code/Engine/Common/NullCheckedAdjusterArg2To1.cpp) | 220 |
| [CopyWordField.cpp](Code/Engine/Objects/CopyWordField.cpp) | 216 |
| [ForwardMemberWithConstArg2.cpp](Code/Engine/Objects/ForwardMemberWithConstArg2.cpp) | 216 |
| [CreateAndInitObjC.cpp](Code/Engine/Common/CreateAndInitObjC.cpp) | 208 |
| [DeleteWithSub8.cpp](Code/Engine/Common/DeleteWithSub8.cpp) | 208 |
| [ltm.cpp](Code/Engine/Scripting/Lua/ltm.cpp) | 208 |
| [SetBitAndForward.cpp](Code/Engine/Common/SetBitAndForward.cpp) | 196 |
| [InitNodeToGlobalList.cpp](Code/Engine/Common/InitNodeToGlobalList.cpp) | 192 |
| [KeyRec14Equal.cpp](Code/Engine/Common/KeyRec14Equal.cpp) | 192 |
| [DeleteWithSub10.cpp](Code/Engine/Common/DeleteWithSub10.cpp) | 192 |
| [StaticInitialization.cpp](Code/Engine/StaticInitialization.cpp) | 192 |
| [CallTwoWithNested28Sub8.cpp](Code/Engine/Common/CallTwoWithNested28Sub8.cpp) | 184 |
| [ComponentLookup.cpp](Code/Engine/Components/ComponentLookup.cpp) | 180 |
| [ForwardMemberVirtual.cpp](Code/Engine/Objects/ForwardMemberVirtual.cpp) | 180 |
| [GlobalOrFallback.cpp](Code/Engine/Common/GlobalOrFallback.cpp) | 180 |
| [DerivedConstruction.cpp](Code/Engine/DerivedConstruction.cpp) | 180 |
| [PooledCallback.cpp](Code/Engine/PooledCallback.cpp) | 176 |
| [SetRefPtr8.cpp](Code/Engine/Common/SetRefPtr8.cpp) | 176 |
| [GetOrCreateSingleton4.cpp](Code/Engine/Common/GetOrCreateSingleton4.cpp) | 176 |
| [DerefWordsNotEqual.cpp](Code/Engine/Common/DerefWordsNotEqual.cpp) | 168 |
| [GlobalArrayElemOffset4.cpp](Code/Engine/Common/GlobalArrayElemOffset4.cpp) | 168 |
| [AssignRefWrap18.cpp](Code/Engine/Common/AssignRefWrap18.cpp) | 168 |
| [FreeLinkNode12.cpp](Code/Engine/Common/FreeLinkNode12.cpp) | 168 |
| [GetGlobalSubobject.cpp](Code/Engine/Objects/GetGlobalSubobject.cpp) | 160 |
| [ForwardDerefArg1Consts.cpp](Code/Engine/Objects/ForwardDerefArg1Consts.cpp) | 160 |
| [EventObjectHelpers.cpp](Code/Engine/Events/EventObjectHelpers.cpp) | 156 |
| [ReallocArray8.cpp](Code/Engine/Common/ReallocArray8.cpp) | 156 |
| [Kaim_41F028.cpp](Code/ThirdParty/Kynapse/Kaim_41F028.cpp) | 152 |
| [IndexU32ArrayU16.cpp](Code/Engine/Common/IndexU32ArrayU16.cpp) | 144 |
| [InitThreeFieldsSign.cpp](Code/Engine/Common/InitThreeFieldsSign.cpp) | 144 |
| [lobject_part1.c](Code/Engine/Scripting/Lua/lobject_part1.c) | 144 |
| [OwnedArrayConstructor.cpp](Code/Engine/Containers/OwnedArrayConstructor.cpp) | 140 |
| [Kaim_422004.cpp](Code/ThirdParty/Kynapse/Kaim_422004.cpp) | 140 |
| [PropertyDescriptor.cpp](Code/Engine/Components/PropertyDescriptor.cpp) | 132 |
| [SetFieldGlobalFloat.cpp](Code/Engine/Objects/SetFieldGlobalFloat.cpp) | 128 |
| [MemberCleanup.cpp](Code/Engine/Objects/MemberCleanup.cpp) | 128 |
| [IsByteFieldZero.cpp](Code/Engine/Objects/IsByteFieldZero.cpp) | 128 |
| [FindAndCallTwo.cpp](Code/Engine/Common/FindAndCallTwo.cpp) | 128 |
| [Brain.cpp](Code/Game/AI/Brain.cpp) | 124 |
| [linit.c](Code/Engine/Scripting/Lua/linit.c) | 124 |
| [ForwardGlobalPtr.cpp](Code/Engine/Objects/ForwardGlobalPtr.cpp) | 120 |
| [RandomIndex.cpp](Code/Game/AI/RandomIndex.cpp) | 120 |
| [PopLinkedPtr4.cpp](Code/Engine/Common/PopLinkedPtr4.cpp) | 120 |
| [InitThreeFieldsSelf4.cpp](Code/Engine/Common/InitThreeFieldsSelf4.cpp) | 120 |
| [CallIsZero.cpp](Code/Engine/Common/CallIsZero.cpp) | 120 |
| [ArrayPushBackWord.cpp](Code/ThirdParty/Havok/ArrayPushBackWord.cpp) | 120 |
| [SetLookAtTarget.cpp](Code/Engine/Components/SetLookAtTarget.cpp) | 120 |
| [GetMemberArrayElem.cpp](Code/Engine/Objects/GetMemberArrayElem.cpp) | 112 |
| [InitSmallObj16.cpp](Code/Engine/Common/InitSmallObj16.cpp) | 112 |
| [FillVec3WithGlobal.cpp](Code/Engine/Common/FillVec3WithGlobal.cpp) | 104 |
| [Vec2Length.cpp](Code/Engine/Common/Vec2Length.cpp) | 104 |
| [Kaim_41F8A0.cpp](Code/ThirdParty/Kynapse/Kaim_41F8A0.cpp) | 100 |
| [CopyWordArg2ToArg1.cpp](Code/Engine/Objects/CopyWordArg2ToArg1.cpp) | 96 |
| [SetTwoArgWords.cpp](Code/Engine/Objects/SetTwoArgWords.cpp) | 96 |
| [InitSmallZero16.cpp](Code/Engine/Common/InitSmallZero16.cpp) | 96 |
| [CallIndirect.cpp](Code/Engine/Common/CallIndirect.cpp) | 96 |
| [GlobalAddressGetter.cpp](Code/Engine/Objects/GlobalAddressGetter.cpp) | 84 |
| [Copy3FloatsDstSrc.cpp](Code/Engine/Common/Copy3FloatsDstSrc.cpp) | 84 |
| [Copy3FloatsSrcDst.cpp](Code/Engine/Common/Copy3FloatsSrcDst.cpp) | 84 |
| [PairNotEqualHkBool.cpp](Code/Engine/Common/PairNotEqualHkBool.cpp) | 84 |
| [MakeOutPair.cpp](Code/Engine/Common/MakeOutPair.cpp) | 80 |
| [InitObj8Val.cpp](Code/Engine/Common/InitObj8Val.cpp) | 80 |
| [GetField8OrNeg1.cpp](Code/Engine/Common/GetField8OrNeg1.cpp) | 72 |
| [CameraOverrideComponent.cpp](Code/Engine/Components/CameraOverrideComponent.cpp) | 72 |
| [DerefEqual.cpp](Code/Engine/Common/DerefEqual.cpp) | 72 |
| [DerefModulo.cpp](Code/Engine/Common/DerefModulo.cpp) | 72 |
| [ForwardUpcast8.cpp](Code/Engine/Common/ForwardUpcast8.cpp) | 72 |
| [ForwardHolderUpcast8.cpp](Code/Engine/Common/ForwardHolderUpcast8.cpp) | 72 |
| [ChainedWordGetter.cpp](Code/Engine/Objects/ChainedWordGetter.cpp) | 72 |
| [SkipArg1Forward2.cpp](Code/Engine/Common/SkipArg1Forward2.cpp) | 72 |
| [InitObj8Zero.cpp](Code/Engine/Common/InitObj8Zero.cpp) | 72 |
| [MemberSerialization.cpp](Code/Engine/Objects/MemberSerialization.cpp) | 68 |
| [VirtualReadWord.cpp](Code/Engine/Common/VirtualReadWord.cpp) | 68 |
| [AdvancePtrBy4.cpp](Code/Engine/Common/AdvancePtrBy4.cpp) | 64 |
| [SubobjectVirtualTailCall.cpp](Code/ThirdParty/Scaleform/SubobjectVirtualTailCall.cpp) | 64 |
| [ForwardWithStride210Offset.cpp](Code/Engine/Common/ForwardWithStride210Offset.cpp) | 64 |
| [Kaim_41F860.cpp](Code/ThirdParty/Kynapse/Kaim_41F860.cpp) | 64 |
| [GetMaskedByte.cpp](Code/Engine/Objects/GetMaskedByte.cpp) | 60 |
| [ClearAndDeleteObj12.cpp](Code/Engine/Common/ClearAndDeleteObj12.cpp) | 60 |
| [StorePairSwapped.cpp](Code/Engine/Common/StorePairSwapped.cpp) | 60 |
| [SetGlobalPtr.cpp](Code/Engine/Common/SetGlobalPtr.cpp) | 60 |
| [StorePtrPlus4.cpp](Code/Engine/Common/StorePtrPlus4.cpp) | 60 |
| [SkipArg0Forward2.cpp](Code/Engine/Common/SkipArg0Forward2.cpp) | 60 |
| [CallWithGlobalByte.cpp](Code/Engine/Common/CallWithGlobalByte.cpp) | 60 |
| [GetNestedWordOrNull.cpp](Code/Engine/Objects/GetNestedWordOrNull.cpp) | 56 |
| [InitObj54.cpp](Code/Engine/Common/InitObj54.cpp) | 56 |
| [DestroyGlobalArr4.cpp](Code/Engine/Common/DestroyGlobalArr4.cpp) | 56 |
| [Fill3FloatsFromGlobal.cpp](Code/Engine/Common/Fill3FloatsFromGlobal.cpp) | 48 |
| [ForwardWithConstArg1.cpp](Code/Engine/Objects/ForwardWithConstArg1.cpp) | 48 |
| [ClearB8W4AndDeleteObj12.cpp](Code/Engine/Common/ClearB8W4AndDeleteObj12.cpp) | 48 |
| [InitObj8VtblZero.cpp](Code/Engine/Common/InitObj8VtblZero.cpp) | 48 |
| [Select1Or2ByByte38.cpp](Code/Engine/Common/Select1Or2ByByte38.cpp) | 48 |
| [CallGlobalSingletonArg1.cpp](Code/Engine/Common/CallGlobalSingletonArg1.cpp) | 48 |
| [ForwardWithGlobalAddr1.cpp](Code/Engine/Common/ForwardWithGlobalAddr1.cpp) | 48 |
| [InitObj18ZeroFloat.cpp](Code/Engine/Common/InitObj18ZeroFloat.cpp) | 48 |
| [IsDerefZero.cpp](Code/Engine/Common/IsDerefZero.cpp) | 48 |
| [SwapArgsForward2.cpp](Code/Engine/Common/SwapArgsForward2.cpp) | 48 |
| [IsField38NonZero.cpp](Code/Engine/Common/IsField38NonZero.cpp) | 40 |
| [RotateArgsForward3.cpp](Code/Engine/Common/RotateArgsForward3.cpp) | 40 |
| [StoreArg2ToOut.cpp](Code/Engine/Common/StoreArg2ToOut.cpp) | 40 |
| [StoreGlobalFloatArg4Ret1.cpp](Code/Engine/Common/StoreGlobalFloatArg4Ret1.cpp) | 40 |
| [InitSpan28From14.cpp](Code/Engine/Common/InitSpan28From14.cpp) | 40 |
| [ForwardWithNested28.cpp](Code/Engine/Common/ForwardWithNested28.cpp) | 36 |
| [GetMaskedWord.cpp](Code/Engine/Objects/GetMaskedWord.cpp) | 36 |
| [CallTwo.cpp](Code/Engine/Common/CallTwo.cpp) | 36 |
| [GetMaskedHalf.cpp](Code/Engine/Objects/GetMaskedHalf.cpp) | 36 |
| [TailAlias.cpp](Code/Engine/Common/TailAlias.cpp) | 36 |
| [ForwardWithConstArg2.cpp](Code/Engine/Objects/ForwardWithConstArg2.cpp) | 32 |
| [Kaim_421EE0.cpp](Code/ThirdParty/Kynapse/Kaim_421EE0.cpp) | 32 |
| [InitVtableAndZero4.cpp](Code/Engine/Common/InitVtableAndZero4.cpp) | 24 |
| [GuardianController.cpp](Code/Game/AI/GuardianController.cpp) | 20 |
| [SetGlobalByteConst.cpp](Code/Engine/Objects/SetGlobalByteConst.cpp) | 16 |
| [Kaim_41ACC8.cpp](Code/ThirdParty/Kynapse/Kaim_41ACC8.cpp) | 12 |
| [Kaim_41DF30.cpp](Code/ThirdParty/Kynapse/Kaim_41DF30.cpp) | 12 |
| [ReturnConstHi.cpp](Code/Engine/Objects/ReturnConstHi.cpp) | 8 |
| [Kaim_41E6CC.cpp](Code/ThirdParty/Kynapse/Kaim_41E6CC.cpp) | 8 |
| [Kaim_41A858.cpp](Code/ThirdParty/Kynapse/Kaim_41A858.cpp) | 4 |

## Named REL read-only data

| Source | Data bytes |
|---|---:|
| [EngineStrings.cpp](Code/Game/SceneApp/EngineStrings.cpp) | 59,368 |
| [BehaviorStrings.cpp](Code/Game/SceneApp/BehaviorStrings.cpp) | 37,128 |
| [GameStrings.cpp](Code/Game/SceneApp/GameStrings.cpp) | 27,512 |
| [PlayerStrings.cpp](Code/Game/SceneApp/PlayerStrings.cpp) | 13,024 |
| [ComponentStrings.cpp](Code/Game/SceneApp/ComponentStrings.cpp) | 8,456 |
| [EffectStrings.cpp](Code/Game/SceneApp/EffectStrings.cpp) | 4,464 |
| [loadlib.c](Code/Engine/Scripting/Lua/loadlib.c) | 856 |
| [lparser.c](Code/Engine/Scripting/Lua/lparser.c) | 792 |
| [llex.c](Code/Engine/Scripting/Lua/llex.c) | 592 |
| [loslib.c](Code/Engine/Scripting/Lua/loslib.c) | 384 |
| [lobject_part1.c](Code/Engine/Scripting/Lua/lobject_part1.c) | 256 |
| [lvm_full.cpp](Code/Engine/Scripting/Lua/lvm_full.cpp) | 208 |
| [lundump.cpp](Code/Engine/Scripting/Lua/lundump.cpp) | 136 |
| [lcode.c](Code/Engine/Scripting/Lua/lcode.c) | 136 |
| [ltable.c](Code/Engine/Scripting/Lua/ltable.c) | 128 |
| [linit.c](Code/Engine/Scripting/Lua/linit.c) | 112 |
| [lobject_part2.c](Code/Engine/Scripting/Lua/lobject_part2.c) | 48 |
| [LuaApiStrings.cpp](Code/Engine/Scripting/Lua/LuaApiStrings.cpp) | 40 |
| [lstr_rest.cpp](Code/Engine/Scripting/Lua/lstr_rest.cpp) | 40 |
| [GameClock.cpp](Code/Engine/GameClock.cpp) | 24 |
| [LogicComponents.cpp](Code/Engine/Components/LogicComponents.cpp) | 8 |
| [AnimationPose.cpp](Code/Engine/Animation/AnimationPose.cpp) | 8 |
| [WeaponComponent.cpp](Code/Engine/Components/WeaponComponent.cpp) | 8 |
| [ldo_rest.c](Code/Engine/Scripting/Lua/ldo_rest.c) | 8 |
| [ltablib_iter.c](Code/Engine/Scripting/Lua/ltablib_iter.c) | 8 |
| [lobject_str2d.c](Code/Engine/Scripting/Lua/lobject_str2d.c) | 8 |
| [RandomIndex.cpp](Code/Game/AI/RandomIndex.cpp) | 8 |
| [Cursor3DComponent.cpp](Code/Engine/Components/Cursor3DComponent.cpp) | 8 |
| [MovieVariables.cpp](Code/Game/SceneApp/MovieVariables.cpp) | 8 |
| [VendingComponent.cpp](Code/Engine/Components/VendingComponent.cpp) | 8 |
| [lapi.cpp](Code/Engine/Scripting/Lua/lapi.cpp) | 8 |

## Named REL writable data

| Source | Data bytes |
|---|---:|
| [PropertyTables.cpp](Code/Engine/Components/PropertyTables.cpp) | 111,600 |
| [ComponentDispatch.cpp](Code/Engine/Components/ComponentDispatch.cpp) | 74,248 |
| [BehaviorDispatch.cpp](Code/Game/AI/BehaviorDispatch.cpp) | 11,024 |
| [ScriptArguments.cpp](Code/Engine/Scripting/ScriptArguments.cpp) | 2,000 |
| [lstr_rest.cpp](Code/Engine/Scripting/Lua/lstr_rest.cpp) | 948 |
| [DeathRewardPalettes.cpp](Code/Engine/Components/DeathRewardPalettes.cpp) | 544 |
| [HealthScripts.cpp](Code/Engine/Scripting/HealthScripts.cpp) | 280 |
| [lcode.c](Code/Engine/Scripting/Lua/lcode.c) | 256 |
| [lvm_full.cpp](Code/Engine/Scripting/Lua/lvm_full.cpp) | 172 |
| [ldebug_rest.cpp](Code/Engine/Scripting/Lua/ldebug_rest.cpp) | 152 |
| [lstrlib_match_class.c](Code/Engine/Scripting/Lua/lstrlib_match_class.c) | 104 |
| [lparser.c](Code/Engine/Scripting/Lua/lparser.c) | 84 |

## files/MickeyF213923.213924.rel

| Region | File offset | Address | Bytes | Recovered |
|---|---:|---:|---:|---:|
| header + table | 00000000 |  | 324 | 0 |
| section 1 (code) | 00000144 |  | 4899484 | 1877000 |
| section 2 | 004AC3E0 |  | 170712 | 153792 |
| section 3 | 004D5EB8 |  | 276 | 4 |
| section 4 | 004D5FCC |  | 12 | 8 |
| section 7 | 004D5FD8 |  | 309600 | 201412 |
| section 8 |  |  | 461836 | see storage |
| imports | 00521938 |  | 16 | 0 |
| relocations | 00521948 |  | 1425200 | 0 |

## sys/main.dol

| Region | File offset | Address | Bytes | Recovered |
|---|---:|---:|---:|---:|
| header | 00000000 |  | 256 | 0 |
| slot 0 | 00000100 | 80004000 | 10048 | 228 |
| slot 1 | 00002840 | 80006AE0 | 6568640 | 868884 |
| slot 7 | 00646300 | 80006740 | 384 | 0 |
| slot 8 | 00646480 | 800068C0 | 544 | 0 |
| slot 9 | 006466A0 | 8064A5A0 | 3424 | 4 |
| slot 10 | 00647400 | 8064B300 | 32 | 8 |
| slot 11 | 00647420 | 8064B340 | 342112 | 66627 |
| slot 12 | 0069AC80 | 8069EBA0 | 383360 | 4357 |
| slot 13 | 006F8600 | 806FC520 | 3264 | 93 |
| slot 14 | 006F92C0 | 806FDB60 | 6432 | 1832 |
| BSS range |  | 806FD1E0 | 871544 | see storage |
