# Wii script registrations

The retail REL has 602 direct registration calls. Each row names the Lua binding and its callback offset in .text.
A plus sign marks a minimum argument count. A dash means no count check was identified. Counts include any entity handle consumed by the script.
The diagnostic column shows the name used in argument errors when it differs from the Lua binding.

Run `python -m tools.script_arguments` after rebuilding the engine index to refresh this table.

| Lua binding | Arguments | Diagnostic | Callback | Source |
|---|---:|---|---:|---|
| `_activator` | 0 | `CallF_GetActivator` | `268C88` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `_player` | 0 | `CallF_GetPlayer` | `2699EC` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `_prev_trigger` | 0 | `CallF_GetPrevious` | `268D90` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `_self` | 0 | `CallF_GetSelf` | `268B80` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `ActivateAnvilSketch` | - |  | `03BC38` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `ActivateBloom` | 1 | `Script_ActivateBloom` | `3AFD78` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `ActivateFog` | 1 | `Script_ActivateFog` | `3AFC80` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `ActivateForces` | 1 | `ScriptActivateForces` | `37137C` | [ForceScripts.cpp](../Code/Engine/Scripting/ForceScripts.cpp) |
| `ActivatePaintBrush` | 1 | `MickeyPlayerController_ActivatePaintBrush` | `090CB8` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `ActivateScene` | 1 | `SceneApp::IScriptActivateScene` | `03034C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `ActivateTVSketch` | - |  | `03BB70` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `ActivateWatchSketch` | - |  | `03B0CC` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `AddAffectedEntity` | 2 | `ScriptAddAffectedEntity` | `3715EC` | [ForceScripts.cpp](../Code/Engine/Scripting/ForceScripts.cpp) |
| `AddHeroPoints` | 2 | `MickeyScoreManager_AddHeroPoints` | `01CA1C` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `AddItem` | 3 | `Script_AddItem` | `345258` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `AddLife` | 1 | `Script_AddLife` | `322A44` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `AddPaintAmmo` | 2 | `Script_AddPaintAmmo` | `2E4BA8` | [ComponentScripts.cpp](../Code/Engine/Scripting/ComponentScripts.cpp) |
| `AddPaladinPoints` | 2 | `MickeyScoreManager_AddHeroPoints` | `01CA1C` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `AddPhysicsToWorld` | 1 | `RigidBody_AddPhysicsToWorld` | `37F238` | [RigidBodyScripts.cpp](../Code/Engine/Scripting/RigidBodyScripts.cpp) |
| `AddScrapperPoints` | 2 | `MickeyScoreManager_AddScrapperPoints` | `01C904` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `AddShotsToWeapon` | 2 | `Script_AddShotsToWeapon` | `3DB71C` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `AddThinnerAmmo` | 2 | `Script_AddThinnerAmmo` | `2E4D08` | [ComponentScripts.cpp](../Code/Engine/Scripting/ComponentScripts.cpp) |
| `AdjustJigsawAmmoSpawnPosition` | 2 |  | `2621F8` |  |
| `AdvanceBossStage` | 1 |  | `26D398` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `AI_ClearTarget` | 1 |  | `2D469C` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AI_GetBehaviorAttribute_Float` | 3 |  | `2D8C00` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AI_GetBehaviorAttribute_Int` | 3 |  | `2D9038` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AI_GetBehaviorAttribute_String` | 3 |  | `2D8E1C` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AI_SetDisabled` | 2 |  | `184730` | [AISystemScripts.cpp](../Code/Game/AI/AISystemScripts.cpp) |
| `AI_SetLookAtRadius` | 2 | `BasicAIControllerComponent::AI_SetLookAtRadius` | `300E2C` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AI_SetPermanentTarget` | 2 |  | `2D47F0` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AI_SetSeeThroughDynamic` | 2 |  | `2D49A0` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetAttraction` | 1 |  | `2D70E8` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetCanReachMostValuedTarget` | 1 |  | `2D7D00` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetCanSeePlayer` | 1 |  | `2D76F8` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetHasChaseStarted` | 1 |  | `2D8600` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetHasScaredPlayer` | 1 |  | `2D8900` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetKamikazeChaseStarted` | 1 |  | `2D8300` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetLastAttackedTime` | 1 |  | `2D8000` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetMostValuedTarget` | 1 |  | `2D79F8` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetRecentlyAttacked` | 1 |  | `2D67D8` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetReevaluateRequired` | 1 |  | `2D64D8` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetRepellent` | 1 |  | `2D6DE0` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetStun` | 1 |  | `2D73F0` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetTarget` | 1 |  | `2D61D0` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_GetTargetHint` | 1 |  | `2D6AD8` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetAttraction` | 2 |  | `2D7274` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetCanReachMostValuedTarget` | 2 |  | `2D7E88` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetCanSeePlayer` | 2 |  | `2D7880` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetHasChaseStarted` | 2 |  | `2D8788` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetHasScaredPlayer` | 2 |  | `2D8A88` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetKamikazeChaseStarted` | 2 |  | `2D8488` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetLastAttackedTime` | 2 |  | `2D8188` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetMostValuedTarget` | 2 |  | `2D7B84` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetRecentlyAttacked` | 2 |  | `2D6960` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetReevaluateRequired` | 2 |  | `2D6660` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetRepellent` | 2 |  | `2D6F6C` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetStun` | 2 |  | `2D757C` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetTarget` | 2 |  | `2D635C` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBB_SetTargetHint` | 2 |  | `2D6C64` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `AIBehaviorExitEvent_BehaviorName` | 1 |  | `2D60C8` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `AIBGetTetherLoc` | 1 | `AISystemBrain_GetTetherLoc` | `184498` | [AISystemScripts.cpp](../Code/Game/AI/AISystemScripts.cpp) |
| `AIBSetTetherLoc` | 2 | `AISystemBrain_SetTetherLoc` | `1845E4` | [AISystemScripts.cpp](../Code/Game/AI/AISystemScripts.cpp) |
| `AIController_SetDisabled` | 2 |  | `300CBC` | [ComponentScripts.cpp](../Code/Engine/Scripting/ComponentScripts.cpp) |
| `AIHintEnable` | 2 | `Script_AIHintEnable` | `2E16A0` | [AIHintScripts.cpp](../Code/Game/AI/AIHintScripts.cpp) |
| `AIHintGetClosest` | 2 | `Script_AIHintGetClosest` | `2E196C` | [AIHintScripts.cpp](../Code/Game/AI/AIHintScripts.cpp) |
| `AIHintGetEntityOfInterest` | 1 | `Script_AIHintGetEntityOfInterest` | `2E1A9C` | [AIHintScripts.cpp](../Code/Game/AI/AIHintScripts.cpp) |
| `AIHintIsType` | 2 | `Script_AIHintIsType` | `2E17E8` | [AIHintScripts.cpp](../Code/Game/AI/AIHintScripts.cpp) |
| `AIHintUsed` | 2 | `Script_AIHintUsed` | `2E1BFC` | [AIHintScripts.cpp](../Code/Game/AI/AIHintScripts.cpp) |
| `AllowJumpBoost` | 2 | `Script_AllowJumpBoost` | `30B110` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `AllowMoveBackwards` | 2 | `Script_AllowMoveBackwards` | `30B258` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `AnimEvent` | 2 | `Script_AnimEvent` | `2E99C4` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `AnimEvent_Type` | 1 |  | `2EA3E0` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `AnimGBGetIdle` | 1 | `Script_GetIdle` | `2F8298` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `AnimGBReset` | 1 | `Script_AnimGBReset` | `2F80B4` | [AnimationSequences.cpp](../Code/Engine/Animation/AnimationSequences.cpp) |
| `AnimGBSequence` | 2+ | `Script_AnimGBSequence` | `2F7DD8` | [AnimationSequences.cpp](../Code/Engine/Animation/AnimationSequences.cpp) |
| `AnimGBSequenceEndedName` | 1 | `AnimGBSequenceEnded_SequenceName` | `2F856C` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `AnimGBSequenceGetSequenceDuration` | 2 | `Script_AnimGBSequenceGetSequenceDuration` | `2F8674` | [AnimationSequences.cpp](../Code/Engine/Animation/AnimationSequences.cpp) |
| `AnimGBSetIdle` | 2 | `Script_SetIdle` | `2F8408` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `AnimGetEventString` | 1 | `Script_AnimGetEventString` | `2E9FD0` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `AnimVarFloat` | 3 | `Script_AnimVarFloat` | `2E9B3C` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `AnimVarInt` | 3 | `Script_AnimVarInt` | `2E9CC4` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `AnimVarIntGet` | 2 | `Script_AnimVarIntGet` | `2E9E4C` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `ApplyAngularImpulse` | 4 |  | `262F20` |  |
| `ApplyForce` | 4+ |  | `2630B0` |  |
| `ApplyImpulse` | 4+ |  | `262C20` |  |
| `ApplyTorque` | 4 |  | `2633EC` |  |
| `AudioPostEventOn` | 2 |  | `31FB48` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `AudioPostEventOnWiiRemote` | 2 |  | `31FCD0` |  |
| `AudioSetParameter` | 3 |  | `3201C0` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `AudioSetState` | 3 |  | `3204DC` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `AudioSetSwitch` | 3 |  | `320340` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `AudioStopPlaying` | 1 |  | `31FE90` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `AudioStopPlayingAll` | 1 |  | `3200BC` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `AudioStopPlayingOn` | 1 |  | `31FF90` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `Bark` | - |  | `1E70F0` |  |
| `Bark_CharacterFound` | 2 |  | `2D5838` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `Bark_CharacterHit` | 2 |  | `2D5964` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `BaseEvent_Type` | 1 |  | `26AF90` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `BeginFogChanges` | 0 | `Script_BeginFogChanges` | `3AF5B4` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `BoolThenTest` | 1 | `Script_BoolThenTest` | `35A2A4` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `BrainEvent_Entity` | 1 |  | `2D5DB0` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `BrainEvent_Instigator` | 1 |  | `2D5A90` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `BrainEvent_Message` | 1 |  | `2D5BA0` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `BrainEvent_Vector` | 1 |  | `2D5CA8` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `BranchListenerThenTest` | 1 | `Script_BranchListenerThenTest` | `35AEAC` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `BuildConfig` | 0 |  | `26CB50` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `CameraReset` | 0 | `MickeyCameraController_CameraReset` | `0107E4` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `CameraResetSD` | 1 | `MickeyCameraController_CameraResetSD` | `010958` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `CanEntitiesCollide` | 2 |  | `37EEEC` |  |
| `ChooseBestWeapon` | 3 | `Script_ChooseBestWeapon` | `2FB500` | [ArsenalComponent.cpp](../Code/Engine/Components/ArsenalComponent.cpp) |
| `CleanLoadLevel` | 1 | `SceneApp::IScriptCleanLoadLevel` | `02F314` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `ClearAllCameraAttributes` | 0 | `MickeyCameraController_ClearAllCameraOverrides` | `0105BC` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearAllCameraAttributesSD` | 1 | `MickeyCameraController_ClearAllCameraOverridesSD` | `010374` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearAllCameraAttributesTimed` | 1 | `MickeyCameraController_ClearAllCameraOverridesTimed` | `0106CC` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearAllCameraAttributesTimedSD` | 2 | `MickeyCameraController_ClearAllCameraOverridesTimedSD` | `010494` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearAppCulled` | 1 |  | `267974` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `ClearCameraHintAll` | 1 | `MickeyCameraController_ClearHintAll` | `00E40C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearCameraHintDist` | 1 | `MickeyCameraController_ClearHintDist` | `00E540` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearCameraHintOffset` | 1 | `MickeyCameraController_ClearHintOffset` | `00E8E8` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearCameraHintPitch` | 1 | `MickeyCameraController_ClearHintPitch` | `00E7B0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearCameraHintSide` | 1 | `MickeyCameraController_ClearHintSide` | `00EA20` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearCameraHintYaw` | 1 | `MickeyCameraController_ClearHintYaw` | `00E678` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearCutSceneStack` | 0 | `MickeyCameraController_ClearCutContextStack` | `00FC70` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ClearNextPatrolNode` | 1 |  | `301028` | [PatrolCommands.cpp](../Code/Game/AI/PatrolCommands.cpp) |
| `ClearParent` | 1 | `Call_ClearParent` | `357490` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `Compare` | 1 | `Script_Compare` | `35D13C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterAdd` | 2 | `Script_CounterAdd` | `35DC68` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterDivide` | 2 | `Script_CounterDivide` | `35E4F0` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterMultiply` | 2 | `Script_CounterMultiply` | `35E250` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterSetMaxValue` | 2 | `Script_CounterSetMaxValue` | `35EDC0` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterSetMinValue` | 2 | `Script_CounterSetMinValue` | `35EC5C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterSetValue` | 2 | `Script_CounterSetValue` | `35E79C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterSetValueNoFire` | 2 | `Script_CounterSetValueNoFire` | `35EA30` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CounterSubtract` | 2 | `Script_CounterSubtract` | `35DFB0` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `CreateEntity` | 3+ | `Call_CreateEntity` | `26965C` |  |
| `CreateMetric` | 1 | `SceneApp::IScriptCreateMetric` | `0300BC` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `CSGOnPhantom` | 2 |  | `277020` | [PaintThinnerScripts.cpp](../Code/Engine/Scripting/PaintThinnerScripts.cpp) |
| `CSGOperation` | 5 |  | `277130` | [PaintThinnerScripts.cpp](../Code/Engine/Scripting/PaintThinnerScripts.cpp) |
| `Damage` | 2 | `Script_Damage` | `32227C` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `DamageEvent_EffectiveAmount` | 2 |  | `322FB4` |  |
| `DamageEvent_HasStimulusType` | 2 |  | `323128` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `DamageEvent_Instigator` | 1 |  | `322D8C` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `DamageEvent_Source` | 1 |  | `322EA0` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `DamageEvent_SourceStimulusAlias` | 1 |  | `32328C` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `DeactivateAnvilSketch` | - |  | `03BC9C` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `DeactivateForces` | 1 | `ScriptDeactivateForces` | `3714D8` | [ForceScripts.cpp](../Code/Engine/Scripting/ForceScripts.cpp) |
| `DeactivateScene` | 1 | `SceneApp::IScriptDeactivateScene` | `03022C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `DeactivateTVSketch` | - |  | `03BBD4` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `DeactivateWatchSketch` | - |  | `03B238` |  |
| `DeathEvent_DeathType` | 1 |  | `323398` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `DestroyEntity` | 1 | `Call_DestroyEntity` | `2698B8` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `DialogBox` | - |  | `26DEF4` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `DialogBoxAdvanced` | - |  | `26E67C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `DialogBoxAdvancedNoPause` | - |  | `26E684` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `DialogBoxNoPause` | - |  | `26DEFC` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `Disable` | 1 |  | `263A0C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `DisableAbilities_Player` | 1 | `DisableAllAbilities` | `091324` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `DisableAbility_Player` | 2 | `MickeyPlayerController_DisableAbility` | `090FC4` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `DisableAutoQuestGiver` | 2 | `Script_DisableAutoQuestGiver` | `314F44` | [QuestGiverScripts.cpp](../Code/Game/SceneApp/QuestGiverScripts.cpp) |
| `DisableComponent` | 2 |  | `312EA0` | [ComponentScripts.cpp](../Code/Engine/Scripting/ComponentScripts.cpp) |
| `DisableGuardianSystem` | - |  | `015D48` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `DisableMotion` | 1 |  | `263C10` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `DisableMotion_Player` | 1 | `DisableMotion` | `263C10` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `DisableMovementInput` | 1 | `Script_DisableMovementInput` | `30B62C` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `Display` | 2 or 3 |  | `26DB8C` |  |
| `DisplayLevelScore` | 2 |  | `01CD9C` | [DisplayLevelScore.cpp](../Code/Game/SceneApp/DisplayLevelScore.cpp) |
| `DriveMotionWithPhysics` | 1 | `Script_DriveMotionWithPhysics` | `30AE90` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `Enable` | 1 |  | `263908` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `EnableAbilities_Player` | 1 | `EnableAllAbilities` | `091444` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `EnableAbility_Player` | 3 | `MickeyPlayerController_EnableAbility` | `09116C` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `EnableComponent` | 2 |  | `312D4C` | [ComponentScripts.cpp](../Code/Engine/Scripting/ComponentScripts.cpp) |
| `EnableGuardianSystem` | - |  | `015CDC` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `EnableMotion` | 1 |  | `263B10` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `EnableMotion_Player` | 1 | `EnableMotion` | `263B10` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `EnableMovementInput` | 1 | `Script_EnableMovementInput` | `30B4D8` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `EndFogChanges` | 1 | `Script_EndFogChanges` | `3AFB88` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `EndHindrance` | 1 | `Script_EndHindrance` | `30B3A0` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `EndTrackingCurrentLevelForScoring` | 1 | `MickeyScoreManager_EndTrackingCurrentLevelForScoring` | `01D0BC` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `EndTrackingCurrentLevelForScoringSD` | 2 | `MickeyScoreManager_EndTrackingCurrentLevelForScoringSD` | `01D300` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `EndTrackingLevelScore` | 1 |  | `01CC68` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `EnterCutscene` | 1+ | `AI_EnterCutscene` | `184B9C` |  |
| `Event_Activator` | 1 | `Call_GetEventActivator` | `2692B4` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `Event_Instigator` | 1 | `Call_GetEventInstigator` | `2691A4` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `Exists` | 1 | `Call_Exists` | `26A18C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `ExitCutscene` | 1 | `AI_ExitCutscene` | `184DDC` | [BrainControl.cpp](../Code/Game/AI/BrainControl.cpp) |
| `FaceEntity` | 2 | `AI_FaceEntity` | `184F90` |  |
| `FacePoint` | 2 | `Script_FacePoint` | `2D53A4` |  |
| `FallFromAir` | 1 | `Script_FallFromAir` | `30AD4C` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `FindNearestAttraction` | 1 | `AttractRepelComponent_FindNearestAttraction` | `2FCED0` | [AttractRepelComponent.cpp](../Code/Engine/Components/AttractRepelComponent.cpp) |
| `FindNearestRepelGoal` | 1 | `AttractRepelComponent_FindNearestRepelGoal` | `2FD09C` |  |
| `FireSequence` | 2 | `Script_StartSequence` | `283144` | [SequenceScripts.cpp](../Code/Engine/Scripting/SequenceScripts.cpp) |
| `FireSequencesOnRole` | 2 | `Script_StartSequencesOnRole` | `283018` | [SequenceScripts.cpp](../Code/Engine/Scripting/SequenceScripts.cpp) |
| `FireThread` | - |  | `26D760` |  |
| `FireUser1` | 1 |  | `26CC50` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `FireUser2` | 1 |  | `26CD8C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `FireUser3` | 1 |  | `26CEC8` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `FireUser4` | 1 |  | `26D004` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `FireWeapon` | 1 | `Script_FireWeapon` | `3DB1D8` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `ForceKamikaze` | 1 | `Script_ForceKamikaze` | `2D4D68` | [PatrolCommands.cpp](../Code/Game/AI/PatrolCommands.cpp) |
| `ForcePainted` | 1+ |  | `276578` | [PaintThinnerScripts.cpp](../Code/Engine/Scripting/PaintThinnerScripts.cpp) |
| `ForcePaintedPop` | 1+ |  | `276858` | [PaintThinnerScripts.cpp](../Code/Engine/Scripting/PaintThinnerScripts.cpp) |
| `ForceSequence` | 2 | `Script_ForceSequence` | `283270` | [SequenceScripts.cpp](../Code/Engine/Scripting/SequenceScripts.cpp) |
| `ForceSketched` | 1+ |  | `2766E8` | [PaintThinnerScripts.cpp](../Code/Engine/Scripting/PaintThinnerScripts.cpp) |
| `ForceSketchedPop` | 1+ |  | `2769B0` | [PaintThinnerScripts.cpp](../Code/Engine/Scripting/PaintThinnerScripts.cpp) |
| `ForceSpawn` | 2 | `TemplateSpawner_ForceSpawn` | `3C98F0` | [TemplateSpawnerScripts.cpp](../Code/Engine/Scripting/TemplateSpawnerScripts.cpp) |
| `ForceSpawnThenParent` | 1 | `TemplateSpawner_ForceSpawnThenParent` | `3C9B54` | [TemplateSpawnerScripts.cpp](../Code/Engine/Scripting/TemplateSpawnerScripts.cpp) |
| `ForEachEntityInGroup` | - |  | `26D828` |  |
| `ForEachEntityInPrefab` | - |  | `26D95C` |  |
| `FreezeCamera` | 0 | `MickeyCameraController_FreezeCamera` | `011604` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `GetActiveWeapon` | 1 | `Script_GetActiveWeapon` | `2FAF6C` | [ArsenalComponent.cpp](../Code/Engine/Components/ArsenalComponent.cpp) |
| `GetAutoTarget_Player` | 0 | `MickeyPlayerController_GetAutoTarget` | `090E28` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `GetCamera` | 1 | `Call_GetCamera` | `269FFC` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `GetCameraPosition` | 0 | `MickeyCameraController_GetCameraPosition` | `0114EC` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `GetChildEntityByIndex` | 2 | `CC_GetChildEntityByIndex` | `311BB0` | [ChildEntityScripts.cpp](../Code/Engine/Scripting/ChildEntityScripts.cpp) |
| `GetChildEntityByName` | 2 | `CC_GetChildEntityByName` | `3119FC` | [ChildEntityScripts.cpp](../Code/Engine/Scripting/ChildEntityScripts.cpp) |
| `GetCombatIntensityBias` | 0 | `CombatIntensity_GetBias` | `0026B4` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `GetConfigVariableBool` | 1 | `Call_GetConfigVariableBool` | `26A69C` |  |
| `GetConfigVariableFloat` | 1 | `Call_GetConfigVariableFloat` | `26A8D8` |  |
| `GetConfigVariableString` | 1 | `Call_GetConfigVariableString` | `26A464` |  |
| `GetConstraintEntity` | 2 |  | `267444` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `GetCurrentCameraOverride` | 0 | `MickeyCameraController_GetLastCameraOverride` | `0112EC` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `GetCurrentTeam` | 1 | `TeamComponent_GetCurrentTeam` | `3C9444` | [TeamScripts.cpp](../Code/Engine/Scripting/TeamScripts.cpp) |
| `GetDialogResponse` | 0 | `GameState::GetDialogResponse` | `1F871C` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `GetDistanceBetweenEntities` | 2 | `Script_GetDistanceBetweenEntities` | `26763C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `GetElapsedTime` | 0 | `CallF_GetElapsedTime` | `268F98` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetElementCount` | 2 |  | `26710C` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `GetEmptyWeapon` | 1 | `Script_GetEmptyWeapon` | `2FB0C8` | [ArsenalComponent.cpp](../Code/Engine/Components/ArsenalComponent.cpp) |
| `GetEntity` | 1 | `Call_GetEntity` | `2693C4` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetEntityGroupSize` | 1 |  | `26D614` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetFacing` | 1 | `Call_GetFacing` | `26B9F0` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetGameTime` | 0 | `CallF_GetDeltaTime` | `268E98` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetGlobal` | 1 | `ScriptGetGlobal` | `209BA4` | [GlobalDataManager.cpp](../Code/Game/SceneApp/GlobalDataManager.cpp) |
| `GetHeading` | 1 | `Call_GetHeading` | `26C238` | [TransformScripts.cpp](../Code/Engine/Scripting/TransformScripts.cpp) |
| `GetHeadingToPosition` | 2 | `Call_GetHeadingToPosition` | `26C6D0` | [TransformScripts.cpp](../Code/Engine/Scripting/TransformScripts.cpp) |
| `GetHeadingToTarget` | 2 | `Call_GetHeadingToTarget` | `26C540` | [TransformScripts.cpp](../Code/Engine/Scripting/TransformScripts.cpp) |
| `GetHealth` | 1 | `Script_GetHealth` | `322634` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `GetHeroPercent` | 1 |  | `015BC8` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `GetIsQuestGiver` | 1 | `Script_GetIsQuestGiver` | `314C80` | [QuestGiverScripts.cpp](../Code/Game/SceneApp/QuestGiverScripts.cpp) |
| `GetLeft` | 1 | `Call_GetLeft` | `26BCC8` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetLetterbox` | 0 | `MickeyCameraController_GetLetterbox` | `00D8C0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `GetLives` | 1 | `Script_GetLives` | `32278C` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `GetMaxAngle` | 1 | `Script_GetMaxAngle` | `3DBCC0` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `GetMaxRange` | 1 | `Script_GetMaxRange` | `3DB9F0` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `GetMaxTickets` | 1 | `Script_GetMaxTickets` | `345E8C` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `GetMinAngle` | 1 | `Script_GetMinAngle` | `3DBB58` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `GetMinRange` | 1 | `Script_GetMinRange` | `3DB888` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `GetName` | 1 | `Call_GetName` | `2694F0` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetObjectType` | 1 | `Call_GetObjectType` | `26ADA4` |  |
| `GetPaladinPercent` | 1 | `GetHeroPercent` | `015BC8` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `GetPlayer` | 0 | `CallF_GetPlayer` | `2699EC` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetPlaythrough` | 0 | `MickeyScoreManager_GetPlaythrough` | `01C700` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `GetPosition` | 1 | `Call_GetPosition` | `26B488` |  |
| `GetPrefabData` | 1 | `Script_GetPrefabData` | `34E81C` |  |
| `GetPropertyBool` | 2 or 3 |  | `265654` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `GetPropertyEntity` | 2 or 3 |  | `26617C` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `GetPropertyFloat` | 2 or 3 |  | `265470` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `GetPropertyInt` | 2 or 3 |  | `26582C` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `GetPropertyScalar` | 2 | `Call_GetPropertyScalar` | `26A2C4` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `GetPropertyString` | 2 or 3 |  | `265B24` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `GetPropertyVector` | 2 or 3 |  | `265D10` |  |
| `GetRelativePrefabEntity` | 2 | `Script_GetRelativePrefabEntity` | `34DAB8` |  |
| `GetScrapperPercent` | 1 |  | `015AB4` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `GetShotsLeft` | 1 | `Script_GetShotsLeft` | `3DB5C0` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `GetSketchCount` | 2 |  | `091A1C` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `GetTargetPosition` | 1 | `Call_GetTargetPosition` | `1CF510` | [SteeringParameters.cpp](../Code/Game/AI/SteeringParameters.cpp) |
| `GetTicketCount` | 0 | `Call_GetTicketCount` | `26B61C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetTurnAroundTime` | 1 | `Script_GetTurnAroundTime` | `3DB458` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `GetUp` | 1 | `Call_GetUp` | `26BB5C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetVelocity` | 1 | `Call_GetVelocity` | `26B888` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetVisualScale` | 1 | `Call_GetVisualScale` | `26BFFC` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetWasEndGame` | 0 |  | `26CA4C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GetWasQuitGame` | 0 |  | `26C840` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `GiveCollectible` | 1 |  | `111AE4` | [Collectibles.cpp](../Code/Game/SceneApp/Collectibles.cpp) |
| `GivePlayerAllCollectibles` | 1 |  | `111E5C` | [Collectibles.cpp](../Code/Game/SceneApp/Collectibles.cpp) |
| `GoToEntity` | 2+ | `Script_GoToEntity` | `2D5158` |  |
| `GoToPoint` | 2+ | `Script_GoToPoint` | `2D4F20` |  |
| `GrabCamera` | 4 | `MickeyCameraController_Cut` | `00F6C0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `GrabCameraNif` | 4 | `MickeyCameraController_CutNif` | `00F814` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `GuardianController_SetTarget` | 2+ |  | `07ED58` |  |
| `HasCollectible` | 1 | `PlayerHasCollectible` | `111C10` | [Collectibles.cpp](../Code/Game/SceneApp/Collectibles.cpp) |
| `HasItem` | 3 | `Script_HasItem` | `345780` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `Hide` | 1 |  | `263D34` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `HideDropdownCounter` | 0 | `DropDownCounter_HideDropdownCounter` | `0EE640` | [DropdownCounter.cpp](../Code/Game/SceneApp/DropdownCounter.cpp) |
| `HideHud` | 0 |  | `0073BC` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `HideReticleOnly` | 0 |  | `007900` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `IncrementCollectibleCount` | 1 | `IncrementCollectible` | `111D3C` | [Collectibles.cpp](../Code/Game/SceneApp/Collectibles.cpp) |
| `InHardLevelLoad` | 0 | `SceneApp::IScriptInHardLevelLoad` | `02FD7C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `InitGlobal` | 2 | `ScriptInitGlobal` | `2098C8` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `InLevelSummaryScreen` | 0 |  | `1F9028` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `InstantRotateToPosition` | 2 |  | `264E2C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `IsAlive` | 1 | `Script_IsCharacterAlive` | `269D7C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `IsAutoQuestGiverDisabled` | 1 | `Script_IsAutoQuestGiverDisabled` | `3150A0` | [QuestGiverScripts.cpp](../Code/Game/SceneApp/QuestGiverScripts.cpp) |
| `IsCharacter` | 1 | `CallF_IsCharacter` | `269AF4` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `IsHidden` | 1 |  | `263F3C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `IsInCutscene` | 1 | `Script_IsInCutscene` | `2D56D4` | [BrainScripts.cpp](../Code/Game/AI/BrainScripts.cpp) |
| `IsLoadingSaveGame` | 0 | `SceneApp::IScriptIsLoadingSaveGame` | `02FE80` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `IsOpponent` | 2 | `TeamComponent_IsOpponent` | `3C92B4` | [TeamScripts.cpp](../Code/Engine/Scripting/TeamScripts.cpp) |
| `IsPlayer` | 1 | `Script_IsPlayerCharacter` | `269C10` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `IsValidHandle` | 1 | `Script_IsValidHandle` | `269EC4` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `Jigsaw_GetPercentagePainted` | 1 |  | `375DA8` | [JigsawEvents.cpp](../Code/Engine/Scripting/JigsawEvents.cpp) |
| `JigsawStateChangedEvent_AmmoType` | 1 |  | `37606C` | [JigsawEvents.cpp](../Code/Engine/Scripting/JigsawEvents.cpp) |
| `JigsawStateChangedEvent_Position` | 1 |  | `375F64` | [JigsawEvents.cpp](../Code/Engine/Scripting/JigsawEvents.cpp) |
| `Kill` | 1 | `Script_Kill` | `299180` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `KillAIAndRescuePlayer` | 1 | `Script_KillAIAndRescuePlayer` | `30AFC8` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `LandEvent_HighVelocity` | 1 |  | `30AC04` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `LaunchEntity` | 4+ |  | `2629DC` |  |
| `LoadGameFromMemory` | - |  | `02FCC8` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `LoadMainMenu` | 2 | `GameState::LoadMainMenu` | `1F89F4` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `LoadNIFImpl` | 1 |  | `039DCC` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `LoadSavedCameraOverride` | 0 | `MickeyCameraController_LoadCameraOverride` | `0113F4` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `LongBark` | - |  | `1E7310` |  |
| `MakeNoticeableNoise` | - |  | `320650` | [AudioComponent.cpp](../Code/Engine/Components/AudioComponent.cpp) |
| `MotionStateEvent_Instigator` | 1 |  | `1F4C1C` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `MotionStateEvent_State` | 1 |  | `1F4D2C` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `MoveScriptedReticleLocation` | - |  | `007A18` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `MoveToEntity` | 2+ | `Call_TeleportToEntity` | `26B098` |  |
| `MultiPosSoundStart` | 1 |  | `2FED4C` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `MultiPosSoundStop` | 1 |  | `2FEE78` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `Mute` | 0 | `MuteSound` | `03A22C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `NotifyKamikazeJump` | 2 | `AI_NotifyKamikazeJump` | `26D140` |  |
| `ObjectiveClear` | 2 | `ScriptClearObjective` | `238680` | [Objectives.cpp](../Code/Game/SceneApp/Objectives.cpp) |
| `ObjectiveClearAll` | 1 | `ScriptClearAllObjectives` | `2387B0` | [Objectives.cpp](../Code/Game/SceneApp/Objectives.cpp) |
| `ObjectiveComplete` | 2 | `ScriptObjectiveComplete` | `238544` | [Objectives.cpp](../Code/Game/SceneApp/Objectives.cpp) |
| `ObjectiveIncrement` | 3 | `ScriptIncrementObjective` | `238404` | [Objectives.cpp](../Code/Game/SceneApp/Objectives.cpp) |
| `ObjectiveNew` | 3 | `ScriptAddNewObjective` | `2382C4` | [Objectives.cpp](../Code/Game/SceneApp/Objectives.cpp) |
| `Openfile` | 1 | `ScriptManager::Openfile` | `26D4D4` |  |
| `PaintExplode` | 2 |  | `276B08` |  |
| `PaintThinnerCounter_GetPaintedPercentage` | 1 | `ScriptGetPaintedPercentage` | `36548C` | [PaintThinnerCounterScripts.cpp](../Code/Engine/Scripting/PaintThinnerCounterScripts.cpp) |
| `PaintThinnerCounter_GetStatus` | 1 | `ScriptGetStatus` | `36575C` | [PaintThinnerCounterScripts.cpp](../Code/Engine/Scripting/PaintThinnerCounterScripts.cpp) |
| `PaintThinnerCounter_GetThinnedPercentage` | 1 | `ScriptGetThinnedPercentage` | `3655F4` | [PaintThinnerCounterScripts.cpp](../Code/Engine/Scripting/PaintThinnerCounterScripts.cpp) |
| `PaintThinnerCounterReset` | 1 | `ScriptPaintThinnerCounterReset` | `365340` | [PaintThinnerCounterScripts.cpp](../Code/Engine/Scripting/PaintThinnerCounterScripts.cpp) |
| `PauseAllAI` | - |  | `1848C4` |  |
| `PauseGame` | 1 | `Call_PauseGame` | `26909C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `PauseMenuObjectives` | 2 | `GameState::SetPauseObjectives` | `1F9288` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `PauseWatchSketch` | - |  | `03B7E4` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `PickCaseRandom` | 1 | `Script_PickCaseRandom` | `35BED8` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `PickCaseRandomShuffle` | 1 | `Script_PickCaseRandomShuffle` | `35C02C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `PlayerHasPaintThinnerAbilities` | 1 | `SetPlayerPaintAbilities` | `091564` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `PlayerHasPaintThinnerAbilitiesSD` | 2 | `SetPlayerPaintAbilitiesSD` | `09168C` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `PlayerHasSketchAbilities` | 1 | `SetPlayerSketchAbilities` | `0917C0` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `PlayerHasSketchAbilitiesSD` | 2 | `SetPlayerSketchAbilitiesSD` | `0918E8` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `PlayerHasUnlockedExtra` | 1 |  | `113210` | [Collectibles.cpp](../Code/Game/SceneApp/Collectibles.cpp) |
| `PlayerPickup_SetPendingActivation` | 2 |  | `38A2C0` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `PlayerSetDripsVisible` | 2 |  | `091D8C` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `PlayMovieInternal` | 2+ | `GameState::IPlayMovie` | `1F8B00` | [FrontEndMenus.cpp](../Code/Game/SceneApp/FrontEndMenus.cpp) |
| `PotentiallyUnhideGuardian` | 1 |  | `015ED0` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `Print` | - |  | `277C48` |  |
| `PrintLuaStack` | 1 |  | `039B0C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `ProjectileComponent_CalculateLobVelocity` | 3 |  | `392160` |  |
| `ProjectileComponent_CalculateLobVelocityTimed` | 3+ |  | `392354` |  |
| `QueueBrainEvent` | 2+ | `Script_QueueBrainEvent` | `2D4B18` | [BrainMovement.cpp](../Code/Game/AI/BrainMovement.cpp) |
| `QueueDropdownCounter` | 2 | `DropDownCounter_QueueDropdownCounter` | `0EE398` | [DropdownCounter.cpp](../Code/Game/SceneApp/DropdownCounter.cpp) |
| `RaiseCrushedByAnvilEvent` | 2 |  | `03BD00` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `RaiseDeathEvent` | 2 | `RaiseDeathEventScript` | `077B94` | [RaiseDeathEvent.cpp](../Code/Game/SceneApp/RaiseDeathEvent.cpp) |
| `RelayDisable` | 1 | `Script_RelayDisable` | `35F928` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `RelayEnable` | 1 | `Script_RelayEnable` | `35F7D4` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `RelayToggle` | 1 | `Script_RelayToggle` | `35FA7C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `RelayTrigger` | 1 | `Script_RelayTrigger` | `35FC0C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `ReleaseCamera` | 2 | `MickeyCameraController_EndCut` | `00F968` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ReleaseSecondaryCameraTarget` | 1 | `MickeyCameraController_ReleaseSecondaryCameraTarget` | `00F238` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `RemoveAffectedEntity` | 2 | `ScriptRemoveAffectedEntity` | `371778` | [ForceScripts.cpp](../Code/Engine/Scripting/ForceScripts.cpp) |
| `RemoveItem` | 3 | `Script_RemoveItem` | `345428` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `RemovePhysicsFromWorld` | 1 | `RigidBody_RemovePhysicsFromWorld` | `37F0DC` | [RigidBodyScripts.cpp](../Code/Engine/Scripting/RigidBodyScripts.cpp) |
| `RequestRobotArmChangeIdle` | 2 |  | `05E32C` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `RequestRobotArmElectrocute` | 3 |  | `05E174` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `RequestRobotArmSmash` | 4 |  | `05DFA0` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `ResetCombatCameraValues` | 0 | `MickeyCameraController_ResetCombatCamera` | `010DC8` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ResetDefaultCameraValues` | 0 | `MickeyCameraController_ResetDefaultCamera` | `010BA0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ResetOverrideTurnRate` | 1 | `Script_ResetOverrideTurnRate` | `30B8D0` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `ResetSaveGameSlot` | 0 | `Script_ResetSaveGameSlot` | `260620` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `ResetTicketCount` | 0 | `Call_ResetTicketCount` | `26B75C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `ResetTravelCameraValues` | 0 | `MickeyCameraController_ResetTravelCamera` | `010FF0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `RestartCurrentLevel` | 0 | `SceneApp::IScriptRestartLevel` | `02F7E8` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `RestoreShadowScale` | 1 | `RestoreShadowScale_Script` | `3B5C78` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `RestrictCutSceneInput` | 0 | `MickeyCameraController_PushCutContext` | `00FA80` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ResumePatrol` | 1 |  | `301454` | [PatrolCommands.cpp](../Code/Game/AI/PatrolCommands.cpp) |
| `ReturnToLastSolidGround` | 1 | `ScriptReturnToLastSolidGround` | `09C364` | [MickeyPlayerMotionControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) |
| `Reverse` | 1 |  | `26358C` |  |
| `Rumble` | 2+ | `ScriptRumble` | `218B18` | [InputManager.cpp](../Code/Engine/Input/InputManager.cpp) |
| `SaveCurrentCameraOverride` | 0 | `MickeyCameraController_SaveCameraOverride` | `0111F4` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SaveGameToMemory` | 1+ | `SceneApp::IScriptSaveCheckpoint` | `02F8E0` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `SaveQuestGlobal` | 1 | `ScriptSaveQuestGlobal` | `209D38` | [GlobalDataManager.cpp](../Code/Game/SceneApp/GlobalDataManager.cpp) |
| `Script_UnlockAllExtras` | 1 |  | `11333C` | [Collectibles.cpp](../Code/Game/SceneApp/Collectibles.cpp) |
| `SendReachedPositionEvent` | 1 | `Script_SendReachedPositionEvent` | `2D555C` | [BrainMovement.cpp](../Code/Game/AI/BrainMovement.cpp) |
| `SetActiveWeapon` | 2 | `Script_SetActiveWeapon` | `2FB224` | [ArsenalComponent.cpp](../Code/Engine/Components/ArsenalComponent.cpp) |
| `SetActiveWeaponByName` | 2 | `Script_SetActiveWeaponByName` | `2FB370` | [ArsenalComponent.cpp](../Code/Engine/Components/ArsenalComponent.cpp) |
| `SetAppCulled` | 1 |  | `267870` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetBlotTentacleThreeBlockerInfo` | 2 |  | `067240` | [BlotTentacleThreeBehavior.cpp](../Code/Game/AI/BlotTentacleThreeBehavior.cpp) |
| `SetBlotTentacleThreeStayHiddenTime` | 2 |  | `067014` | [BlotTentacleThreeBehavior.cpp](../Code/Game/AI/BlotTentacleThreeBehavior.cpp) |
| `SetBoneScale` | 3 | `Script_SetBoneScale` | `06A378` | [BoneScaleComponent.cpp](../Code/Engine/Components/BoneScaleComponent.cpp) |
| `SetBoneScaleAll` | 2 | `Script_SetBoneScaleAll` | `06A5EC` | [BoneScaleComponent.cpp](../Code/Engine/Components/BoneScaleComponent.cpp) |
| `SetBoolValue` | 2 | `Script_SetBoolValue` | `359BCC` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `SetBoolValueThenTest` | 2 | `Script_SetBoolValueThenTest` | `359D2C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `SetCameraAttributes` | 1 | `MickeyCameraController_ActivateCameraOverride` | `010224` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCameraHint` | 4 | `MickeyCameraController_SetHint` | `00DBE0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCameraHintDist` | 2 | `MickeyCameraController_SetHintDist` | `00DD5C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCameraHintOffset` | 2 | `MickeyCameraController_SetHintOffset` | `00E154` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCameraHintPitch` | 2 | `MickeyCameraController_SetHintPitch` | `00DFF8` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCameraHintSide` | 2 | `MickeyCameraController_SetHintSide` | `00E2B0` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCameraHintYaw` | 2 | `MickeyCameraController_SetHintYaw` | `00DE9C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCannonFleeEnabled` | 2 |  | `0429B4` | [BeetleworxCannonScripts.cpp](../Code/Game/AI/BeetleworxCannonScripts.cpp) |
| `SetCharacterInConversation` | 2 | `Script_BlockingConvoEvent` | `283544` | [ConversationSequence.cpp](../Code/Engine/Scripting/ConversationSequence.cpp) |
| `SetCharacterWantsCollisionEventsSet` | 2 | `CharacterRigidBody_SetWantsCollisionEventsSet` | `37B30C` | [RigidBodyScripts.cpp](../Code/Engine/Scripting/RigidBodyScripts.cpp) |
| `SetCombatCameraValues` | 3 | `MickeyCameraController_SetCombatCamera` | `010C9C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetCombatIntensityBias` | 1 | `CombatIntensity_SetBias` | `0025AC` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `SetCompareValue` | 2 | `Script_SetCompareValue` | `35CC44` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `SetCompareValueThenCompare` | 2 | `Script_SetCompareValueThenCompare` | `35CDA8` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `SetConfigVariableString` | 3 | `Call_SetConfigVariableString` | `26AB34` |  |
| `SetConstraintEntities` | 2+ |  | `262760` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetCurrentTeam` | 2+ | `TeamComponent_SetCurrentTeam` | `3C95BC` | [TeamComponent.cpp](../Code/Engine/Components/TeamComponent.cpp) |
| `SetCutSceneCameraRatio` | 2 | `MickeyCameraController_SetCutSceneCameraRatio` | `00FD68` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetDefaultCameraValues` | 3 | `MickeyCameraController_SetDefaultCamera` | `010A74` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetDeliveryMethod` | 2 |  | `264A6C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetDrawSilhouettes` | 1 | `SceneApp::IScriptSetDrawSilhouettes` | `03A11C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `SetElementCount` | 3 |  | `2672B0` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetEmitterSpawnRate` | 3 | `Script_SetEmitterSpawnRate` | `36AF90` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `SetEndingGame` | 1 |  | `26C944` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `SetEntitiesToNotCollide` | 2 | `CharacterRigidBody_SetEntitiesToNotCollide` | `37B45C` | [RigidBodyScripts.cpp](../Code/Engine/Scripting/RigidBodyScripts.cpp) |
| `SetExternalVelocity` | 3 | `Script_SetExternalVelocity` | `30AAC8` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `SetFacing` | 2 | `Call_SetFacing` | `26BE34` |  |
| `SetFirstPersonCameraEnabled` | 1 | `MickeyCameraController_SetFirstPersonEnabled` | `0110EC` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetFogColor` | 1 | `Script_SetFogColor` | `3AF798` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `SetFogEnable` | 1 | `Script_SetFogEnable` | `3AF6A0` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `SetFogEnd` | 1 | `Script_SetFogEnd` | `3AF998` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `SetFogStart` | 1 | `Script_SetFogStart` | `3AF8A0` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `SetFogType` | 1 | `Script_SetFogType` | `3AFA90` | [EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) |
| `SetGlobal` | 2+ | `ScriptSetGlobal` | `2099EC` | [GlobalDataManager.cpp](../Code/Game/SceneApp/GlobalDataManager.cpp) |
| `SetGroundPlaneActive` | 1 | `MickeyCameraController_SetGroundPlaneActive` | `0116FC` | [CameraGroundPlane.cpp](../Code/Game/SceneApp/CameraGroundPlane.cpp) |
| `SetGuardianSystemVisible` | 2 | `MickeyPlaystyleManager_SetGuardianSystemVisible` | `015DB4` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `SetHeading` | 2 | `Call_SetHeading` | `26C3B0` |  |
| `SetHealth` | 2 | `Script_SetHealth` | `3224D4` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `SetHudFor2D` | 2 | `GameState::SetHudFor2D` | `1F93B8` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `SetInitialValue` | 2 | `Script_SetInitialValue` | `35CFDC` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `SetIsQuestGiver` | 2 | `Script_SetIsQuestGiver` | `314DE8` | [QuestGiverScripts.cpp](../Code/Game/SceneApp/QuestGiverScripts.cpp) |
| `SetItemCount` | 3 | `Script_SetItemCount` | `3455D4` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `SetLedgeGrabEnabled` | 2 | `MMC_SetLedgeGrabEnabled` | `09C5E4` | [MickeyPlayerMotionControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) |
| `SetLetterbox` | 1 | `MickeyCameraController_SetLetterbox` | `00D9C4` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetLives` | 2 | `Script_SetLives` | `3228E8` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `SetLookAtTarget` | 2 | `AI_SetLookAtTarget` | `18518C` | [AISystemScripts.cpp](../Code/Game/AI/AISystemScripts.cpp) |
| `SetMap` | 3 | `GameState::SetMapInfo` | `1F94D4` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `SetNextPatrolNode` | 2 |  | `301200` | [PatrolCommands.cpp](../Code/Game/AI/PatrolCommands.cpp) |
| `SetNIFLoaded` | 2 |  | `039C18` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `SetNPCMood` | 2 | `Script_SetNPCMood` | `2EA0E8` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `SetNPCState` | 2 | `Script_SetNPCState` | `2EA264` | [AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) |
| `SetOverrideTurnRate` | 2 | `Script_SetOverrideTurnRate` | `30B780` | [MotionScripts.cpp](../Code/Engine/Components/MotionScripts.cpp) |
| `SetPaintMax` | 3 | `Script_SetPaintMax` | `345938` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `SetParent` | 2 | `Call_SetParent` | `357304` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `SetParentEntity` | 2 | `Call_SetParentEntity` | `35714C` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `SetPercentGameSpeed` | 1 |  | `265368` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetPhysicsVelocity` | 4 |  | `2625C0` |  |
| `SetPlayerSpawnTransform` | 1 | `SceneApp::IScriptSetPlayerSpawnTransform` | `02EF88` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `SetPlayerSpawnTransformEntity` | 1 | `SceneApp::IScriptSetPlayerSpawnTransformEntity` | `02F0EC` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `SetPlaythrough` | 1 | `MickeyScoreManager_SetPlaythrough` | `01C800` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `SetPropertyBool` | 3 or 4 |  | `266578` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetPropertyEntity` | 3 or 4 |  | `266F08` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetPropertyFloat` | 3 or 4 |  | `26639C` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetPropertyInt` | 3 or 4 |  | `266754` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetPropertyString` | 3 or 4 |  | `2669D4` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetPropertyVector` | 3 or 4 |  | `266BD4` | [PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) |
| `SetR3MTColorReg` | 3 |  | `3ACC0C` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTColorRegOnSubGraph` | 4 |  | `3ACEA4` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTConstReg` | 3 |  | `3ACD58` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTConstRegAlpha` | 3 |  | `3AD378` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTConstRegOnSubGraph` | 4 |  | `3ACFFC` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTLockAnimation` | 2 |  | `3AD51C` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTOverrideTransparent` | 1 |  | `3AD24C` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetR3MTUnlockAnimation` | 1 |  | `3AD664` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetReticleScriptDriven` | - |  | `007BD8` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `SetReversed` | 2 |  | `2637C0` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetRobotArmAttackTypeAngleInfo` | 3 |  | `05DA54` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRobotArmAttackTypeCooldownInfo` | 3 |  | `05DDDC` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRobotArmAttackTypeDelayInfo` | 3 |  | `05DC18` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRobotArmAttackTypeEnabled` | 3 |  | `05D7FC` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRobotArmSpotlightDisabled` | 2 |  | `05E89C` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRobotArmSpotlightEntity` | 2 |  | `05E4D4` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRobotArmSpotlightStatus` | 2 |  | `05E6D8` | [RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) |
| `SetRotatorMaxSpeed` | 2 |  | `264580` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetScriptedReticleLocation` | - |  | `007AF8` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `SetScriptedReticleType` | - |  | `007C60` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `SetSecondaryCameraTarget` | 1 | `MickeyCameraController_SetSecondaryCameraTarget` | `00EC9C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetSecondaryCameraTargetReverse` | 1 | `MickeyCameraController_SetSecondaryCameraTargetReverse` | `00EE5C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetShadowScale` | 2 | `SetShadowScale_Script` | `3B5B34` | [RenderScripts.cpp](../Code/Engine/Scripting/RenderScripts.cpp) |
| `SetShooterSpeed` | 2 |  | `2646A4` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetSpawnDelay` | 2 |  | `264928` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetSpeed` | 2 |  | `264358` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetSplineFollowerInitialSpeed` | 2 |  | `26445C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetStayInCombatIdle` | 2 | `MickeyPlayerController_SetStayInCombatIdle` | `091C14` | [MickeyPlayerControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) |
| `SetStompHeightJumpMultiplier` | 2 | `Script_SetStompHeightJumpMultiplier` | `09C49C` | [MickeyPlayerMotionControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) |
| `SetTarget` | 2 |  | `2647E8` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetThinnerMax` | 3 | `Script_SetThinnerMax` | `345BE0` | [InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) |
| `SetTicketsVisible` | 1 |  | `1F9628` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `SetTransformation` | 3 | `Call_SetTransformation` | `26B29C` |  |
| `SetTravelCameraValues` | 3 | `MickeyCameraController_SetTravelCamera` | `010EC4` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `SetUnlockedExtra` | 1+ |  | `11307C` | [SetUnlockedExtra.cpp](../Code/Game/SceneApp/SetUnlockedExtra.cpp) |
| `SetVisualScale` | 2 | `Call_SetVisualScale` | `26C120` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `SetVulnerability` | 3 |  | `264088` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `SetWallPushingEnabled` | 2 | `MMC_SetWallPushingEnabled` | `09C754` | [MickeyPlayerMotionControllerComponent.cpp](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) |
| `ShakeCamera` | 6 | `MickeyCameraController_Shake` | `00F508` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `Shooter_ClearTargetPoint` | 1 |  | `3B9AB4` | [ShooterComponent.cpp](../Code/Engine/Components/ShooterComponent.cpp) |
| `Shooter_DropBombs` | 1+ |  | `3B9324` | [ShooterComponent.cpp](../Code/Engine/Components/ShooterComponent.cpp) |
| `Shooter_LaunchProjectiles` | 1 |  | `3B965C` | [ShooterComponent.cpp](../Code/Engine/Components/ShooterComponent.cpp) |
| `Shooter_PrepareProjectiles` | 1 |  | `3B94F4` | [ShooterComponent.cpp](../Code/Engine/Components/ShooterComponent.cpp) |
| `Shooter_RemoveProjectiles` | 1 |  | `3B97C4` | [ShooterComponent.cpp](../Code/Engine/Components/ShooterComponent.cpp) |
| `Shooter_SetTargetPoint` | 2 |  | `3B992C` | [ShooterComponent.cpp](../Code/Engine/Components/ShooterComponent.cpp) |
| `Show` | 1 | `Unhide` | `263E38` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `ShowDropdownCounter` | 2 | `DropDownCounter_ShowDropdownCounter` | `0EE4EC` | [DropdownCounter.cpp](../Code/Game/SceneApp/DropdownCounter.cpp) |
| `ShowHud` | 0 |  | `0074C8` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `ShowReticleOnly` | 0 |  | `0077E8` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `ShowWatchParticle` | 2 | `GameState::ShowWatchParticle` | `1F912C` | [GameMenus.cpp](../Code/Game/SceneApp/GameMenus.cpp) |
| `SplineFollower_ClearDeadEndFlag` | 1 |  | `3BE198` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `SplineFollower_ClearStopPosition` | 1 |  | `3BE598` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `SplineFollower_HasSplinePath` | 1 |  | `3BE028` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `SplineFollower_SetDisabled` | 2 |  | `3BDEB8` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `SplineFollower_StopAtPosition` | 4 |  | `3BE324` |  |
| `SplineFollower_TeleportToKnot` | 2 |  | `3BDACC` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `SplineFollower_TeleportToPosition` | 4 |  | `3BDC80` |  |
| `SplineKnotComponent_GetNextSplineKnot` | 1 | `SKC_GetNextSplineKnot` | `3C0344` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `SplineKnotComponent_SetBranchProbability` | 2 | `SKC_SetBranchProbability` | `3C04A4` | [SplineScripts.cpp](../Code/Engine/Scripting/SplineScripts.cpp) |
| `StartCamControl` | 1 | `StartCameraControl` | `264F5C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `StartCameraPivotSnap` | 5 | `MickeyCameraController_StartPivotSnap` | `00F01C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `StartCameraSideScrollPass` | 7 | `MickeyCameraController_StartSideScroll` | `010068` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `StartCameraSideScrollPassSD` | 8 | `MickeyCameraController_StartSideScrollSD` | `00FE9C` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `StartCameraSplinePass` | 7 | `MickeyCameraController_SetSpline` | `00F360` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `StartEmitterByName` | 2 | `Script_StartEmitterByName` | `31BC30` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `StartEmitterByNameFireForget` | 2+ | `Script_StartEmitterByNameFireForget` | `31BDA8` |  |
| `StartEmitters` | 1 | `Script_StartEmitters` | `36ACB0` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `StartFadeIn` | - |  | `0076E0` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `StartFadeInNoHUD` | - |  | `007764` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `StartFadeOut` | 1 |  | `0075D4` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `StartRotateToPosition` | 2 |  | `264BB0` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `StartSequence` | 2+ | `Call_StartSequence` | `1F8834` | [GameState.cpp](../Code/Game/SceneApp/GameState.cpp) |
| `StartTrackingCurrentLevelForScoring` | 1 | `MickeyScoreManager_StartTrackingCurrentLevelForScoring` | `01CFA4` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `StartTrackingCurrentLevelForScoringSD` | 2 | `MickeyScoreManager_StartTrackingCurrentLevelForScoringSD` | `01D1D4` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `StartTrackingLevelScore` | 1 |  | `01CB34` | [PlayerScore.cpp](../Code/Game/SceneApp/PlayerScore.cpp) |
| `StimulusEntity` | 5 |  | `2898D4` |  |
| `StimulusEntityWithAlias` | 6 |  | `289ACC` |  |
| `StimulusEntityWithAliasCalculateDirectionInRadius` | 6 |  | `289CE0` |  |
| `StimulusEntityWithAliasInEntityDirectionInRadius` | 7 |  | `289FF0` |  |
| `StimulusEvent_Center` | 1 |  | `289400` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_DirectHit` | 1 |  | `2890A8` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_Direction` | 1 |  | `288FA8` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_EffectiveAmount` | 2 |  | `288E40` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_HasStimulusType` | 2 |  | `2891A8` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_Instigator` | 1 |  | `288C30` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_Source` | 1 |  | `288D38` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusEvent_SourceStimulusAlias` | 1 |  | `289300` | [EventScripts.cpp](../Code/Engine/Scripting/EventScripts.cpp) |
| `StimulusSphere` | 5 |  | `289500` |  |
| `StimulusSphereWithAlias` | 6 |  | `2896DC` |  |
| `StopCamControl` | 1 | `StopCameraControl` | `2651C8` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `StopConversation` | 1 | `Script_StopConversation` | `28339C` | [ConversationSequence.cpp](../Code/Engine/Scripting/ConversationSequence.cpp) |
| `StopEmitterByName` | 2 | `Script_StopEmitterByName` | `31BFD4` | [AudioPlaybackScripts.cpp](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) |
| `StopEmitters` | 1 | `Script_StopEmitters` | `36AE20` | [EntityEffectScripts.cpp](../Code/Engine/Scripting/EntityEffectScripts.cpp) |
| `StopFiringWeapon` | 1 | `Script_StopFiringWeapon` | `3DB318` | [WeaponComponent.cpp](../Code/Engine/Components/WeaponComponent.cpp) |
| `StopRotateToPosition` | 2 |  | `264D08` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `StoreEndgameData` | 0 | `SceneApp::IScriptStoreEndgameData` | `02FBD0` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `StreamInteriorZone` | 1 | `SceneApp::IScriptStreamInterior` | `02F6CC` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `StreamPart` | 1 | `SceneApp::IScriptStreamZones` | `02F5A0` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `SubtractLife` | 1 | `Script_SubtractLife` | `322BE4` | [HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) |
| `TargetSetEvent_NewTarget` | 1 |  | `2D5EB8` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `TargetSetEvent_OldTarget` | 1 |  | `2D5FC0` | [GameplayEvents.cpp](../Code/Engine/Scripting/GameplayEvents.cpp) |
| `TeleportToEntity` | 2+ | `Call_TeleportToEntity` | `26B098` |  |
| `TestCaseValue` | 2 | `Script_TestCaseValue` | `35BCCC` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `ThinnerExplode` | 4+ |  | `276D4C` |  |
| `TimerAddTime` | 1 | `ScriptTimerAddTime` | `2115D8` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerDisable` | 1 | `Script_TimerDisable` | `360E5C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerEnable` | 1 | `Script_TimerEnable` | `360D08` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerForceFire` | 1 | `Script_TimerForceFire` | `361140` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerGetState` | 0 | `ScriptTimerGetState` | `2118E8` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerGetTime` | 0 | `ScriptTimerGetTime` | `2117E8` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerPause` | 0 | `ScriptTimerPause` | `211BE0` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerReset` | 1 | `Script_TimerReset` | `36133C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerSetInterval` | 2 | `Script_TimerSetInterval` | `36147C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerSetMaxRandomInterval` | 2 | `Script_TimerSetMaxRandomInterval` | `361744` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerSetMinRandomInterval` | 2 | `Script_TimerSetMinRandomInterval` | `3615E0` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerSetTime` | 1 | `ScriptTimerSetTime` | `2116E0` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerStart` | 1+ | `ScriptTimerStart` | `211A2C` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerStop` | 0 | `ScriptTimerStop` | `211DD0` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `TimerToggle` | 1 | `Script_TimerToggle` | `360FB0` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `TimerUnpause` | 0 | `ScriptTimerUnpause` | `211CD8` | [CountdownTimer.cpp](../Code/Game/SceneApp/CountdownTimer.cpp) |
| `ToggleBool` | 1 | `Script_ToggleBool` | `359F5C` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `ToggleBoolThenTest` | 1 | `Script_ToggleBoolThenTest` | `35A0EC` | [LogicScripts.cpp](../Code/Engine/Scripting/LogicScripts.cpp) |
| `ToggleCameraOcclusion` | 2 | `MickeyCameraController_SetOcclusionActive` | `00EB58` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `ToggleDebugText` | 0 |  | `007F2C` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `ToggleHudVisibility` | 0 |  | `008024` | [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) |
| `ToggleLetterbox` | 0 | `MickeyCameraController_ToggleLetterbox` | `00D7C8` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `TransitionToLevel` | 1 | `SceneApp::IScriptTransitionToLevel` | `02F460` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `Trigger` | 2 |  | `2641BC` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `Unhide` | 1 |  | `263E38` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `UnloadNIFImpl` | 1 |  | `039F74` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `Unmute` | 0 | `UnmuteSound` | `03A338` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `UnpauseAllAI` | - |  | `184A30` |  |
| `UnpauseWatchSketch` | - |  | `03B9D8` | [SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) |
| `UnrestrictCutSceneInput` | 0 | `MickeyCameraController_PopCutContext` | `00FB78` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
| `UnuseTurret` | 1+ | `GameState::UnuseTurret` | `1F8ED8` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `UpdatePins` | 0 | `SceneApp::IScriptUpdatePins` | `02F21C` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `UseTurret` | 1+ | `GameState::UseTurret` | `1F8D54` | [GameStateScripts.cpp](../Code/Game/SceneApp/GameStateScripts.cpp) |
| `WaitForLevelToLoad` | 0 | `SceneApp::IScriptWaitForLevelLoad` | `02FF84` | [SceneScripts.cpp](../Code/Game/SceneApp/SceneScripts.cpp) |
| `YesNoDialogBox` | - |  | `26E68C` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `YesNoDialogBoxNoPause` | - |  | `26E694` | [WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) |
| `ZeroCharacterVelocity` | 1 |  | `26247C` | [EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) |
| `ZoomToLevel` | 1 | `MickeyCameraController_ZoomTo` | `00DACC` | [CameraController.cpp](../Code/Game/SceneApp/CameraController.cpp) |
