#include "Scripting/ScriptArgs.h"

struct CombatIntensity {
    char unknown00[0x28];
    float bias;
};
struct Playstyle {
    char unknown00[0x58];
    bool enabled, visible, pending;
};
struct Scores {
    char unknown00[0xB0];
    float points;
    char unknownB4[0x2C];
    int playthrough;
};
struct ScoreEvent {
    unsigned short id;
    unsigned target, source;
    const char* dispatch;
};

extern "C" {
extern int expectedArgs;
extern CombatIntensity* combat;
extern Playstyle* playstyle;
extern const char eventTable[];
extern void* eventManager;
void SendEvent(void*, ScoreEvent&, bool);
void PushFloat(ScriptArgs*, float);
Scores* GetScores();
void StartTracking(Scores*, const Name&);
void EndTracking(Scores*, const Name&);
void RefreshGuardians(Playstyle*);
void RefreshVisibility(Playstyle*);
void SetHidden(EntityView*, int);
float GetHeroPercent(Playstyle*);
float GetScrapperPercent(Playstyle*);
void SetBias(CombatIntensity*, float);
float GetBias(CombatIntensity*);
void SetGuardianEnabled(Playstyle*, bool);
void SetGuardianVisible(Playstyle*, bool);
void AdjustPoints(Scores*, float);
void AddHeroPoints(Scores*, float);
void AddScrapperPoints(Scores*, float);

#ifdef RANGE_SetBias
void SetBias(CombatIntensity* self, float value) {
    self->bias = value;
}
#endif
#ifdef RANGE_GetBias
float GetBias(CombatIntensity* self) {
    return self->bias;
}
#endif

#ifdef RANGE_SetGuardianEnabled
void SetGuardianEnabled(Playstyle* self, bool enabled) {
    if (enabled != self->enabled) {
        self->enabled = enabled;
        if (self->enabled && self->pending) RefreshGuardians(self);
        if (self->visible) RefreshVisibility(self);
    }
}
#endif
#ifdef RANGE_SetGuardianVisible
void SetGuardianVisible(Playstyle* self, bool visible) {
    if (visible != self->visible) {
        self->visible = visible;
        if (self->enabled) RefreshVisibility(self);
    }
}
#endif

#ifdef RANGE_AdjustPoints
void AdjustPoints(Scores* self, float amount) {
    if (playstyle->enabled)
        self->points += amount;
}
#endif
#ifdef RANGE_AddHeroPoints
void AddHeroPoints(Scores* self, float amount) {
    AdjustPoints(self, amount);
}
#endif
#ifdef RANGE_AddScrapperPoints
void AddScrapperPoints(Scores* self, float amount) {
    AdjustPoints(self, -amount);
}
#endif

// Script entry points

#ifdef RANGE_Script_SetCombatIntensityBias
int Script_SetCombatIntensityBias(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "CombatIntensity_SetBias", expectedArgs);
    float value;
    PopFloat(&args, value);
    SetBias(combat, value);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetCombatIntensityBias
int Script_GetCombatIntensityBias(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "CombatIntensity_GetBias", expectedArgs);
    PushFloat(&args, GetBias(combat));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetScrapperPercent
int Script_GetScrapperPercent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "GetScrapperPercent", expectedArgs);
    Handle target;
    PopHandle(&args, target);
    PushFloat(&args, GetScrapperPercent(playstyle));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetHeroPercent
int Script_GetHeroPercent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "GetHeroPercent", expectedArgs);
    Handle target;
    PopHandle(&args, target);
    PushFloat(&args, GetHeroPercent(playstyle));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_EnableGuardianSystem
int Script_EnableGuardianSystem(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    Handle target;
    if (Count(&args) > 0) PopHandle(&args, target);
    SetGuardianEnabled(playstyle, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DisableGuardianSystem
int Script_DisableGuardianSystem(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    Handle target;
    if (Count(&args) > 0) PopHandle(&args, target);
    SetGuardianEnabled(playstyle, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetGuardianSystemVisible
int Script_SetGuardianSystemVisible(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "MickeyPlaystyleManager_SetGuardianSystemVisible", expectedArgs);
    Handle target;
    bool value;
    PopBool(&args, value);
    PopHandle(&args, target);
    SetGuardianVisible(playstyle, value);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_PotentiallyUnhideGuardian
int Script_PotentiallyUnhideGuardian(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "PotentiallyUnhideGuardian", expectedArgs);
    EntityView* value;
    PopEntityPointer(&args, value);
    if (playstyle->enabled && playstyle->visible) SetHidden(value, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetPlaythrough
int Script_GetPlaythrough(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "MickeyScoreManager_GetPlaythrough", expectedArgs);
    PushInt(&args, GetScores()->playthrough);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetPlaythrough
int Script_SetPlaythrough(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "MickeyScoreManager_SetPlaythrough", expectedArgs);
    int value;
    PopInt(&args, value);
    int playthrough = value;
    GetScores()->playthrough = playthrough;
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AddScrapperPoints
int Script_AddScrapperPoints(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "MickeyScoreManager_AddScrapperPoints", expectedArgs);
    Handle target;
    float value;
    PopFloat(&args, value);
    PopHandle(&args, target);
    AddScrapperPoints(GetScores(), value);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AddHeroPoints
int Script_AddHeroPoints(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "MickeyScoreManager_AddHeroPoints", expectedArgs);
    Handle target;
    float value;
    PopFloat(&args, value);
    PopHandle(&args, target);
    AddHeroPoints(GetScores(), value);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StartTrackingLevelScore
int Script_StartTrackingLevelScore(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "StartTrackingLevelScore", expectedArgs);
    Handle target;
    PopHandle(&args, target);
    ScoreEvent event;
    event.dispatch = eventTable;
    event.target = 0;
    event.source = 0;
    event.id = 0x800A;
    SendEvent(eventManager, event, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EndTrackingLevelScore
int Script_EndTrackingLevelScore(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "EndTrackingLevelScore", expectedArgs);
    Handle target;
    PopHandle(&args, target);
    ScoreEvent event;
    event.dispatch = eventTable;
    event.target = 0;
    event.source = 0;
    event.id = 0x800B;
    SendEvent(eventManager, event, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StartTrackingCurrentLevelForScoring
int Script_StartTrackingCurrentLevelForScoring(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "MickeyScoreManager_StartTrackingCurrentLevelForScoring", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    StartTracking(GetScores(), name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EndTrackingCurrentLevelForScoring
int Script_EndTrackingCurrentLevelForScoring(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "MickeyScoreManager_EndTrackingCurrentLevelForScoring", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    EndTracking(GetScores(), name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StartTrackingCurrentLevelForScoringSD
int Script_StartTrackingCurrentLevelForScoringSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "MickeyScoreManager_StartTrackingCurrentLevelForScoringSD", expectedArgs);
    Handle target;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, target);
    StartTracking(GetScores(), name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EndTrackingCurrentLevelForScoringSD
int Script_EndTrackingCurrentLevelForScoringSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "MickeyScoreManager_EndTrackingCurrentLevelForScoringSD", expectedArgs);
    Handle target;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, target);
    EndTracking(GetScores(), name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
