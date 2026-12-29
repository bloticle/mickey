#include "BehaviorSettings.h"

extern "C" {
struct Mood : Behavior {
    char unknown38[0x30];
    Property* negativeMoodTime;
    Property* originalMoodTime;
    Property* negativeMoodOnStartup;
    Name weaponName;
};
void LoadMood(Mood*, Source*);
void LoadChase(Behavior*, Source*);
void LoadAttraction(Behavior*, Source*);
inline void Integer(Behavior* self, Source* source, int& destination, const char* key, const char* fallback) {
    Name name;
    ReturnedName group = self->GetName();
    name.text = Intern(key);
    ReadInteger(source->properties, group, name, destination, fallback);
    ReleaseName(&name);
    ReleaseName(&group);
}

#ifdef RANGE_LoadPaintThin
struct PaintThin : RangedAttack {
    char unknown84[0x4];
    bool paintInObjects;
    bool thinOutObjects;
    bool active;
    char unknown8B[0x19];
    float moveSpeed;
    float paintThinDistance;
    float timeToRememberAttacks;
    Property* paintWeapon;
    Property* thinWeapon;
    Property* jigsawPerEvaluation;
    Property* activateOnlyOnTeamAI;
};

void LoadPaintThin(PaintThin* self, Source* source) {
    LoadRangedAttack(self, source);
    Boolean(self, source, self->paintInObjects, "PaintInObjects", "false");
    Boolean(self, source, self->thinOutObjects, "ThinOutObjects", "false");
    Float(self, source, self->moveSpeed, "MoveSpeed", "2.f");
    Float(self, source, self->paintThinDistance, "PaintThinDistance", "4.f");
    self->paintThinDistance *= self->paintThinDistance;
    Float(self, source, self->timeToRememberAttacks, "TimeToRememberAttacks", "10.f");
    Bind(self, source, self->paintWeapon, "PaintWeapon", "");
    Bind(self, source, self->thinWeapon, "ThinWeapon", "");
    Bind(self, source, self->jigsawPerEvaluation, "JigsawPerEvaluation", "1");
    Bind(self, source, self->activateOnlyOnTeamAI, "ActivateOnlyOnTeamAI", "false");
    self->background = true;
    self->active = false;
}
#endif

#ifdef RANGE_LoadFat
struct Fat : Behavior {
    char unknown38[0x18];
    Property* fatTime;
};

void LoadFat(Fat* self, Source* source) {
    BindConfig(self, source, self->fatTime, "FatTime", "5.f");
}
#endif

#ifdef RANGE_LoadCarry
struct Carry : Behavior {
    char unknown38[0x22];
    bool carrying;
    char unknown5B[0x5];
    float attachDistance;
    float carryHeight;
    float hazardDistance;
    float hindranceMultiplier;
    float pursuitSpeed;
    float timeBetweenUses;
    int numberRequiredForCarry;
};

void LoadCarry(Carry* self, Source* source) {
    Float(self, source, self->attachDistance, "AttachDistance", "0.5f");
    Float(self, source, self->carryHeight, "CarryHeight", "0.5f");
    Float(self, source, self->hazardDistance, "HazardDistance", "10.f");
    Float(self, source, self->hindranceMultiplier, "HindranceMultiplier", "0.8f");
    Float(self, source, self->pursuitSpeed, "PursuitSpeed", "5.f");
    Float(self, source, self->timeBetweenUses, "TimeBetweenUses", "1.f");
    Integer(self, source, self->numberRequiredForCarry, "NumberRequiredForCarry", "9");
    self->carrying = false;
}
#endif

#ifdef RANGE_LoadMeld
struct Meld : Behavior {
    char unknown38[0xc];
    float pursuitSpeed;
    float disableSpatterDistance;
    float meldDistance;
};

void LoadMeld(Meld* self, Source* source) {
    Float(self, source, self->pursuitSpeed, "PursuitSpeed", "5.f");
    Float(self, source, self->disableSpatterDistance, "DisableSpatterDistance", "2.f");
    Float(self, source, self->meldDistance, "MeldDistance", "1.1f");
    if (self->disableSpatterDistance < self->meldDistance)
        self->disableSpatterDistance = self->meldDistance;
}
#endif

#ifdef RANGE_LoadStunReaction
struct StunReaction : Mood {
    char unknown78[0x18];
    Property* timeBetweenReacts;
    float stunDuration;
};

void LoadStunReaction(StunReaction* self, Source* source) {
    FloatConfig(self, source, self->stunDuration, "StunDuration", "2.f");
    BindConfig(self, source, self->timeBetweenReacts, "TimeBetweenReacts", "0.f");
    LoadMood(self, source);
}
#endif

#ifdef RANGE_LoadExitAttraction
struct ExitAttraction : Behavior {
    char unknown38[0x70];
    Property* damageToExit;
};

void LoadExitAttraction(ExitAttraction* self, Source* source) {
    LoadAttraction(self, source);
    BindConfig(self, source, self->damageToExit, "DamageToExit", "10.f");
}
#endif

#ifdef RANGE_LoadTentacleReach
struct TentacleReach : Behavior {
    char unknown38[0x4];
    float tentacleHideTime;
    char unknown40[0xc];
    bool tentacleUseTriggeredReach;
};

void LoadTentacleReach(TentacleReach* self, Source* source) {
    FloatConfig(self, source, self->tentacleHideTime, "TentacleHideTime", "5.0");
    BooleanConfig(self, source, self->tentacleUseTriggeredReach, "TentacleUseTriggeredReach", "false");
}
#endif

#ifdef RANGE_LoadTentacleHide
struct TentacleHide : Behavior {
    int state;
    float tentacleHideTime;
};

void LoadTentacleHide(TentacleHide* self, Source* source) {
    FloatConfig(self, source, self->tentacleHideTime, "TentacleHideTime", "5.0");
    self->state = 0;
}
#endif

#ifdef RANGE_LoadPuddle
struct Puddle : Behavior {
    char unknown38[0x14];
    int puddleTemplateIndex;
    Property* puddleCountdown;
    Property* anvilPuddleDistance;
};

void LoadPuddle(Puddle* self, Source* source) {
    IntegerConfig(self, source, self->puddleTemplateIndex, "PuddleTemplateIndex", "0");
    BindConfig(self, source, self->puddleCountdown, "PuddleCountdown", "0.f");
    BindConfig(self, source, self->anvilPuddleDistance, "AnvilPuddleDistance", "0.f");
}
#endif

#ifdef RANGE_LoadAlarmMode
struct AlarmMode : Behavior {
    char unknown38[0x4];
    float timeBetweenAlarms;
    float timeInAlarmMode;
};

void LoadAlarmMode(AlarmMode* self, Source* source) {
    FloatConfig(self, source, self->timeBetweenAlarms, "TimeBetweenAlarms", "2.f");
    FloatConfig(self, source, self->timeInAlarmMode, "TimeInAlarmMode", "2.f");
}
#endif

#ifdef RANGE_LoadBombChase
struct BombChase : Behavior {
    char unknown38[0x58];
    Property* bombTimer;
    Property* stage1BlendStart;
    Property* stage1BlendTime;
    Property* stage1Blend;
    Property* stage2BlendStart;
    Property* stage2BlendTime;
    Property* stage2Blend;
    Property* bellyReachGreenPercent;
};

void LoadBombChase(BombChase* self, Source* source) {
    LoadChase(self, source);
    Bind(self, source, self->bombTimer, "BombTimer", "6.f");
    Bind(self, source, self->stage1BlendStart, "Stage1BlendStart", "0.3f");
    Bind(self, source, self->stage1BlendTime, "Stage1BlendTime", "0.3f");
    Bind(self, source, self->stage1Blend, "Stage1Blend", "0.5f");
    Bind(self, source, self->stage2BlendStart, "Stage2BlendStart", "0.7f");
    Bind(self, source, self->stage2BlendTime, "Stage2BlendTime", "0.7f");
    Bind(self, source, self->stage2Blend, "Stage2Blend", "1.0f");
    Bind(self, source, self->bellyReachGreenPercent, "BellyReachGreenPercent", "1.0f");
}
#endif

#ifdef RANGE_LoadAnvilAwake
struct AnvilAwake : Behavior {
    char unknown38[0x38];
    Property* awakeTimer;
    Property* faceAnvil;
    Property* anvilRememberTime;
};

void LoadAnvilAwake(AnvilAwake* self, Source* source) {
    BindConfig(self, source, self->awakeTimer, "AwakeTimer", "5.0");
    BindConfig(self, source, self->faceAnvil, "FaceAnvil", "true");
    BindConfig(self, source, self->anvilRememberTime, "AnvilRememberTime", "1.0");
}
#endif

#ifdef RANGE_LoadWindupPlayback
struct WindupPlayback : Behavior {
    char unknown38[0x24];
    Property* thinnerStimPlaybackIncrease;
    Property* thinnerStimMaximumPlayback;
    Property* paintStimPlaybackDecrease;
    Property* paintStimMinimumPlayback;
    Property* continueFacingDuringWindup;
    Property* faceBeforeWindup;
    Property* distanceToCancel;
    Property* noTurnBackTime;
    Property* resetPaintThinnerCounterOnDistance;
};

void LoadWindupPlayback(WindupPlayback* self, Source* source) {
    BindConfig(self, source, self->thinnerStimPlaybackIncrease, "ThinnerStimPlaybackIncrease", "0.3");
    BindConfig(self, source, self->thinnerStimMaximumPlayback, "ThinnerStimMaximumPlayback", "5.0");
    BindConfig(self, source, self->paintStimPlaybackDecrease, "PaintStimPlaybackDecrease", "5.0");
    BindConfig(self, source, self->paintStimMinimumPlayback, "PaintStimMinimumPlayback", "5.0");
    BindConfig(self, source, self->continueFacingDuringWindup, "ContinueFacingDuringWindup", "true");
    BindConfig(self, source, self->faceBeforeWindup, "FaceBeforeWindup", "true");
    BindConfig(self, source, self->distanceToCancel, "DistanceToCancel", "10.0");
    BindConfig(self, source, self->noTurnBackTime, "NoTurnBackTime", "5.0");
    BindConfig(self, source, self->resetPaintThinnerCounterOnDistance, "ResetPaintThinnerCounterOnDistance", "true");
}
#endif

#ifdef RANGE_LoadReactionInterval
struct ReactionInterval : Behavior {
    char unknown38[0x18];
    Property* timeBetweenReactions;
};

void LoadReactionInterval(ReactionInterval* self, Source* source) {
    Bind(self, source, self->timeBetweenReactions, "TimeBetweenReactions", "2.f");
}
#endif

#ifdef RANGE_LoadScarePlayback
struct ScarePlayback : Behavior {
    char unknown38[0x8];
    Property* scareDistance;
    Property* scareTurnRate;
    Property* maxScarePlayback;
};

void LoadScarePlayback(ScarePlayback* self, Source* source) {
    Bind(self, source, self->scareDistance, "ScareDistance", "2.f");
    Bind(self, source, self->scareTurnRate, "ScareTurnRate", "2.f");
    Bind(self, source, self->maxScarePlayback, "MaxScarePlayback", "2.f");
}
#endif

#ifdef RANGE_LoadSwoop
struct Swoop : Attack {
    Property* canSwoop;
    char unknown60[8];
    bool swooping;
};

void LoadSwoop(Swoop* self, Source* source) {
    LoadAttack(self, source);
    self->swooping = false;
    BindConfig(self, source, self->canSwoop, "CanSwoop", "false");
}
#endif

#ifdef RANGE_LoadMood
void ReadString(void*, const Name&, const Name&, const char*&, const char*);
unsigned strlen(const char*);

inline void ReadWeapon(Mood* self, Source* source, const char*& weapon, const char* label, const char* fallback) {
    Name key;
    ReturnedName group = self->GetConfigName();
    key.text = Intern(label);
    ReadString(source->properties, group, key, weapon, fallback);
    ReleaseName(&key);
    ReleaseName(&group);
}

inline void SaveWeapon(Mood* self, const char* weapon) {
    if (strlen(weapon)) {
        Name name = {Intern(weapon)};
        CopyInternedName(&self->weaponName, name);
        ReleaseName(&name);
    }
}

void LoadMood(Mood* self, Source* source) {
    const char* weapon;
    BindConfig(self, source, self->negativeMoodTime, "NegativeMoodTime", "0.f");
    BindConfig(self, source, self->originalMoodTime, "OriginalMoodTime", "0.f");
    BindConfig(self, source, self->negativeMoodOnStartup, "NegativeMoodOnStartup", "false");
    ReadWeapon(self, source, weapon, "WeaponName", "");
    SaveWeapon(self, weapon);
}
#endif

#ifdef RANGE_LoadSweep
extern const float defaults[];
struct Sweep : Behavior {
    int step, count, target;
    float positions[32], speeds[32], times[32];
    int next, current;
    bool active;
    int index;
    float scale;
    char unknown1D8[8];
    int last;
    bool tracking;
    int firstSweep, lastSweep;
    char unknown1F0[0x10];
    Property* rotateSpeed;
    Property* trackingSpeed;
};

void LoadSweep(Sweep* self, Source* source) {
    const float* values = defaults;
    self->scale = values[2];
    self->index = -1;
    self->count = 0;
    self->target = -1;
    self->last = -1;
    self->tracking = false;
    self->firstSweep = -1;
    self->lastSweep = -1;
    self->next = -1;
    self->step = 0;
    for (int i = 0; i < 32; ++i) {
        self->positions[i] = values[52];
        self->speeds[i] = values[44];
        self->times[i] = values[0];
    }
    self->current = 0;
    self->active = false;
    Bind(self, source, self->rotateSpeed, "SpeedToRotateToPositionForSweeps", "180.f");
    Bind(self, source, self->trackingSpeed, "SpeedToRotateWhenTrackingPlayer", "15.f");
}
#endif
}
