// The Wii script names identify the callbacks. Each group keeps the
// original registration order.
#include "ScriptRegistry.h"
#if defined(Scripts_AnimEvent_Type)
#include "../Animation/AnimationTable.h"
#endif

extern "C" {
void PushInteger(Registry*, int);
void SetGlobal(Registry*, const char*, int);

inline void RegisterConstant(const char* name, int value) {
    PushInteger(GetRegistry(), value);
    SetGlobal(GetRegistry(), name, 0);
}


#ifdef Scripts_SetCombatIntensityBias
int Script_SetCombatIntensityBias(ScriptState*);
int Script_GetCombatIntensityBias(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetCombatIntensityBias", Script_SetCombatIntensityBias);
    RegisterFunction(GetRegistry(), "GetCombatIntensityBias", Script_GetCombatIntensityBias);
}
#endif

#ifdef Scripts_HideHud
int Script_HideHud(ScriptState*);
int Script_ShowHud(ScriptState*);
int Script_StartFadeOut(ScriptState*);
int Script_StartFadeIn(ScriptState*);
int Script_StartFadeInNoHUD(ScriptState*);
int Script_ShowReticleOnly(ScriptState*);
int Script_HideReticleOnly(ScriptState*);
int Script_SetScriptedReticleLocation(ScriptState*);
int Script_MoveScriptedReticleLocation(ScriptState*);
int Script_SetReticleScriptDriven(ScriptState*);
int Script_SetScriptedReticleType(ScriptState*);
int Script_ToggleDebugText(ScriptState*);
int Script_ToggleHudVisibility(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "HideHud", Script_HideHud);
    RegisterFunction(GetRegistry(), "ShowHud", Script_ShowHud);
    RegisterFunction(GetRegistry(), "StartFadeOut", Script_StartFadeOut);
    RegisterFunction(GetRegistry(), "StartFadeIn", Script_StartFadeIn);
    RegisterFunction(GetRegistry(), "StartFadeInNoHUD", Script_StartFadeInNoHUD);
    RegisterFunction(GetRegistry(), "ShowReticleOnly", Script_ShowReticleOnly);
    RegisterFunction(GetRegistry(), "HideReticleOnly", Script_HideReticleOnly);
    RegisterFunction(GetRegistry(), "SetScriptedReticleLocation", Script_SetScriptedReticleLocation);
    RegisterFunction(GetRegistry(), "MoveScriptedReticleLocation", Script_MoveScriptedReticleLocation);
    RegisterFunction(GetRegistry(), "SetReticleScriptDriven", Script_SetReticleScriptDriven);
    RegisterFunction(GetRegistry(), "SetScriptedReticleType", Script_SetScriptedReticleType);
    RegisterFunction(GetRegistry(), "ToggleDebugText", Script_ToggleDebugText);
    RegisterFunction(GetRegistry(), "ToggleHudVisibility", Script_ToggleHudVisibility);
}
#endif

#ifdef Scripts_ToggleLetterbox
int Script_ToggleLetterbox(ScriptState*);
int Script_GetLetterbox(ScriptState*);
int Script_SetLetterbox(ScriptState*);
int Script_ZoomToLevel(ScriptState*);
int Script_SetCameraHint(ScriptState*);
int Script_SetCameraHintDist(ScriptState*);
int Script_SetCameraHintYaw(ScriptState*);
int Script_SetCameraHintPitch(ScriptState*);
int Script_SetCameraHintOffset(ScriptState*);
int Script_SetCameraHintSide(ScriptState*);
int Script_ClearCameraHintAll(ScriptState*);
int Script_ClearCameraHintDist(ScriptState*);
int Script_ClearCameraHintYaw(ScriptState*);
int Script_ClearCameraHintPitch(ScriptState*);
int Script_ClearCameraHintOffset(ScriptState*);
int Script_ClearCameraHintSide(ScriptState*);
int Script_ToggleCameraOcclusion(ScriptState*);
int Script_SetSecondaryCameraTarget(ScriptState*);
int Script_SetSecondaryCameraTargetReverse(ScriptState*);
int Script_StartCameraPivotSnap(ScriptState*);
int Script_ReleaseSecondaryCameraTarget(ScriptState*);
int Script_StartCameraSplinePass(ScriptState*);
int Script_GrabCamera(ScriptState*);
int Script_GrabCameraNif(ScriptState*);
int Script_ShakeCamera(ScriptState*);
int Script_ReleaseCamera(ScriptState*);
int Script_RestrictCutSceneInput(ScriptState*);
int Script_UnrestrictCutSceneInput(ScriptState*);
int Script_ClearCutSceneStack(ScriptState*);
int Script_SetCutSceneCameraRatio(ScriptState*);
int Script_SetCameraAttributes(ScriptState*);
int Script_ClearAllCameraAttributes(ScriptState*);
int Script_ClearAllCameraAttributesTimed(ScriptState*);
int Script_ClearAllCameraAttributesSD(ScriptState*);
int Script_ClearAllCameraAttributesTimedSD(ScriptState*);
int Script_StartCameraSideScrollPass(ScriptState*);
int Script_StartCameraSideScrollPassSD(ScriptState*);
int Script_CameraReset(ScriptState*);
int Script_CameraResetSD(ScriptState*);
int Script_SetDefaultCameraValues(ScriptState*);
int Script_SetCombatCameraValues(ScriptState*);
int Script_SetTravelCameraValues(ScriptState*);
int Script_ResetDefaultCameraValues(ScriptState*);
int Script_ResetCombatCameraValues(ScriptState*);
int Script_ResetTravelCameraValues(ScriptState*);
int Script_SetFirstPersonCameraEnabled(ScriptState*);
int Script_SaveCurrentCameraOverride(ScriptState*);
int Script_LoadSavedCameraOverride(ScriptState*);
int Script_GetCurrentCameraOverride(ScriptState*);
int Script_GetCameraPosition(ScriptState*);
int Script_FreezeCamera(ScriptState*);
int Script_SetGroundPlaneActive(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ToggleLetterbox", Script_ToggleLetterbox);
    RegisterFunction(GetRegistry(), "GetLetterbox", Script_GetLetterbox);
    RegisterFunction(GetRegistry(), "SetLetterbox", Script_SetLetterbox);
    RegisterFunction(GetRegistry(), "ZoomToLevel", Script_ZoomToLevel);
    RegisterFunction(GetRegistry(), "SetCameraHint", Script_SetCameraHint);
    RegisterFunction(GetRegistry(), "SetCameraHintDist", Script_SetCameraHintDist);
    RegisterFunction(GetRegistry(), "SetCameraHintYaw", Script_SetCameraHintYaw);
    RegisterFunction(GetRegistry(), "SetCameraHintPitch", Script_SetCameraHintPitch);
    RegisterFunction(GetRegistry(), "SetCameraHintOffset", Script_SetCameraHintOffset);
    RegisterFunction(GetRegistry(), "SetCameraHintSide", Script_SetCameraHintSide);
    RegisterFunction(GetRegistry(), "ClearCameraHintAll", Script_ClearCameraHintAll);
    RegisterFunction(GetRegistry(), "ClearCameraHintDist", Script_ClearCameraHintDist);
    RegisterFunction(GetRegistry(), "ClearCameraHintYaw", Script_ClearCameraHintYaw);
    RegisterFunction(GetRegistry(), "ClearCameraHintPitch", Script_ClearCameraHintPitch);
    RegisterFunction(GetRegistry(), "ClearCameraHintOffset", Script_ClearCameraHintOffset);
    RegisterFunction(GetRegistry(), "ClearCameraHintSide", Script_ClearCameraHintSide);
    RegisterFunction(GetRegistry(), "ToggleCameraOcclusion", Script_ToggleCameraOcclusion);
    RegisterFunction(GetRegistry(), "SetSecondaryCameraTarget", Script_SetSecondaryCameraTarget);
    RegisterFunction(GetRegistry(), "SetSecondaryCameraTargetReverse", Script_SetSecondaryCameraTargetReverse);
    RegisterFunction(GetRegistry(), "StartCameraPivotSnap", Script_StartCameraPivotSnap);
    RegisterFunction(GetRegistry(), "ReleaseSecondaryCameraTarget", Script_ReleaseSecondaryCameraTarget);
    RegisterFunction(GetRegistry(), "StartCameraSplinePass", Script_StartCameraSplinePass);
    RegisterFunction(GetRegistry(), "GrabCamera", Script_GrabCamera);
    RegisterFunction(GetRegistry(), "GrabCameraNif", Script_GrabCameraNif);
    RegisterFunction(GetRegistry(), "ShakeCamera", Script_ShakeCamera);
    RegisterFunction(GetRegistry(), "ReleaseCamera", Script_ReleaseCamera);
    RegisterFunction(GetRegistry(), "RestrictCutSceneInput", Script_RestrictCutSceneInput);
    RegisterFunction(GetRegistry(), "UnrestrictCutSceneInput", Script_UnrestrictCutSceneInput);
    RegisterFunction(GetRegistry(), "ClearCutSceneStack", Script_ClearCutSceneStack);
    RegisterFunction(GetRegistry(), "SetCutSceneCameraRatio", Script_SetCutSceneCameraRatio);
    RegisterFunction(GetRegistry(), "SetCameraAttributes", Script_SetCameraAttributes);
    RegisterFunction(GetRegistry(), "ClearAllCameraAttributes", Script_ClearAllCameraAttributes);
    RegisterFunction(GetRegistry(), "ClearAllCameraAttributesTimed", Script_ClearAllCameraAttributesTimed);
    RegisterFunction(GetRegistry(), "ClearAllCameraAttributesSD", Script_ClearAllCameraAttributesSD);
    RegisterFunction(GetRegistry(), "ClearAllCameraAttributesTimedSD", Script_ClearAllCameraAttributesTimedSD);
    RegisterFunction(GetRegistry(), "StartCameraSideScrollPass", Script_StartCameraSideScrollPass);
    RegisterFunction(GetRegistry(), "StartCameraSideScrollPassSD", Script_StartCameraSideScrollPassSD);
    RegisterFunction(GetRegistry(), "CameraReset", Script_CameraReset);
    RegisterFunction(GetRegistry(), "CameraResetSD", Script_CameraResetSD);
    RegisterFunction(GetRegistry(), "SetDefaultCameraValues", Script_SetDefaultCameraValues);
    RegisterFunction(GetRegistry(), "SetCombatCameraValues", Script_SetCombatCameraValues);
    RegisterFunction(GetRegistry(), "SetTravelCameraValues", Script_SetTravelCameraValues);
    RegisterFunction(GetRegistry(), "ResetDefaultCameraValues", Script_ResetDefaultCameraValues);
    RegisterFunction(GetRegistry(), "ResetCombatCameraValues", Script_ResetCombatCameraValues);
    RegisterFunction(GetRegistry(), "ResetTravelCameraValues", Script_ResetTravelCameraValues);
    RegisterFunction(GetRegistry(), "SetFirstPersonCameraEnabled", Script_SetFirstPersonCameraEnabled);
    RegisterFunction(GetRegistry(), "SaveCurrentCameraOverride", Script_SaveCurrentCameraOverride);
    RegisterFunction(GetRegistry(), "LoadSavedCameraOverride", Script_LoadSavedCameraOverride);
    RegisterFunction(GetRegistry(), "GetCurrentCameraOverride", Script_GetCurrentCameraOverride);
    RegisterFunction(GetRegistry(), "GetCameraPosition", Script_GetCameraPosition);
    RegisterFunction(GetRegistry(), "FreezeCamera", Script_FreezeCamera);
    RegisterFunction(GetRegistry(), "SetGroundPlaneActive", Script_SetGroundPlaneActive);
}
#endif

#ifdef Scripts_GetScrapperPercent
int Script_GetScrapperPercent(ScriptState*);
int Script_GetPaladinPercent(ScriptState*);
int Script_GetHeroPercent(ScriptState*);
int Script_EnableGuardianSystem(ScriptState*);
int Script_DisableGuardianSystem(ScriptState*);
int Script_SetGuardianSystemVisible(ScriptState*);
int Script_PotentiallyUnhideGuardian(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetScrapperPercent", Script_GetScrapperPercent);
    RegisterFunction(GetRegistry(), "GetPaladinPercent", Script_GetPaladinPercent);
    RegisterFunction(GetRegistry(), "GetHeroPercent", Script_GetHeroPercent);
    RegisterFunction(GetRegistry(), "EnableGuardianSystem", Script_EnableGuardianSystem);
    RegisterFunction(GetRegistry(), "DisableGuardianSystem", Script_DisableGuardianSystem);
    RegisterFunction(GetRegistry(), "SetGuardianSystemVisible", Script_SetGuardianSystemVisible);
    RegisterFunction(GetRegistry(), "PotentiallyUnhideGuardian", Script_PotentiallyUnhideGuardian);
}
#endif

#ifdef Scripts_SetPlaythrough
int Script_SetPlaythrough(ScriptState*);
int Script_GetPlaythrough(ScriptState*);
int Script_AddScrapperPoints(ScriptState*);
int Script_AddPaladinPoints(ScriptState*);
int Script_AddHeroPoints(ScriptState*);
int Script_StartTrackingLevelScore(ScriptState*);
int Script_EndTrackingLevelScore(ScriptState*);
int Script_DisplayLevelScore(ScriptState*);
int Script_StartTrackingCurrentLevelForScoring(ScriptState*);
int Script_EndTrackingCurrentLevelForScoring(ScriptState*);
int Script_StartTrackingCurrentLevelForScoringSD(ScriptState*);
int Script_EndTrackingCurrentLevelForScoringSD(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetPlaythrough", Script_SetPlaythrough);
    RegisterFunction(GetRegistry(), "GetPlaythrough", Script_GetPlaythrough);
    RegisterFunction(GetRegistry(), "AddScrapperPoints", Script_AddScrapperPoints);
    RegisterFunction(GetRegistry(), "AddPaladinPoints", Script_AddPaladinPoints);
    RegisterFunction(GetRegistry(), "AddHeroPoints", Script_AddHeroPoints);
    RegisterFunction(GetRegistry(), "StartTrackingLevelScore", Script_StartTrackingLevelScore);
    RegisterFunction(GetRegistry(), "EndTrackingLevelScore", Script_EndTrackingLevelScore);
    RegisterFunction(GetRegistry(), "DisplayLevelScore", Script_DisplayLevelScore);
    RegisterFunction(GetRegistry(), "StartTrackingCurrentLevelForScoring", Script_StartTrackingCurrentLevelForScoring);
    RegisterFunction(GetRegistry(), "EndTrackingCurrentLevelForScoring", Script_EndTrackingCurrentLevelForScoring);
    RegisterFunction(GetRegistry(), "StartTrackingCurrentLevelForScoringSD", Script_StartTrackingCurrentLevelForScoringSD);
    RegisterFunction(GetRegistry(), "EndTrackingCurrentLevelForScoringSD", Script_EndTrackingCurrentLevelForScoringSD);
}
#endif

#ifdef Scripts_ActivateWatchSketch
int Script_ActivateWatchSketch(ScriptState*);
int Script_DeactivateWatchSketch(ScriptState*);
int Script_PauseWatchSketch(ScriptState*);
int Script_UnpauseWatchSketch(ScriptState*);
int Script_ActivateTVSketch(ScriptState*);
int Script_DeactivateTVSketch(ScriptState*);
int Script_ActivateAnvilSketch(ScriptState*);
int Script_DeactivateAnvilSketch(ScriptState*);
int Script_RaiseCrushedByAnvilEvent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ActivateWatchSketch", Script_ActivateWatchSketch);
    RegisterFunction(GetRegistry(), "DeactivateWatchSketch", Script_DeactivateWatchSketch);
    RegisterFunction(GetRegistry(), "PauseWatchSketch", Script_PauseWatchSketch);
    RegisterFunction(GetRegistry(), "UnpauseWatchSketch", Script_UnpauseWatchSketch);
    RegisterFunction(GetRegistry(), "ActivateTVSketch", Script_ActivateTVSketch);
    RegisterFunction(GetRegistry(), "DeactivateTVSketch", Script_DeactivateTVSketch);
    RegisterFunction(GetRegistry(), "ActivateAnvilSketch", Script_ActivateAnvilSketch);
    RegisterFunction(GetRegistry(), "DeactivateAnvilSketch", Script_DeactivateAnvilSketch);
    RegisterFunction(GetRegistry(), "RaiseCrushedByAnvilEvent", Script_RaiseCrushedByAnvilEvent);
}
#endif

#ifdef Scripts_SetRobotArmAttackTypeEnabled
int Script_SetRobotArmAttackTypeEnabled(ScriptState*);
int Script_RequestRobotArmSmash(ScriptState*);
int Script_RequestRobotArmElectrocute(ScriptState*);
int Script_SetRobotArmAttackTypeAngleInfo(ScriptState*);
int Script_SetRobotArmAttackTypeDelayInfo(ScriptState*);
int Script_SetRobotArmAttackTypeCooldownInfo(ScriptState*);
int Script_RequestRobotArmChangeIdle(ScriptState*);
int Script_SetRobotArmSpotlightEntity(ScriptState*);
int Script_SetRobotArmSpotlightStatus(ScriptState*);
int Script_SetRobotArmSpotlightDisabled(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetRobotArmAttackTypeEnabled", Script_SetRobotArmAttackTypeEnabled);
    RegisterFunction(GetRegistry(), "RequestRobotArmSmash", Script_RequestRobotArmSmash);
    RegisterFunction(GetRegistry(), "RequestRobotArmElectrocute", Script_RequestRobotArmElectrocute);
    RegisterFunction(GetRegistry(), "SetRobotArmAttackTypeAngleInfo", Script_SetRobotArmAttackTypeAngleInfo);
    RegisterFunction(GetRegistry(), "SetRobotArmAttackTypeDelayInfo", Script_SetRobotArmAttackTypeDelayInfo);
    RegisterFunction(GetRegistry(), "SetRobotArmAttackTypeCooldownInfo", Script_SetRobotArmAttackTypeCooldownInfo);
    RegisterFunction(GetRegistry(), "RequestRobotArmChangeIdle", Script_RequestRobotArmChangeIdle);
    RegisterFunction(GetRegistry(), "SetRobotArmSpotlightEntity", Script_SetRobotArmSpotlightEntity);
    RegisterFunction(GetRegistry(), "SetRobotArmSpotlightStatus", Script_SetRobotArmSpotlightStatus);
    RegisterFunction(GetRegistry(), "SetRobotArmSpotlightDisabled", Script_SetRobotArmSpotlightDisabled);
}
#endif

#ifdef Scripts_SetBlotTentacleThreeStayHiddenTime
int Script_SetBlotTentacleThreeStayHiddenTime(ScriptState*);
int Script_SetBlotTentacleThreeBlockerInfo(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetBlotTentacleThreeStayHiddenTime", Script_SetBlotTentacleThreeStayHiddenTime);
    RegisterFunction(GetRegistry(), "SetBlotTentacleThreeBlockerInfo", Script_SetBlotTentacleThreeBlockerInfo);
}
#endif

#ifdef Scripts_SetBoneScale
int Script_SetBoneScale(ScriptState*);
int Script_SetBoneScaleAll(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetBoneScale", Script_SetBoneScale);
    RegisterFunction(GetRegistry(), "SetBoneScaleAll", Script_SetBoneScaleAll);
}
#endif

#ifdef Scripts_ActivatePaintBrush
int Script_ActivatePaintBrush(ScriptState*);
int Script_GetAutoTarget_Player(ScriptState*);
int Script_DisableAbility_Player(ScriptState*);
int Script_EnableAbility_Player(ScriptState*);
int Script_DisableAbilities_Player(ScriptState*);
int Script_EnableAbilities_Player(ScriptState*);
int Script_PlayerHasPaintThinnerAbilities(ScriptState*);
int Script_PlayerHasPaintThinnerAbilitiesSD(ScriptState*);
int Script_PlayerHasSketchAbilities(ScriptState*);
int Script_PlayerHasSketchAbilitiesSD(ScriptState*);
int Script_SetStayInCombatIdle(ScriptState*);
int Script_GetSketchCount(ScriptState*);
int Script_PlayerSetDripsVisible(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ActivatePaintBrush", Script_ActivatePaintBrush);
    RegisterFunction(GetRegistry(), "GetAutoTarget_Player", Script_GetAutoTarget_Player);
    RegisterFunction(GetRegistry(), "DisableAbility_Player", Script_DisableAbility_Player);
    RegisterFunction(GetRegistry(), "EnableAbility_Player", Script_EnableAbility_Player);
    RegisterFunction(GetRegistry(), "DisableAbilities_Player", Script_DisableAbilities_Player);
    RegisterFunction(GetRegistry(), "EnableAbilities_Player", Script_EnableAbilities_Player);
    RegisterFunction(GetRegistry(), "PlayerHasPaintThinnerAbilities", Script_PlayerHasPaintThinnerAbilities);
    RegisterFunction(GetRegistry(), "PlayerHasPaintThinnerAbilitiesSD", Script_PlayerHasPaintThinnerAbilitiesSD);
    RegisterFunction(GetRegistry(), "PlayerHasSketchAbilities", Script_PlayerHasSketchAbilities);
    RegisterFunction(GetRegistry(), "PlayerHasSketchAbilitiesSD", Script_PlayerHasSketchAbilitiesSD);
    RegisterFunction(GetRegistry(), "SetStayInCombatIdle", Script_SetStayInCombatIdle);
    RegisterFunction(GetRegistry(), "GetSketchCount", Script_GetSketchCount);
    RegisterFunction(GetRegistry(), "PlayerSetDripsVisible", Script_PlayerSetDripsVisible);
}
#endif

#ifdef Scripts_QueueDropdownCounter
int Script_QueueDropdownCounter(ScriptState*);
int Script_ShowDropdownCounter(ScriptState*);
int Script_HideDropdownCounter(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "QueueDropdownCounter", Script_QueueDropdownCounter);
    RegisterFunction(GetRegistry(), "ShowDropdownCounter", Script_ShowDropdownCounter);
    RegisterFunction(GetRegistry(), "HideDropdownCounter", Script_HideDropdownCounter);
}
#endif

#ifdef Scripts_GiveCollectible
int Script_GiveCollectible(ScriptState*);
int Script_HasCollectible(ScriptState*);
int Script_IncrementCollectibleCount(ScriptState*);
int Script_GivePlayerAllCollectibles(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GiveCollectible", Script_GiveCollectible);
    RegisterFunction(GetRegistry(), "HasCollectible", Script_HasCollectible);
    RegisterFunction(GetRegistry(), "IncrementCollectibleCount", Script_IncrementCollectibleCount);
    RegisterFunction(GetRegistry(), "GivePlayerAllCollectibles", Script_GivePlayerAllCollectibles);
}
#endif

#ifdef Scripts_SetUnlockedExtra
int Script_SetUnlockedExtra(ScriptState*);
int Script_PlayerHasUnlockedExtra(ScriptState*);
int Script_Script_UnlockAllExtras(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetUnlockedExtra", Script_SetUnlockedExtra);
    RegisterFunction(GetRegistry(), "PlayerHasUnlockedExtra", Script_PlayerHasUnlockedExtra);
    RegisterFunction(GetRegistry(), "Script_UnlockAllExtras", Script_Script_UnlockAllExtras);
}
#endif

#ifdef Scripts_FaceEntity
int Script_FaceEntity(ScriptState*);
int Script_EnterCutscene(ScriptState*);
int Script_ExitCutscene(ScriptState*);
int Script_PauseAllAI(ScriptState*);
int Script_UnpauseAllAI(ScriptState*);
int Script_SetLookAtTarget(ScriptState*);
int Script_AI_SetDisabled(ScriptState*);
int Script_AIBSetTetherLoc(ScriptState*);
int Script_AIBGetTetherLoc(ScriptState*);
void RegisterAIScripts();
void RegisterRelatedScripts();

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "FaceEntity", Script_FaceEntity);
    RegisterFunction(GetRegistry(), "EnterCutscene", Script_EnterCutscene);
    RegisterFunction(GetRegistry(), "ExitCutscene", Script_ExitCutscene);
    RegisterFunction(GetRegistry(), "PauseAllAI", Script_PauseAllAI);
    RegisterFunction(GetRegistry(), "UnpauseAllAI", Script_UnpauseAllAI);
    RegisterFunction(GetRegistry(), "SetLookAtTarget", Script_SetLookAtTarget);
    RegisterFunction(GetRegistry(), "AI_SetDisabled", Script_AI_SetDisabled);
    RegisterFunction(GetRegistry(), "AIBSetTetherLoc", Script_AIBSetTetherLoc);
    RegisterFunction(GetRegistry(), "AIBGetTetherLoc", Script_AIBGetTetherLoc);
    RegisterAIScripts();
    RegisterRelatedScripts();
}
#endif

#ifdef Scripts_Bark
int Script_Bark(ScriptState*);
int Script_LongBark(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Bark", Script_Bark);
    RegisterFunction(GetRegistry(), "LongBark", Script_LongBark);
}
#endif

#ifdef Scripts_GetDialogResponse
int Script_GetDialogResponse(ScriptState*);
int Script_StartSequence(ScriptState*);
int Script_LoadMainMenu(ScriptState*);
int Script_PlayMovieInternal(ScriptState*);
int Script_UseTurret(ScriptState*);
int Script_UnuseTurret(ScriptState*);
int Script_InLevelSummaryScreen(ScriptState*);
int Script_ShowWatchParticle(ScriptState*);
int Script_PauseMenuObjectives(ScriptState*);
int Script_SetHudFor2D(ScriptState*);
int Script_SetMap(ScriptState*);
int Script_SetTicketsVisible(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetDialogResponse", Script_GetDialogResponse);
    RegisterFunction(GetRegistry(), "StartSequence", Script_StartSequence);
    RegisterFunction(GetRegistry(), "LoadMainMenu", Script_LoadMainMenu);
    RegisterFunction(GetRegistry(), "PlayMovieInternal", Script_PlayMovieInternal);
    RegisterFunction(GetRegistry(), "UseTurret", Script_UseTurret);
    RegisterFunction(GetRegistry(), "UnuseTurret", Script_UnuseTurret);
    RegisterFunction(GetRegistry(), "InLevelSummaryScreen", Script_InLevelSummaryScreen);
    RegisterFunction(GetRegistry(), "ShowWatchParticle", Script_ShowWatchParticle);
    RegisterFunction(GetRegistry(), "PauseMenuObjectives", Script_PauseMenuObjectives);
    RegisterFunction(GetRegistry(), "SetHudFor2D", Script_SetHudFor2D);
    RegisterFunction(GetRegistry(), "SetMap", Script_SetMap);
    RegisterFunction(GetRegistry(), "SetTicketsVisible", Script_SetTicketsVisible);
}
#endif

#ifdef Scripts_InitGlobal
int Script_InitGlobal(ScriptState*);
int Script_SetGlobal(ScriptState*);
int Script_GetGlobal(ScriptState*);
int Script_SaveQuestGlobal(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "InitGlobal", Script_InitGlobal);
    RegisterFunction(GetRegistry(), "SetGlobal", Script_SetGlobal);
    RegisterFunction(GetRegistry(), "GetGlobal", Script_GetGlobal);
    RegisterFunction(GetRegistry(), "SaveQuestGlobal", Script_SaveQuestGlobal);
}
#endif

#ifdef Scripts_TimerAddTime
int Script_TimerAddTime(ScriptState*);
int Script_TimerSetTime(ScriptState*);
int Script_TimerGetTime(ScriptState*);
int Script_TimerGetState(ScriptState*);
int Script_TimerStart(ScriptState*);
int Script_TimerPause(ScriptState*);
int Script_TimerUnpause(ScriptState*);
int Script_TimerStop(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "TimerAddTime", Script_TimerAddTime);
    RegisterFunction(GetRegistry(), "TimerSetTime", Script_TimerSetTime);
    RegisterFunction(GetRegistry(), "TimerGetTime", Script_TimerGetTime);
    RegisterFunction(GetRegistry(), "TimerGetState", Script_TimerGetState);
    RegisterFunction(GetRegistry(), "TimerStart", Script_TimerStart);
    RegisterFunction(GetRegistry(), "TimerPause", Script_TimerPause);
    RegisterFunction(GetRegistry(), "TimerUnpause", Script_TimerUnpause);
    RegisterFunction(GetRegistry(), "TimerStop", Script_TimerStop);
}
#endif

#ifdef Scripts_ObjectiveNew
int Script_ObjectiveNew(ScriptState*);
int Script_ObjectiveIncrement(ScriptState*);
int Script_ObjectiveComplete(ScriptState*);
int Script_ObjectiveClear(ScriptState*);
int Script_ObjectiveClearAll(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ObjectiveNew", Script_ObjectiveNew);
    RegisterFunction(GetRegistry(), "ObjectiveIncrement", Script_ObjectiveIncrement);
    RegisterFunction(GetRegistry(), "ObjectiveComplete", Script_ObjectiveComplete);
    RegisterFunction(GetRegistry(), "ObjectiveClear", Script_ObjectiveClear);
    RegisterFunction(GetRegistry(), "ObjectiveClearAll", Script_ObjectiveClearAll);
}
#endif

#ifdef Scripts_Enable
int Script_Enable(ScriptState*);
int Script_Disable(ScriptState*);
int Script_EnableMotion(ScriptState*);
int Script_DisableMotion(ScriptState*);
int Script_EnableMotion_Player(ScriptState*);
int Script_DisableMotion_Player(ScriptState*);
int Script_Hide(ScriptState*);
int Script_Unhide(ScriptState*);
int Script_IsHidden(ScriptState*);
int Script_Show(ScriptState*);
int Script_Trigger(ScriptState*);
int Script_Reverse(ScriptState*);
int Script_SetReversed(ScriptState*);
int Script_SetSpeed(ScriptState*);
int Script_SetSplineFollowerInitialSpeed(ScriptState*);
int Script_SetRotatorMaxSpeed(ScriptState*);
int Script_SetShooterSpeed(ScriptState*);
int Script_SetTarget(ScriptState*);
int Script_SetDeliveryMethod(ScriptState*);
int Script_SetSpawnDelay(ScriptState*);
int Script_StartCamControl(ScriptState*);
int Script_StopCamControl(ScriptState*);
int Script_StartRotateToPosition(ScriptState*);
int Script_StopRotateToPosition(ScriptState*);
int Script_InstantRotateToPosition(ScriptState*);
int Script_SetVulnerability(ScriptState*);
int Script_SetPercentGameSpeed(ScriptState*);
int Script_SetConstraintEntities(ScriptState*);
int Script_ZeroCharacterVelocity(ScriptState*);
int Script_SetPhysicsVelocity(ScriptState*);
int Script_ApplyForce(ScriptState*);
int Script_ApplyTorque(ScriptState*);
int Script_ApplyImpulse(ScriptState*);
int Script_LaunchEntity(ScriptState*);
int Script_ApplyAngularImpulse(ScriptState*);
int Script_GetConstraintEntity(ScriptState*);
int Script_GetDistanceBetweenEntities(ScriptState*);
int Script_GetPropertyFloat(ScriptState*);
int Script_GetPropertyBool(ScriptState*);
int Script_GetPropertyInt(ScriptState*);
int Script_GetPropertyString(ScriptState*);
int Script_GetPropertyVector(ScriptState*);
int Script_GetPropertyEntity(ScriptState*);
int Script_GetElementCount(ScriptState*);
int Script_SetPropertyFloat(ScriptState*);
int Script_SetPropertyBool(ScriptState*);
int Script_SetPropertyInt(ScriptState*);
int Script_SetPropertyString(ScriptState*);
int Script_SetPropertyVector(ScriptState*);
int Script_SetPropertyEntity(ScriptState*);
int Script_SetElementCount(ScriptState*);
int Script_AdjustJigsawAmmoSpawnPosition(ScriptState*);
int Script_SetAppCulled(ScriptState*);
int Script_ClearAppCulled(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Enable", Script_Enable);
    RegisterFunction(GetRegistry(), "Disable", Script_Disable);
    RegisterFunction(GetRegistry(), "EnableMotion", Script_EnableMotion);
    RegisterFunction(GetRegistry(), "DisableMotion", Script_DisableMotion);
    RegisterFunction(GetRegistry(), "EnableMotion_Player", Script_EnableMotion_Player);
    RegisterFunction(GetRegistry(), "DisableMotion_Player", Script_DisableMotion_Player);
    RegisterFunction(GetRegistry(), "Hide", Script_Hide);
    RegisterFunction(GetRegistry(), "Unhide", Script_Unhide);
    RegisterFunction(GetRegistry(), "IsHidden", Script_IsHidden);
    RegisterFunction(GetRegistry(), "Show", Script_Show);
    RegisterFunction(GetRegistry(), "Trigger", Script_Trigger);
    RegisterFunction(GetRegistry(), "Reverse", Script_Reverse);
    RegisterFunction(GetRegistry(), "SetReversed", Script_SetReversed);
    RegisterFunction(GetRegistry(), "SetSpeed", Script_SetSpeed);
    RegisterFunction(GetRegistry(), "SetSplineFollowerInitialSpeed", Script_SetSplineFollowerInitialSpeed);
    RegisterFunction(GetRegistry(), "SetRotatorMaxSpeed", Script_SetRotatorMaxSpeed);
    RegisterFunction(GetRegistry(), "SetShooterSpeed", Script_SetShooterSpeed);
    RegisterFunction(GetRegistry(), "SetTarget", Script_SetTarget);
    RegisterFunction(GetRegistry(), "SetDeliveryMethod", Script_SetDeliveryMethod);
    RegisterFunction(GetRegistry(), "SetSpawnDelay", Script_SetSpawnDelay);
    RegisterFunction(GetRegistry(), "StartCamControl", Script_StartCamControl);
    RegisterFunction(GetRegistry(), "StopCamControl", Script_StopCamControl);
    RegisterFunction(GetRegistry(), "StartRotateToPosition", Script_StartRotateToPosition);
    RegisterFunction(GetRegistry(), "StopRotateToPosition", Script_StopRotateToPosition);
    RegisterFunction(GetRegistry(), "InstantRotateToPosition", Script_InstantRotateToPosition);
    RegisterFunction(GetRegistry(), "SetVulnerability", Script_SetVulnerability);
    RegisterFunction(GetRegistry(), "SetPercentGameSpeed", Script_SetPercentGameSpeed);
    RegisterFunction(GetRegistry(), "SetConstraintEntities", Script_SetConstraintEntities);
    RegisterFunction(GetRegistry(), "ZeroCharacterVelocity", Script_ZeroCharacterVelocity);
    RegisterFunction(GetRegistry(), "SetPhysicsVelocity", Script_SetPhysicsVelocity);
    RegisterFunction(GetRegistry(), "ApplyForce", Script_ApplyForce);
    RegisterFunction(GetRegistry(), "ApplyTorque", Script_ApplyTorque);
    RegisterFunction(GetRegistry(), "ApplyImpulse", Script_ApplyImpulse);
    RegisterFunction(GetRegistry(), "LaunchEntity", Script_LaunchEntity);
    RegisterFunction(GetRegistry(), "ApplyAngularImpulse", Script_ApplyAngularImpulse);
    RegisterFunction(GetRegistry(), "GetConstraintEntity", Script_GetConstraintEntity);
    RegisterFunction(GetRegistry(), "GetDistanceBetweenEntities", Script_GetDistanceBetweenEntities);
    RegisterFunction(GetRegistry(), "GetPropertyFloat", Script_GetPropertyFloat);
    RegisterFunction(GetRegistry(), "GetPropertyBool", Script_GetPropertyBool);
    RegisterFunction(GetRegistry(), "GetPropertyInt", Script_GetPropertyInt);
    RegisterFunction(GetRegistry(), "GetPropertyString", Script_GetPropertyString);
    RegisterFunction(GetRegistry(), "GetPropertyVector", Script_GetPropertyVector);
    RegisterFunction(GetRegistry(), "GetPropertyEntity", Script_GetPropertyEntity);
    RegisterFunction(GetRegistry(), "GetElementCount", Script_GetElementCount);
    RegisterFunction(GetRegistry(), "SetPropertyFloat", Script_SetPropertyFloat);
    RegisterFunction(GetRegistry(), "SetPropertyBool", Script_SetPropertyBool);
    RegisterFunction(GetRegistry(), "SetPropertyInt", Script_SetPropertyInt);
    RegisterFunction(GetRegistry(), "SetPropertyString", Script_SetPropertyString);
    RegisterFunction(GetRegistry(), "SetPropertyVector", Script_SetPropertyVector);
    RegisterFunction(GetRegistry(), "SetPropertyEntity", Script_SetPropertyEntity);
    RegisterFunction(GetRegistry(), "SetElementCount", Script_SetElementCount);
    RegisterFunction(GetRegistry(), "AdjustJigsawAmmoSpawnPosition", Script_AdjustJigsawAmmoSpawnPosition);
    RegisterFunction(GetRegistry(), "SetAppCulled", Script_SetAppCulled);
    RegisterFunction(GetRegistry(), "ClearAppCulled", Script_ClearAppCulled);
}
#endif

#ifdef Scripts__self
int Script__self(ScriptState*);
int Script__activator(ScriptState*);
int Script__prev_trigger(ScriptState*);
int Script_Event_Instigator(ScriptState*);
int Script_Event_Activator(ScriptState*);
int Script_GetGameTime(ScriptState*);
int Script_GetElapsedTime(ScriptState*);
int Script_PauseGame(ScriptState*);
int Script_GetTicketCount(ScriptState*);
int Script_ResetTicketCount(ScriptState*);
int Script_IsPlayer(ScriptState*);
int Script_IsAlive(ScriptState*);
int Script_IsValidHandle(ScriptState*);
int Script_CreateEntity(ScriptState*);
int Script_DestroyEntity(ScriptState*);
int Script_GetEntity(ScriptState*);
int Script_GetName(ScriptState*);
int Script__player(ScriptState*);
int Script_GetPlayer(ScriptState*);
int Script_IsCharacter(ScriptState*);
int Script_GetCamera(ScriptState*);
int Script_Exists(ScriptState*);
int Script_GetPropertyScalar(ScriptState*);
int Script_GetConfigVariableString(ScriptState*);
int Script_GetConfigVariableBool(ScriptState*);
int Script_GetConfigVariableFloat(ScriptState*);
int Script_SetConfigVariableString(ScriptState*);
int Script_GetObjectType(ScriptState*);
int Script_BaseEvent_Type(ScriptState*);
int Script_SetTransformation(ScriptState*);
int Script_MoveToEntity(ScriptState*);
int Script_TeleportToEntity(ScriptState*);
int Script_GetPosition(ScriptState*);
int Script_GetVelocity(ScriptState*);
int Script_GetFacing(ScriptState*);
int Script_GetUp(ScriptState*);
int Script_GetLeft(ScriptState*);
int Script_SetFacing(ScriptState*);
int Script_GetVisualScale(ScriptState*);
int Script_SetVisualScale(ScriptState*);
int Script_GetHeading(ScriptState*);
int Script_SetHeading(ScriptState*);
int Script_GetHeadingToTarget(ScriptState*);
int Script_GetHeadingToPosition(ScriptState*);
int Script_NotifyKamikazeJump(ScriptState*);
int Script_AdvanceBossStage(ScriptState*);
int Script_GetWasQuitGame(ScriptState*);
int Script_GetWasEndGame(ScriptState*);
int Script_SetEndingGame(ScriptState*);
int Script_FireUser1(ScriptState*);
int Script_FireUser2(ScriptState*);
int Script_FireUser3(ScriptState*);
int Script_FireUser4(ScriptState*);
int Script_BuildConfig(ScriptState*);
int Script_Print(ScriptState*);
int Script_Openfile(ScriptState*);
int Script_Display(ScriptState*);
int Script_DialogBox(ScriptState*);
int Script_DialogBoxNoPause(ScriptState*);
int Script_YesNoDialogBox(ScriptState*);
int Script_YesNoDialogBoxNoPause(ScriptState*);
int Script_DialogBoxAdvanced(ScriptState*);
int Script_DialogBoxAdvancedNoPause(ScriptState*);
int Script_FireThread(ScriptState*);
int Script_ForEachEntityInGroup(ScriptState*);
int Script_ForEachEntityInPrefab(ScriptState*);
int Script_GetEntityGroupSize(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "_self", Script__self);
    RegisterFunction(GetRegistry(), "_activator", Script__activator);
    RegisterFunction(GetRegistry(), "_prev_trigger", Script__prev_trigger);
    RegisterFunction(GetRegistry(), "Event_Instigator", Script_Event_Instigator);
    RegisterFunction(GetRegistry(), "Event_Activator", Script_Event_Activator);
    RegisterFunction(GetRegistry(), "GetGameTime", Script_GetGameTime);
    RegisterFunction(GetRegistry(), "GetElapsedTime", Script_GetElapsedTime);
    RegisterFunction(GetRegistry(), "PauseGame", Script_PauseGame);
    RegisterFunction(GetRegistry(), "GetTicketCount", Script_GetTicketCount);
    RegisterFunction(GetRegistry(), "ResetTicketCount", Script_ResetTicketCount);
    RegisterFunction(GetRegistry(), "IsPlayer", Script_IsPlayer);
    RegisterFunction(GetRegistry(), "IsAlive", Script_IsAlive);
    RegisterFunction(GetRegistry(), "IsValidHandle", Script_IsValidHandle);
    RegisterFunction(GetRegistry(), "CreateEntity", Script_CreateEntity);
    RegisterFunction(GetRegistry(), "DestroyEntity", Script_DestroyEntity);
    RegisterFunction(GetRegistry(), "GetEntity", Script_GetEntity);
    RegisterFunction(GetRegistry(), "GetName", Script_GetName);
    RegisterFunction(GetRegistry(), "_player", Script__player);
    RegisterFunction(GetRegistry(), "GetPlayer", Script_GetPlayer);
    RegisterFunction(GetRegistry(), "IsCharacter", Script_IsCharacter);
    RegisterFunction(GetRegistry(), "GetCamera", Script_GetCamera);
    RegisterFunction(GetRegistry(), "Exists", Script_Exists);
    RegisterFunction(GetRegistry(), "GetPropertyScalar", Script_GetPropertyScalar);
    RegisterFunction(GetRegistry(), "GetConfigVariableString", Script_GetConfigVariableString);
    RegisterFunction(GetRegistry(), "GetConfigVariableBool", Script_GetConfigVariableBool);
    RegisterFunction(GetRegistry(), "GetConfigVariableFloat", Script_GetConfigVariableFloat);
    RegisterFunction(GetRegistry(), "SetConfigVariableString", Script_SetConfigVariableString);
    RegisterFunction(GetRegistry(), "GetObjectType", Script_GetObjectType);
    RegisterFunction(GetRegistry(), "BaseEvent_Type", Script_BaseEvent_Type);
    RegisterFunction(GetRegistry(), "SetTransformation", Script_SetTransformation);
    RegisterFunction(GetRegistry(), "MoveToEntity", Script_MoveToEntity);
    RegisterFunction(GetRegistry(), "TeleportToEntity", Script_TeleportToEntity);
    RegisterFunction(GetRegistry(), "GetPosition", Script_GetPosition);
    RegisterFunction(GetRegistry(), "GetVelocity", Script_GetVelocity);
    RegisterFunction(GetRegistry(), "GetFacing", Script_GetFacing);
    RegisterFunction(GetRegistry(), "GetUp", Script_GetUp);
    RegisterFunction(GetRegistry(), "GetLeft", Script_GetLeft);
    RegisterFunction(GetRegistry(), "SetFacing", Script_SetFacing);
    RegisterFunction(GetRegistry(), "GetVisualScale", Script_GetVisualScale);
    RegisterFunction(GetRegistry(), "SetVisualScale", Script_SetVisualScale);
    RegisterFunction(GetRegistry(), "GetHeading", Script_GetHeading);
    RegisterFunction(GetRegistry(), "SetHeading", Script_SetHeading);
    RegisterFunction(GetRegistry(), "GetHeadingToTarget", Script_GetHeadingToTarget);
    RegisterFunction(GetRegistry(), "GetHeadingToPosition", Script_GetHeadingToPosition);
    RegisterFunction(GetRegistry(), "NotifyKamikazeJump", Script_NotifyKamikazeJump);
    RegisterFunction(GetRegistry(), "AdvanceBossStage", Script_AdvanceBossStage);
    RegisterFunction(GetRegistry(), "GetWasQuitGame", Script_GetWasQuitGame);
    RegisterFunction(GetRegistry(), "GetWasEndGame", Script_GetWasEndGame);
    RegisterFunction(GetRegistry(), "SetEndingGame", Script_SetEndingGame);
    RegisterFunction(GetRegistry(), "FireUser1", Script_FireUser1);
    RegisterFunction(GetRegistry(), "FireUser2", Script_FireUser2);
    RegisterFunction(GetRegistry(), "FireUser3", Script_FireUser3);
    RegisterFunction(GetRegistry(), "FireUser4", Script_FireUser4);
    RegisterFunction(GetRegistry(), "BuildConfig", Script_BuildConfig);
    RegisterFunction(GetRegistry(), "Print", Script_Print);
    RegisterFunction(GetRegistry(), "Openfile", Script_Openfile);
    RegisterFunction(GetRegistry(), "Display", Script_Display);
    RegisterFunction(GetRegistry(), "DialogBox", Script_DialogBox);
    RegisterFunction(GetRegistry(), "DialogBoxNoPause", Script_DialogBoxNoPause);
    RegisterFunction(GetRegistry(), "YesNoDialogBox", Script_YesNoDialogBox);
    RegisterFunction(GetRegistry(), "YesNoDialogBoxNoPause", Script_YesNoDialogBoxNoPause);
    RegisterFunction(GetRegistry(), "DialogBoxAdvanced", Script_DialogBoxAdvanced);
    RegisterFunction(GetRegistry(), "DialogBoxAdvancedNoPause", Script_DialogBoxAdvancedNoPause);
    RegisterFunction(GetRegistry(), "FireThread", Script_FireThread);
    RegisterFunction(GetRegistry(), "ForEachEntityInGroup", Script_ForEachEntityInGroup);
    RegisterFunction(GetRegistry(), "ForEachEntityInPrefab", Script_ForEachEntityInPrefab);
    RegisterFunction(GetRegistry(), "GetEntityGroupSize", Script_GetEntityGroupSize);
}
#endif

#ifdef Scripts_ForcePainted
int Script_ForcePainted(ScriptState*);
int Script_ForceSketched(ScriptState*);
int Script_ForcePaintedPop(ScriptState*);
int Script_ForceSketchedPop(ScriptState*);
int Script_PaintExplode(ScriptState*);
int Script_ThinnerExplode(ScriptState*);
int Script_CSGOnPhantom(ScriptState*);
int Script_CSGOperation(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ForcePainted", Script_ForcePainted);
    RegisterFunction(GetRegistry(), "ForceSketched", Script_ForceSketched);
    RegisterFunction(GetRegistry(), "ForcePaintedPop", Script_ForcePaintedPop);
    RegisterFunction(GetRegistry(), "ForceSketchedPop", Script_ForceSketchedPop);
    RegisterFunction(GetRegistry(), "PaintExplode", Script_PaintExplode);
    RegisterFunction(GetRegistry(), "ThinnerExplode", Script_ThinnerExplode);
    RegisterFunction(GetRegistry(), "CSGOnPhantom", Script_CSGOnPhantom);
    RegisterFunction(GetRegistry(), "CSGOperation", Script_CSGOperation);
}
#endif

#ifdef Scripts_FireSequencesOnRole
int Script_FireSequencesOnRole(ScriptState*);
int Script_FireSequence(ScriptState*);
int Script_ForceSequence(ScriptState*);
int Script_StopConversation(ScriptState*);
int Script_SetCharacterInConversation(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "FireSequencesOnRole", Script_FireSequencesOnRole);
    RegisterFunction(GetRegistry(), "FireSequence", Script_FireSequence);
    RegisterFunction(GetRegistry(), "ForceSequence", Script_ForceSequence);
    RegisterFunction(GetRegistry(), "StopConversation", Script_StopConversation);
    RegisterFunction(GetRegistry(), "SetCharacterInConversation", Script_SetCharacterInConversation);
}
#endif

#ifdef Scripts_AddPaintAmmo
int Script_AddPaintAmmo(ScriptState*);
int Script_AddThinnerAmmo(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AddPaintAmmo", Script_AddPaintAmmo);
    RegisterFunction(GetRegistry(), "AddThinnerAmmo", Script_AddThinnerAmmo);
}
#endif

#ifdef Scripts_AnimGBSequence
int Script_AnimGBSequence(ScriptState*);
int Script_AnimGBReset(ScriptState*);
int Script_AnimGBSetIdle(ScriptState*);
int Script_AnimGBGetIdle(ScriptState*);
int Script_AnimGBSequenceEndedName(ScriptState*);
int Script_AnimGBSequenceGetSequenceDuration(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AnimGBSequence", Script_AnimGBSequence);
    RegisterFunction(GetRegistry(), "AnimGBReset", Script_AnimGBReset);
    RegisterFunction(GetRegistry(), "AnimGBSetIdle", Script_AnimGBSetIdle);
    RegisterFunction(GetRegistry(), "AnimGBGetIdle", Script_AnimGBGetIdle);
    RegisterFunction(GetRegistry(), "AnimGBSequenceEndedName", Script_AnimGBSequenceEndedName);
    RegisterFunction(GetRegistry(), "AnimGBSequenceGetSequenceDuration", Script_AnimGBSequenceGetSequenceDuration);
}
#endif

#ifdef Scripts_GetActiveWeapon
int Script_GetActiveWeapon(ScriptState*);
int Script_GetEmptyWeapon(ScriptState*);
int Script_SetActiveWeapon(ScriptState*);
int Script_SetActiveWeaponByName(ScriptState*);
int Script_ChooseBestWeapon(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetActiveWeapon", Script_GetActiveWeapon);
    RegisterFunction(GetRegistry(), "GetEmptyWeapon", Script_GetEmptyWeapon);
    RegisterFunction(GetRegistry(), "SetActiveWeapon", Script_SetActiveWeapon);
    RegisterFunction(GetRegistry(), "SetActiveWeaponByName", Script_SetActiveWeaponByName);
    RegisterFunction(GetRegistry(), "ChooseBestWeapon", Script_ChooseBestWeapon);
}
#endif

#ifdef Scripts_MultiPosSoundStart
int Script_MultiPosSoundStart(ScriptState*);
int Script_MultiPosSoundStop(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "MultiPosSoundStart", Script_MultiPosSoundStart);
    RegisterFunction(GetRegistry(), "MultiPosSoundStop", Script_MultiPosSoundStop);
}
#endif

#ifdef Scripts_AIController_SetDisabled
int Script_AIController_SetDisabled(ScriptState*);
int Script_AI_SetLookAtRadius(ScriptState*);
int Script_ClearNextPatrolNode(ScriptState*);
int Script_SetNextPatrolNode(ScriptState*);
int Script_ResumePatrol(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AIController_SetDisabled", Script_AIController_SetDisabled);
    RegisterFunction(GetRegistry(), "AI_SetLookAtRadius", Script_AI_SetLookAtRadius);
    RegisterFunction(GetRegistry(), "ClearNextPatrolNode", Script_ClearNextPatrolNode);
    RegisterFunction(GetRegistry(), "SetNextPatrolNode", Script_SetNextPatrolNode);
    RegisterFunction(GetRegistry(), "ResumePatrol", Script_ResumePatrol);
}
#endif

#ifdef Scripts_SetExternalVelocity
int Script_SetExternalVelocity(ScriptState*);
int Script_LandEvent_HighVelocity(ScriptState*);
int Script_FallFromAir(ScriptState*);
int Script_DriveMotionWithPhysics(ScriptState*);
int Script_KillAIAndRescuePlayer(ScriptState*);
int Script_AllowJumpBoost(ScriptState*);
int Script_AllowMoveBackwards(ScriptState*);
int Script_EndHindrance(ScriptState*);
int Script_EnableMovementInput(ScriptState*);
int Script_DisableMovementInput(ScriptState*);
int Script_SetOverrideTurnRate(ScriptState*);
int Script_ResetOverrideTurnRate(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetExternalVelocity", Script_SetExternalVelocity);
    RegisterFunction(GetRegistry(), "LandEvent_HighVelocity", Script_LandEvent_HighVelocity);
    RegisterFunction(GetRegistry(), "FallFromAir", Script_FallFromAir);
    RegisterFunction(GetRegistry(), "DriveMotionWithPhysics", Script_DriveMotionWithPhysics);
    RegisterFunction(GetRegistry(), "KillAIAndRescuePlayer", Script_KillAIAndRescuePlayer);
    RegisterFunction(GetRegistry(), "AllowJumpBoost", Script_AllowJumpBoost);
    RegisterFunction(GetRegistry(), "AllowMoveBackwards", Script_AllowMoveBackwards);
    RegisterFunction(GetRegistry(), "EndHindrance", Script_EndHindrance);
    RegisterFunction(GetRegistry(), "EnableMovementInput", Script_EnableMovementInput);
    RegisterFunction(GetRegistry(), "DisableMovementInput", Script_DisableMovementInput);
    RegisterFunction(GetRegistry(), "SetOverrideTurnRate", Script_SetOverrideTurnRate);
    RegisterFunction(GetRegistry(), "ResetOverrideTurnRate", Script_ResetOverrideTurnRate);
}
#endif

#ifdef Scripts_GetChildEntityByName
int Script_GetChildEntityByName(ScriptState*);
int Script_GetChildEntityByIndex(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetChildEntityByName", Script_GetChildEntityByName);
    RegisterFunction(GetRegistry(), "GetChildEntityByIndex", Script_GetChildEntityByIndex);
}
#endif

#ifdef Scripts_DisableComponent
int Script_DisableComponent(ScriptState*);
int Script_EnableComponent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "DisableComponent", Script_DisableComponent);
    RegisterFunction(GetRegistry(), "EnableComponent", Script_EnableComponent);
}
#endif

#ifdef Scripts_StartEmitterByName
int Script_StartEmitterByName(ScriptState*);
int Script_StopEmitterByName(ScriptState*);
int Script_StartEmitterByNameFireForget(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "StartEmitterByName", Script_StartEmitterByName);
    RegisterFunction(GetRegistry(), "StopEmitterByName", Script_StopEmitterByName);
    RegisterFunction(GetRegistry(), "StartEmitterByNameFireForget", Script_StartEmitterByNameFireForget);
}
#endif

#ifdef Scripts_AudioPostEventOn
int Script_AudioPostEventOn(ScriptState*);
int Script_AudioPostEventOnWiiRemote(ScriptState*);
int Script_AudioStopPlaying(ScriptState*);
int Script_AudioStopPlayingOn(ScriptState*);
int Script_AudioStopPlayingAll(ScriptState*);
int Script_AudioSetParameter(ScriptState*);
int Script_AudioSetSwitch(ScriptState*);
int Script_AudioSetState(ScriptState*);
int Script_MakeNoticeableNoise(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AudioPostEventOn", Script_AudioPostEventOn);
    RegisterFunction(GetRegistry(), "AudioPostEventOnWiiRemote", Script_AudioPostEventOnWiiRemote);
    RegisterFunction(GetRegistry(), "AudioStopPlaying", Script_AudioStopPlaying);
    RegisterFunction(GetRegistry(), "AudioStopPlayingOn", Script_AudioStopPlayingOn);
    RegisterFunction(GetRegistry(), "AudioStopPlayingAll", Script_AudioStopPlayingAll);
    RegisterFunction(GetRegistry(), "AudioSetParameter", Script_AudioSetParameter);
    RegisterFunction(GetRegistry(), "AudioSetSwitch", Script_AudioSetSwitch);
    RegisterFunction(GetRegistry(), "AudioSetState", Script_AudioSetState);
    RegisterFunction(GetRegistry(), "MakeNoticeableNoise", Script_MakeNoticeableNoise);
}
#endif

#ifdef Scripts_Damage
int Script_Damage(ScriptState*);
int Script_SetHealth(ScriptState*);
int Script_GetHealth(ScriptState*);
int Script_GetLives(ScriptState*);
int Script_SetLives(ScriptState*);
int Script_AddLife(ScriptState*);
int Script_SubtractLife(ScriptState*);
int Script_DamageEvent_Instigator(ScriptState*);
int Script_DamageEvent_Source(ScriptState*);
int Script_DamageEvent_EffectiveAmount(ScriptState*);
int Script_DamageEvent_HasStimulusType(ScriptState*);
int Script_DamageEvent_SourceStimulusAlias(ScriptState*);
int Script_DeathEvent_DeathType(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Damage", Script_Damage);
    RegisterFunction(GetRegistry(), "SetHealth", Script_SetHealth);
    RegisterFunction(GetRegistry(), "GetHealth", Script_GetHealth);
    RegisterFunction(GetRegistry(), "GetLives", Script_GetLives);
    RegisterFunction(GetRegistry(), "SetLives", Script_SetLives);
    RegisterFunction(GetRegistry(), "AddLife", Script_AddLife);
    RegisterFunction(GetRegistry(), "SubtractLife", Script_SubtractLife);
    RegisterFunction(GetRegistry(), "DamageEvent_Instigator", Script_DamageEvent_Instigator);
    RegisterFunction(GetRegistry(), "DamageEvent_Source", Script_DamageEvent_Source);
    RegisterFunction(GetRegistry(), "DamageEvent_EffectiveAmount", Script_DamageEvent_EffectiveAmount);
    RegisterFunction(GetRegistry(), "DamageEvent_HasStimulusType", Script_DamageEvent_HasStimulusType);
    RegisterFunction(GetRegistry(), "DamageEvent_SourceStimulusAlias", Script_DamageEvent_SourceStimulusAlias);
    RegisterFunction(GetRegistry(), "DeathEvent_DeathType", Script_DeathEvent_DeathType);
}
#endif

#ifdef Scripts_AddItem
int Script_AddItem(ScriptState*);
int Script_RemoveItem(ScriptState*);
int Script_SetItemCount(ScriptState*);
int Script_HasItem(ScriptState*);
int Script_SetPaintMax(ScriptState*);
int Script_SetThinnerMax(ScriptState*);
int Script_GetMaxTickets(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AddItem", Script_AddItem);
    RegisterFunction(GetRegistry(), "RemoveItem", Script_RemoveItem);
    RegisterFunction(GetRegistry(), "SetItemCount", Script_SetItemCount);
    RegisterFunction(GetRegistry(), "HasItem", Script_HasItem);
    RegisterFunction(GetRegistry(), "SetPaintMax", Script_SetPaintMax);
    RegisterFunction(GetRegistry(), "SetThinnerMax", Script_SetThinnerMax);
    RegisterFunction(GetRegistry(), "GetMaxTickets", Script_GetMaxTickets);
}
#endif

#ifdef Scripts_GetRelativePrefabEntity
int Script_GetRelativePrefabEntity(ScriptState*);
int Script_GetPrefabData(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetRelativePrefabEntity", Script_GetRelativePrefabEntity);
    RegisterFunction(GetRegistry(), "GetPrefabData", Script_GetPrefabData);
}
#endif

#ifdef Scripts_SetParentEntity
int Script_SetParentEntity(ScriptState*);
int Script_SetParent(ScriptState*);
int Script_ClearParent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetParentEntity", Script_SetParentEntity);
    RegisterFunction(GetRegistry(), "SetParent", Script_SetParent);
    RegisterFunction(GetRegistry(), "ClearParent", Script_ClearParent);
}
#endif

#ifdef Scripts_SetBoolValue
int Script_SetBoolValue(ScriptState*);
int Script_SetBoolValueThenTest(ScriptState*);
int Script_ToggleBool(ScriptState*);
int Script_ToggleBoolThenTest(ScriptState*);
int Script_BoolThenTest(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetBoolValue", Script_SetBoolValue);
    RegisterFunction(GetRegistry(), "SetBoolValueThenTest", Script_SetBoolValueThenTest);
    RegisterFunction(GetRegistry(), "ToggleBool", Script_ToggleBool);
    RegisterFunction(GetRegistry(), "ToggleBoolThenTest", Script_ToggleBoolThenTest);
    RegisterFunction(GetRegistry(), "BoolThenTest", Script_BoolThenTest);
}
#endif

#ifdef Scripts_TestCaseValue
int Script_TestCaseValue(ScriptState*);
int Script_PickCaseRandom(ScriptState*);
int Script_PickCaseRandomShuffle(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "TestCaseValue", Script_TestCaseValue);
    RegisterFunction(GetRegistry(), "PickCaseRandom", Script_PickCaseRandom);
    RegisterFunction(GetRegistry(), "PickCaseRandomShuffle", Script_PickCaseRandomShuffle);
}
#endif

#ifdef Scripts_SetCompareValue
int Script_SetCompareValue(ScriptState*);
int Script_SetCompareValueThenCompare(ScriptState*);
int Script_SetInitialValue(ScriptState*);
int Script_Compare(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetCompareValue", Script_SetCompareValue);
    RegisterFunction(GetRegistry(), "SetCompareValueThenCompare", Script_SetCompareValueThenCompare);
    RegisterFunction(GetRegistry(), "SetInitialValue", Script_SetInitialValue);
    RegisterFunction(GetRegistry(), "Compare", Script_Compare);
}
#endif

#ifdef Scripts_CounterAdd
int Script_CounterAdd(ScriptState*);
int Script_CounterSubtract(ScriptState*);
int Script_CounterMultiply(ScriptState*);
int Script_CounterDivide(ScriptState*);
int Script_CounterSetValue(ScriptState*);
int Script_CounterSetValueNoFire(ScriptState*);
int Script_CounterSetMinValue(ScriptState*);
int Script_CounterSetMaxValue(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "CounterAdd", Script_CounterAdd);
    RegisterFunction(GetRegistry(), "CounterSubtract", Script_CounterSubtract);
    RegisterFunction(GetRegistry(), "CounterMultiply", Script_CounterMultiply);
    RegisterFunction(GetRegistry(), "CounterDivide", Script_CounterDivide);
    RegisterFunction(GetRegistry(), "CounterSetValue", Script_CounterSetValue);
    RegisterFunction(GetRegistry(), "CounterSetValueNoFire", Script_CounterSetValueNoFire);
    RegisterFunction(GetRegistry(), "CounterSetMinValue", Script_CounterSetMinValue);
    RegisterFunction(GetRegistry(), "CounterSetMaxValue", Script_CounterSetMaxValue);
}
#endif

#ifdef Scripts_RelayEnable
int Script_RelayEnable(ScriptState*);
int Script_RelayDisable(ScriptState*);
int Script_RelayToggle(ScriptState*);
int Script_RelayTrigger(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "RelayEnable", Script_RelayEnable);
    RegisterFunction(GetRegistry(), "RelayDisable", Script_RelayDisable);
    RegisterFunction(GetRegistry(), "RelayToggle", Script_RelayToggle);
    RegisterFunction(GetRegistry(), "RelayTrigger", Script_RelayTrigger);
}
#endif

#ifdef Scripts_TimerEnable
int Script_TimerEnable(ScriptState*);
int Script_TimerDisable(ScriptState*);
int Script_TimerToggle(ScriptState*);
int Script_TimerForceFire(ScriptState*);
int Script_TimerSetInterval(ScriptState*);
int Script_TimerReset(ScriptState*);
int Script_TimerSetMinRandomInterval(ScriptState*);
int Script_TimerSetMaxRandomInterval(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "TimerEnable", Script_TimerEnable);
    RegisterFunction(GetRegistry(), "TimerDisable", Script_TimerDisable);
    RegisterFunction(GetRegistry(), "TimerToggle", Script_TimerToggle);
    RegisterFunction(GetRegistry(), "TimerForceFire", Script_TimerForceFire);
    RegisterFunction(GetRegistry(), "TimerSetInterval", Script_TimerSetInterval);
    RegisterFunction(GetRegistry(), "TimerReset", Script_TimerReset);
    RegisterFunction(GetRegistry(), "TimerSetMinRandomInterval", Script_TimerSetMinRandomInterval);
    RegisterFunction(GetRegistry(), "TimerSetMaxRandomInterval", Script_TimerSetMaxRandomInterval);
}
#endif

#ifdef Scripts_StartEmitters
int Script_StartEmitters(ScriptState*);
int Script_StopEmitters(ScriptState*);
int Script_SetEmitterSpawnRate(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "StartEmitters", Script_StartEmitters);
    RegisterFunction(GetRegistry(), "StopEmitters", Script_StopEmitters);
    RegisterFunction(GetRegistry(), "SetEmitterSpawnRate", Script_SetEmitterSpawnRate);
}
#endif

#ifdef Scripts_ActivateForces
int Script_ActivateForces(ScriptState*);
int Script_DeactivateForces(ScriptState*);
int Script_AddAffectedEntity(ScriptState*);
int Script_RemoveAffectedEntity(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ActivateForces", Script_ActivateForces);
    RegisterFunction(GetRegistry(), "DeactivateForces", Script_DeactivateForces);
    RegisterFunction(GetRegistry(), "AddAffectedEntity", Script_AddAffectedEntity);
    RegisterFunction(GetRegistry(), "RemoveAffectedEntity", Script_RemoveAffectedEntity);
}
#endif

#ifdef Scripts_Jigsaw_GetPercentagePainted
int Script_Jigsaw_GetPercentagePainted(ScriptState*);
int Script_JigsawStateChangedEvent_Position(ScriptState*);
int Script_JigsawStateChangedEvent_AmmoType(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Jigsaw_GetPercentagePainted", Script_Jigsaw_GetPercentagePainted);
    RegisterFunction(GetRegistry(), "JigsawStateChangedEvent_Position", Script_JigsawStateChangedEvent_Position);
    RegisterFunction(GetRegistry(), "JigsawStateChangedEvent_AmmoType", Script_JigsawStateChangedEvent_AmmoType);
}
#endif

#ifdef Scripts_SetCharacterWantsCollisionEventsSet
int Script_SetCharacterWantsCollisionEventsSet(ScriptState*);
int Script_SetEntitiesToNotCollide(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetCharacterWantsCollisionEventsSet", Script_SetCharacterWantsCollisionEventsSet);
    RegisterFunction(GetRegistry(), "SetEntitiesToNotCollide", Script_SetEntitiesToNotCollide);
}
#endif

#ifdef Scripts_CanEntitiesCollide
int Script_CanEntitiesCollide(ScriptState*);
int Script_RemovePhysicsFromWorld(ScriptState*);
int Script_AddPhysicsToWorld(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "CanEntitiesCollide", Script_CanEntitiesCollide);
    RegisterFunction(GetRegistry(), "RemovePhysicsFromWorld", Script_RemovePhysicsFromWorld);
    RegisterFunction(GetRegistry(), "AddPhysicsToWorld", Script_AddPhysicsToWorld);
}
#endif

#ifdef Scripts_ProjectileComponent_CalculateLobVelocity
int Script_ProjectileComponent_CalculateLobVelocity(ScriptState*);
int Script_ProjectileComponent_CalculateLobVelocityTimed(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ProjectileComponent_CalculateLobVelocity", Script_ProjectileComponent_CalculateLobVelocity);
    RegisterFunction(GetRegistry(), "ProjectileComponent_CalculateLobVelocityTimed", Script_ProjectileComponent_CalculateLobVelocityTimed);
}
#endif

#ifdef Scripts_SetR3MTColorReg
int Script_SetR3MTColorReg(ScriptState*);
int Script_SetR3MTConstReg(ScriptState*);
int Script_SetR3MTColorRegOnSubGraph(ScriptState*);
int Script_SetR3MTConstRegOnSubGraph(ScriptState*);
int Script_SetR3MTConstRegAlpha(ScriptState*);
int Script_SetR3MTOverrideTransparent(ScriptState*);
int Script_SetR3MTLockAnimation(ScriptState*);
int Script_SetR3MTUnlockAnimation(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetR3MTColorReg", Script_SetR3MTColorReg);
    RegisterFunction(GetRegistry(), "SetR3MTConstReg", Script_SetR3MTConstReg);
    RegisterFunction(GetRegistry(), "SetR3MTColorRegOnSubGraph", Script_SetR3MTColorRegOnSubGraph);
    RegisterFunction(GetRegistry(), "SetR3MTConstRegOnSubGraph", Script_SetR3MTConstRegOnSubGraph);
    RegisterFunction(GetRegistry(), "SetR3MTConstRegAlpha", Script_SetR3MTConstRegAlpha);
    RegisterFunction(GetRegistry(), "SetR3MTOverrideTransparent", Script_SetR3MTOverrideTransparent);
    RegisterFunction(GetRegistry(), "SetR3MTLockAnimation", Script_SetR3MTLockAnimation);
    RegisterFunction(GetRegistry(), "SetR3MTUnlockAnimation", Script_SetR3MTUnlockAnimation);
}
#endif

#ifdef Scripts_BeginFogChanges
int Script_BeginFogChanges(ScriptState*);
int Script_SetFogEnable(ScriptState*);
int Script_SetFogColor(ScriptState*);
int Script_SetFogStart(ScriptState*);
int Script_SetFogEnd(ScriptState*);
int Script_SetFogType(ScriptState*);
int Script_EndFogChanges(ScriptState*);
int Script_ActivateFog(ScriptState*);
int Script_ActivateBloom(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "BeginFogChanges", Script_BeginFogChanges);
    RegisterFunction(GetRegistry(), "SetFogEnable", Script_SetFogEnable);
    RegisterFunction(GetRegistry(), "SetFogColor", Script_SetFogColor);
    RegisterFunction(GetRegistry(), "SetFogStart", Script_SetFogStart);
    RegisterFunction(GetRegistry(), "SetFogEnd", Script_SetFogEnd);
    RegisterFunction(GetRegistry(), "SetFogType", Script_SetFogType);
    RegisterFunction(GetRegistry(), "EndFogChanges", Script_EndFogChanges);
    RegisterFunction(GetRegistry(), "ActivateFog", Script_ActivateFog);
    RegisterFunction(GetRegistry(), "ActivateBloom", Script_ActivateBloom);
}
#endif

#ifdef Scripts_SetShadowScale
int Script_SetShadowScale(ScriptState*);
int Script_RestoreShadowScale(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetShadowScale", Script_SetShadowScale);
    RegisterFunction(GetRegistry(), "RestoreShadowScale", Script_RestoreShadowScale);
}
#endif

#ifdef Scripts_Shooter_DropBombs
int Script_Shooter_DropBombs(ScriptState*);
int Script_Shooter_PrepareProjectiles(ScriptState*);
int Script_Shooter_LaunchProjectiles(ScriptState*);
int Script_Shooter_RemoveProjectiles(ScriptState*);
int Script_Shooter_SetTargetPoint(ScriptState*);
int Script_Shooter_ClearTargetPoint(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Shooter_DropBombs", Script_Shooter_DropBombs);
    RegisterFunction(GetRegistry(), "Shooter_PrepareProjectiles", Script_Shooter_PrepareProjectiles);
    RegisterFunction(GetRegistry(), "Shooter_LaunchProjectiles", Script_Shooter_LaunchProjectiles);
    RegisterFunction(GetRegistry(), "Shooter_RemoveProjectiles", Script_Shooter_RemoveProjectiles);
    RegisterFunction(GetRegistry(), "Shooter_SetTargetPoint", Script_Shooter_SetTargetPoint);
    RegisterFunction(GetRegistry(), "Shooter_ClearTargetPoint", Script_Shooter_ClearTargetPoint);
}
#endif

#ifdef Scripts_SplineFollower_HasSplinePath
int Script_SplineFollower_HasSplinePath(ScriptState*);
int Script_SplineFollower_SetDisabled(ScriptState*);
int Script_SplineFollower_TeleportToKnot(ScriptState*);
int Script_SplineFollower_TeleportToPosition(ScriptState*);
int Script_SplineFollower_ClearDeadEndFlag(ScriptState*);
int Script_SplineFollower_StopAtPosition(ScriptState*);
int Script_SplineFollower_ClearStopPosition(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SplineFollower_HasSplinePath", Script_SplineFollower_HasSplinePath);
    RegisterFunction(GetRegistry(), "SplineFollower_SetDisabled", Script_SplineFollower_SetDisabled);
    RegisterFunction(GetRegistry(), "SplineFollower_TeleportToKnot", Script_SplineFollower_TeleportToKnot);
    RegisterFunction(GetRegistry(), "SplineFollower_TeleportToPosition", Script_SplineFollower_TeleportToPosition);
    RegisterFunction(GetRegistry(), "SplineFollower_ClearDeadEndFlag", Script_SplineFollower_ClearDeadEndFlag);
    RegisterFunction(GetRegistry(), "SplineFollower_StopAtPosition", Script_SplineFollower_StopAtPosition);
    RegisterFunction(GetRegistry(), "SplineFollower_ClearStopPosition", Script_SplineFollower_ClearStopPosition);
}
#endif

#ifdef Scripts_SplineKnotComponent_GetNextSplineKnot
int Script_SplineKnotComponent_GetNextSplineKnot(ScriptState*);
int Script_SplineKnotComponent_SetBranchProbability(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SplineKnotComponent_GetNextSplineKnot", Script_SplineKnotComponent_GetNextSplineKnot);
    RegisterFunction(GetRegistry(), "SplineKnotComponent_SetBranchProbability", Script_SplineKnotComponent_SetBranchProbability);
}
#endif

#ifdef Scripts_IsOpponent
int Script_IsOpponent(ScriptState*);
int Script_SetCurrentTeam(ScriptState*);
int Script_GetCurrentTeam(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "IsOpponent", Script_IsOpponent);
    RegisterFunction(GetRegistry(), "SetCurrentTeam", Script_SetCurrentTeam);
    RegisterFunction(GetRegistry(), "GetCurrentTeam", Script_GetCurrentTeam);
}
#endif

#ifdef Scripts_ForceSpawn
int Script_ForceSpawn(ScriptState*);
int Script_ForceSpawnThenParent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ForceSpawn", Script_ForceSpawn);
    RegisterFunction(GetRegistry(), "ForceSpawnThenParent", Script_ForceSpawnThenParent);
}
#endif

#ifdef Scripts_FireWeapon
int Script_FireWeapon(ScriptState*);
int Script_StopFiringWeapon(ScriptState*);
int Script_GetTurnAroundTime(ScriptState*);
int Script_GetShotsLeft(ScriptState*);
int Script_AddShotsToWeapon(ScriptState*);
int Script_GetMinRange(ScriptState*);
int Script_GetMaxRange(ScriptState*);
int Script_GetMinAngle(ScriptState*);
int Script_GetMaxAngle(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "FireWeapon", Script_FireWeapon);
    RegisterFunction(GetRegistry(), "StopFiringWeapon", Script_StopFiringWeapon);
    RegisterFunction(GetRegistry(), "GetTurnAroundTime", Script_GetTurnAroundTime);
    RegisterFunction(GetRegistry(), "GetShotsLeft", Script_GetShotsLeft);
    RegisterFunction(GetRegistry(), "AddShotsToWeapon", Script_AddShotsToWeapon);
    RegisterFunction(GetRegistry(), "GetMinRange", Script_GetMinRange);
    RegisterFunction(GetRegistry(), "GetMaxRange", Script_GetMaxRange);
    RegisterFunction(GetRegistry(), "GetMinAngle", Script_GetMinAngle);
    RegisterFunction(GetRegistry(), "GetMaxAngle", Script_GetMaxAngle);
}
#endif

#ifdef Scripts_SetCannonFleeEnabled
int Script_SetCannonFleeEnabled(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "SetCannonFleeEnabled", Script_SetCannonFleeEnabled);
}
#endif

#ifdef Scripts_RaiseDeathEvent
int Script_RaiseDeathEvent(ScriptState*);

void RegisterScripts() {
    RegisterConstant("DET_Stomp", 0);
    RegisterConstant("DET_Suicide", 1);
    RegisterConstant("DET_HP", 2);
    RegisterConstant("DET_Script", 3);
    RegisterConstant("DET_DamageLeap", 4);
    RegisterConstant("DET_PuddleDestroyed", 5);
    RegisterConstant("DET_Fall", 6);
    RegisterConstant("DET_Eaten", 7);
    RegisterConstant("DET_Anvil", 8);
    RegisterFunction(GetRegistry(), "RaiseDeathEvent", Script_RaiseDeathEvent);
}
#endif

#ifdef Scripts_GuardianController_SetTarget
int Script_GuardianController_SetTarget(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GuardianController_SetTarget", Script_GuardianController_SetTarget);
}
#endif

#ifdef Scripts_GetTargetPosition
int Script_GetTargetPosition(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetTargetPosition", Script_GetTargetPosition);
}
#endif

#ifdef Scripts_MotionStateEvent_Instigator
int Script_MotionStateEvent_Instigator(ScriptState*);
int Script_MotionStateEvent_State(ScriptState*);

void RegisterScripts() {
    RegisterConstant("MT_CHARACTER_DOUBLEJUMPING", 5);
    RegisterConstant("MT_CHARACTER_DOUBLEJUMPING", 5);
    RegisterConstant("MT_CHARACTER_STOMPING", 6);
    RegisterConstant("MT_CHARACTER_DAMAGED_LEAP", 7);
    RegisterConstant("MT_CHARACTER_LEDGE_GRAB", 8);
    RegisterConstant("MT_CHARACTER_WAIT_FOR_ANIMATION", 9);
    RegisterConstant("MT_CHARACTER_KNOCKBACK", 10);
    RegisterConstant("MT_CHARACTER_SLIDING", 3);
    RegisterConstant("HK_CHARACTER_ON_GROUND", 0);
    RegisterConstant("HK_CHARACTER_JUMPING", 1);
    RegisterConstant("HK_CHARACTER_IN_AIR", 2);
    RegisterConstant("HK_CHARACTER_CLIMBING", 3);
    RegisterFunction(GetRegistry(), "MotionStateEvent_Instigator", Script_MotionStateEvent_Instigator);
    RegisterFunction(GetRegistry(), "MotionStateEvent_State", Script_MotionStateEvent_State);
}
#endif

#ifdef Scripts_Rumble
int Script_Rumble(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Rumble", Script_Rumble);
}
#endif

#ifdef Scripts_ResetSaveGameSlot
int Script_ResetSaveGameSlot(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "ResetSaveGameSlot", Script_ResetSaveGameSlot);
}
#endif

#ifdef Scripts_StimulusEvent_Instigator
int Script_StimulusEvent_Instigator(ScriptState*);
int Script_StimulusEvent_Source(ScriptState*);
int Script_StimulusEvent_EffectiveAmount(ScriptState*);
int Script_StimulusEvent_DirectHit(ScriptState*);
int Script_StimulusEvent_Direction(ScriptState*);
int Script_StimulusEvent_HasStimulusType(ScriptState*);
int Script_StimulusEvent_SourceStimulusAlias(ScriptState*);
int Script_StimulusEvent_Center(ScriptState*);
int Script_StimulusSphere(ScriptState*);
int Script_StimulusSphereWithAlias(ScriptState*);
int Script_StimulusEntity(ScriptState*);
int Script_StimulusEntityWithAlias(ScriptState*);
int Script_StimulusEntityWithAliasCalculateDirectionInRadius(ScriptState*);
int Script_StimulusEntityWithAliasInEntityDirectionInRadius(ScriptState*);

void RegisterScripts() {
    RegisterConstant("ST_THINNER", 0);
    RegisterConstant("ST_PAINT", 1);
    RegisterConstant("ST_PHYSICAL", 2);
    RegisterConstant("ST_KNOCKBACK", 3);
    RegisterConstant("ST_CONTACT", 4);
    RegisterConstant("ST_BREAKABLE", 5);
    RegisterConstant("ST_DAMAGE_LEAP", 6);
    RegisterConstant("ST_MAGIC", 7);
    RegisterConstant("ST_SPIN", 8);
    RegisterConstant("ST_FRIENDLY", 9);
    RegisterConstant("ST_STUN", 10);
    RegisterConstant("ST_SLOW", 11);
    RegisterConstant("ST_DRAIN_THINNER", 12);
    RegisterConstant("ST_DRAIN_PAINT", 13);
    RegisterConstant("ST_ELECTRO_STUN", 14);
    RegisterFunction(GetRegistry(), "StimulusEvent_Instigator", Script_StimulusEvent_Instigator);
    RegisterFunction(GetRegistry(), "StimulusEvent_Source", Script_StimulusEvent_Source);
    RegisterFunction(GetRegistry(), "StimulusEvent_EffectiveAmount", Script_StimulusEvent_EffectiveAmount);
    RegisterFunction(GetRegistry(), "StimulusEvent_DirectHit", Script_StimulusEvent_DirectHit);
    RegisterFunction(GetRegistry(), "StimulusEvent_Direction", Script_StimulusEvent_Direction);
    RegisterFunction(GetRegistry(), "StimulusEvent_HasStimulusType", Script_StimulusEvent_HasStimulusType);
    RegisterFunction(GetRegistry(), "StimulusEvent_SourceStimulusAlias", Script_StimulusEvent_SourceStimulusAlias);
    RegisterFunction(GetRegistry(), "StimulusEvent_Center", Script_StimulusEvent_Center);
    RegisterFunction(GetRegistry(), "StimulusSphere", Script_StimulusSphere);
    RegisterFunction(GetRegistry(), "StimulusSphereWithAlias", Script_StimulusSphereWithAlias);
    RegisterFunction(GetRegistry(), "StimulusEntity", Script_StimulusEntity);
    RegisterFunction(GetRegistry(), "StimulusEntityWithAlias", Script_StimulusEntityWithAlias);
    RegisterFunction(GetRegistry(), "StimulusEntityWithAliasCalculateDirectionInRadius", Script_StimulusEntityWithAliasCalculateDirectionInRadius);
    RegisterFunction(GetRegistry(), "StimulusEntityWithAliasInEntityDirectionInRadius", Script_StimulusEntityWithAliasInEntityDirectionInRadius);
}
#endif

#ifdef Scripts_Kill
int Script_Kill(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "Kill", Script_Kill);
}
#endif

#ifdef Scripts_AI_ClearTarget
int Script_AI_ClearTarget(ScriptState*);
int Script_AI_SetPermanentTarget(ScriptState*);
int Script_AI_SetSeeThroughDynamic(ScriptState*);
int Script_QueueBrainEvent(ScriptState*);
int Script_ForceKamikaze(ScriptState*);
int Script_GoToPoint(ScriptState*);
int Script_GoToEntity(ScriptState*);
int Script_FacePoint(ScriptState*);
int Script_SendReachedPositionEvent(ScriptState*);
int Script_IsInCutscene(ScriptState*);
int Script_Bark_CharacterFound(ScriptState*);
int Script_Bark_CharacterHit(ScriptState*);
int Script_BrainEvent_Instigator(ScriptState*);
int Script_BrainEvent_Message(ScriptState*);
int Script_BrainEvent_Vector(ScriptState*);
int Script_BrainEvent_Entity(ScriptState*);
int Script_TargetSetEvent_NewTarget(ScriptState*);
int Script_TargetSetEvent_OldTarget(ScriptState*);
int Script_AIBehaviorExitEvent_BehaviorName(ScriptState*);
int Script_AIBB_GetTarget(ScriptState*);
int Script_AIBB_SetTarget(ScriptState*);
int Script_AIBB_GetReevaluateRequired(ScriptState*);
int Script_AIBB_SetReevaluateRequired(ScriptState*);
int Script_AIBB_GetRecentlyAttacked(ScriptState*);
int Script_AIBB_SetRecentlyAttacked(ScriptState*);
int Script_AIBB_GetTargetHint(ScriptState*);
int Script_AIBB_SetTargetHint(ScriptState*);
int Script_AIBB_GetRepellent(ScriptState*);
int Script_AIBB_SetRepellent(ScriptState*);
int Script_AIBB_GetAttraction(ScriptState*);
int Script_AIBB_SetAttraction(ScriptState*);
int Script_AIBB_GetStun(ScriptState*);
int Script_AIBB_SetStun(ScriptState*);
int Script_AIBB_GetCanSeePlayer(ScriptState*);
int Script_AIBB_SetCanSeePlayer(ScriptState*);
int Script_AIBB_GetMostValuedTarget(ScriptState*);
int Script_AIBB_SetMostValuedTarget(ScriptState*);
int Script_AIBB_GetCanReachMostValuedTarget(ScriptState*);
int Script_AIBB_SetCanReachMostValuedTarget(ScriptState*);
int Script_AIBB_GetLastAttackedTime(ScriptState*);
int Script_AIBB_SetLastAttackedTime(ScriptState*);
int Script_AIBB_GetKamikazeChaseStarted(ScriptState*);
int Script_AIBB_SetKamikazeChaseStarted(ScriptState*);
int Script_AIBB_GetHasChaseStarted(ScriptState*);
int Script_AIBB_SetHasChaseStarted(ScriptState*);
int Script_AIBB_GetHasScaredPlayer(ScriptState*);
int Script_AIBB_SetHasScaredPlayer(ScriptState*);
int Script_AI_GetBehaviorAttribute_Float(ScriptState*);
int Script_AI_GetBehaviorAttribute_String(ScriptState*);
int Script_AI_GetBehaviorAttribute_Int(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AI_ClearTarget", Script_AI_ClearTarget);
    RegisterFunction(GetRegistry(), "AI_SetPermanentTarget", Script_AI_SetPermanentTarget);
    RegisterFunction(GetRegistry(), "AI_SetSeeThroughDynamic", Script_AI_SetSeeThroughDynamic);
    RegisterFunction(GetRegistry(), "QueueBrainEvent", Script_QueueBrainEvent);
    RegisterFunction(GetRegistry(), "ForceKamikaze", Script_ForceKamikaze);
    RegisterFunction(GetRegistry(), "GoToPoint", Script_GoToPoint);
    RegisterFunction(GetRegistry(), "GoToEntity", Script_GoToEntity);
    RegisterFunction(GetRegistry(), "FacePoint", Script_FacePoint);
    RegisterFunction(GetRegistry(), "SendReachedPositionEvent", Script_SendReachedPositionEvent);
    RegisterFunction(GetRegistry(), "IsInCutscene", Script_IsInCutscene);
    RegisterConstant("BRAIN_GotoPoint", 0);
    RegisterConstant("BRAIN_GotoEntity", 1);
    RegisterConstant("BRAIN_FacePoint", 2);
    RegisterConstant("BRAIN_FaceEntity", 3);
    RegisterConstant("BRAIN_Explode", 4);
    RegisterConstant("BRAIN_ExplodeImmediate", 5);
    RegisterConstant("BRAIN_Tired", 6);
    RegisterConstant("BRAIN_Disable", 7);
    RegisterConstant("BRAIN_Enable", 8);
    RegisterConstant("BRAIN_BounceOffWall", 9);
    RegisterConstant("BRAIN_KamikazeInbound", 10);
    RegisterConstant("BRAIN_EnterCutscene", 11);
    RegisterConstant("BRAIN_ExitCutscene", 12);
    RegisterConstant("BRAIN_Pause", 13);
    RegisterConstant("BRAIN_Unpause", 14);
    RegisterConstant("BRAIN_CustomBehaviorOne", 15);
    RegisterConstant("BRAIN_CustomBehaviorTwo", 16);
    RegisterConstant("BRAIN_Sleep", 17);
    RegisterConstant("BRAIN_ToggleFollowEntity", 18);
    RegisterConstant("BRAIN_StartFollowEntity", 19);
    RegisterConstant("BRAIN_StopFollowEntity", 20);
    RegisterConstant("BRAIN_StartConversation", 21);
    RegisterConstant("BRAIN_StopConversation", 22);
    RegisterConstant("BRAIN_StartSelling", 23);
    RegisterConstant("BRAIN_StopSelling", 24);
    RegisterConstant("BRAIN_SetNextPatrolNode", 25);
    RegisterConstant("BRAIN_ResumePatrol", 26);
    RegisterFunction(GetRegistry(), "Bark_CharacterFound", Script_Bark_CharacterFound);
    RegisterFunction(GetRegistry(), "Bark_CharacterHit", Script_Bark_CharacterHit);
    RegisterFunction(GetRegistry(), "BrainEvent_Instigator", Script_BrainEvent_Instigator);
    RegisterFunction(GetRegistry(), "BrainEvent_Message", Script_BrainEvent_Message);
    RegisterFunction(GetRegistry(), "BrainEvent_Vector", Script_BrainEvent_Vector);
    RegisterFunction(GetRegistry(), "BrainEvent_Entity", Script_BrainEvent_Entity);
    RegisterFunction(GetRegistry(), "TargetSetEvent_NewTarget", Script_TargetSetEvent_NewTarget);
    RegisterFunction(GetRegistry(), "TargetSetEvent_OldTarget", Script_TargetSetEvent_OldTarget);
    RegisterFunction(GetRegistry(), "AIBehaviorExitEvent_BehaviorName", Script_AIBehaviorExitEvent_BehaviorName);
    RegisterConstant("AIBP_None", 0);
    RegisterConstant("AIBP_Idle", 1);
    RegisterConstant("AIBP_LowPriorityAttraction", 2);
    RegisterConstant("AIBP_RunHome", 3);
    RegisterConstant("AIBP_Patrol", 4);
    RegisterConstant("AIBP_ChaseTarget", 5);
    RegisterConstant("AIBP_AlarmResponse", 6);
    RegisterConstant("AIBP_NPCNoticePlayer", 7);
    RegisterConstant("AIBP_Greet", 8);
    RegisterConstant("AIBP_ExtractAmmo", 9);
    RegisterConstant("AIBP_Cheer", 10);
    RegisterConstant("AIBP_Meld", 11);
    RegisterConstant("AIBP_CombatStateLeave", 12);
    RegisterConstant("AIBP_AttackPriority1", 13);
    RegisterConstant("AIBP_AttackPriority2", 14);
    RegisterConstant("AIBP_Alarm", 15);
    RegisterConstant("AIBP_ReactToAnvilDrop", 16);
    RegisterConstant("AIBP_CombatStateEnter", 17);
    RegisterConstant("AIBP_EmergeFromPuddle", 18);
    RegisterConstant("AIBP_WatchTV", 19);
    RegisterConstant("AIBP_AttractAttack", 20);
    RegisterConstant("AIBP_Follow", 21);
    RegisterConstant("AIBP_FindTreasure", 22);
    RegisterConstant("AIBP_Charmed", 23);
    RegisterConstant("AIBP_Flee", 24);
    RegisterConstant("AIBP_GetBackOnMesh", 25);
    RegisterConstant("AIBP_InAir", 26);
    RegisterConstant("AIBP_Spawn", 27);
    RegisterConstant("AIBP_Knockback", 28);
    RegisterConstant("AIBP_Stunned", 29);
    RegisterConstant("AIBP_ElectroStunned", 30);
    RegisterConstant("AIBP_Blind", 31);
    RegisterConstant("AIBP_HitReaction", 32);
    RegisterConstant("AIBP_Stomped", 33);
    RegisterConstant("AIBP_AttackBoosted", 34);
    RegisterConstant("AIBP_Berserk", 35);
    RegisterConstant("AIBP_StunnedPriority2", 36);
    RegisterConstant("AIBP_TeamSwitch", 37);
    RegisterConstant("AIBP_Explode", 38);
    RegisterConstant("AIBP_FastExplode", 39);
    RegisterConstant("AIBP_Paused", 40);
    RegisterConstant("AIBP_StuckInGeometry", 41);
    RegisterConstant("AIBP_Conversation", 42);
    RegisterConstant("AIBP_ScriptedIdle", 43);
    RegisterConstant("AIBP_ScriptedMove", 44);
    RegisterConstant("AIBP_Death", 45);
    RegisterFunction(GetRegistry(), "AIBB_GetTarget", Script_AIBB_GetTarget);
    RegisterFunction(GetRegistry(), "AIBB_SetTarget", Script_AIBB_SetTarget);
    RegisterFunction(GetRegistry(), "AIBB_GetReevaluateRequired", Script_AIBB_GetReevaluateRequired);
    RegisterFunction(GetRegistry(), "AIBB_SetReevaluateRequired", Script_AIBB_SetReevaluateRequired);
    RegisterFunction(GetRegistry(), "AIBB_GetRecentlyAttacked", Script_AIBB_GetRecentlyAttacked);
    RegisterFunction(GetRegistry(), "AIBB_SetRecentlyAttacked", Script_AIBB_SetRecentlyAttacked);
    RegisterFunction(GetRegistry(), "AIBB_GetTargetHint", Script_AIBB_GetTargetHint);
    RegisterFunction(GetRegistry(), "AIBB_SetTargetHint", Script_AIBB_SetTargetHint);
    RegisterFunction(GetRegistry(), "AIBB_GetRepellent", Script_AIBB_GetRepellent);
    RegisterFunction(GetRegistry(), "AIBB_SetRepellent", Script_AIBB_SetRepellent);
    RegisterFunction(GetRegistry(), "AIBB_GetAttraction", Script_AIBB_GetAttraction);
    RegisterFunction(GetRegistry(), "AIBB_SetAttraction", Script_AIBB_SetAttraction);
    RegisterFunction(GetRegistry(), "AIBB_GetStun", Script_AIBB_GetStun);
    RegisterFunction(GetRegistry(), "AIBB_SetStun", Script_AIBB_SetStun);
    RegisterFunction(GetRegistry(), "AIBB_GetCanSeePlayer", Script_AIBB_GetCanSeePlayer);
    RegisterFunction(GetRegistry(), "AIBB_SetCanSeePlayer", Script_AIBB_SetCanSeePlayer);
    RegisterFunction(GetRegistry(), "AIBB_GetMostValuedTarget", Script_AIBB_GetMostValuedTarget);
    RegisterFunction(GetRegistry(), "AIBB_SetMostValuedTarget", Script_AIBB_SetMostValuedTarget);
    RegisterFunction(GetRegistry(), "AIBB_GetCanReachMostValuedTarget", Script_AIBB_GetCanReachMostValuedTarget);
    RegisterFunction(GetRegistry(), "AIBB_SetCanReachMostValuedTarget", Script_AIBB_SetCanReachMostValuedTarget);
    RegisterFunction(GetRegistry(), "AIBB_GetLastAttackedTime", Script_AIBB_GetLastAttackedTime);
    RegisterFunction(GetRegistry(), "AIBB_SetLastAttackedTime", Script_AIBB_SetLastAttackedTime);
    RegisterFunction(GetRegistry(), "AIBB_GetKamikazeChaseStarted", Script_AIBB_GetKamikazeChaseStarted);
    RegisterFunction(GetRegistry(), "AIBB_SetKamikazeChaseStarted", Script_AIBB_SetKamikazeChaseStarted);
    RegisterFunction(GetRegistry(), "AIBB_GetHasChaseStarted", Script_AIBB_GetHasChaseStarted);
    RegisterFunction(GetRegistry(), "AIBB_SetHasChaseStarted", Script_AIBB_SetHasChaseStarted);
    RegisterFunction(GetRegistry(), "AIBB_GetHasScaredPlayer", Script_AIBB_GetHasScaredPlayer);
    RegisterFunction(GetRegistry(), "AIBB_SetHasScaredPlayer", Script_AIBB_SetHasScaredPlayer);
    RegisterFunction(GetRegistry(), "AI_GetBehaviorAttribute_Float", Script_AI_GetBehaviorAttribute_Float);
    RegisterFunction(GetRegistry(), "AI_GetBehaviorAttribute_String", Script_AI_GetBehaviorAttribute_String);
    RegisterFunction(GetRegistry(), "AI_GetBehaviorAttribute_Int", Script_AI_GetBehaviorAttribute_Int);
}
#endif

#ifdef Scripts_AIHintEnable
void InitAIHints();
int Script_AIHintEnable(ScriptState*);
int Script_AIHintGetClosest(ScriptState*);
int Script_AIHintIsType(ScriptState*);
int Script_AIHintGetEntityOfInterest(ScriptState*);
int Script_AIHintUsed(ScriptState*);

void RegisterScripts() {
    InitAIHints();
    RegisterFunction(GetRegistry(), "AIHintEnable", Script_AIHintEnable);
    RegisterFunction(GetRegistry(), "AIHintGetClosest", Script_AIHintGetClosest);
    RegisterFunction(GetRegistry(), "AIHintIsType", Script_AIHintIsType);
    RegisterFunction(GetRegistry(), "AIHintGetEntityOfInterest", Script_AIHintGetEntityOfInterest);
    RegisterFunction(GetRegistry(), "AIHintUsed", Script_AIHintUsed);
}
#endif

#ifdef Scripts_AnimEvent_Type
int Script_AnimEvent_Type(ScriptState*);
int Script_AnimEvent(ScriptState*);
int Script_AnimVarFloat(ScriptState*);
int Script_AnimVarInt(ScriptState*);
int Script_AnimVarIntGet(ScriptState*);
int Script_AnimGetEventString(ScriptState*);
int Script_SetNPCMood(ScriptState*);
int Script_SetNPCState(ScriptState*);
void InitMap(void*, const char*);
void ReleaseMap(void*, int);
void ReleaseArray(AnimationTable*, int);
void BuildAttributes(AnimationTable*);
void BuildVariables(AnimationTable*);
void BuildEvents(AnimationTable*);

inline void InitTable(AnimationTable* table, AnimationTable*& result) {
    table->data = 0;
    result = table;
    table->size = 0;
    table->capacity = 0x80000000;
    struct Key { char value; char padding[3]; };
    Key empty;
    empty.value = 0;
    InitMap(table->map, &empty.value);
}

inline void ReleaseTable(AnimationTable* table) {
    ReleaseMap(table->map, -1);
    ReleaseArray(table, -1);
}

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "AnimEvent_Type", Script_AnimEvent_Type);
    RegisterFunction(GetRegistry(), "AnimEvent", Script_AnimEvent);
    RegisterFunction(GetRegistry(), "AnimVarFloat", Script_AnimVarFloat);
    RegisterFunction(GetRegistry(), "AnimVarInt", Script_AnimVarInt);
    RegisterFunction(GetRegistry(), "AnimVarIntGet", Script_AnimVarIntGet);
    RegisterFunction(GetRegistry(), "AnimGetEventString", Script_AnimGetEventString);
    RegisterFunction(GetRegistry(), "SetNPCMood", Script_SetNPCMood);
    RegisterFunction(GetRegistry(), "SetNPCState", Script_SetNPCState);
    struct Tables { AnimationTable events, variables, attributes; } tables;
    AnimationTable* attr;
    InitTable(&tables.attributes, attr);
    AnimationTable* vars;
    InitTable(&tables.variables, vars);
    AnimationTable* ids;
    InitTable(&tables.events, ids);
    BuildAttributes(attr);
    BuildVariables(vars);
    BuildEvents(ids);
    ReleaseTable(ids);
    ReleaseTable(vars);
    ReleaseTable(attr);
}
#endif

#ifdef Scripts_FindNearestAttraction
int Script_FindNearestAttraction(ScriptState*);
int Script_FindNearestRepelGoal(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "FindNearestAttraction", Script_FindNearestAttraction);
    RegisterFunction(GetRegistry(), "FindNearestRepelGoal", Script_FindNearestRepelGoal);
    RegisterConstant("ARP_Low", 0);
    RegisterConstant("ARP_High", 1);
}
#endif

#ifdef Scripts_GetIsQuestGiver
int Script_GetIsQuestGiver(ScriptState*);
int Script_SetIsQuestGiver(ScriptState*);
int Script_DisableAutoQuestGiver(ScriptState*);
int Script_IsAutoQuestGiverDisabled(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "GetIsQuestGiver", Script_GetIsQuestGiver);
    RegisterFunction(GetRegistry(), "SetIsQuestGiver", Script_SetIsQuestGiver);
    RegisterFunction(GetRegistry(), "DisableAutoQuestGiver", Script_DisableAutoQuestGiver);
    RegisterFunction(GetRegistry(), "IsAutoQuestGiverDisabled", Script_IsAutoQuestGiverDisabled);
    RegisterConstant("MOOD_Negative", 0);
    RegisterConstant("MOOD_Positive", 1);
    RegisterConstant("MOOD_CustomMood1", 2);
    RegisterConstant("MOOD_CustomMood2", 3);
    RegisterConstant("MOOD_CustomMood3", 4);
    RegisterConstant("MOOD_CustomMood4", 5);
    RegisterConstant("MOOD_CustomMood5", 6);
    RegisterConstant("REACTION_Negative", 0);
    RegisterConstant("REACTION_Positive", 1);
    RegisterConstant("REACTION_Shrug", 2);
    RegisterConstant("REACTION_CustomReaction1", 3);
    RegisterConstant("REACTION_CustomReaction2", 4);
    RegisterConstant("REACTION_CustomReaction3", 5);
    RegisterConstant("REACTION_CustomReaction4", 6);
    RegisterConstant("REACTION_CustomReaction5", 7);
}
#endif

#ifdef Scripts_BranchListenerThenTest
int Script_BranchListenerThenTest(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "BranchListenerThenTest", Script_BranchListenerThenTest);
}
#endif

#ifdef Scripts_PaintThinnerCounterReset
int Script_PaintThinnerCounterReset(ScriptState*);
int Script_PaintThinnerCounter_GetPaintedPercentage(ScriptState*);
int Script_PaintThinnerCounter_GetThinnedPercentage(ScriptState*);
int Script_PaintThinnerCounter_GetStatus(ScriptState*);

void RegisterScripts() {
    RegisterConstant("PTCS_Neutral", 0);
    RegisterConstant("PTCS_Paint", 1);
    RegisterConstant("PTCS_Thinner", 2);
    RegisterFunction(GetRegistry(), "PaintThinnerCounterReset", Script_PaintThinnerCounterReset);
    RegisterFunction(GetRegistry(), "PaintThinnerCounter_GetPaintedPercentage", Script_PaintThinnerCounter_GetPaintedPercentage);
    RegisterFunction(GetRegistry(), "PaintThinnerCounter_GetThinnedPercentage", Script_PaintThinnerCounter_GetThinnedPercentage);
    RegisterFunction(GetRegistry(), "PaintThinnerCounter_GetStatus", Script_PaintThinnerCounter_GetStatus);
}
#endif

#ifdef Scripts_PlayerPickup_SetPendingActivation
int Script_PlayerPickup_SetPendingActivation(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), "PlayerPickup_SetPendingActivation", Script_PlayerPickup_SetPendingActivation);
}
#endif
}
