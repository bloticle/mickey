#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct GameState;
extern GameState* gameState;
Name* GetDialogResponse(GameState*);
void PushString(ScriptArgs*, const char*);
bool InLevelSummaryScreen(GameState*);
void SetPauseObjectives(GameState*, const Name&);
void SetHudFor2D(GameState*, bool);
void SetTicketsVisible(GameState*, bool);
struct SaveManager;
extern SaveManager* saves;
void ResetSaveGameSlot(SaveManager*);

#ifdef RANGE_Script_GetDialogResponse
int Script_GetDialogResponse(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "GameState::GetDialogResponse", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Name* response = GetDialogResponse(gameState);
    RetainName(response);
    Name copy = *response;
    PushString(&args, copy.text);
    ReleaseName(&copy);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_LoadMainMenu
int Script_LoadMainMenu(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "GameState::LoadMainMenu", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool requested;
    PopBool(&args, requested);
    PopHandle(&args, owner);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_InLevelSummaryScreen
int Script_InLevelSummaryScreen(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "InLevelSummaryScreen", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    PushBool(&args, InLevelSummaryScreen(gameState));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_PauseMenuObjectives
int Script_PauseMenuObjectives(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "GameState::SetPauseObjectives", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    SetPauseObjectives(gameState, name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetHudFor2D
int Script_SetHudFor2D(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "GameState::SetHudFor2D", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, owner);
    SetHudFor2D(gameState, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetTicketsVisible
int Script_SetTicketsVisible(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SetTicketsVisible", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    bool visible;
    PopBool(&args, visible);
    SetTicketsVisible(gameState, visible);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_InitGlobal
int Script_InitGlobal(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "ScriptInitGlobal", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Name name = {emptyName};
    int value;
    PopInt(&args, value);
    PopName(&args, name);
    PushInt(&args, value);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_ResetSaveGameSlot
int Script_ResetSaveGameSlot(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "Script_ResetSaveGameSlot", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    ResetSaveGameSlot(saves);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

void SetMapName(GameState*, const Name&);
void SetMapArea(GameState*, const Name&);
extern const float defaultTime;
void UseTurret(GameState*, const Handle&, float, bool);
void UnuseTurret(GameState*, float);

#ifdef RANGE_Script_SetMap
int Script_SetMap(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "GameState::SetMapInfo", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name map = {emptyName};
    Name area = {emptyName};
    PopName(&args, area);
    PopName(&args, map);
    PopHandle(&args, owner);
    SetMapName(gameState, map);
    SetMapArea(gameState, area);
    ReleaseName(&area);
    ReleaseName(&map);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_UseTurret
int Script_UseTurret(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "GameState::UseTurret", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    float time = defaultTime;
    bool enabled = true;
    int count = Count(&args);
    if (count > 2) {
        enabled = true;
        PopBool(&args, enabled);
    }
    if (count > 1) {
        time = defaultTime;
        PopFloat(&args, time);
    }
    if (count > 0) PopHandle(&args, owner);
    Handle turret = owner;
    UseTurret(gameState, turret, time, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_UnuseTurret
int Script_UnuseTurret(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "GameState::UnuseTurret", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    float time = defaultTime;
    int count = Count(&args);
    if (count > 1) {
        time = defaultTime;
        PopFloat(&args, time);
    }
    if (count > 0) PopHandle(&args, owner);
    UnuseTurret(gameState, time);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
