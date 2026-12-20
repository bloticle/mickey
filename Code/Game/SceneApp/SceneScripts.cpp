#include "Entities/EntityProperties.h"
#include "Scripting/ScriptArgs.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/Transform.h"

struct SceneList;
struct ZoneManager;
struct Renderer;
struct EntityDirectory;
struct MetricManager;
struct SceneApp {
    char unknown00[0xC0];
    char scenes[0x122E8];
    Renderer* renderer;
    char unknown123AC[0x20];
    ZoneManager* zones;
    char unknown123D0[0x111];
    bool cleanLoad, hardLoad, loadingSave;
};
struct GameClock {
    char unknown00[0x40];
    float time;
};
struct AudioCommands {
    unsigned short mute[5];
    unsigned short unmuteAll[11];
};

extern "C" {
extern int expectedArgs;
extern SceneApp* app;
extern EntityDirectory* directory;
extern MetricManager* metrics;
extern GameClock* clock;
extern const float epsilon;
extern AudioCommands commands;
extern unsigned audio;
void SetAudioState(const unsigned short*, unsigned, unsigned, unsigned, unsigned);
void UpdatePins(SceneApp*);
void RestartLevel(SceneApp*);
void StoreEndgameData(SceneApp*);
int FixedString_Length(const Name*);
unsigned LevelID(const char*);
void TransitionToLevel(SceneApp*, unsigned, unsigned, unsigned);
void StreamZones(ZoneManager*, const char*, unsigned, unsigned);
void StreamInterior(SceneApp*, const Name&);
void ActivateScene(void*, const Name&);
void DeactivateScene(void*, const Name&);
void DrawSilhouettes(Renderer*, bool);
void LoadPrimary(SceneApp*);
void LoadAlternate(SceneApp*);
void BeginWait(SceneApp*, unsigned);
int YieldScript(ScriptState*, int);
void PushFloat(ScriptArgs*, float);
void CreateMetric(MetricManager*, const char*, JPSGeneralEntity*, unsigned, unsigned);
Handle FindNamedHandle(EntityDirectory*, const Name&);
void GetTransform(EntityView*, Transform&);
void SetSpawnTransform(World*, const Transform&);

inline void UseSpawnPoint(EntityView* entity) {
    Transform transform;
    GetTransform(entity, transform);
    SetSpawnTransform(world, transform);
}

// Scene entry points

#ifdef RANGE_Script_SetPlayerSpawnTransform
int Script_SetPlayerSpawnTransform(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptSetPlayerSpawnTransform", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    Handle handle = FindNamedHandle(directory, name);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (entity) UseSpawnPoint(entity);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetPlayerSpawnTransformEntity
int Script_SetPlayerSpawnTransformEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptSetPlayerSpawnTransformEntity", expectedArgs);
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    UseSpawnPoint(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_UpdatePins
int Script_UpdatePins(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "SceneApp::IScriptUpdatePins", expectedArgs);
    UpdatePins(app);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_CleanLoadLevel
int Script_CleanLoadLevel(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptCleanLoadLevel", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    if (FixedString_Length(&name)) {
        SceneApp* scene = app;
        scene->cleanLoad = true;
        TransitionToLevel(scene, LevelID(name.text), 0, 0);
    }
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_TransitionToLevel
int Script_TransitionToLevel(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptTransitionToLevel", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    if (FixedString_Length(&name)) {
        SceneApp* scene = app;
        TransitionToLevel(scene, LevelID(name.text), 0, 0);
    }
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StreamPart
int Script_StreamPart(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptStreamZones", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    StreamZones(app->zones, name.text, 0, 0);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StreamInteriorZone
int Script_StreamInteriorZone(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptStreamInterior", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    StreamInterior(app, name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_RestartCurrentLevel
int Script_RestartCurrentLevel(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "SceneApp::IScriptRestartLevel", expectedArgs);
    RestartLevel(app);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SaveGameToMemory
struct Hud;
extern Hud* hud;
void NotifyHud(Hud*);
bool SaveCheckpoint(SceneApp*, const Name&, EntityView*, bool);
inline void ResetName(Name& name, const char* text) {
    if (name.text != text) {
        Name previous = name;
        name.text = Intern(text);
        ReleaseName(&previous);
    }
}

int Script_SaveGameToMemory(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "SceneApp::IScriptSaveCheckpoint", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");

    Name checkpoint = {Intern("")};
    bool useEntity = true;
    Name target = {Intern(0)};
    bool option = true;
    int slot = 0;
    int count = Count(&args);
    if (count > 4) {
        slot = 0;
        PopInt(&args, slot);
    }
    if (count > 3) {
        option = true;
        PopBool(&args, option);
    }
    if (count > 2) {
        ResetName(target, 0);
        PopName(&args, target);
    }
    if (count > 1) {
        useEntity = true;
        PopBool(&args, useEntity);
    }
    if (count > 0) {
        ResetName(checkpoint, "");
        PopName(&args, checkpoint);
    }

    bool failed;
    EntityView* entity = 0;
    if (useEntity) {
        Handle handle;
        if (FixedString_Length(&target)) {
            Handle named = FindNamedHandle(directory, target);
            handle = named;
        }
        World* registry = world;
        entity = handle.id == 0 ? 0 : Resolve(registry, handle);
        if (!entity) {
            ReleaseName(&target);
            ReleaseName(&checkpoint);
            ReleaseArgs(&args, -1);
            return 0;
        }
    }
    SceneApp* scene = app;
    RetainName(&checkpoint);
    Name copy = checkpoint;
    failed = SaveCheckpoint(scene, copy, entity, option) == 0;
    ReleaseName(&copy);
    if (!failed) NotifyHud(hud);
    ReleaseName(&target);
    ReleaseName(&checkpoint);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StoreEndgameData
int Script_StoreEndgameData(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "SceneApp::IScriptStoreEndgameData", expectedArgs);
    StoreEndgameData(app);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_LoadGameFromMemory
int Script_LoadGameFromMemory(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    bool primary = false;
    int slot = 0;
    int count = Count(&args);
    if (count > 1) {
        slot = 0;
        PopInt(&args, slot);
    }
    if (count > 0) {
        primary = false;
        PopBool(&args, primary);
    }
    SceneApp* scene = app;
    if (primary) LoadPrimary(scene);
    else LoadAlternate(scene);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_InHardLevelLoad
int Script_InHardLevelLoad(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "SceneApp::IScriptInHardLevelLoad", expectedArgs);
    PushBool(&args, app->hardLoad);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_IsLoadingSaveGame
int Script_IsLoadingSaveGame(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "SceneApp::IScriptIsLoadingSaveGame", expectedArgs);
    PushBool(&args, app->loadingSave);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_WaitForLevelToLoad
int Script_WaitForLevelToLoad(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "SceneApp::IScriptWaitForLevelLoad", expectedArgs);
    BeginWait(app, 0);
    int result = YieldScript(state, 1);
    float current = clock->time;
    float time = epsilon + current;
    PushFloat(&args, time);
    ReleaseArgs(&args, -1);
    return result;
}
#endif

#ifdef RANGE_Script_CreateMetric
int Script_CreateMetric(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptCreateMetric", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    if (FixedString_Length(&name)) {
        MetricManager* manager = metrics;
        World* registry = world;
        Handle player = registry->player;
        EntityView* entity = player.id == 0 ? 0 : Resolve(registry, player);
        CreateMetric(manager, name.text, static_cast<JPSGeneralEntity*>(entity), 0, 0);
    }
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DeactivateScene
int Script_DeactivateScene(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptDeactivateScene", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    DeactivateScene(app->scenes, name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ActivateScene
int Script_ActivateScene(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptActivateScene", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    ActivateScene(app->scenes, name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_PrintLuaStack
int Script_PrintLuaStack(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "PrintLuaStack", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    // The retail callback consumes the name without logging it.
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

int FormatText(char*, unsigned, const char*, ...);

inline EntityProperties* LookupEntity(const Handle& handle) {
    World* registry = world;
    return handle.id == 0 ? 0 : static_cast<EntityProperties*>(Resolve(registry, handle));
}

// Keep a Lua bool by reference until the property write. Literal flags pass by value.
extern "C++" {
template<class Flag>
inline void SetLoaded(EntityProperties* entity, Flag loaded, const char* format) {
    if (entity) {
        char message[256];
        Name property;
        ReturnedName name = entity->GetName();
        FormatText(message, sizeof(message), format, name.text);
        ReleaseName(&name);
        property.text = Intern("Loaded");
        entity->WriteBool(property, loaded, 0);
        ReleaseName(&property);
    }
}
}

#ifdef RANGE_Script_SetNIFLoaded
int Script_SetNIFLoaded(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetNIFLoaded", expectedArgs);
    Handle handle;
    bool loaded;
    PopBool(&args, loaded);
    PopHandle(&args, handle);
    SetLoaded<bool&>(LookupEntity(handle), loaded, "SetNIFLoaded Entity %s\n");
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_LoadNIFImpl
int Script_LoadNIFImpl(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "LoadNIFImpl", expectedArgs);
    Handle handle;
    PopHandle(&args, handle);
    SetLoaded(LookupEntity(handle), true, "LoadNIF Entity %s\n");
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_UnloadNIFImpl
int Script_UnloadNIFImpl(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "UnloadNIFImpl", expectedArgs);
    Handle handle;
    PopHandle(&args, handle);
    SetLoaded(LookupEntity(handle), false, "UnLoadNif Entity %s\n");
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetDrawSilhouettes
int Script_SetDrawSilhouettes(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SceneApp::IScriptSetDrawSilhouettes", expectedArgs);
    bool enabled;
    PopBool(&args, enabled);
    DrawSilhouettes(app->renderer, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_Mute
int Script_Mute(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "MuteSound", expectedArgs);
    SetAudioState(commands.mute, audio, 0, 0, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_Unmute
int Script_Unmute(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "UnmuteSound", expectedArgs);
    SetAudioState(commands.unmuteAll, audio, 0, 0, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_RegisterSceneScripts
int Script_SetPlayerSpawnTransform(ScriptState*);
int Script_SetPlayerSpawnTransformEntity(ScriptState*);
int Script_StoreEndgameData(ScriptState*);
int Script_UpdatePins(ScriptState*);
int Script_CleanLoadLevel(ScriptState*);
int Script_TransitionToLevel(ScriptState*);
int Script_RestartCurrentLevel(ScriptState*);
int Script_SaveGameToMemory(ScriptState*);
int Script_LoadGameFromMemory(ScriptState*);
int Script_WaitForLevelToLoad(ScriptState*);
int Script_CreateMetric(ScriptState*);
int Script_StreamPart(ScriptState*);
int Script_StreamInteriorZone(ScriptState*);
int Script_ActivateScene(ScriptState*);
int Script_DeactivateScene(ScriptState*);
int Script_InHardLevelLoad(ScriptState*);
int Script_IsLoadingSaveGame(ScriptState*);
int Script_Mute(ScriptState*);
int Script_Unmute(ScriptState*);
int Script_PrintLuaStack(ScriptState*);
int Script_SetNIFLoaded(ScriptState*);
int Script_LoadNIFImpl(ScriptState*);
int Script_UnloadNIFImpl(ScriptState*);
int Script_SetDrawSilhouettes(ScriptState*);
void RegisterForcePainted();
void RegisterEnable();
void RegisterFireSequencesOnRole();
void RegisterAIHints();
void RegisterAddPaintAmmo();
void RegisterAnimation();
void RegisterAnimGBSequence();
void RegisterGetActiveWeapon();
void RegisterAttraction();
void RegisterMultiPosSoundStart();
void RegisterGroup_3C74B8();
void RegisterAIController_SetDisabled();
void RegisterSetExternalVelocity();
void RegisterGetChildEntityByName();
void RegisterGiveCollectible();
void RegisterQuestGiver();
void RegisterDeathEvent();
void RegisterAudioPostEventOn();
void RegisterDamage();
void RegisterAddItem();
void RegisterGetRelativePrefabEntity();
void RegisterSetParentEntity();
void RegisterSetBoolValue();
void RegisterBranchListener();
void RegisterTestCaseValue();
void RegisterSetCompareValue();
void RegisterCounterAdd();
void RegisterRelayEnable();
void RegisterTimerEnable();
void RegisterActivatePaintBrush();
void RegisterMotionScripts();
void RegisterGroup_A079C();
void RegisterStartEmitters();
void RegisterStartEmitterByName();
void RegisterActivateForces();
void RegisterSetCharacterWantsCollisionEventsSet();
void RegisterCanEntitiesCollide();
void RegisterJigsaw_GetPercentagePainted();
void RegisterProjectileComponent_CalculateLobVelocity();
void RegisterSetR3MTColorReg();
void RegisterBeginFogChanges();
void RegisterSetShadowScale();
void RegisterShooter_DropBombs();
void RegisterSplineFollower_HasSplinePath();
void RegisterSplineKnotComponent_GetNextSplineKnot();
void RegisterGroup_A1128();
void RegisterIsOpponent();
void RegisterForceSpawn();
void RegisterFireWeapon();
void RegisterSetBoneScale();
void RegisterFaceEntity();
void RegisterDisableComponent();
void RegisterBark();
void RegisterKill();
void RegisterSetUnlockedExtra();
void RegisterGetDialogResponse();
void RegisterInitGlobal();
void RegisterTimerAddTime();
void RegisterRumble();
void RegisterToggleLetterbox();
void RegisterSetPlaythrough();
void RegisterGetScrapperPercent();
void RegisterMotionStateEvents();
void RegisterObjectiveNew();
void RegisterStimulusEvents();
void RegisterGroup_25792C();
void RegisterPaintThinnerCounter();
void RegisterResetSaveGameSlot();
void RegisterActivateWatchSketch();
void RegisterSetBlotTentacleThreeStayHiddenTime();
void RegisterSetRobotArmAttackTypeEnabled();
void RegisterCannonFlee();
void RegisterPlayerPickup();
void RegisterGuardianController();
void RegisterSetCombatIntensityBias();
void RegisterHideHud();

void RegisterSceneScripts() {
    RegisterForcePainted();
    RegisterEnable();
    RegisterFireSequencesOnRole();
    RegisterFunction(GetRegistry(), "SetPlayerSpawnTransform", Script_SetPlayerSpawnTransform);
    RegisterFunction(GetRegistry(), "SetPlayerSpawnTransformEntity", Script_SetPlayerSpawnTransformEntity);
    RegisterFunction(GetRegistry(), "StoreEndgameData", Script_StoreEndgameData);
    RegisterFunction(GetRegistry(), "UpdatePins", Script_UpdatePins);
    RegisterFunction(GetRegistry(), "CleanLoadLevel", Script_CleanLoadLevel);
    RegisterFunction(GetRegistry(), "TransitionToLevel", Script_TransitionToLevel);
    RegisterFunction(GetRegistry(), "RestartCurrentLevel", Script_RestartCurrentLevel);
    RegisterFunction(GetRegistry(), "SaveGameToMemory", Script_SaveGameToMemory);
    RegisterFunction(GetRegistry(), "LoadGameFromMemory", Script_LoadGameFromMemory);
    RegisterFunction(GetRegistry(), "WaitForLevelToLoad", Script_WaitForLevelToLoad);
    RegisterFunction(GetRegistry(), "CreateMetric", Script_CreateMetric);
    RegisterFunction(GetRegistry(), "StreamPart", Script_StreamPart);
    RegisterFunction(GetRegistry(), "StreamInteriorZone", Script_StreamInteriorZone);
    RegisterFunction(GetRegistry(), "ActivateScene", Script_ActivateScene);
    RegisterFunction(GetRegistry(), "DeactivateScene", Script_DeactivateScene);
    RegisterFunction(GetRegistry(), "InHardLevelLoad", Script_InHardLevelLoad);
    RegisterFunction(GetRegistry(), "IsLoadingSaveGame", Script_IsLoadingSaveGame);
    RegisterFunction(GetRegistry(), "Mute", Script_Mute);
    RegisterFunction(GetRegistry(), "Unmute", Script_Unmute);
    RegisterFunction(GetRegistry(), "PrintLuaStack", Script_PrintLuaStack);
    RegisterFunction(GetRegistry(), "SetNIFLoaded", Script_SetNIFLoaded);
    RegisterFunction(GetRegistry(), "LoadNIFImpl", Script_LoadNIFImpl);
    RegisterFunction(GetRegistry(), "UnloadNIFImpl", Script_UnloadNIFImpl);
    RegisterFunction(GetRegistry(), "SetDrawSilhouettes", Script_SetDrawSilhouettes);
    RegisterAIHints();
    RegisterAddPaintAmmo();
    RegisterAnimation();
    RegisterAnimGBSequence();
    RegisterGetActiveWeapon();
    RegisterAttraction();
    RegisterMultiPosSoundStart();
    RegisterGroup_3C74B8();
    RegisterAIController_SetDisabled();
    RegisterSetExternalVelocity();
    RegisterGetChildEntityByName();
    RegisterGiveCollectible();
    RegisterQuestGiver();
    RegisterDeathEvent();
    RegisterAudioPostEventOn();
    RegisterDamage();
    RegisterAddItem();
    RegisterGetRelativePrefabEntity();
    RegisterSetParentEntity();
    RegisterSetBoolValue();
    RegisterBranchListener();
    RegisterTestCaseValue();
    RegisterSetCompareValue();
    RegisterCounterAdd();
    RegisterRelayEnable();
    RegisterTimerEnable();
    RegisterActivatePaintBrush();
    RegisterMotionScripts();
    RegisterGroup_A079C();
    RegisterStartEmitters();
    RegisterStartEmitterByName();
    RegisterActivateForces();
    RegisterSetCharacterWantsCollisionEventsSet();
    RegisterCanEntitiesCollide();
    RegisterJigsaw_GetPercentagePainted();
    RegisterProjectileComponent_CalculateLobVelocity();
    RegisterSetR3MTColorReg();
    RegisterBeginFogChanges();
    RegisterSetShadowScale();
    RegisterShooter_DropBombs();
    RegisterSplineFollower_HasSplinePath();
    RegisterSplineKnotComponent_GetNextSplineKnot();
    RegisterGroup_A1128();
    RegisterIsOpponent();
    RegisterForceSpawn();
    RegisterFireWeapon();
    RegisterSetBoneScale();
    RegisterFaceEntity();
    RegisterDisableComponent();
    RegisterBark();
    RegisterKill();
    RegisterSetUnlockedExtra();
    RegisterGetDialogResponse();
    RegisterInitGlobal();
    RegisterTimerAddTime();
    RegisterRumble();
    RegisterToggleLetterbox();
    RegisterSetPlaythrough();
    RegisterGetScrapperPercent();
    RegisterMotionStateEvents();
    RegisterObjectiveNew();
    RegisterStimulusEvents();
    RegisterGroup_25792C();
    RegisterPaintThinnerCounter();
    RegisterResetSaveGameSlot();
    RegisterActivateWatchSketch();
    RegisterSetBlotTentacleThreeStayHiddenTime();
    RegisterSetRobotArmAttackTypeEnabled();
    RegisterCannonFlee();
    RegisterPlayerPickup();
    RegisterGuardianController();
    RegisterSetCombatIntensityBias();
    RegisterHideHud();
}
#endif
}
