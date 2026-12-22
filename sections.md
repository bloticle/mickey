# Retail section inventory

Counts cover linked source ranges in the mixed build. Eight bytes of DOL zero-initialized arena state are excluded from file totals. The REL exception index remains unrecovered. Offsets and addresses are hexadecimal. BSS occupies no file bytes.

**1,759,424 of 14,124,120 file bytes** are attributed to linked source (12.4569%). Both binaries still depend on retail objects.

| Target | Recovered | Remaining |
|---|---:|---:|
| sys/main.dol | 264,872 | 7,053,624 |
| files/MickeyF213923.213924.rel | 1,494,552 | 5,311,072 |

Named source files account for 858,556 REL code bytes. Another 290,384 bytes come from shared implementations whose class identities are unresolved.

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
| [RegisteredTypeName.cpp](Code/Engine/RegisteredTypeName.cpp) | 22,792 |
| [ArrayProperty.cpp](Code/Engine/Components/ArrayProperty.cpp) | 21,064 |
| [CameraController.cpp](Code/Game/SceneApp/CameraController.cpp) | 18,240 |
| [ComponentProperties.cpp](Code/Engine/Components/ComponentProperties.cpp) | 16,968 |
| [BrainScripts.cpp](Code/Game/AI/BrainScripts.cpp) | 14,524 |
| [LogicScripts.cpp](Code/Engine/Scripting/LogicScripts.cpp) | 13,684 |
| [lparser.c](Code/Engine/Scripting/Lua/lparser.c) | 12,968 |
| [FloatFactories.cpp](Code/Engine/Components/FloatFactories.cpp) | 12,204 |
| [PropertyBindings.cpp](Code/Engine/Components/PropertyBindings.cpp) | 10,920 |
| [AnimationComponent.cpp](Code/Engine/Animation/AnimationComponent.cpp) | 10,312 |
| [AnimationNames.cpp](Code/Engine/Animation/AnimationNames.cpp) | 10,192 |
| [EntityScripts.cpp](Code/Engine/Scripting/EntityScripts.cpp) | 10,108 |
| [WorldScripts.cpp](Code/Engine/Scripting/WorldScripts.cpp) | 10,076 |
| [SceneScripts.cpp](Code/Game/SceneApp/SceneScripts.cpp) | 9,976 |
| [lvm_full.cpp](Code/Engine/Scripting/Lua/lvm_full.cpp) | 9,652 |
| [LinkedTrivial_REL.cpp](Code/AutoRecovered/LinkedTrivial_REL.cpp) | 9,392 |
| [lapi.cpp](Code/Engine/Scripting/Lua/lapi.cpp) | 8,180 |
| [lcode.c](Code/Engine/Scripting/Lua/lcode.c) | 8,004 |
| [lstr_rest.cpp](Code/Engine/Scripting/Lua/lstr_rest.cpp) | 7,828 |
| [JPSGeneralEntity.cpp](Code/Engine/Entities/JPSGeneralEntity.cpp) | 7,496 |
| [llex.c](Code/Engine/Scripting/Lua/llex.c) | 7,496 |
| [ScalarProperty.cpp](Code/Engine/Components/ScalarProperty.cpp) | 7,404 |
| [PropertyDefaults.cpp](Code/Engine/Components/PropertyDefaults.cpp) | 7,088 |
| [PropertyScripts.cpp](Code/Engine/Scripting/PropertyScripts.cpp) | 7,016 |
| [ComponentConstruction.cpp](Code/Engine/Components/ComponentConstruction.cpp) | 6,872 |
| [WeaponComponent.cpp](Code/Engine/Components/WeaponComponent.cpp) | 6,140 |
| [MickeyPlayerControllerComponent.cpp](Code/Engine/Components/MickeyPlayerControllerComponent.cpp) | 6,112 |
| [liolib.cpp](Code/Engine/Scripting/Lua/liolib.cpp) | 5,892 |
| [lbaselib.cpp](Code/Engine/Scripting/Lua/lbaselib.cpp) | 5,668 |
| [PropertyConstruction.cpp](Code/Engine/Components/PropertyConstruction.cpp) | 5,476 |
| [ltable.c](Code/Engine/Scripting/Lua/ltable.c) | 5,440 |
| [ComponentFactories.cpp](Code/Engine/Components/ComponentFactories.cpp) | 5,396 |
| [RobotArmGeneralBehavior.cpp](Code/Game/AI/RobotArmGeneralBehavior.cpp) | 5,044 |
| [lauxlib.cpp](Code/Engine/Scripting/Lua/lauxlib.cpp) | 4,964 |
| [PlayerScore.cpp](Code/Game/SceneApp/PlayerScore.cpp) | 4,916 |
| [loadlib.c](Code/Engine/Scripting/Lua/loadlib.c) | 4,600 |
| [ldebug_rest.cpp](Code/Engine/Scripting/Lua/ldebug_rest.cpp) | 4,568 |
| [DescriptorAccessors.cpp](Code/Engine/Components/DescriptorAccessors.cpp) | 4,304 |
| [ldblib.cpp](Code/Engine/Scripting/Lua/ldblib.cpp) | 4,276 |
| [MotionScripts.cpp](Code/Engine/Components/MotionScripts.cpp) | 4,216 |
| [AnimationScripts.cpp](Code/Engine/Animation/AnimationScripts.cpp) | 4,176 |
| [lundump.cpp](Code/Engine/Scripting/Lua/lundump.cpp) | 4,092 |
| [MickeyPlayerMotionControllerComponent.cpp](Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) | 4,012 |
| [Brush.cpp](Code/Game/SceneApp/Brush.cpp) | 3,984 |
| [InterfaceForwarding.cpp](Code/Engine/Components/InterfaceForwarding.cpp) | 3,896 |
| [GameplayEvents.cpp](Code/Engine/Scripting/GameplayEvents.cpp) | 3,824 |
| [ComponentMetadata.cpp](Code/Engine/Components/ComponentMetadata.cpp) | 3,716 |
| [EventScripts.cpp](Code/Engine/Scripting/EventScripts.cpp) | 3,600 |
| [JPSComponentTemplate.cpp](Code/Engine/Components/JPSComponentTemplate.cpp) | 3,524 |
| [InventoryScripts.cpp](Code/Engine/Scripting/InventoryScripts.cpp) | 3,496 |
| [ldo_rest.c](Code/Engine/Scripting/Lua/ldo_rest.c) | 3,464 |
| [Hud.cpp](Code/Game/SceneApp/Hud.cpp) | 3,460 |
| [lgc_rest.cpp](Code/Engine/Scripting/Lua/lgc_rest.cpp) | 3,448 |
| [LogicComponents.cpp](Code/Engine/Components/LogicComponents.cpp) | 3,416 |
| [lstr_pat.cpp](Code/Engine/Scripting/Lua/lstr_pat.cpp) | 3,336 |
| [DescriptorMethods.cpp](Code/Engine/Components/DescriptorMethods.cpp) | 3,308 |
| [ShooterComponent.cpp](Code/Engine/Components/ShooterComponent.cpp) | 3,276 |
| [InventoryComponent.cpp](Code/Engine/Components/InventoryComponent.cpp) | 3,120 |
| [ComponentInitialization.cpp](Code/Engine/Components/ComponentInitialization.cpp) | 2,972 |
| [HealthScripts.cpp](Code/Engine/Scripting/HealthScripts.cpp) | 2,832 |
| [BeetleworxCrawlerSpin.cpp](Code/Game/AI/BeetleworxCrawlerSpin.cpp) | 2,796 |
| [CountdownTimer.cpp](Code/Game/SceneApp/CountdownTimer.cpp) | 2,772 |
| [ArsenalComponent.cpp](Code/Engine/Components/ArsenalComponent.cpp) | 2,732 |
| [GameClock.cpp](Code/Engine/GameClock.cpp) | 2,680 |
| [SketchScripts.cpp](Code/Engine/Scripting/SketchScripts.cpp) | 2,596 |
| [Objectives.cpp](Code/Game/SceneApp/Objectives.cpp) | 2,472 |
| [ReferenceCount.cpp](Code/Engine/ReferenceCount.cpp) | 2,400 |
| [loslib.c](Code/Engine/Scripting/Lua/loslib.c) | 2,276 |
| [ScriptArgs.cpp](Code/Engine/Scripting/ScriptArgs.cpp) | 2,244 |
| [ltablib.cpp](Code/Engine/Scripting/Lua/ltablib.cpp) | 2,240 |
| [EnvironmentScripts.cpp](Code/Engine/Scripting/EnvironmentScripts.cpp) | 2,236 |
| [AnimationPose.cpp](Code/Engine/Animation/AnimationPose.cpp) | 2,104 |
| [ldo.cpp](Code/Engine/Scripting/Lua/ldo.cpp) | 2,044 |
| [lgc.cpp](Code/Engine/Scripting/Lua/lgc.cpp) | 1,988 |
| [PropertyValue.cpp](Code/Engine/Components/PropertyValue.cpp) | 1,968 |
| [lmathlib.cpp](Code/Engine/Scripting/Lua/lmathlib.cpp) | 1,944 |
| [lstrlib.cpp](Code/Engine/Scripting/Lua/lstrlib.cpp) | 1,800 |
| [PaintThinnerCounterComponent.cpp](Code/Engine/Components/PaintThinnerCounterComponent.cpp) | 1,764 |
| [GuardianManagerComponent.cpp](Code/Engine/Components/GuardianManagerComponent.cpp) | 1,732 |
| [Collectibles.cpp](Code/Game/SceneApp/Collectibles.cpp) | 1,732 |
| [BrainMovement.cpp](Code/Game/AI/BrainMovement.cpp) | 1,724 |
| [PropertyStorage.cpp](Code/Engine/Components/PropertyStorage.cpp) | 1,692 |
| [BehaviorLookup.cpp](Code/Game/AI/BehaviorLookup.cpp) | 1,628 |
| [Name.cpp](Code/Engine/Name.cpp) | 1,440 |
| [ComponentUpdate.cpp](Code/Engine/Components/ComponentUpdate.cpp) | 1,220 |
| [EntityCollision.cpp](Code/Engine/Entities/EntityCollision.cpp) | 1,164 |
| [lauxlib_loadfile.c](Code/Engine/Scripting/Lua/lauxlib_loadfile.c) | 1,156 |
| [JPSEntityTemplate.cpp](Code/Engine/Components/JPSEntityTemplate.cpp) | 1,140 |
| [lobject_part2.c](Code/Engine/Scripting/Lua/lobject_part2.c) | 1,140 |
| [PropertyAccess.cpp](Code/Engine/Components/PropertyAccess.cpp) | 1,096 |
| [lfunc.cpp](Code/Engine/Scripting/Lua/lfunc.cpp) | 1,024 |
| [lstate.cpp](Code/Engine/Scripting/Lua/lstate.cpp) | 1,016 |
| [EntityTransform.cpp](Code/Engine/Entities/EntityTransform.cpp) | 900 |
| [lstring.cpp](Code/Engine/Scripting/Lua/lstring.cpp) | 852 |
| [HealthComponent.cpp](Code/Engine/Components/HealthComponent.cpp) | 824 |
| [lstrlib_match.c](Code/Engine/Scripting/Lua/lstrlib_match.c) | 816 |
| [Archive.cpp](Code/Engine/Archive.cpp) | 784 |
| [lstrlib_match_class.c](Code/Engine/Scripting/Lua/lstrlib_match_class.c) | 772 |
| [ComponentHeader.cpp](Code/Engine/Components/ComponentHeader.cpp) | 644 |
| [ldebug.cpp](Code/Engine/Scripting/Lua/ldebug.cpp) | 632 |
| [ltablib_iter.c](Code/Engine/Scripting/Lua/ltablib_iter.c) | 588 |
| [JigsawEvents.cpp](Code/Engine/Scripting/JigsawEvents.cpp) | 528 |
| [PlayerPickupComponent.cpp](Code/Engine/Components/PlayerPickupComponent.cpp) | 520 |
| [AnimationComponentGB.cpp](Code/Engine/Components/AnimationComponentGB.cpp) | 476 |
| [lfunc_gaps.c](Code/Engine/Scripting/Lua/lfunc_gaps.c) | 468 |
| [lstrlib_case.c](Code/Engine/Scripting/Lua/lstrlib_case.c) | 448 |
| [lzio.cpp](Code/Engine/Scripting/Lua/lzio.cpp) | 420 |
| [lbaselib_open.c](Code/Engine/Scripting/Lua/lbaselib_open.c) | 372 |
| [ldebug_gaps.c](Code/Engine/Scripting/Lua/ldebug_gaps.c) | 364 |
| [lmem.cpp](Code/Engine/Scripting/Lua/lmem.cpp) | 364 |
| [DamageReaction.cpp](Code/Game/AI/DamageReaction.cpp) | 328 |
| [lobject.cpp](Code/Engine/Scripting/Lua/lobject.cpp) | 308 |
| [Kaim_4171B0.cpp](Code/ThirdParty/Kynapse/Kaim_4171B0.cpp) | 304 |
| [EntityLookup.cpp](Code/Engine/Entities/EntityLookup.cpp) | 292 |
| [lobject_str2d.c](Code/Engine/Scripting/Lua/lobject_str2d.c) | 276 |
| [ProjectileEvent.cpp](Code/Engine/Components/ProjectileEvent.cpp) | 272 |
| [ltm.cpp](Code/Engine/Scripting/Lua/ltm.cpp) | 208 |
| [ComponentLookup.cpp](Code/Engine/Components/ComponentLookup.cpp) | 180 |
| [Kaim_41F028.cpp](Code/ThirdParty/Kynapse/Kaim_41F028.cpp) | 152 |
| [lobject_part1.c](Code/Engine/Scripting/Lua/lobject_part1.c) | 144 |
| [Kaim_422004.cpp](Code/ThirdParty/Kynapse/Kaim_422004.cpp) | 140 |
| [PropertyDescriptor.cpp](Code/Engine/Components/PropertyDescriptor.cpp) | 132 |
| [Brain.cpp](Code/Game/AI/Brain.cpp) | 124 |
| [linit.c](Code/Engine/Scripting/Lua/linit.c) | 124 |
| [Kaim_41F8A0.cpp](Code/ThirdParty/Kynapse/Kaim_41F8A0.cpp) | 100 |
| [CameraOverrideComponent.cpp](Code/Engine/Components/CameraOverrideComponent.cpp) | 72 |
| [Kaim_41F860.cpp](Code/ThirdParty/Kynapse/Kaim_41F860.cpp) | 64 |
| [JPSLightComponent.cpp](Code/Engine/Components/JPSLightComponent.cpp) | 32 |
| [Kaim_421EE0.cpp](Code/ThirdParty/Kynapse/Kaim_421EE0.cpp) | 32 |
| [Kaim_41ACC8.cpp](Code/ThirdParty/Kynapse/Kaim_41ACC8.cpp) | 12 |
| [Kaim_41DF30.cpp](Code/ThirdParty/Kynapse/Kaim_41DF30.cpp) | 12 |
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

## Named REL writable data

| Source | Data bytes |
|---|---:|
| [PropertyTables.cpp](Code/Engine/Components/PropertyTables.cpp) | 111,600 |
| [ComponentDispatch.cpp](Code/Engine/Components/ComponentDispatch.cpp) | 74,248 |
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
| section 1 (code) | 00000144 |  | 4899484 | 1150400 |
| section 2 | 004AC3E0 |  | 170712 | 153752 |
| section 3 | 004D5EB8 |  | 276 | 4 |
| section 4 | 004D5FCC |  | 12 | 8 |
| section 7 | 004D5FD8 |  | 309600 | 190388 |
| section 8 |  |  | 461836 | 0 |
| imports | 00521938 |  | 16 | 0 |
| relocations | 00521948 |  | 1425200 | 0 |

## sys/main.dol

| Region | File offset | Address | Bytes | Recovered |
|---|---:|---:|---:|---:|
| header | 00000000 |  | 256 | 0 |
| slot 0 | 00000100 | 80004000 | 10048 | 228 |
| slot 1 | 00002840 | 80006AE0 | 6568640 | 264276 |
| slot 7 | 00646300 | 80006740 | 384 | 0 |
| slot 8 | 00646480 | 800068C0 | 544 | 0 |
| slot 9 | 006466A0 | 8064A5A0 | 3424 | 4 |
| slot 10 | 00647400 | 8064B300 | 32 | 8 |
| slot 11 | 00647420 | 8064B340 | 342112 | 0 |
| slot 12 | 0069AC80 | 8069EBA0 | 383360 | 344 |
| slot 13 | 006F8600 | 806FC520 | 3264 | 12 |
| slot 14 | 006F92C0 | 806FDB60 | 6432 | 0 |
| BSS range |  | 806FD1E0 | 871544 | 0 |
