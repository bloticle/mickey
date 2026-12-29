#include "BehaviorSettings.h"

extern "C" {
struct EffectList {
    Name* names;
    unsigned short size, capacity;
};
extern EffectList berserkEffects, crawlerEffects, thinnedEffects;
void ReadBerserkList(EffectList*, const Name&, Source*, const Name&, const char*);
void ReadCrawlerList(EffectList*, const Name&, Source*, const Name&, const char*);
void ReadThinnedList(EffectList*, const Name&, Source*, const Name&, const char*);
void LoadMood(Behavior*, Source*);
struct StimReaction;
void LoadStimReaction(StimReaction*, Source*);

struct Stage { char pattern[0x28]; };
void ParsePatterns(Behavior*, const char*, void*);
void ParseAngles(Behavior*, const char*, void*);
void ParseStage(Behavior*, const char*, int, Stage*);
extern const float initialTime;

#ifdef RANGE_LoadBerserk
struct Berserk : Behavior {
    char unknown38[0x68];
    Property* berserkTime;
    Property* minFleeDistance;
    Property* fleeDistance;
    Property* fleeTime;
    Property* fleeSpeed;
    Property* turnAnimationPlayback;
    Property* turnRate;
    Property* armorInvulnerabilityDuration;
    Property* stage1Blend;
    Property* stage2Blend;
    Property* stage3Blend;
    Property* berserkShotDistance;
    Property* paintInPerFrame;
    bool berserk;
};

void LoadBerserk(Berserk* self, Source* source) {
    if (!berserkEffects.size) {
        ReturnedName group = self->GetName();
        Name key = {Intern("PaintInFXCount")};
        ReadBerserkList(&berserkEffects, group, source, key, "PaintInFX%03d");
        ReleaseName(&key);
        ReleaseName(&group);
    }
    Bind(self, source, self->berserkTime, "BerserkTime", "10.f");
    Bind(self, source, self->minFleeDistance, "MinFleeDistance", "10.f");
    Bind(self, source, self->fleeDistance, "FleeDistance", "10.f");
    Bind(self, source, self->fleeTime, "FleeTime", "10.f");
    Bind(self, source, self->fleeSpeed, "FleeSpeed", "10.f");
    Bind(self, source, self->turnAnimationPlayback, "TurnAnimationPlayback", "1.f");
    Bind(self, source, self->turnRate, "TurnRate", "1.f");
    Bind(self, source, self->armorInvulnerabilityDuration, "ArmorInvulnerabilityDuration", "1.f");
    Bind(self, source, self->stage1Blend, "Stage1Blend", "1.f");
    Bind(self, source, self->stage2Blend, "Stage2Blend", "1.f");
    Bind(self, source, self->stage3Blend, "Stage3Blend", "1.f");
    Bind(self, source, self->berserkShotDistance, "BerserkShotDistance", "8.f");
    Bind(self, source, self->paintInPerFrame, "PaintInPerFrame", "0.5");
    self->berserk = false;
}
#endif

#ifdef RANGE_LoadFiringPattern
struct FiringPattern : RangedAttack {
    char unknown84[0x8];
    Property* firingPatterns;
    Property* firingAngles;
    Property* firingPatternNoShotTime;
    Property* firingPatternToUse;
    Property* minimumSupportedTrackHeight;
    Property* minimumTrackHeight;
    Property* switchToMeleeDistance;
    Property* meleeWaitDistance;
    Property* meleeAttackDistance;
    Property* meleeAcceptPreviousAttackPositionTolerance;
    Property* firingPatternByHealth;
    Property* firingPatternStage1;
    Property* firingPatternToUseStage1;
    Property* firingPatternStage2;
    Property* firingPatternToUseStage2;
    Property* firingPatternStage3;
    Property* firingPatternToUseStage3;
    Property* firingPatternRest;
    char unknownD4[0x14];
    Property* losFailForceMeleeTimeOut;
    char unknownEC[0x8];
    float timer;
    float meleeTimer;
    char unknownFC[0x4];
    char patterns[0x400];
    Stage stages[3];
    char unknown578[0x24];
    void* context;
};

void LoadFiringPattern(FiringPattern* self, Source* source) {
    LoadRangedAttack(self, source);
    BindConfig(self, source, self->firingPatterns, "FiringPatterns", "3-0-4-1-5-------,0-1-0-4-52------,");
    BindConfig(self, source, self->firingAngles, "FiringAngles", "0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1;0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1");
    BindConfig(self, source, self->firingPatternNoShotTime, "FiringPatternNoShotTime", "0.1");
    BindConfig(self, source, self->firingPatternToUse, "FiringPatternToUse", "0");
    BindConfig(self, source, self->minimumSupportedTrackHeight, "MinimumSupportedTrackHeight", "100.0");
    BindConfig(self, source, self->minimumTrackHeight, "MinimumTrackHeight", "100.0");
    BindConfig(self, source, self->switchToMeleeDistance, "SwitchToMeleeDistance", "7.0");
    BindConfig(self, source, self->meleeWaitDistance, "MeleeWaitDistance", "7.0");
    BindConfig(self, source, self->meleeAttackDistance, "MeleeAttackDistance", "7.0");
    BindConfig(self, source, self->meleeAcceptPreviousAttackPositionTolerance, "MeleeAcceptPreviousAttackPositionTolerance", "4.0");
    BindConfig(self, source, self->firingPatternByHealth, "FiringPatternByHealth", "false");
    BindConfig(self, source, self->firingPatternStage1, "FiringPatternStage1", "false");
    BindConfig(self, source, self->firingPatternToUseStage1, "FiringPatternToUseStage1", "false");
    BindConfig(self, source, self->firingPatternStage2, "FiringPatternStage2", "false");
    BindConfig(self, source, self->firingPatternToUseStage2, "FiringPatternToUseStage2", "false");
    BindConfig(self, source, self->firingPatternStage3, "FiringPatternStage3", "false");
    BindConfig(self, source, self->firingPatternToUseStage3, "FiringPatternToUseStage3", "false");
    BindConfig(self, source, self->firingPatternRest, "FiringPatternRest", "2.0");
    BindConfig(self, source, self->losFailForceMeleeTimeOut, "LOSFailForceMeleeTimeOut", "2.0");
    ParsePatterns(self, self->firingPatterns->text, self->patterns);
    ParseAngles(self, self->firingAngles->text, self->patterns);
    if (self->firingPatternByHealth->integer) {
        ParseStage(self, self->firingPatternStage1->text, self->firingPatternToUseStage1->integer, &self->stages[0]);
        ParseStage(self, self->firingPatternStage2->text, self->firingPatternToUseStage2->integer, &self->stages[1]);
        ParseStage(self, self->firingPatternStage3->text, self->firingPatternToUseStage3->integer, &self->stages[2]);
    }
    PropertySource::Context* context = source->properties->context;
    void* data = context;
    if (context) data = context->data;
    self->context = data;
    self->timer = initialTime;
    self->meleeTimer = initialTime;
    self->background = true;
}
#endif

#ifdef RANGE_LoadScare
struct Scare : Behavior {
    char unknown38[0x8];
    Property* scareDistance;
    Property* scareTurnRate;
};

void LoadScare(Scare* self, Source* source) {
    Bind(self, source, self->scareDistance, "ScareDistance", "2.f");
    Bind(self, source, self->scareTurnRate, "ScareTurnRate", "2.f");
}
#endif

#ifdef RANGE_LoadCrawlerSpin
struct CrawlerSpin : Attack {
    char unknown5C[0x8];
    Property* travelTolerance;
    Property* turnRate;
    Property* spinFXName;
    Property* paintCoverLeftFrontFX;
    Property* paintCoverRightFrontFX;
    Property* paintCoverLeftBackFX;
    Property* paintCoverRightBackFX;
    Property* desiredMinDistanceFromTarget;
    Property* fleeMinTravelDistance;
    Property* fleeTime;
    Property* fleeSpeed;
    Property* spinAttackMaxSpeedStartDistance;
    Property* spinAttackMinSpeedStartDistance;
    Property* spinAttackTravelSpeedMin;
    Property* spinAttackTravelSpeedMax;
    Property* spinAttackOffScreenSpeedMultiplier;
    Property* paintInPerFrame;
    EffectList toonPieces;
};

void LoadCrawlerSpin(CrawlerSpin* self, Source* source) {
    LoadAttack(self, source);
    if (!crawlerEffects.size) {
        ReturnedName group = self->GetName();
        Name key = {Intern("PaintInFXCount")};
        ReadCrawlerList(&crawlerEffects, group, source, key, "PaintInFX%03d");
        ReleaseName(&key);
        ReleaseName(&group);
    }
    if (!self->toonPieces.size) {
        ReturnedName group = self->GetName();
        Name key = {Intern("ToonPieceCount")};
        ReadCrawlerList(&self->toonPieces, group, source, key, "ToonPiece%03d");
        ReleaseName(&key);
        ReleaseName(&group);
    }
    Bind(self, source, self->travelTolerance, "TravelTolerance", "0.3");
    Bind(self, source, self->turnRate, "TurnRate", "1.f");
    Bind(self, source, self->spinFXName, "SpinFXName", "BeetleworxCrawler_SpinFX");
    Bind(self, source, self->paintCoverLeftFrontFX, "PaintCoverLeftFrontFX", "BeetleworxCrawler_PaintIn_LeftFront");
    Bind(self, source, self->paintCoverRightFrontFX, "PaintCoverRightFrontFX", "BeetleworxCrawler_PaintIn_RightFront");
    Bind(self, source, self->paintCoverLeftBackFX, "PaintCoverLeftBackFX", "BeetleworxCrawler_PaintIn_LeftBack");
    Bind(self, source, self->paintCoverRightBackFX, "PaintCoverRightBackFX", "BeetleworxCrawler_PaintIn_RightBack");
    Bind(self, source, self->desiredMinDistanceFromTarget, "DesiredMinDistanceFromTarget", "1.0");
    Bind(self, source, self->fleeMinTravelDistance, "FleeMinTravelDistance", "1.0");
    Bind(self, source, self->fleeTime, "FleeTime", "10.f");
    Bind(self, source, self->fleeSpeed, "FleeSpeed", "10.f");
    Bind(self, source, self->spinAttackMaxSpeedStartDistance, "SpinAttackMaxSpeedStartDistance", "1.0");
    Bind(self, source, self->spinAttackMinSpeedStartDistance, "SpinAttackMinSpeedStartDistance", "1.0");
    Bind(self, source, self->spinAttackTravelSpeedMin, "SpinAttackTravelSpeedMin", "1.0");
    Bind(self, source, self->spinAttackTravelSpeedMax, "SpinAttackTravelSpeedMax", "1.0");
    Bind(self, source, self->spinAttackOffScreenSpeedMultiplier, "SpinAttackOffScreenSpeedMultiplier", "1.0");
    Bind(self, source, self->paintInPerFrame, "PaintInPerFrame", "0.5");
}
#endif

#ifdef RANGE_LoadVulnerable
struct Vulnerable : Attack {
    char unknown5C[0x24];
    Property* weakPointFX;
    Property* smokeFX;
    Property* shockFX;
    Property* shockFXLeg;
    Property* vulnerableTime;
    Property* vulnerableSpotFaceAway;
};

void LoadVulnerable(Vulnerable* self, Source* source) {
    LoadAttack(self, source);
    Bind(self, source, self->vulnerableTime, "VulnerableTime", "5.f");
    Bind(self, source, self->vulnerableSpotFaceAway, "VulnerableSpotFaceAway", "false");
    Bind(self, source, self->weakPointFX, "WeakPointFX", "");
    Bind(self, source, self->smokeFX, "SmokeFX", "");
    Bind(self, source, self->shockFX, "ShockFX", "");
    Bind(self, source, self->shockFXLeg, "ShockFXLeg", "");
}
#endif

#ifdef RANGE_LoadThinned
struct Thinned : Melee {
    char unknown7C[0xc];
    EffectList toonPieces;
    char unknown90[0x10];
    Property* fleeDesiredMinDistanceFromTarget;
    Property* fleeMinTravelDistance;
    Property* fleeTime;
    Property* fleeSpeed;
    Property* paintInPerFrame;
};

void LoadThinned(Thinned* self, Source* source) {
    LoadMelee(self, source);
    if (!self->toonPieces.size) {
        ReturnedName group = self->GetName();
        Name key = {Intern("ToonPieceCount")};
        ReadThinnedList(&self->toonPieces, group, source, key, "ToonPiece%03d");
        ReleaseName(&key);
        ReleaseName(&group);
    }
    if (!thinnedEffects.size) {
        ReturnedName group = self->GetName();
        Name key = {Intern("PaintInFXCount")};
        ReadThinnedList(&thinnedEffects, group, source, key, "PaintInFX%03d");
        ReleaseName(&key);
        ReleaseName(&group);
    }
    Bind(self, source, self->fleeDesiredMinDistanceFromTarget, "FleeDesiredMinDistanceFromTarget", "1.0");
    Bind(self, source, self->fleeMinTravelDistance, "FleeMinTravelDistance", "1.0");
    Bind(self, source, self->fleeTime, "FleeTime", "10.f");
    Bind(self, source, self->fleeSpeed, "FleeSpeed", "10.f");
    Bind(self, source, self->paintInPerFrame, "PaintInPerFrame", "0.5");
}
#endif

#ifdef RANGE_LoadFlee
struct Flee : Behavior {
    Property* fleeSpeed;
    Property* fleeDistance;
};

void LoadFlee(Flee* self, Source* source) {
    BindConfig(self, source, self->fleeSpeed, "FleeSpeed", "5.f");
    BindConfig(self, source, self->fleeDistance, "FleeDistance", "30.f");
}
#endif

struct StimReaction : Behavior {
    char unknown38[0x74];
    Property* reactToNonDamagingStim;
    Property* timeBetweenReacts;
    Property* faceStimDirection;
    Property* hitEffectName;
    Property* missEffectName;
    Property* differentReactionForBackStim;
    Property* backStimRangeRadiansMin;
    Property* backStimRangeRadiansMax;
    Property* animationTimeOut;
    Property* minimumStimAmount;
    Property* stimulusAlias;
};

#ifdef RANGE_LoadStimReaction
void LoadStimReaction(StimReaction* self, Source* source) {
    BindConfig(self, source, self->reactToNonDamagingStim, "ReactToNonDamagingStim", "false");
    BindConfig(self, source, self->timeBetweenReacts, "TimeBetweenReacts", "0.f");
    BindConfig(self, source, self->faceStimDirection, "FaceStimDirection", "false");
    BindConfig(self, source, self->hitEffectName, "HitEffectName", "");
    BindConfig(self, source, self->missEffectName, "MissEffectName", "");
    BindConfig(self, source, self->differentReactionForBackStim, "DifferentReactionForBackStim", "false");
    BindConfig(self, source, self->backStimRangeRadiansMin, "BackStimRangeRadiansMin", "0");
    BindConfig(self, source, self->backStimRangeRadiansMax, "BackStimRangeRadiansMax", "0");
    BindConfig(self, source, self->animationTimeOut, "AnimationTimeOut", "5.f");
    BindConfig(self, source, self->minimumStimAmount, "MinimumStimAmount", "0.f");
    BindConfig(self, source, self->stimulusAlias, "StimulusAlias", "");
    LoadMood(self, source);
}
#endif

#ifdef RANGE_LoadHideReaction
struct HideReaction : StimReaction {
    char unknownD8[0x10];
    Property* disableCollision;
    Property* hideCharacter;
    Property* snapToFacePlayer;
};

void LoadHideReaction(HideReaction* self, Source* source) {
    BindConfig(self, source, self->disableCollision, "DisableCollision", "false");
    BindConfig(self, source, self->hideCharacter, "HideCharacter", "false");
    BindConfig(self, source, self->snapToFacePlayer, "SnapToFacePlayer", "false");
    LoadStimReaction(self, source);
}
#endif

#ifdef RANGE_LoadVacuum
struct Vacuum : Attack {
    char unknown5C[0x5c];
    Property* rotateToFaceTarget;
    Property* suctionMinSpeed;
    Property* suctionMaxSpeed;
    Property* abortDistance;
    Property* damageToChoke;
    Property* moveAwayAfterChoke;
    Property* coneHalfAngle;
    Property* vacuumTime;
    Property* timeBetweenHitReacts;
    Property* vacuumNoTargetTime;
    Property* paintGuardianMultiplier;
    Property* thinnerGuardianMultiplier;
};

void LoadVacuum(Vacuum* self, Source* source) {
    LoadAttack(self, source);
    Bind(self, source, self->suctionMinSpeed, "SuctionMinSpeed", "0.12f");
    Bind(self, source, self->suctionMaxSpeed, "SuctionMaxSpeed", "0.20f");
    Bind(self, source, self->abortDistance, "AbortDistance", "3.f");
    Bind(self, source, self->damageToChoke, "DamageToChoke", "10.f");
    Bind(self, source, self->moveAwayAfterChoke, "MoveAwayAfterChoke", "2.f");
    Bind(self, source, self->coneHalfAngle, "ConeHalfAngle", "90.f");
    Bind(self, source, self->vacuumTime, "VacuumTime", "8.f");
    Bind(self, source, self->vacuumNoTargetTime, "VacuumNoTargetTime", "1.f");
    Bind(self, source, self->timeBetweenHitReacts, "TimeBetweenHitReacts", "0.5f");
    Bind(self, source, self->rotateToFaceTarget, "RotateToFaceTarget", "true");
    Bind(self, source, self->paintGuardianMultiplier, "PaintGuardianMultiplier", "1.f");
    Bind(self, source, self->thinnerGuardianMultiplier, "ThinnerGuardianMultiplier", "1.f");
}
#endif

#ifdef RANGE_LoadSweepArc
struct SweepArc : Behavior {
    bool sweeping;
    bool returning;
    char unknown3A[0x6];
    int arc;
    Property* arcOneSweepAngle;
    Property* arcOneSweepSpeed;
    Property* arcTwoSweepAngle;
    Property* arcTwoSweepSpeed;
};

void LoadSweepArc(SweepArc* self, Source* source) {
    self->sweeping = false;
    self->returning = false;
    self->arc = 0;
    Bind(self, source, self->arcOneSweepAngle, "ArcOneSweepAngle", "180");
    Bind(self, source, self->arcOneSweepSpeed, "ArcOneSweepSpeed", "90");
    Bind(self, source, self->arcTwoSweepAngle, "ArcTwoSweepAngle", "360");
    Bind(self, source, self->arcTwoSweepSpeed, "ArcTwoSweepSpeed", "180");
}
#endif

#ifdef RANGE_LoadMoodRange
struct MoodRange : Behavior {
    char unknown38[0x18];
    Property* idleTime;
    Property* range;
    Property* angleTolerance;
    Property* activateInNegativeMood;
};

void LoadMoodRange(MoodRange* self, Source* source) {
    BindConfig(self, source, self->range, "Range", "3.0f");
    BindConfig(self, source, self->idleTime, "IdleTime", "1.0f");
    BindConfig(self, source, self->angleTolerance, "AngleTolerance", "45.0f");
    BindConfig(self, source, self->activateInNegativeMood, "ActivateInNegativeMood", "false");
}
#endif
}
