// The diagnostic paths read writable counts independently of the comparisons.
// Keep explicit zero counts alongside the other initializers.
#pragma section data_type ".data" ".data"
extern "C" {

#ifdef RANGE_Arguments_CombatIntensity_SetBias
int CombatIntensity_SetBiasArgs = 1;
int CombatIntensity_GetBiasArgs = 0;
#endif

#ifdef RANGE_Arguments_HideHud
int HideHudArgs = 0;
int ShowHudArgs = 0;
#endif

#ifdef RANGE_Arguments_ToggleHudVisibility
int ToggleHudVisibilityArgs = 0;
int ToggleLetterboxArgs = 0;
int GetLetterboxArgs = 0;
int SetLetterboxArgs = 1;
int ZoomToLevelArgs = 1;
int SetCameraHintArgs = 4;
int SetCameraHintDistArgs = 2;
int SetCameraHintYawArgs = 2;
int SetCameraHintPitchArgs = 2;
int SetCameraHintOffsetArgs = 2;
int SetCameraHintSideArgs = 2;
int ClearCameraHintAllArgs = 1;
int ClearCameraHintDistArgs = 1;
int ClearCameraHintYawArgs = 1;
int ClearCameraHintPitchArgs = 1;
int ClearCameraHintOffsetArgs = 1;
int ClearCameraHintSideArgs = 1;
int ToggleCameraOcclusionArgs = 2;
int SetSecondaryCameraTargetArgs = 1;
int SetSecondaryCameraTargetReverseArgs = 1;
int StartCameraPivotSnapArgs = 5;
int ReleaseSecondaryCameraTargetArgs = 1;
int StartCameraSplinePassArgs = 7;
int ShakeCameraArgs = 6;
int GrabCameraArgs = 4;
int GrabCameraNifArgs = 4;
int ReleaseCameraArgs = 2;
int RestrictCutSceneInputArgs = 0;
int UnrestrictCutSceneInputArgs = 0;
int ClearCutSceneStackArgs = 0;
int SetCutSceneCameraRatioArgs = 2;
int StartCameraSideScrollPassSDArgs = 8;
int StartCameraSideScrollPassArgs = 7;
int SetCameraAttributesArgs = 1;
int ClearAllCameraAttributesSDArgs = 1;
int ClearAllCameraAttributesTimedSDArgs = 2;
int ClearAllCameraAttributesArgs = 0;
int ClearAllCameraAttributesTimedArgs = 1;
int CameraResetArgs = 0;
int CameraResetSDArgs = 1;
int SetDefaultCameraValuesArgs = 3;
int ResetDefaultCameraValuesArgs = 0;
int SetCombatCameraValuesArgs = 3;
int ResetCombatCameraValuesArgs = 0;
int SetTravelCameraValuesArgs = 3;
int ResetTravelCameraValuesArgs = 0;
int SetFirstPersonCameraEnabledArgs = 1;
int SaveCurrentCameraOverrideArgs = 0;
int GetCurrentCameraOverrideArgs = 0;
int LoadSavedCameraOverrideArgs = 0;
int GetCameraPositionArgs = 0;
int FreezeCameraArgs = 0;
int MickeyCameraController_SetGroundPlaneActiveArgs = 1;
int GetScrapperPercentArgs = 1;
#endif

#ifdef RANGE_Arguments_PotentiallyUnhideGuardian
int PotentiallyUnhideGuardianArgs = 1;
int MickeyScoreManager_GetPlaythroughArgs = 0;
int MickeyScoreManager_SetPlaythroughArgs = 1;
int MickeyScoreManager_AddScrapperPointsArgs = 2;
int MickeyScoreManager_AddHeroPointsArgs = 2;
int StartTrackingLevelScoreArgs = 1;
int EndTrackingLevelScoreArgs = 1;
int DisplayLevelScoreArgs = 2;
int MickeyScoreManager_StartTrackingCurrentLevelForScoringArgs = 1;
int MickeyScoreManager_EndTrackingCurrentLevelForScoringArgs = 1;
int MickeyScoreManager_StartTrackingCurrentLevelForScoringSDArgs = 2;
int MickeyScoreManager_EndTrackingCurrentLevelForScoringSDArgs = 2;
#endif

#ifdef RANGE_Arguments_SceneApp_IScriptSetPlayerSpawnTransform
int SceneApp_IScriptSetPlayerSpawnTransformArgs = 1;
int SceneApp_IScriptSetPlayerSpawnTransformEntityArgs = 1;
int SceneApp_IScriptUpdatePinsArgs = 0;
int SceneApp_IScriptCleanLoadLevelArgs = 1;
int SceneApp_IScriptTransitionToLevelArgs = 1;
int SceneApp_IScriptStreamZonesArgs = 1;
int SceneApp_IScriptStreamInteriorArgs = 1;
int SceneApp_IScriptRestartLevelArgs = 0;
int SceneApp_IScriptSaveCheckpointMinimumArgs = 1;
int SceneApp_IScriptStoreEndgameDataArgs = 0;
#endif

#ifdef RANGE_Arguments_SceneApp_IScriptIsLoadingSaveGame
int SceneApp_IScriptIsLoadingSaveGameArgs = 0;
int SceneApp_IScriptWaitForLevelLoadArgs = 0;
int SceneApp_IScriptCreateMetricArgs = 1;
int SceneApp_IScriptDeactivateSceneArgs = 1;
#endif

#ifdef RANGE_Arguments_PrintLuaStack
int PrintLuaStackArgs = 1;
int SetNIFLoadedArgs = 2;
int LoadNIFImplArgs = 1;
int UnloadNIFImplArgs = 1;
int SceneApp_IScriptSetDrawSilhouettesArgs = 1;
int MuteSoundArgs = 0;
int UnmuteSoundArgs = 0;
int RaiseCrushedByAnvilEventArgs = 2;
#endif

#ifdef RANGE_Arguments_SetRobotArmAttackTypeAngleInfo
int SetRobotArmAttackTypeAngleInfoArgs = 3;
int SetRobotArmAttackTypeDelayInfoArgs = 3;
int SetRobotArmAttackTypeCooldownInfoArgs = 3;
int RequestRobotArmSmashArgs = 4;
int RequestRobotArmElectrocuteArgs = 3;
int RequestRobotArmChangeIdleArgs = 2;
int SetRobotArmSpotlightEntityArgs = 2;
int SetRobotArmSpotlightStatusArgs = 2;
#endif

#ifdef RANGE_Arguments_Script_SetBoneScale
int Script_SetBoneScaleArgs = 3;
int Script_SetBoneScaleAllArgs = 2;
int RaiseDeathEventScriptArgs = 2;
int GuardianController_SetTargetMinimumArgs = 2;
#endif

#ifdef RANGE_Arguments_MickeyPlayerController_ActivatePaintBrush
int ActivatePaintBrushArgs = 1;
int GetAutoTarget_PlayerArgs = 0;
int DisableAbility_PlayerArgs = 2;
int EnableAbility_PlayerArgs = 3;
int DisableAbilities_PlayerArgs = 1;
int EnableAbilities_PlayerArgs = 1;
int PlayerHasPaintThinnerAbilitiesArgs = 1;
int PlayerHasPaintThinnerAbilitiesSDArgs = 2;
int PlayerHasSketchAbilitiesArgs = 1;
int PlayerHasSketchAbilitiesSDArgs = 2;
int GetSketchCountArgs = 2;
int SetStayInCombatIdleArgs = 2;
#endif

#ifdef RANGE_Arguments_ScriptReturnToLastSolidGround
int returnCount = 1;
int stompCount = 2;
int ledgeCount = 2;
int wallCount = 2;
#endif

#ifdef RANGE_Arguments_DropDownCounter_QueueDropdownCounter
int DropDownCounter_QueueDropdownCounterArgs = 2;
int DropDownCounter_ShowDropdownCounterArgs = 2;
#endif

#ifdef RANGE_Arguments_PlayerHasCollectible
int PlayerHasCollectibleArgs = 1;
int IncrementCollectibleArgs = 1;
int GivePlayerAllCollectiblesArgs = 1;
int SetUnlockedExtraMinimumArgs = 1;
int PlayerHasUnlockedExtraArgs = 1;
int Script_UnlockAllExtrasArgs = 1;
#endif

#ifdef RANGE_Arguments_AISystemBrain_SetTetherLoc
int AISystemBrain_SetTetherLocArgs = 2;
int AI_SetDisabledArgs = 2;
#endif

#ifdef RANGE_Arguments_AI_EnterCutscene
int AI_EnterCutsceneMinimumArgs = 1;
int AI_ExitCutsceneArgs = 1;
int AI_FaceEntityArgs = 2;
int AI_SetLookAtTargetArgs = 2;
#endif

#ifdef RANGE_Arguments_Call_StartSequence
int Call_StartSequenceMinimumArgs = 2;
int GameState_LoadMainMenuArgs = 2;
int GameState_IPlayMovieMinimumArgs = 2;
int GameState_UseTurretMinimumArgs = 1;
int GameState_UnuseTurretMinimumArgs = 1;
int InLevelSummaryScreenArgs = 0;
int GameState_ShowWatchParticleArgs = 2;
int GameState_SetPauseObjectivesArgs = 2;
int GameState_SetHudFor2DArgs = 2;
int GameState_SetMapInfoArgs = 3;
int SetTicketsVisibleArgs = 1;
int ScriptInitGlobalArgs = 2;
int ScriptSetGlobalMinimumArgs = 2;
int ScriptGetGlobalArgs = 1;
#endif

#ifdef RANGE_Arguments_ScriptTimerAddTime
int ScriptTimerAddTimeArgs = 1;
int ScriptTimerSetTimeArgs = 1;
int ScriptTimerGetTimeArgs = 0;
int ScriptTimerGetStateArgs = 0;
int ScriptTimerStartMinimumArgs = 1;
int ScriptTimerPauseArgs = 0;
int ScriptTimerUnpauseArgs = 0;
int ScriptTimerStopArgs = 0;
#endif

#ifdef RANGE_Arguments_ScriptAddNewObjective
int ScriptAddNewObjectiveArgs = 3;
int ScriptIncrementObjectiveArgs = 3;
int ScriptObjectiveCompleteArgs = 2;
int ScriptClearObjectiveArgs = 2;
#endif

#ifdef RANGE_Arguments_Script_ResetSaveGameSlot
int Script_ResetSaveGameSlotArgs = 0;
int AdjustJigsawAmmoSpawnPositionArgs = 2;
int ZeroCharacterVelocityArgs = 1;
int SetPhysicsVelocityArgs = 4;
int SetConstraintEntitiesMinimumArgs = 2;
int LaunchEntityMinimumArgs = 4;
int ApplyImpulseMinimumArgs = 4;
int ApplyAngularImpulseArgs = 4;
int ApplyForceMinimumArgs = 4;
int ApplyTorqueArgs = 4;
int ReverseArgs = 1;
int SetReversedArgs = 2;
int EnableArgs = 1;
int DisableArgs = 1;
int EnableMotionArgs = 1;
int DisableMotionArgs = 1;
int HideArgs = 1;
int UnhideArgs = 1;
int IsHiddenArgs = 1;
int SetVulnerabilityArgs = 3;
int TriggerArgs = 2;
int SetSpeedArgs = 2;
int SetSplineFollowerInitialSpeedArgs = 2;
int SetRotatorMaxSpeedArgs = 2;
int SetShooterSpeedArgs = 2;
int SetTargetArgs = 2;
int SetSpawnDelayArgs = 2;
int SetDeliveryMethodArgs = 2;
int StartRotateToPositionArgs = 2;
int StopRotateToPositionArgs = 2;
int InstantRotateToPositionArgs = 2;
int StartCameraControlArgs = 1;
int StopCameraControlArgs = 1;
int SetPercentGameSpeedArgs = 1;
int GetElementCountArgs = 2;
int SetElementCountArgs = 3;
int GetConstraintEntityArgs = 2;
int Script_GetDistanceBetweenEntitiesArgs = 2;
int SetAppCulledArgs = 1;
int ClearAppCulledArgs = 1;
#endif

#ifdef RANGE_Arguments_CallF_GetActivator
int CallF_GetActivatorArgs = 0;
int CallF_GetPreviousArgs = 0;
int CallF_GetDeltaTimeArgs = 0;
int CallF_GetElapsedTimeArgs = 0;
int Call_PauseGameArgs = 1;
int Call_GetEventInstigatorArgs = 1;
int Call_GetEventActivatorArgs = 1;
int Call_GetEntityArgs = 1;
int Call_GetNameArgs = 1;
int Call_CreateEntityMinimumArgs = 3;
int Call_DestroyEntityArgs = 1;
int CallF_GetPlayerArgs = 0;
int CallF_IsCharacterArgs = 1;
int Script_IsPlayerCharacterArgs = 1;
int Script_IsCharacterAliveArgs = 1;
int Script_IsValidHandleArgs = 1;
int Call_GetCameraArgs = 1;
int Call_ExistsArgs = 1;
int Call_GetPropertyScalarArgs = 2;
int Call_GetConfigVariableStringArgs = 1;
int Call_GetConfigVariableBoolArgs = 1;
int Call_GetConfigVariableFloatArgs = 1;
int Call_SetConfigVariableStringArgs = 3;
int Call_GetObjectTypeArgs = 1;
int BaseEvent_TypeArgs = 1;
int Call_TeleportToEntityMinimumArgs = 2;
int Call_SetTransformationArgs = 3;
int Call_GetPositionArgs = 1;
int Call_GetTicketCountArgs = 0;
int Call_ResetTicketCountArgs = 0;
int Call_GetVelocityArgs = 1;
int Call_GetFacingArgs = 1;
int Call_GetUpArgs = 1;
int Call_GetLeftArgs = 1;
int Call_SetFacingArgs = 2;
int Call_GetVisualScaleArgs = 1;
int Call_SetVisualScaleArgs = 2;
int Call_GetHeadingArgs = 1;
int Call_SetHeadingArgs = 2;
int Call_GetHeadingToTargetArgs = 2;
int Call_GetHeadingToPositionArgs = 2;
int GetWasQuitGameArgs = 0;
int SetEndingGameArgs = 1;
int GetWasEndGameArgs = 0;
int BuildConfigArgs = 0;
int FireUser1Args = 1;
int FireUser2Args = 1;
int FireUser3Args = 1;
int FireUser4Args = 1;
int AI_NotifyKamikazeJumpArgs = 2;
int AdvanceBossStageArgs = 1;
int ScriptManager_OpenfileArgs = 1;
#endif

#ifdef RANGE_Arguments_ForcePainted
int ForcePaintedMinimumArgs = 1;
int ForceSketchedMinimumArgs = 1;
int ForcePaintedPopMinimumArgs = 1;
int ForceSketchedPopMinimumArgs = 1;
int PaintExplodeArgs = 2;
int ThinnerExplodeMinimumArgs = 4;
int CSGOnPhantomArgs = 2;
int CSGOperationArgs = 5;
#endif

#ifdef RANGE_Arguments_Script_StartSequence
int Script_StartSequenceArgs = 2;
int Script_ForceSequenceArgs = 2;
int Script_StopConversationArgs = 1;
int Script_BlockingConvoEventArgs = 2;
#endif

#ifdef RANGE_Arguments_StimulusEvent_Instigator
int StimulusEvent_InstigatorArgs = 1;
int StimulusEvent_SourceArgs = 1;
int StimulusEvent_EffectiveAmountArgs = 2;
int StimulusEvent_DirectionArgs = 1;
int StimulusEvent_DirectHitArgs = 1;
int StimulusEvent_HasStimulusTypeArgs = 2;
int StimulusEvent_SourceStimulusAliasArgs = 1;
int StimulusEvent_CenterArgs = 1;
int StimulusSphereArgs = 5;
int StimulusSphereWithAliasArgs = 6;
int StimulusEntityArgs = 5;
int StimulusEntityWithAliasArgs = 6;
int StimulusEntityWithAliasCalculateDirectionInRadiusArgs = 6;
int StimulusEntityWithAliasInEntityDirectionInRadiusArgs = 7;
#endif

#ifdef RANGE_Arguments_AI_ClearTarget
int AI_ClearTargetArgs = 1;
int AI_SetPermanentTargetArgs = 2;
int AI_SetSeeThroughDynamicArgs = 2;
int Script_QueueBrainEventMinimumArgs = 2;
int Script_ForceKamikazeArgs = 1;
int Script_GoToPointMinimumArgs = 2;
int Script_GoToEntityMinimumArgs = 2;
int Script_FacePointArgs = 2;
int Script_SendReachedPositionEventArgs = 1;
int Script_IsInCutsceneArgs = 1;
int Bark_CharacterFoundArgs = 2;
int Bark_CharacterHitArgs = 2;
int BrainEvent_InstigatorArgs = 1;
int BrainEvent_MessageArgs = 1;
int BrainEvent_VectorArgs = 1;
int BrainEvent_EntityArgs = 1;
int TargetSetEvent_NewTargetArgs = 1;
int TargetSetEvent_OldTargetArgs = 1;
int AIBehaviorExitEvent_BehaviorNameArgs = 1;
int AIBB_GetTargetArgs = 1;
int AIBB_SetTargetArgs = 2;
int AIBB_GetReevaluateRequiredArgs = 1;
int AIBB_SetReevaluateRequiredArgs = 2;
int AIBB_GetRecentlyAttackedArgs = 1;
int AIBB_SetRecentlyAttackedArgs = 2;
int AIBB_GetTargetHintArgs = 1;
int AIBB_SetTargetHintArgs = 2;
int AIBB_GetRepellentArgs = 1;
int AIBB_SetRepellentArgs = 2;
int AIBB_GetAttractionArgs = 1;
int AIBB_SetAttractionArgs = 2;
int AIBB_GetStunArgs = 1;
int AIBB_SetStunArgs = 2;
int AIBB_GetCanSeePlayerArgs = 1;
int AIBB_SetCanSeePlayerArgs = 2;
int AIBB_GetMostValuedTargetArgs = 1;
int AIBB_SetMostValuedTargetArgs = 2;
int AIBB_GetCanReachMostValuedTargetArgs = 1;
int AIBB_SetCanReachMostValuedTargetArgs = 2;
int AIBB_GetLastAttackedTimeArgs = 1;
int AIBB_SetLastAttackedTimeArgs = 2;
int AIBB_GetKamikazeChaseStartedArgs = 1;
int AIBB_SetKamikazeChaseStartedArgs = 2;
int AIBB_GetHasChaseStartedArgs = 1;
int AIBB_SetHasChaseStartedArgs = 2;
int AIBB_GetHasScaredPlayerArgs = 1;
int AIBB_SetHasScaredPlayerArgs = 2;
int AI_GetBehaviorAttribute_FloatArgs = 3;
int AI_GetBehaviorAttribute_StringArgs = 3;
int AI_GetBehaviorAttribute_IntArgs = 3;
#endif

#ifdef RANGE_Arguments_Script_AIHintIsType
int Script_AIHintIsTypeArgs = 2;
int Script_AIHintGetClosestArgs = 2;
int Script_AIHintGetEntityOfInterestArgs = 1;
int Script_AIHintUsedArgs = 2;
int Script_AddPaintAmmoArgs = 2;
int Script_AddThinnerAmmoArgs = 2;
#endif

#ifdef RANGE_Arguments_Script_AnimEvent
int Script_AnimEventArgs = 2;
int Script_AnimVarFloatArgs = 3;
int Script_AnimVarIntArgs = 3;
int Script_AnimVarIntGetArgs = 2;
int Script_AnimGetEventStringArgs = 1;
int Script_SetNPCMoodArgs = 2;
int Script_SetNPCStateArgs = 2;
int AnimEvent_TypeArgs = 1;
#endif

#ifdef RANGE_Arguments_Script_AnimGBSequence
int Script_AnimGBSequenceMinimumArgs = 2;
int Script_AnimGBResetArgs = 1;
int Script_GetIdleArgs = 1;
int Script_SetIdleArgs = 2;
int AnimGBSequenceEnded_SequenceNameArgs = 1;
int Script_AnimGBSequenceGetSequenceDurationArgs = 2;
int Script_GetActiveWeaponArgs = 1;
int Script_GetEmptyWeaponArgs = 1;
int Script_SetActiveWeaponArgs = 2;
int Script_SetActiveWeaponByNameArgs = 2;
int Script_ChooseBestWeaponArgs = 3;
int AttractRepelComponent_FindNearestAttractionArgs = 1;
#endif

#ifdef RANGE_Arguments_MultiPosSoundStop
int MultiPosSoundStopArgs = 1;
int AIController_SetDisabledArgs = 2;
int BasicAIControllerComponent_AI_SetLookAtRadiusArgs = 2;
int ClearNextPatrolNodeArgs = 1;
int SetNextPatrolNodeArgs = 2;
int ResumePatrolArgs = 1;
#endif

#ifdef RANGE_Arguments_LandEvent_HighVelocity
int LandEvent_HighVelocityArgs = 1;
int Script_FallFromAirArgs = 1;
int Script_DriveMotionWithPhysicsArgs = 1;
int Script_KillAIAndRescuePlayerArgs = 1;
int Script_AllowJumpBoostArgs = 2;
int Script_AllowMoveBackwardsArgs = 2;
int Script_EndHindranceArgs = 1;
int Script_EnableMovementInputArgs = 1;
int Script_DisableMovementInputArgs = 1;
int Script_SetOverrideTurnRateArgs = 2;
int Script_ResetOverrideTurnRateArgs = 1;
int CC_GetChildEntityByNameArgs = 2;
int CC_GetChildEntityByIndexArgs = 2;
int EnableComponentArgs = 2;
int DisableComponentArgs = 2;
int Script_GetIsQuestGiverArgs = 1;
int Script_SetIsQuestGiverArgs = 2;
int Script_DisableAutoQuestGiverArgs = 2;
#endif

#ifdef RANGE_Arguments_Script_StartEmitterByNameFireForget
int Script_StartEmitterByNameFireForgetMinimumArgs = 2;
int Script_StopEmitterByNameArgs = 2;
#endif

#ifdef RANGE_Arguments_AudioPostEventOn
int AudioPostEventOnArgs = 2;
int AudioPostEventOnWiiRemoteArgs = 2;
int AudioStopPlayingArgs = 1;
int AudioStopPlayingOnArgs = 1;
int AudioStopPlayingAllArgs = 1;
int AudioSetParameterArgs = 3;
int AudioSetSwitchArgs = 3;
int AudioSetStateArgs = 3;
#endif

#ifdef RANGE_Arguments_Script_SetHealth
int Script_SetHealthArgs = 2;
int Script_GetHealthArgs = 1;
int Script_GetLivesArgs = 1;
int Script_SetLivesArgs = 2;
int Script_AddLifeArgs = 1;
int Script_SubtractLifeArgs = 1;
int DamageEvent_InstigatorArgs = 1;
int DamageEvent_SourceArgs = 1;
int DamageEvent_EffectiveAmountArgs = 2;
int DamageEvent_HasStimulusTypeArgs = 2;
int DamageEvent_SourceStimulusAliasArgs = 1;
int DeathEvent_DeathTypeArgs = 1;
#endif

#ifdef RANGE_Arguments_Script_AddItem
int Script_AddItemArgs = 3;
int Script_RemoveItemArgs = 3;
int Script_SetItemCountArgs = 3;
int Script_HasItemArgs = 3;
int Script_SetPaintMaxArgs = 3;
int Script_SetThinnerMaxArgs = 3;
int Script_GetMaxTicketsArgs = 1;
int Script_GetRelativePrefabEntityArgs = 2;
#endif

#ifdef RANGE_Arguments_Call_SetParentEntity
int Call_SetParentEntityArgs = 2;
int Call_SetParentArgs = 2;
#endif

#ifdef RANGE_Arguments_Script_SetBoolValue
int Script_SetBoolValueArgs = 2;
int Script_SetBoolValueThenTestArgs = 2;
int Script_ToggleBoolArgs = 1;
int Script_ToggleBoolThenTestArgs = 1;
int Script_BoolThenTestArgs = 1;
int Script_BranchListenerThenTestArgs = 1;
int Script_TestCaseValueArgs = 2;
int Script_PickCaseRandomArgs = 1;
int Script_PickCaseRandomShuffleArgs = 1;
int Script_SetCompareValueArgs = 2;
int Script_SetCompareValueThenCompareArgs = 2;
int Script_SetInitialValueArgs = 2;
int Script_CompareArgs = 1;
int Script_CounterAddArgs = 2;
int Script_CounterSubtractArgs = 2;
int Script_CounterMultiplyArgs = 2;
int Script_CounterDivideArgs = 2;
int Script_CounterSetValueArgs = 2;
int Script_CounterSetValueNoFireArgs = 2;
int Script_CounterSetMinValueArgs = 2;
int Script_CounterSetMaxValueArgs = 2;
int Script_RelayEnableArgs = 1;
int Script_RelayDisableArgs = 1;
int Script_RelayToggleArgs = 1;
int Script_RelayTriggerArgs = 1;
int Script_TimerEnableArgs = 1;
int Script_TimerDisableArgs = 1;
int Script_TimerToggleArgs = 1;
int Script_TimerForceFireArgs = 1;
int Script_TimerResetArgs = 1;
int Script_TimerSetIntervalArgs = 2;
int Script_TimerSetMinRandomIntervalArgs = 2;
#endif

#ifdef RANGE_Arguments_ScriptPaintThinnerCounterReset
int ScriptPaintThinnerCounterResetArgs = 1;
int ScriptGetPaintedPercentageArgs = 1;
int ScriptGetThinnedPercentageArgs = 1;
int ScriptGetStatusArgs = 1;
#endif

#ifdef RANGE_Arguments_Script_StopEmitters
int Script_StopEmittersArgs = 1;
int Script_SetEmitterSpawnRateArgs = 3;
int ScriptActivateForcesArgs = 1;
int ScriptDeactivateForcesArgs = 1;
int ScriptAddAffectedEntityArgs = 2;
int ScriptRemoveAffectedEntityArgs = 2;
int Jigsaw_GetPercentagePaintedArgs = 1;
int JigsawStateChangedEvent_PositionArgs = 1;
#endif

#ifdef RANGE_Arguments_CharacterRigidBody_SetWantsCollisionEventsSet
int CharacterRigidBody_SetWantsCollisionEventsSetArgs = 2;
int CharacterRigidBody_SetEntitiesToNotCollideArgs = 2;
#endif

#ifdef RANGE_Arguments_RigidBody_RemovePhysicsFromWorld
int RigidBody_RemovePhysicsFromWorldArgs = 1;
int RigidBody_AddPhysicsToWorldArgs = 1;
#endif

#ifdef RANGE_Arguments_SetR3MTColorReg
int SetR3MTColorRegArgs = 3;
int SetR3MTConstRegArgs = 3;
int SetR3MTColorRegOnSubGraphArgs = 4;
int SetR3MTConstRegOnSubGraphArgs = 4;
int SetR3MTOverrideTransparentArgs = 1;
int SetR3MTConstRegAlphaArgs = 3;
int SetR3MTLockAnimationArgs = 2;
int SetR3MTUnlockAnimationArgs = 1;
int Script_BeginFogChangesArgs = 0;
int Script_SetFogEnableArgs = 1;
int Script_SetFogColorArgs = 1;
int Script_SetFogStartArgs = 1;
int Script_SetFogEndArgs = 1;
int Script_SetFogTypeArgs = 1;
int Script_EndFogChangesArgs = 1;
int Script_ActivateFogArgs = 1;
#endif

#ifdef RANGE_Arguments_Shooter_PrepareProjectiles
int Shooter_PrepareProjectilesArgs = 1;
int Shooter_LaunchProjectilesArgs = 1;
int Shooter_RemoveProjectilesArgs = 1;
int Shooter_SetTargetPointArgs = 2;
int Shooter_ClearTargetPointArgs = 1;
int SplineFollower_TeleportToKnotArgs = 2;
int SplineFollower_TeleportToPositionArgs = 4;
int SplineFollower_SetDisabledArgs = 2;
int SplineFollower_HasSplinePathArgs = 1;
int SplineFollower_ClearDeadEndFlagArgs = 1;
int SplineFollower_StopAtPositionArgs = 4;
int SplineFollower_ClearStopPositionArgs = 1;
int SKC_GetNextSplineKnotArgs = 1;
int SKC_SetBranchProbabilityArgs = 2;
#endif

#ifdef RANGE_Arguments_TeamComponent_IsOpponent
int TeamComponent_IsOpponentArgs = 2;
int TeamComponent_GetCurrentTeamArgs = 1;
int TeamComponent_SetCurrentTeamMinimumArgs = 2;
int TemplateSpawner_ForceSpawnArgs = 2;
#endif

#ifdef RANGE_Arguments_Script_StopFiringWeapon
int Script_StopFiringWeaponArgs = 1;
int Script_GetTurnAroundTimeArgs = 1;
int Script_GetShotsLeftArgs = 1;
int Script_AddShotsToWeaponArgs = 2;
int Script_GetMinRangeArgs = 1;
int Script_GetMaxRangeArgs = 1;
int Script_GetMinAngleArgs = 1;
int Script_GetMaxAngleArgs = 1;
#endif
}
