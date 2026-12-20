// The Wii script names identify the callbacks. Each group keeps the
// original registration order and string pool offsets.
#include "ScriptRegistry.h"

extern "C" {

#ifdef Scripts_SetCombatIntensityBias
int Script_SetCombatIntensityBias(ScriptState*);
int Script_GetCombatIntensityBias(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x266, Script_SetCombatIntensityBias);
    RegisterFunction(GetRegistry(), scriptNames + 0x27D, Script_GetCombatIntensityBias);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x550, Script_HideHud);
    RegisterFunction(GetRegistry(), scriptNames + 0x558, Script_ShowHud);
    RegisterFunction(GetRegistry(), scriptNames + 0x560, Script_StartFadeOut);
    RegisterFunction(GetRegistry(), scriptNames + 0x65A, Script_StartFadeIn);
    RegisterFunction(GetRegistry(), scriptNames + 0x666, Script_StartFadeInNoHUD);
    RegisterFunction(GetRegistry(), scriptNames + 0x56D, Script_ShowReticleOnly);
    RegisterFunction(GetRegistry(), scriptNames + 0x57D, Script_HideReticleOnly);
    RegisterFunction(GetRegistry(), scriptNames + 0x677, Script_SetScriptedReticleLocation);
    RegisterFunction(GetRegistry(), scriptNames + 0x692, Script_MoveScriptedReticleLocation);
    RegisterFunction(GetRegistry(), scriptNames + 0x5EA, Script_SetReticleScriptDriven);
    RegisterFunction(GetRegistry(), scriptNames + 0x61F, Script_SetScriptedReticleType);
    RegisterFunction(GetRegistry(), scriptNames + 0x636, Script_ToggleDebugText);
    RegisterFunction(GetRegistry(), scriptNames + 0x646, Script_ToggleHudVisibility);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x1030, Script_ToggleLetterbox);
    RegisterFunction(GetRegistry(), scriptNames + 0x1040, Script_GetLetterbox);
    RegisterFunction(GetRegistry(), scriptNames + 0x104D, Script_SetLetterbox);
    RegisterFunction(GetRegistry(), scriptNames + 0x105A, Script_ZoomToLevel);
    RegisterFunction(GetRegistry(), scriptNames + 0x1066, Script_SetCameraHint);
    RegisterFunction(GetRegistry(), scriptNames + 0x1074, Script_SetCameraHintDist);
    RegisterFunction(GetRegistry(), scriptNames + 0x1086, Script_SetCameraHintYaw);
    RegisterFunction(GetRegistry(), scriptNames + 0x1097, Script_SetCameraHintPitch);
    RegisterFunction(GetRegistry(), scriptNames + 0x10AA, Script_SetCameraHintOffset);
    RegisterFunction(GetRegistry(), scriptNames + 0x10BE, Script_SetCameraHintSide);
    RegisterFunction(GetRegistry(), scriptNames + 0x10D0, Script_ClearCameraHintAll);
    RegisterFunction(GetRegistry(), scriptNames + 0x10E3, Script_ClearCameraHintDist);
    RegisterFunction(GetRegistry(), scriptNames + 0x10F7, Script_ClearCameraHintYaw);
    RegisterFunction(GetRegistry(), scriptNames + 0x110A, Script_ClearCameraHintPitch);
    RegisterFunction(GetRegistry(), scriptNames + 0x111F, Script_ClearCameraHintOffset);
    RegisterFunction(GetRegistry(), scriptNames + 0x1135, Script_ClearCameraHintSide);
    RegisterFunction(GetRegistry(), scriptNames + 0x1149, Script_ToggleCameraOcclusion);
    RegisterFunction(GetRegistry(), scriptNames + 0x115F, Script_SetSecondaryCameraTarget);
    RegisterFunction(GetRegistry(), scriptNames + 0x1178, Script_SetSecondaryCameraTargetReverse);
    RegisterFunction(GetRegistry(), scriptNames + 0x1198, Script_StartCameraPivotSnap);
    RegisterFunction(GetRegistry(), scriptNames + 0x11AD, Script_ReleaseSecondaryCameraTarget);
    RegisterFunction(GetRegistry(), scriptNames + 0x11CA, Script_StartCameraSplinePass);
    RegisterFunction(GetRegistry(), scriptNames + 0x11E0, Script_GrabCamera);
    RegisterFunction(GetRegistry(), scriptNames + 0x11EB, Script_GrabCameraNif);
    RegisterFunction(GetRegistry(), scriptNames + 0x11F9, Script_ShakeCamera);
    RegisterFunction(GetRegistry(), scriptNames + 0x1205, Script_ReleaseCamera);
    RegisterFunction(GetRegistry(), scriptNames + 0x1213, Script_RestrictCutSceneInput);
    RegisterFunction(GetRegistry(), scriptNames + 0x1229, Script_UnrestrictCutSceneInput);
    RegisterFunction(GetRegistry(), scriptNames + 0x1241, Script_ClearCutSceneStack);
    RegisterFunction(GetRegistry(), scriptNames + 0x1254, Script_SetCutSceneCameraRatio);
    RegisterFunction(GetRegistry(), scriptNames + 0x126B, Script_SetCameraAttributes);
    RegisterFunction(GetRegistry(), scriptNames + 0x127F, Script_ClearAllCameraAttributes);
    RegisterFunction(GetRegistry(), scriptNames + 0x1298, Script_ClearAllCameraAttributesTimed);
    RegisterFunction(GetRegistry(), scriptNames + 0x12B6, Script_ClearAllCameraAttributesSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x12D1, Script_ClearAllCameraAttributesTimedSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x12F1, Script_StartCameraSideScrollPass);
    RegisterFunction(GetRegistry(), scriptNames + 0x130B, Script_StartCameraSideScrollPassSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x1327, Script_CameraReset);
    RegisterFunction(GetRegistry(), scriptNames + 0x1333, Script_CameraResetSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x1341, Script_SetDefaultCameraValues);
    RegisterFunction(GetRegistry(), scriptNames + 0x1358, Script_SetCombatCameraValues);
    RegisterFunction(GetRegistry(), scriptNames + 0x136E, Script_SetTravelCameraValues);
    RegisterFunction(GetRegistry(), scriptNames + 0x1384, Script_ResetDefaultCameraValues);
    RegisterFunction(GetRegistry(), scriptNames + 0x139D, Script_ResetCombatCameraValues);
    RegisterFunction(GetRegistry(), scriptNames + 0x13B5, Script_ResetTravelCameraValues);
    RegisterFunction(GetRegistry(), scriptNames + 0x13CD, Script_SetFirstPersonCameraEnabled);
    RegisterFunction(GetRegistry(), scriptNames + 0x13E9, Script_SaveCurrentCameraOverride);
    RegisterFunction(GetRegistry(), scriptNames + 0x1403, Script_LoadSavedCameraOverride);
    RegisterFunction(GetRegistry(), scriptNames + 0x141B, Script_GetCurrentCameraOverride);
    RegisterFunction(GetRegistry(), scriptNames + 0x1434, Script_GetCameraPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x1446, Script_FreezeCamera);
    RegisterFunction(GetRegistry(), scriptNames + 0x1453, Script_SetGroundPlaneActive);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x1588, Script_GetScrapperPercent);
    RegisterFunction(GetRegistry(), scriptNames + 0x15F4, Script_GetPaladinPercent);
    RegisterFunction(GetRegistry(), scriptNames + 0x159B, Script_GetHeroPercent);
    RegisterFunction(GetRegistry(), scriptNames + 0x1606, Script_EnableGuardianSystem);
    RegisterFunction(GetRegistry(), scriptNames + 0x161B, Script_DisableGuardianSystem);
    RegisterFunction(GetRegistry(), scriptNames + 0x1631, Script_SetGuardianSystemVisible);
    RegisterFunction(GetRegistry(), scriptNames + 0x15DA, Script_PotentiallyUnhideGuardian);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x1CFE, Script_SetPlaythrough);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D0D, Script_GetPlaythrough);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D1C, Script_AddScrapperPoints);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D2E, Script_AddPaladinPoints);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D3F, Script_AddHeroPoints);
    RegisterFunction(GetRegistry(), scriptNames + 0x1BE2, Script_StartTrackingLevelScore);
    RegisterFunction(GetRegistry(), scriptNames + 0x1BFA, Script_EndTrackingLevelScore);
    RegisterFunction(GetRegistry(), scriptNames + 0x1C10, Script_DisplayLevelScore);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D4D, Script_StartTrackingCurrentLevelForScoring);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D71, Script_EndTrackingCurrentLevelForScoring);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D93, Script_StartTrackingCurrentLevelForScoringSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x1DB9, Script_EndTrackingCurrentLevelForScoringSD);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x3CEC, Script_ActivateWatchSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D00, Script_DeactivateWatchSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D16, Script_PauseWatchSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D27, Script_UnpauseWatchSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D3A, Script_ActivateTVSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D4B, Script_DeactivateTVSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D5E, Script_ActivateAnvilSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3D72, Script_DeactivateAnvilSketch);
    RegisterFunction(GetRegistry(), scriptNames + 0x3CD3, Script_RaiseCrushedByAnvilEvent);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x5288, Script_SetRobotArmAttackTypeEnabled);
    RegisterFunction(GetRegistry(), scriptNames + 0x5305, Script_RequestRobotArmSmash);
    RegisterFunction(GetRegistry(), scriptNames + 0x531A, Script_RequestRobotArmElectrocute);
    RegisterFunction(GetRegistry(), scriptNames + 0x52A5, Script_SetRobotArmAttackTypeAngleInfo);
    RegisterFunction(GetRegistry(), scriptNames + 0x52C4, Script_SetRobotArmAttackTypeDelayInfo);
    RegisterFunction(GetRegistry(), scriptNames + 0x52E3, Script_SetRobotArmAttackTypeCooldownInfo);
    RegisterFunction(GetRegistry(), scriptNames + 0x5335, Script_RequestRobotArmChangeIdle);
    RegisterFunction(GetRegistry(), scriptNames + 0x534F, Script_SetRobotArmSpotlightEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x536A, Script_SetRobotArmSpotlightStatus);
    RegisterFunction(GetRegistry(), scriptNames + 0x5385, Script_SetRobotArmSpotlightDisabled);
}
#endif

#ifdef Scripts_SetBlotTentacleThreeStayHiddenTime
int Script_SetBlotTentacleThreeStayHiddenTime(ScriptState*);
int Script_SetBlotTentacleThreeBlockerInfo(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x5729, Script_SetBlotTentacleThreeStayHiddenTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x574C, Script_SetBlotTentacleThreeBlockerInfo);
}
#endif

#ifdef Scripts_SetBoneScale
int Script_SetBoneScale(ScriptState*);
int Script_SetBoneScaleAll(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x5896, Script_SetBoneScale);
    RegisterFunction(GetRegistry(), scriptNames + 0x58A3, Script_SetBoneScaleAll);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x77D6, Script_ActivatePaintBrush);
    RegisterFunction(GetRegistry(), scriptNames + 0x77E9, Script_GetAutoTarget_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x77FE, Script_DisableAbility_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x7814, Script_EnableAbility_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x7829, Script_DisableAbilities_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x7841, Script_EnableAbilities_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x7858, Script_PlayerHasPaintThinnerAbilities);
    RegisterFunction(GetRegistry(), scriptNames + 0x7877, Script_PlayerHasPaintThinnerAbilitiesSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x7898, Script_PlayerHasSketchAbilities);
    RegisterFunction(GetRegistry(), scriptNames + 0x78B1, Script_PlayerHasSketchAbilitiesSD);
    RegisterFunction(GetRegistry(), scriptNames + 0x78CC, Script_SetStayInCombatIdle);
    RegisterFunction(GetRegistry(), scriptNames + 0x7786, Script_GetSketchCount);
    RegisterFunction(GetRegistry(), scriptNames + 0x77C0, Script_PlayerSetDripsVisible);
}
#endif

#ifdef Scripts_QueueDropdownCounter
int Script_QueueDropdownCounter(ScriptState*);
int Script_ShowDropdownCounter(ScriptState*);
int Script_HideDropdownCounter(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0xC3AA, Script_QueueDropdownCounter);
    RegisterFunction(GetRegistry(), scriptNames + 0xC3BF, Script_ShowDropdownCounter);
    RegisterFunction(GetRegistry(), scriptNames + 0xC3D3, Script_HideDropdownCounter);
}
#endif

#ifdef Scripts_GiveCollectible
int Script_GiveCollectible(ScriptState*);
int Script_HasCollectible(ScriptState*);
int Script_IncrementCollectibleCount(ScriptState*);
int Script_GivePlayerAllCollectibles(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0xE675, Script_GiveCollectible);
    RegisterFunction(GetRegistry(), scriptNames + 0xE6C9, Script_HasCollectible);
    RegisterFunction(GetRegistry(), scriptNames + 0xE6D8, Script_IncrementCollectibleCount);
    RegisterFunction(GetRegistry(), scriptNames + 0xE6AF, Script_GivePlayerAllCollectibles);
}
#endif

#ifdef Scripts_SetUnlockedExtra
int Script_SetUnlockedExtra(ScriptState*);
int Script_PlayerHasUnlockedExtra(ScriptState*);
int Script_Script_UnlockAllExtras(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0xE794, Script_SetUnlockedExtra);
    RegisterFunction(GetRegistry(), scriptNames + 0xE7A5, Script_PlayerHasUnlockedExtra);
    RegisterFunction(GetRegistry(), scriptNames + 0xE7BC, Script_Script_UnlockAllExtras);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x3F3, Script_FaceEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x3FE, Script_EnterCutscene);
    RegisterFunction(GetRegistry(), scriptNames + 0x40C, Script_ExitCutscene);
    RegisterFunction(GetRegistry(), scriptNames + 0x419, Script_PauseAllAI);
    RegisterFunction(GetRegistry(), scriptNames + 0x424, Script_UnpauseAllAI);
    RegisterFunction(GetRegistry(), scriptNames + 0x431, Script_SetLookAtTarget);
    RegisterFunction(GetRegistry(), scriptNames + 0x154, Script_AI_SetDisabled);
    RegisterFunction(GetRegistry(), scriptNames + 0x441, Script_AIBSetTetherLoc);
    RegisterFunction(GetRegistry(), scriptNames + 0x451, Script_AIBGetTetherLoc);
    RegisterAIScripts();
    RegisterRelatedScripts();
}
#endif

#ifdef Scripts_Bark
int Script_Bark(ScriptState*);
int Script_LongBark(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x2F8B, Script_Bark);
    RegisterFunction(GetRegistry(), scriptNames + 0x2F90, Script_LongBark);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x35CA, Script_GetDialogResponse);
    RegisterFunction(GetRegistry(), scriptNames + 0x35DC, Script_StartSequence);
    RegisterFunction(GetRegistry(), scriptNames + 0x35EA, Script_LoadMainMenu);
    RegisterFunction(GetRegistry(), scriptNames + 0x35F7, Script_PlayMovieInternal);
    RegisterFunction(GetRegistry(), scriptNames + 0x3609, Script_UseTurret);
    RegisterFunction(GetRegistry(), scriptNames + 0x3613, Script_UnuseTurret);
    RegisterFunction(GetRegistry(), scriptNames + 0x3523, Script_InLevelSummaryScreen);
    RegisterFunction(GetRegistry(), scriptNames + 0x361F, Script_ShowWatchParticle);
    RegisterFunction(GetRegistry(), scriptNames + 0x3631, Script_PauseMenuObjectives);
    RegisterFunction(GetRegistry(), scriptNames + 0x3645, Script_SetHudFor2D);
    RegisterFunction(GetRegistry(), scriptNames + 0x3651, Script_SetMap);
    RegisterFunction(GetRegistry(), scriptNames + 0x35B8, Script_SetTicketsVisible);
}
#endif

#ifdef Scripts_InitGlobal
int Script_InitGlobal(ScriptState*);
int Script_SetGlobal(ScriptState*);
int Script_GetGlobal(ScriptState*);
int Script_SaveQuestGlobal(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x3B2F, Script_InitGlobal);
    RegisterFunction(GetRegistry(), scriptNames + 0x3B3A, Script_SetGlobal);
    RegisterFunction(GetRegistry(), scriptNames + 0x3B44, Script_GetGlobal);
    RegisterFunction(GetRegistry(), scriptNames + 0x3B4E, Script_SaveQuestGlobal);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x4004, Script_TimerAddTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x4011, Script_TimerSetTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x401E, Script_TimerGetTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x402B, Script_TimerGetState);
    RegisterFunction(GetRegistry(), scriptNames + 0x4039, Script_TimerStart);
    RegisterFunction(GetRegistry(), scriptNames + 0x4044, Script_TimerPause);
    RegisterFunction(GetRegistry(), scriptNames + 0x404F, Script_TimerUnpause);
    RegisterFunction(GetRegistry(), scriptNames + 0x405C, Script_TimerStop);
}
#endif

#ifdef Scripts_ObjectiveNew
int Script_ObjectiveNew(ScriptState*);
int Script_ObjectiveIncrement(ScriptState*);
int Script_ObjectiveComplete(ScriptState*);
int Script_ObjectiveClear(ScriptState*);
int Script_ObjectiveClearAll(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x61D4, Script_ObjectiveNew);
    RegisterFunction(GetRegistry(), scriptNames + 0x61E1, Script_ObjectiveIncrement);
    RegisterFunction(GetRegistry(), scriptNames + 0x61F4, Script_ObjectiveComplete);
    RegisterFunction(GetRegistry(), scriptNames + 0x6206, Script_ObjectiveClear);
    RegisterFunction(GetRegistry(), scriptNames + 0x6215, Script_ObjectiveClearAll);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x6CBE, Script_Enable);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CC5, Script_Disable);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CCD, Script_EnableMotion);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CDA, Script_DisableMotion);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E73, Script_EnableMotion_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E87, Script_DisableMotion_Player);
    RegisterFunction(GetRegistry(), scriptNames + 0x3568, Script_Hide);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CE8, Script_Unhide);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CEF, Script_IsHidden);
    RegisterFunction(GetRegistry(), scriptNames + 0x3563, Script_Show);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D09, Script_Trigger);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CAA, Script_Reverse);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CB2, Script_SetReversed);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D11, Script_SetSpeed);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D1A, Script_SetSplineFollowerInitialSpeed);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D38, Script_SetRotatorMaxSpeed);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D4B, Script_SetShooterSpeed);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D5B, Script_SetTarget);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D73, Script_SetDeliveryMethod);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D65, Script_SetSpawnDelay);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E9C, Script_StartCamControl);
    RegisterFunction(GetRegistry(), scriptNames + 0x6EAC, Script_StopCamControl);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D85, Script_StartRotateToPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x6D9B, Script_StopRotateToPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x6DB0, Script_InstantRotateToPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x6CF8, Script_SetVulnerability);
    RegisterFunction(GetRegistry(), scriptNames + 0x6DED, Script_SetPercentGameSpeed);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C4F, Script_SetConstraintEntities);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C26, Script_ZeroCharacterVelocity);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C3C, Script_SetPhysicsVelocity);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C93, Script_ApplyForce);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C9E, Script_ApplyTorque);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C72, Script_ApplyImpulse);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C65, Script_LaunchEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C7F, Script_ApplyAngularImpulse);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E21, Script_GetConstraintEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x6EBB, Script_GetDistanceBetweenEntities);
    RegisterFunction(GetRegistry(), scriptNames + 0x6ED6, Script_GetPropertyFloat);
    RegisterFunction(GetRegistry(), scriptNames + 0x6EE7, Script_GetPropertyBool);
    RegisterFunction(GetRegistry(), scriptNames + 0x6EF7, Script_GetPropertyInt);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F06, Script_GetPropertyString);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F18, Script_GetPropertyVector);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F2A, Script_GetPropertyEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E01, Script_GetElementCount);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F3C, Script_SetPropertyFloat);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F4D, Script_SetPropertyBool);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F5D, Script_SetPropertyInt);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F6C, Script_SetPropertyString);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F7E, Script_SetPropertyVector);
    RegisterFunction(GetRegistry(), scriptNames + 0x6F90, Script_SetPropertyEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E11, Script_SetElementCount);
    RegisterFunction(GetRegistry(), scriptNames + 0x6C08, Script_AdjustJigsawAmmoSpawnPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E57, Script_SetAppCulled);
    RegisterFunction(GetRegistry(), scriptNames + 0x6E64, Script_ClearAppCulled);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x749D, Script__self);
    RegisterFunction(GetRegistry(), scriptNames + 0x74A3, Script__activator);
    RegisterFunction(GetRegistry(), scriptNames + 0x74AE, Script__prev_trigger);
    RegisterFunction(GetRegistry(), scriptNames + 0x74BC, Script_Event_Instigator);
    RegisterFunction(GetRegistry(), scriptNames + 0x74CD, Script_Event_Activator);
    RegisterFunction(GetRegistry(), scriptNames + 0x74DD, Script_GetGameTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x74E9, Script_GetElapsedTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x74F8, Script_PauseGame);
    RegisterFunction(GetRegistry(), scriptNames + 0x7502, Script_GetTicketCount);
    RegisterFunction(GetRegistry(), scriptNames + 0x7511, Script_ResetTicketCount);
    RegisterFunction(GetRegistry(), scriptNames + 0x7522, Script_IsPlayer);
    RegisterFunction(GetRegistry(), scriptNames + 0x752B, Script_IsAlive);
    RegisterFunction(GetRegistry(), scriptNames + 0x7533, Script_IsValidHandle);
    RegisterFunction(GetRegistry(), scriptNames + 0x7541, Script_CreateEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x754E, Script_DestroyEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x755C, Script_GetEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x7566, Script_GetName);
    RegisterFunction(GetRegistry(), scriptNames + 0x756E, Script__player);
    RegisterFunction(GetRegistry(), scriptNames + 0x7576, Script_GetPlayer);
    RegisterFunction(GetRegistry(), scriptNames + 0x7580, Script_IsCharacter);
    RegisterFunction(GetRegistry(), scriptNames + 0x758C, Script_GetCamera);
    RegisterFunction(GetRegistry(), scriptNames + 0x7596, Script_Exists);
    RegisterFunction(GetRegistry(), scriptNames + 0x759D, Script_GetPropertyScalar);
    RegisterFunction(GetRegistry(), scriptNames + 0x75AF, Script_GetConfigVariableString);
    RegisterFunction(GetRegistry(), scriptNames + 0x75C7, Script_GetConfigVariableBool);
    RegisterFunction(GetRegistry(), scriptNames + 0x75DD, Script_GetConfigVariableFloat);
    RegisterFunction(GetRegistry(), scriptNames + 0x75F4, Script_SetConfigVariableString);
    RegisterFunction(GetRegistry(), scriptNames + 0x760C, Script_GetObjectType);
    RegisterFunction(GetRegistry(), scriptNames + 0x719A, Script_BaseEvent_Type);
    RegisterFunction(GetRegistry(), scriptNames + 0x761A, Script_SetTransformation);
    RegisterFunction(GetRegistry(), scriptNames + 0x762C, Script_MoveToEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x7639, Script_TeleportToEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x764A, Script_GetPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x7656, Script_GetVelocity);
    RegisterFunction(GetRegistry(), scriptNames + 0x7662, Script_GetFacing);
    RegisterFunction(GetRegistry(), scriptNames + 0x766C, Script_GetUp);
    RegisterFunction(GetRegistry(), scriptNames + 0x7672, Script_GetLeft);
    RegisterFunction(GetRegistry(), scriptNames + 0x767A, Script_SetFacing);
    RegisterFunction(GetRegistry(), scriptNames + 0x7684, Script_GetVisualScale);
    RegisterFunction(GetRegistry(), scriptNames + 0x7693, Script_SetVisualScale);
    RegisterFunction(GetRegistry(), scriptNames + 0x76A2, Script_GetHeading);
    RegisterFunction(GetRegistry(), scriptNames + 0x76AD, Script_SetHeading);
    RegisterFunction(GetRegistry(), scriptNames + 0x76B8, Script_GetHeadingToTarget);
    RegisterFunction(GetRegistry(), scriptNames + 0x76CB, Script_GetHeadingToPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0x76E0, Script_NotifyKamikazeJump);
    RegisterFunction(GetRegistry(), scriptNames + 0x734D, Script_AdvanceBossStage);
    RegisterFunction(GetRegistry(), scriptNames + 0x72D2, Script_GetWasQuitGame);
    RegisterFunction(GetRegistry(), scriptNames + 0x72EF, Script_GetWasEndGame);
    RegisterFunction(GetRegistry(), scriptNames + 0x72E1, Script_SetEndingGame);
    RegisterFunction(GetRegistry(), scriptNames + 0x730F, Script_FireUser1);
    RegisterFunction(GetRegistry(), scriptNames + 0x7319, Script_FireUser2);
    RegisterFunction(GetRegistry(), scriptNames + 0x7323, Script_FireUser3);
    RegisterFunction(GetRegistry(), scriptNames + 0x732D, Script_FireUser4);
    RegisterFunction(GetRegistry(), scriptNames + 0x72FD, Script_BuildConfig);
    RegisterFunction(GetRegistry(), scriptNames + 0x76F3, Script_Print);
    RegisterFunction(GetRegistry(), scriptNames + 0x76F9, Script_Openfile);
    RegisterFunction(GetRegistry(), scriptNames + 0x7702, Script_Display);
    RegisterFunction(GetRegistry(), scriptNames + 0x770A, Script_DialogBox);
    RegisterFunction(GetRegistry(), scriptNames + 0x7714, Script_DialogBoxNoPause);
    RegisterFunction(GetRegistry(), scriptNames + 0x7725, Script_YesNoDialogBox);
    RegisterFunction(GetRegistry(), scriptNames + 0x7734, Script_YesNoDialogBoxNoPause);
    RegisterFunction(GetRegistry(), scriptNames + 0x774A, Script_DialogBoxAdvanced);
    RegisterFunction(GetRegistry(), scriptNames + 0x775C, Script_DialogBoxAdvancedNoPause);
    RegisterFunction(GetRegistry(), scriptNames + 0x7775, Script_FireThread);
    RegisterFunction(GetRegistry(), scriptNames + 0x7780, Script_ForEachEntityInGroup);
    RegisterFunction(GetRegistry(), scriptNames + 0x7795, Script_ForEachEntityInPrefab);
    RegisterFunction(GetRegistry(), scriptNames + 0x7376, Script_GetEntityGroupSize);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x81A3, Script_ForcePainted);
    RegisterFunction(GetRegistry(), scriptNames + 0x81B0, Script_ForceSketched);
    RegisterFunction(GetRegistry(), scriptNames + 0x81BE, Script_ForcePaintedPop);
    RegisterFunction(GetRegistry(), scriptNames + 0x81CE, Script_ForceSketchedPop);
    RegisterFunction(GetRegistry(), scriptNames + 0x81DF, Script_PaintExplode);
    RegisterFunction(GetRegistry(), scriptNames + 0x8215, Script_ThinnerExplode);
    RegisterFunction(GetRegistry(), scriptNames + 0x8224, Script_CSGOnPhantom);
    RegisterFunction(GetRegistry(), scriptNames + 0x8231, Script_CSGOperation);
}
#endif

#ifdef Scripts_FireSequencesOnRole
int Script_FireSequencesOnRole(ScriptState*);
int Script_FireSequence(ScriptState*);
int Script_ForceSequence(ScriptState*);
int Script_StopConversation(ScriptState*);
int Script_SetCharacterInConversation(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x855E, Script_FireSequencesOnRole);
    RegisterFunction(GetRegistry(), scriptNames + 0x8572, Script_FireSequence);
    RegisterFunction(GetRegistry(), scriptNames + 0x857F, Script_ForceSequence);
    RegisterFunction(GetRegistry(), scriptNames + 0x858D, Script_StopConversation);
    RegisterFunction(GetRegistry(), scriptNames + 0x859E, Script_SetCharacterInConversation);
}
#endif

#ifdef Scripts_AddPaintAmmo
int Script_AddPaintAmmo(ScriptState*);
int Script_AddThinnerAmmo(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x110E, Script_AddPaintAmmo);
    RegisterFunction(GetRegistry(), scriptNames + 0x111B, Script_AddThinnerAmmo);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x4C2F, Script_AnimGBSequence);
    RegisterFunction(GetRegistry(), scriptNames + 0x4C3E, Script_AnimGBReset);
    RegisterFunction(GetRegistry(), scriptNames + 0x4C4A, Script_AnimGBSetIdle);
    RegisterFunction(GetRegistry(), scriptNames + 0x4C58, Script_AnimGBGetIdle);
    RegisterFunction(GetRegistry(), scriptNames + 0x4C66, Script_AnimGBSequenceEndedName);
    RegisterFunction(GetRegistry(), scriptNames + 0x4C7E, Script_AnimGBSequenceGetSequenceDuration);
}
#endif

#ifdef Scripts_GetActiveWeapon
int Script_GetActiveWeapon(ScriptState*);
int Script_GetEmptyWeapon(ScriptState*);
int Script_SetActiveWeapon(ScriptState*);
int Script_SetActiveWeaponByName(ScriptState*);
int Script_ChooseBestWeapon(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x4D6D, Script_GetActiveWeapon);
    RegisterFunction(GetRegistry(), scriptNames + 0x4D7D, Script_GetEmptyWeapon);
    RegisterFunction(GetRegistry(), scriptNames + 0x4D8C, Script_SetActiveWeapon);
    RegisterFunction(GetRegistry(), scriptNames + 0x4D9C, Script_SetActiveWeaponByName);
    RegisterFunction(GetRegistry(), scriptNames + 0x4DB2, Script_ChooseBestWeapon);
}
#endif

#ifdef Scripts_MultiPosSoundStart
int Script_MultiPosSoundStart(ScriptState*);
int Script_MultiPosSoundStop(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x504F, Script_MultiPosSoundStart);
    RegisterFunction(GetRegistry(), scriptNames + 0x5062, Script_MultiPosSoundStop);
}
#endif

#ifdef Scripts_AIController_SetDisabled
int Script_AIController_SetDisabled(ScriptState*);
int Script_AI_SetLookAtRadius(ScriptState*);
int Script_ClearNextPatrolNode(ScriptState*);
int Script_SetNextPatrolNode(ScriptState*);
int Script_ResumePatrol(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x51DD, Script_AIController_SetDisabled);
    RegisterFunction(GetRegistry(), scriptNames + 0x5258, Script_AI_SetLookAtRadius);
    RegisterFunction(GetRegistry(), scriptNames + 0x5225, Script_ClearNextPatrolNode);
    RegisterFunction(GetRegistry(), scriptNames + 0x5239, Script_SetNextPatrolNode);
    RegisterFunction(GetRegistry(), scriptNames + 0x524B, Script_ResumePatrol);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x58B2, Script_SetExternalVelocity);
    RegisterFunction(GetRegistry(), scriptNames + 0x579A, Script_LandEvent_HighVelocity);
    RegisterFunction(GetRegistry(), scriptNames + 0x58C6, Script_FallFromAir);
    RegisterFunction(GetRegistry(), scriptNames + 0x58D2, Script_DriveMotionWithPhysics);
    RegisterFunction(GetRegistry(), scriptNames + 0x58E9, Script_KillAIAndRescuePlayer);
    RegisterFunction(GetRegistry(), scriptNames + 0x58FF, Script_AllowJumpBoost);
    RegisterFunction(GetRegistry(), scriptNames + 0x590E, Script_AllowMoveBackwards);
    RegisterFunction(GetRegistry(), scriptNames + 0x5921, Script_EndHindrance);
    RegisterFunction(GetRegistry(), scriptNames + 0x592E, Script_EnableMovementInput);
    RegisterFunction(GetRegistry(), scriptNames + 0x5942, Script_DisableMovementInput);
    RegisterFunction(GetRegistry(), scriptNames + 0x5957, Script_SetOverrideTurnRate);
    RegisterFunction(GetRegistry(), scriptNames + 0x596B, Script_ResetOverrideTurnRate);
}
#endif

#ifdef Scripts_GetChildEntityByName
int Script_GetChildEntityByName(ScriptState*);
int Script_GetChildEntityByIndex(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x5CDD, Script_GetChildEntityByName);
    RegisterFunction(GetRegistry(), scriptNames + 0x5CF2, Script_GetChildEntityByIndex);
}
#endif

#ifdef Scripts_DisableComponent
int Script_DisableComponent(ScriptState*);
int Script_EnableComponent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x5D18, Script_DisableComponent);
    RegisterFunction(GetRegistry(), scriptNames + 0x5D08, Script_EnableComponent);
}
#endif

#ifdef Scripts_StartEmitterByName
int Script_StartEmitterByName(ScriptState*);
int Script_StopEmitterByName(ScriptState*);
int Script_StartEmitterByNameFireForget(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x6432, Script_StartEmitterByName);
    RegisterFunction(GetRegistry(), scriptNames + 0x6445, Script_StopEmitterByName);
    RegisterFunction(GetRegistry(), scriptNames + 0x6457, Script_StartEmitterByNameFireForget);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x65CD, Script_AudioPostEventOn);
    RegisterFunction(GetRegistry(), scriptNames + 0x65DE, Script_AudioPostEventOnWiiRemote);
    RegisterFunction(GetRegistry(), scriptNames + 0x65F8, Script_AudioStopPlaying);
    RegisterFunction(GetRegistry(), scriptNames + 0x6609, Script_AudioStopPlayingOn);
    RegisterFunction(GetRegistry(), scriptNames + 0x661C, Script_AudioStopPlayingAll);
    RegisterFunction(GetRegistry(), scriptNames + 0x6630, Script_AudioSetParameter);
    RegisterFunction(GetRegistry(), scriptNames + 0x6642, Script_AudioSetSwitch);
    RegisterFunction(GetRegistry(), scriptNames + 0x6651, Script_AudioSetState);
    RegisterFunction(GetRegistry(), scriptNames + 0x665F, Script_MakeNoticeableNoise);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x68B5, Script_Damage);
    RegisterFunction(GetRegistry(), scriptNames + 0x68BC, Script_SetHealth);
    RegisterFunction(GetRegistry(), scriptNames + 0x68C6, Script_GetHealth);
    RegisterFunction(GetRegistry(), scriptNames + 0x68D0, Script_GetLives);
    RegisterFunction(GetRegistry(), scriptNames + 0x68D9, Script_SetLives);
    RegisterFunction(GetRegistry(), scriptNames + 0x68E2, Script_AddLife);
    RegisterFunction(GetRegistry(), scriptNames + 0x68EA, Script_SubtractLife);
    RegisterFunction(GetRegistry(), scriptNames + 0x681E, Script_DamageEvent_Instigator);
    RegisterFunction(GetRegistry(), scriptNames + 0x6835, Script_DamageEvent_Source);
    RegisterFunction(GetRegistry(), scriptNames + 0x6848, Script_DamageEvent_EffectiveAmount);
    RegisterFunction(GetRegistry(), scriptNames + 0x6864, Script_DamageEvent_HasStimulusType);
    RegisterFunction(GetRegistry(), scriptNames + 0x6880, Script_DamageEvent_SourceStimulusAlias);
    RegisterFunction(GetRegistry(), scriptNames + 0x68A0, Script_DeathEvent_DeathType);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x311, Script_AddItem);
    RegisterFunction(GetRegistry(), scriptNames + 0x319, Script_RemoveItem);
    RegisterFunction(GetRegistry(), scriptNames + 0x324, Script_SetItemCount);
    RegisterFunction(GetRegistry(), scriptNames + 0x331, Script_HasItem);
    RegisterFunction(GetRegistry(), scriptNames + 0x339, Script_SetPaintMax);
    RegisterFunction(GetRegistry(), scriptNames + 0x345, Script_SetThinnerMax);
    RegisterFunction(GetRegistry(), scriptNames + 0x353, Script_GetMaxTickets);
}
#endif

#ifdef Scripts_GetRelativePrefabEntity
int Script_GetRelativePrefabEntity(ScriptState*);
int Script_GetPrefabData(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x933, Script_GetRelativePrefabEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x94B, Script_GetPrefabData);
}
#endif

#ifdef Scripts_SetParentEntity
int Script_SetParentEntity(ScriptState*);
int Script_SetParent(ScriptState*);
int Script_ClearParent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0xE20, Script_SetParentEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0xE30, Script_SetParent);
    RegisterFunction(GetRegistry(), scriptNames + 0xE3A, Script_ClearParent);
}
#endif

#ifdef Scripts_SetBoolValue
int Script_SetBoolValue(ScriptState*);
int Script_SetBoolValueThenTest(ScriptState*);
int Script_ToggleBool(ScriptState*);
int Script_ToggleBoolThenTest(ScriptState*);
int Script_BoolThenTest(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0xFEB, Script_SetBoolValue);
    RegisterFunction(GetRegistry(), scriptNames + 0xFF8, Script_SetBoolValueThenTest);
    RegisterFunction(GetRegistry(), scriptNames + 0x100D, Script_ToggleBool);
    RegisterFunction(GetRegistry(), scriptNames + 0x1018, Script_ToggleBoolThenTest);
    RegisterFunction(GetRegistry(), scriptNames + 0x102B, Script_BoolThenTest);
}
#endif

#ifdef Scripts_TestCaseValue
int Script_TestCaseValue(ScriptState*);
int Script_PickCaseRandom(ScriptState*);
int Script_PickCaseRandomShuffle(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x1121, Script_TestCaseValue);
    RegisterFunction(GetRegistry(), scriptNames + 0x112F, Script_PickCaseRandom);
    RegisterFunction(GetRegistry(), scriptNames + 0x113E, Script_PickCaseRandomShuffle);
}
#endif

#ifdef Scripts_SetCompareValue
int Script_SetCompareValue(ScriptState*);
int Script_SetCompareValueThenCompare(ScriptState*);
int Script_SetInitialValue(ScriptState*);
int Script_Compare(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x11F7, Script_SetCompareValue);
    RegisterFunction(GetRegistry(), scriptNames + 0x1207, Script_SetCompareValueThenCompare);
    RegisterFunction(GetRegistry(), scriptNames + 0x1222, Script_SetInitialValue);
    RegisterFunction(GetRegistry(), scriptNames + 0x1232, Script_Compare);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x1347, Script_CounterAdd);
    RegisterFunction(GetRegistry(), scriptNames + 0x1352, Script_CounterSubtract);
    RegisterFunction(GetRegistry(), scriptNames + 0x1362, Script_CounterMultiply);
    RegisterFunction(GetRegistry(), scriptNames + 0x1372, Script_CounterDivide);
    RegisterFunction(GetRegistry(), scriptNames + 0x1380, Script_CounterSetValue);
    RegisterFunction(GetRegistry(), scriptNames + 0x1390, Script_CounterSetValueNoFire);
    RegisterFunction(GetRegistry(), scriptNames + 0x13A6, Script_CounterSetMinValue);
    RegisterFunction(GetRegistry(), scriptNames + 0x13B9, Script_CounterSetMaxValue);
}
#endif

#ifdef Scripts_RelayEnable
int Script_RelayEnable(ScriptState*);
int Script_RelayDisable(ScriptState*);
int Script_RelayToggle(ScriptState*);
int Script_RelayTrigger(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x1447, Script_RelayEnable);
    RegisterFunction(GetRegistry(), scriptNames + 0x1453, Script_RelayDisable);
    RegisterFunction(GetRegistry(), scriptNames + 0x1460, Script_RelayToggle);
    RegisterFunction(GetRegistry(), scriptNames + 0x146C, Script_RelayTrigger);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x15D6, Script_TimerEnable);
    RegisterFunction(GetRegistry(), scriptNames + 0x15E2, Script_TimerDisable);
    RegisterFunction(GetRegistry(), scriptNames + 0x15EF, Script_TimerToggle);
    RegisterFunction(GetRegistry(), scriptNames + 0x15FB, Script_TimerForceFire);
    RegisterFunction(GetRegistry(), scriptNames + 0x160A, Script_TimerSetInterval);
    RegisterFunction(GetRegistry(), scriptNames + 0x161B, Script_TimerReset);
    RegisterFunction(GetRegistry(), scriptNames + 0x1626, Script_TimerSetMinRandomInterval);
    RegisterFunction(GetRegistry(), scriptNames + 0x1640, Script_TimerSetMaxRandomInterval);
}
#endif

#ifdef Scripts_StartEmitters
int Script_StartEmitters(ScriptState*);
int Script_StopEmitters(ScriptState*);
int Script_SetEmitterSpawnRate(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x1D01, Script_StartEmitters);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D0F, Script_StopEmitters);
    RegisterFunction(GetRegistry(), scriptNames + 0x1D1C, Script_SetEmitterSpawnRate);
}
#endif

#ifdef Scripts_ActivateForces
int Script_ActivateForces(ScriptState*);
int Script_DeactivateForces(ScriptState*);
int Script_AddAffectedEntity(ScriptState*);
int Script_RemoveAffectedEntity(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x216E, Script_ActivateForces);
    RegisterFunction(GetRegistry(), scriptNames + 0x217D, Script_DeactivateForces);
    RegisterFunction(GetRegistry(), scriptNames + 0x218E, Script_AddAffectedEntity);
    RegisterFunction(GetRegistry(), scriptNames + 0x21A0, Script_RemoveAffectedEntity);
}
#endif

#ifdef Scripts_Jigsaw_GetPercentagePainted
int Script_Jigsaw_GetPercentagePainted(ScriptState*);
int Script_JigsawStateChangedEvent_Position(ScriptState*);
int Script_JigsawStateChangedEvent_AmmoType(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x2363, Script_Jigsaw_GetPercentagePainted);
    RegisterFunction(GetRegistry(), scriptNames + 0x237F, Script_JigsawStateChangedEvent_Position);
    RegisterFunction(GetRegistry(), scriptNames + 0x23A0, Script_JigsawStateChangedEvent_AmmoType);
}
#endif

#ifdef Scripts_SetCharacterWantsCollisionEventsSet
int Script_SetCharacterWantsCollisionEventsSet(ScriptState*);
int Script_SetEntitiesToNotCollide(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x26AE, Script_SetCharacterWantsCollisionEventsSet);
    RegisterFunction(GetRegistry(), scriptNames + 0x26D2, Script_SetEntitiesToNotCollide);
}
#endif

#ifdef Scripts_CanEntitiesCollide
int Script_CanEntitiesCollide(ScriptState*);
int Script_RemovePhysicsFromWorld(ScriptState*);
int Script_AddPhysicsToWorld(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x280E, Script_CanEntitiesCollide);
    RegisterFunction(GetRegistry(), scriptNames + 0x285E, Script_RemovePhysicsFromWorld);
    RegisterFunction(GetRegistry(), scriptNames + 0x2875, Script_AddPhysicsToWorld);
}
#endif

#ifdef Scripts_ProjectileComponent_CalculateLobVelocity
int Script_ProjectileComponent_CalculateLobVelocity(ScriptState*);
int Script_ProjectileComponent_CalculateLobVelocityTimed(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x3256, Script_ProjectileComponent_CalculateLobVelocity);
    RegisterFunction(GetRegistry(), scriptNames + 0x32B2, Script_ProjectileComponent_CalculateLobVelocityTimed);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x2DD, Script_SetR3MTColorReg);
    RegisterFunction(GetRegistry(), scriptNames + 0x2ED, Script_SetR3MTConstReg);
    RegisterFunction(GetRegistry(), scriptNames + 0x2FD, Script_SetR3MTColorRegOnSubGraph);
    RegisterFunction(GetRegistry(), scriptNames + 0x317, Script_SetR3MTConstRegOnSubGraph);
    RegisterFunction(GetRegistry(), scriptNames + 0x34C, Script_SetR3MTConstRegAlpha);
    RegisterFunction(GetRegistry(), scriptNames + 0x331, Script_SetR3MTOverrideTransparent);
    RegisterFunction(GetRegistry(), scriptNames + 0x376, Script_SetR3MTLockAnimation);
    RegisterFunction(GetRegistry(), scriptNames + 0x38B, Script_SetR3MTUnlockAnimation);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x5CD, Script_BeginFogChanges);
    RegisterFunction(GetRegistry(), scriptNames + 0x5DD, Script_SetFogEnable);
    RegisterFunction(GetRegistry(), scriptNames + 0x5EA, Script_SetFogColor);
    RegisterFunction(GetRegistry(), scriptNames + 0x5F6, Script_SetFogStart);
    RegisterFunction(GetRegistry(), scriptNames + 0x602, Script_SetFogEnd);
    RegisterFunction(GetRegistry(), scriptNames + 0x60C, Script_SetFogType);
    RegisterFunction(GetRegistry(), scriptNames + 0x617, Script_EndFogChanges);
    RegisterFunction(GetRegistry(), scriptNames + 0x625, Script_ActivateFog);
    RegisterFunction(GetRegistry(), scriptNames + 0x631, Script_ActivateBloom);
}
#endif

#ifdef Scripts_SetShadowScale
int Script_SetShadowScale(ScriptState*);
int Script_RestoreShadowScale(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x939, Script_SetShadowScale);
    RegisterFunction(GetRegistry(), scriptNames + 0x948, Script_RestoreShadowScale);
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
    RegisterFunction(GetRegistry(), scriptNames + 0xB0B, Script_Shooter_DropBombs);
    RegisterFunction(GetRegistry(), scriptNames + 0xB1D, Script_Shooter_PrepareProjectiles);
    RegisterFunction(GetRegistry(), scriptNames + 0xB38, Script_Shooter_LaunchProjectiles);
    RegisterFunction(GetRegistry(), scriptNames + 0xB52, Script_Shooter_RemoveProjectiles);
    RegisterFunction(GetRegistry(), scriptNames + 0xB6C, Script_Shooter_SetTargetPoint);
    RegisterFunction(GetRegistry(), scriptNames + 0xB83, Script_Shooter_ClearTargetPoint);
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
    RegisterFunction(GetRegistry(), scriptNames + 0xD58, Script_SplineFollower_HasSplinePath);
    RegisterFunction(GetRegistry(), scriptNames + 0xD3D, Script_SplineFollower_SetDisabled);
    RegisterFunction(GetRegistry(), scriptNames + 0xCFD, Script_SplineFollower_TeleportToKnot);
    RegisterFunction(GetRegistry(), scriptNames + 0xD1B, Script_SplineFollower_TeleportToPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0xD75, Script_SplineFollower_ClearDeadEndFlag);
    RegisterFunction(GetRegistry(), scriptNames + 0xD95, Script_SplineFollower_StopAtPosition);
    RegisterFunction(GetRegistry(), scriptNames + 0xDB3, Script_SplineFollower_ClearStopPosition);
}
#endif

#ifdef Scripts_SplineKnotComponent_GetNextSplineKnot
int Script_SplineKnotComponent_GetNextSplineKnot(ScriptState*);
int Script_SplineKnotComponent_SetBranchProbability(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0xF1F, Script_SplineKnotComponent_GetNextSplineKnot);
    RegisterFunction(GetRegistry(), scriptNames + 0xF45, Script_SplineKnotComponent_SetBranchProbability);
}
#endif

#ifdef Scripts_IsOpponent
int Script_IsOpponent(ScriptState*);
int Script_SetCurrentTeam(ScriptState*);
int Script_GetCurrentTeam(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x13A7, Script_IsOpponent);
    RegisterFunction(GetRegistry(), scriptNames + 0x13B2, Script_SetCurrentTeam);
    RegisterFunction(GetRegistry(), scriptNames + 0x13C1, Script_GetCurrentTeam);
}
#endif

#ifdef Scripts_ForceSpawn
int Script_ForceSpawn(ScriptState*);
int Script_ForceSpawnThenParent(ScriptState*);

void RegisterScripts() {
    RegisterFunction(GetRegistry(), scriptNames + 0x1410, Script_ForceSpawn);
    RegisterFunction(GetRegistry(), scriptNames + 0x141B, Script_ForceSpawnThenParent);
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
    RegisterFunction(GetRegistry(), scriptNames + 0x208B, Script_FireWeapon);
    RegisterFunction(GetRegistry(), scriptNames + 0x2096, Script_StopFiringWeapon);
    RegisterFunction(GetRegistry(), scriptNames + 0x20A7, Script_GetTurnAroundTime);
    RegisterFunction(GetRegistry(), scriptNames + 0x20B9, Script_GetShotsLeft);
    RegisterFunction(GetRegistry(), scriptNames + 0x20C6, Script_AddShotsToWeapon);
    RegisterFunction(GetRegistry(), scriptNames + 0x20D7, Script_GetMinRange);
    RegisterFunction(GetRegistry(), scriptNames + 0x20E3, Script_GetMaxRange);
    RegisterFunction(GetRegistry(), scriptNames + 0x20EF, Script_GetMinAngle);
    RegisterFunction(GetRegistry(), scriptNames + 0x20FB, Script_GetMaxAngle);
}
#endif
}
