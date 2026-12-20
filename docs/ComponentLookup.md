# Component lookup evidence

Each row follows an EM1 [name getter](ComponentNames.md) through a pair of function pointers in REL .data. The second pointer sits 0x118 bytes after the first and targets a function that reads one byte from .bss. The [lookup](../Code/Engine/Components/ComponentLookup.h) uses that same byte as its type ID. A blank lookup means no specialization in the identity map uses that byte.

All offsets are hexadecimal. The last two columns record independent EM2 evidence for the spelling. The prototype contains a matching .cpp basename and the Wii U build contains a JPSGeneralEntity::GetComponentByType specialization where marked. Neither establishes an EM1 directory or virtual slot.

Regenerate with `python -m tools.component_lookup` after setting EM2_GCM and EM2_RPX.

| Component | Name slot .data | Getter .text | ID reader .text | ID .bss | Lookup .text | Prototype | Wii U |
| --- | ---: | ---: | ---: | ---: | --- | --- | --- |
| AIHintComponent | 1DBDC | 2E0EEC | 333F28 | 26E20 | 4405C | yes | yes |
| AIPathDatabaseComponent | 1D77C | 2E2E6C | 3341C4 | 26E78 | 186284 | yes |  |
| AmmoRechargeComponent | 1D214 | 2E3ED4 | 3347C4 | 26F00 | 1F5DC | yes |  |
| AnimationComponent | 1F4D4 | 2E87D4 | 333194 | 26FE0 | CF0 | yes | yes |
| AnimationComponentGB | 12004 | 2F4F1C | 2B86A4 | 27928 | 5F5C4 | yes | yes |
| AnimationSyncComponent | 1B624 | 2F9074 | 335D48 | 27978 |  | yes |  |
| ArsenalComponent | 1F144 | 2FABD0 | 333250 | 279B0 | 4101C | yes | yes |
| AudioControllerComponent | 1ADE4 | 2FE238 | 3361A0 | 27AA0 | 2FEC84 | yes | yes |
| BasicAIControllerComponent | 1E82C | 2FFDE8 | 333880 | 27B30 | 41674 | yes | yes |
| BasicMotionControllerComponent | 1A304 | 3048C8 | 3375B8 | 27C50 | B878 | yes | yes |
| BasicPlayerControllerComponent | 1E484 | 30D5E4 | 3338F0 | 27E28 | B29C | yes | yes |
| BeamComponent | 19DD4 | 30F114 | 337B44 | 27E80 |  | yes |  |
| BoneScalerComponent | 143C | 69A94 | 12FEDC | 4A8 | 6A564 | yes | yes |
| CameraControlPointComponent | 19A5C | 310424 | 337C60 | 27EE0 | 26513C | yes |  |
| CameraOverrideComponent | 6B0C | 6E934 | 12C6C8 | 5F8 |  | yes | yes |
| ChildComponent | 1B284 | 311878 | 335E68 | 27F28 | 3640 | yes | yes |
| ConversationComponent | 1C744 | 314B7C | 335160 | 27F98 | 5B104 | yes | yes |
| Cursor3DComponent | 8070 | 720C4 | 12AB30 | 770 | 6B84 | yes | yes |
| DeathRewardComponent | 2934 | 76180 | 12F484 | 830 |  | yes | yes |
| DecalComponent | 1C014 | 316470 | 3353A0 | 28010 | 74550 | yes | yes |
| EntityTrackerComponent | 19204 | 3184F4 | 3380E0 | 280E8 | D690 | yes | yes |
| ExplodeComponent | 18DB8 | 31A49C | 33838C | 28160 | 1A8768 | yes | yes |
| FXComponent | 1C3D4 | 31B490 | 335228 | 281B8 | E4C | yes | yes |
| GameEventsComponent | 1CCD4 | 31DF9C | 334C88 | 28230 | 1D7214 | yes | yes |
| GuardianControllerComponent | 2184 | 798BC | 12F7C8 | 918 | 7D5E0 | yes | yes |
| GuardianManagerComponent | 8D44 | 811D0 | 129F28 | A00 | 34A8 | yes | yes |
| HealthComponent | 1DF7C | 3239CC | 333E08 | 282E0 | 132BC | yes | yes |
| InputOutputComponent | 1B998 | 325E68 | 335BE8 | 28408 | 1F2CEC | yes | yes |
| InventoryComponent | 2EDD4 | 3431A8 | 39A620 | 2C1D8 | 13D84 | yes |  |
| JPSCameraComponent | 2CDDC | 347DBC | 39BBD0 | 2C278 | 1DAC24 | yes | yes |
| JPSLightComponent | 2C254 | 34ADA4 | 39C5EC | 2C590 | 24DFD4 | yes | yes |
| JPSLightReceiverComponent | 2BE6C | 34C97C | 39C80C | 2C608 |  | yes |  |
| JPSPrefabComponent | 2B9B4 | 34D574 | 39CB94 | 2C678 | 1DC0DC | yes | yes |
| JPSSceneGraphComponent | 2D26C | 35004C | 39B8E4 | 2C7A0 | 1DA4E0 | yes | yes |
| JPSSceneGraphComponent | 2D5B8 | 35004C | 39B8E4 | 2C7A0 | 1DA4E0 | yes | yes |
| JPSTransformationComponent | 2DF0C | 3530C8 | 39B21C | 2C850 | 549A8 | yes | yes |
| LODComponent | 2DB84 | 357D7C | 39B310 | 2C8C0 | 18EB24 | yes | yes |
| LifetimeComponent | 29DC4 | 358DE0 | 39E008 | 2C918 | 5C570 | yes | yes |
| LogicBranchComponent | 29A7C | 359A50 | 39E078 | 2C968 | 359ED4 | yes |  |
| LogicBranchListenerComponent | 2971C | 35AC0C | 39E0E8 | 2C9A0 | 35B020 | yes |  |
| LogicCaseComponent | 293D4 | 35B864 | 39E158 | 2C9D8 | 35BE50 | yes |  |
| LogicCompareComponent | 29064 | 35CAA4 | 39E220 | 2CA18 | 35CF54 | yes |  |
| LogicCounterComponent | 28CCC | 35DAC8 | 39E340 | 2CA60 | 35DF28 | yes | yes |
| LogicRelayComponent | 28984 | 35F658 | 39E3B0 | 2CAA0 | 35FDD4 | yes |  |
| LogicTimerComponent | 2859C | 360A88 | 39E580 | 2CAE8 | 3612B4 | yes | yes |
| MickeyPlayerControllerComponent | 85D4 | 8842C | 12A608 | A80 | 5818 | yes | yes |
| MickeyPlayerMotionControllerComponent | 5D74 | 9625C | 12DB90 | BA0 | 8BE1C | yes | yes |
| MoodComponent | 17C4 | 9E524 | 12FE00 | C70 | 579B0 | yes | yes |
| OutlinableHealthComponent | 2FDC | A06FC | 12E6C4 | DD0 |  | yes |  |
| PaintThinnerCounterComponent | 27EF4 | 363410 | 39EAE0 | 2CB60 | 629B4 | yes | yes |
| ParentComponent | 27B34 | 366930 | 39EC78 | 2CCC8 | 366DE4 | yes |  |
| ParticleSystemControllerComponent | 276CC | 368EBC | 39EF78 | 2CD30 | 36E8 | yes | yes |
| PathVolumeComponent | 27334 | 36B914 | 39F098 | 2CDD0 |  | yes | yes |
| PatrolNodeComponent | 26DAC | 36CBBC | 39F5B0 | 2CDE8 | 1AC3B4 | yes | yes |
| PhysicsConstraintBallAndSocketComponent | 26674 | 36DD44 | 39F7F0 | 2CEB0 |  | yes |  |
| PhysicsConstraintComponent | 26998 | 36E764 | 39F7D8 | 2CF00 | 262954 | yes | yes |
| PhysicsConstraintHingedComponent | 262FC | 36F760 | 39F8B8 | 2CF58 |  | yes |  |
| PhysicsForceComponent | 25EC4 | 370598 | 39FB38 | 2CFB0 | 8E75C | yes | yes |
| PhysicsPhantomComponent | 2E9C4 | 377704 | 39A8BC | 2D098 | 7AABC | yes | yes |
| PhysicsStimulusComponent | 249EC | 387580 | 3A1B38 | 2D400 | 2B9D40 | yes | yes |
| PlayerPickupComponent | 2E534 | 3891A8 | 39AC24 | 2D498 | 6A068 | yes | yes |
| PressurePlateComponent | 243EC | 38B500 | 3A208C | 2D538 | B4610 | yes | yes |
| ProjectileComponent | 24E38 | 38D47C | 3A10BC | 2D5C0 |  | yes | yes |
| R3MTEffectsComponent | 3B74C | 3ABFAC | 3E375C | 31390 | 1B1D10 | yes | yes |
| RadialEffectComponent | 3B3B4 | 3AE23C | 3E387C | 31420 |  | yes |  |
| RenderProxyComponent | 3AC14 | 3AF524 | 3E3B44 | 31460 |  | yes |  |
| RenderSceneEffectsComponent | 3A78C | 3B09A8 | 3E3EAC | 31578 |  | yes | yes |
| RotatorComponent | 3A274 | 3B2894 | 3E42F4 | 31600 | 5EEAC | yes | yes |
| ScriptComponent | 39F2C | 3B3E84 | 3E4364 | 31678 |  | yes |  |
| SeedPointComponent | 39BBC | 3B461C | 3E442C | 316B8 |  | yes |  |
| ShadowComponent | 397D4 | 3B5AAC | 3E4614 | 31708 | 61190 | yes | yes |
| ShooterComponent | 38EF4 | 3B6CF0 | 3E4B80 | 31790 | 40718 | yes | yes |
| SkyboxComponent | 38154 | 3BA1E0 | 3E54E8 | 317F0 |  | yes |  |
| SplineFollowerComponent | 384A4 | 3BB5AC | 3E54D0 | 31858 | 3DDCC | yes | yes |
| SplineKnotComponent | 37B9C | 3BFD6C | 3E5AB0 | 31898 | EC088 | yes | yes |
| SplineTrackerComponent | 37768 | 3C2510 | 3E5D30 | 31990 | EAEA8 | yes | yes |
| StatusComponent | 373AC | 3C52DC | 3E5F64 | 319E8 | 12F44 | yes | yes |
| StimulusReflectComponent | 36DCC | 3C62B0 | 3E6554 | 31A60 |  | yes |  |
| StimulusSpawnerComponent | 25AC | A0C1C | 12F54C | E10 |  | yes |  |
| TargetableComponent | 36694 | 3C7BFC | 3E6768 | 31B48 | 7354C | yes | yes |
| TemplateSpawnerComponent | 389A4 | 3CAFBC | 3E5068 | 31C80 | 5C308 | yes | yes |
| TriggerDamageComponent | 35E24 | 3CD3DC | 3E6BC8 | 31D10 | 66124 | yes | yes |
| TriggerPlaneComponent | 3546C | 3CE8B4 | 3E735C | 31D78 | 2FE8D0 | yes | yes |
| TriggerPlaneProxyComponent | 35120 | 3CF310 | 3E7374 | 31DD0 |  | yes |  |
| TriggerVolumeComponent | 36234 | 3D046C | 3E69F8 | 31E40 | 658EC | yes | yes |
| TriggerVolumeProxyComponent | 34DD4 | 3D2030 | 3E738C | 31EB0 |  | yes |  |
| TurretComponent | 348BC | 3D2D84 | 3E78B8 | 31F10 | C5ABC |  |  |
| VendingComponent | 34524 | 3D5560 | 3E79D8 | 32010 | C6318 |  |  |
| WeaponComponent | 35844 | 3D9E84 | 3E7204 | 32210 | 40F74 | yes | yes |
