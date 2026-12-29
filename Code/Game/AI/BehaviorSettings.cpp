#include "BehaviorSettings.h"

struct Timer { virtual void Set(float); };

extern "C" {
#ifdef RANGE_LoadAttack
void LoadAttack(Attack* self, Source* source) {
    FloatConfig(self, source, self->windupIdleTime, "WindupIdleTime", 0);
    IntegerConfig(self, source, self->postAttackIdleCycleMin, "PostAttack_IdleCycleMin", 0);
    IntegerConfig(self, source, self->postAttackIdleCycleMax, "PostAttack_IdleCycleMax", 0);
    BooleanConfig(self, source, self->requiresPermission, "RequiresPermission", "true");
}
#endif

#ifdef RANGE_LoadAlarm
struct Alarm : Behavior {
    char unknown38[0x1c];
    float delayMin;
    float delayMax;
    char unknown5C[0x4];
    float tolerance;
    float timeBetweenAlarmResponses;
    char unknown68[0x10];
    Timer timer;
};

void LoadAlarm(Alarm* self, Source* source) {
    FloatConfig(self, source, self->delayMin, "DelayMin", "2.f");
    FloatConfig(self, source, self->delayMax, "DelayMax", "2.f");
    FloatConfig(self, source, self->tolerance, "Tolerance", "2.f");
    FloatConfig(self, source, self->timeBetweenAlarmResponses, "TimeBetweenAlarmResponses", "2.f");
    self->timer.Set(zero);
}
#endif

#ifdef RANGE_LoadAttackMove
struct AttackMove : Attack {
    char unknown5C[0xc];
    Property* overrideTurnRate;
    Property* turnRate;
    Property* moveSpeed;
    Property* turnBeforeAttack;
    Property* fudgeFactor;
    Property* stopFx;
};

void LoadAttackMove(AttackMove* self, Source* source) {
    LoadAttack(self, source);
    Bind(self, source, self->fudgeFactor, "FudgeFactor", "0.f");
    Bind(self, source, self->stopFx, "StopFx", "false");
    Bind(self, source, self->overrideTurnRate, "OverrideTurnRate", "False");
    Bind(self, source, self->turnRate, "TurnRate", "1.f");
    Bind(self, source, self->moveSpeed, "MoveSpeed", "9.f");
    Bind(self, source, self->turnBeforeAttack, "TurnBeforeAttack", "false");
}
#endif

#ifdef RANGE_LoadCharge
struct Charge : Attack {
    char unknown5C[0x60];
    Vulnerabilities charging;
    Vulnerabilities normal;
    char unknownCC[0xc];
    Property* moveSpeed;
    Property* targetHitTolerance;
    Property* hintTolerance;
    Property* hintSpeed;
    Property* hintHitTolerance;
    Property* loopingCharge;
    Property* topMoveSpeed;
    Property* rampUpTime;
    Property* timeStoppedToDetectHit;
    Property* minimumDistanceToFleeAfterAttack;
    Property* boundaryHitTolerance;
    Property* fleeDistance;
    Property* fleeTime;
    Property* fleeSpeed;
    Property* changeVulnerabilitiesOnCharge;
    Property* chargePaintVulnerability;
    Property* chargeThinnerVulnerability;
    Property* chargeKnockbackVulnerability;
    Property* timeToRelinquishAttackSlot;
};

void LoadCharge(Charge* self, Source* source) {
    LoadAttack(self, source);
    Bind(self, source, self->moveSpeed, "MoveSpeed", "10.f");
    Bind(self, source, self->targetHitTolerance, "TargetHitTolerance", "1.5f");
    Bind(self, source, self->hintTolerance, "HintTolerance", "2.f");
    Bind(self, source, self->hintSpeed, "HintSpeed", "4.f");
    Bind(self, source, self->hintHitTolerance, "HintHitTolerance", "2.f");
    Bind(self, source, self->loopingCharge, "LoopingCharge", "false");
    Bind(self, source, self->topMoveSpeed, "TopMoveSpeed", "0.f");
    Bind(self, source, self->rampUpTime, "RampUpTime", "0.f");
    Bind(self, source, self->timeStoppedToDetectHit, "TimeStoppedToDetectHit", "0.1f");
    Bind(self, source, self->minimumDistanceToFleeAfterAttack, "MinimumDistanceToFleeAfterAttack", "10.0f");
    Bind(self, source, self->boundaryHitTolerance, "BoundaryHitTolerance", "10.0f");
    Bind(self, source, self->fleeDistance, "FleeDistance", "10.f");
    Bind(self, source, self->fleeTime, "FleeTime", "10.f");
    Bind(self, source, self->fleeSpeed, "FleeSpeed", "10.f");
    Bind(self, source, self->changeVulnerabilitiesOnCharge, "ChangeVulnerabilitiesOnCharge", "false");
    Bind(self, source, self->chargePaintVulnerability, "ChargePaintVulnerability", "1.f");
    Bind(self, source, self->chargeThinnerVulnerability, "ChargeThinnerVulnerability", "1.f");
    Bind(self, source, self->chargeKnockbackVulnerability, "ChargeKnockbackVulnerability", "1.f");
    Bind(self, source, self->timeToRelinquishAttackSlot, "TimeToRelinquishAttackSlot", "5000.f");

    Vulnerability entry;
    entry.amount = zero;
    entry.duration = zero;
    entry.type = 0;
    entry.amount = self->chargeThinnerVulnerability->value;
    InsertVulnerability(&self->charging, self->charging.size, entry);
    entry.type = 1;
    entry.amount = self->chargePaintVulnerability->value;
    InsertVulnerability(&self->charging, self->charging.size, entry);
    entry.type = 3;
    entry.amount = self->chargeKnockbackVulnerability->value;
    InsertVulnerability(&self->charging, self->charging.size, entry);
    entry.type = 3;
    entry.amount = zero;
    InsertVulnerability(&self->normal, self->normal.size, entry);
}
#endif

#ifdef RANGE_LoadChase
struct Chase : Behavior {
    char unknown38[0x8];
    Property* chaseSpeed;
    Property* chaseTolerance;
    Property* slowChaseSpeed;
    Property* slowChaseRange;
    Property* slowChaseTime;
    Property* extraLineTest;
    Property* chaseHintRefineGoalTolerance;
    Property* chaseHintGotoTolerance;
};

void LoadChase(Chase* self, Source* source) {
    Bind(self, source, self->chaseSpeed, "ChaseSpeed", "5.f");
    Bind(self, source, self->chaseTolerance, "ChaseTolerance", "2.f");
    Bind(self, source, self->slowChaseSpeed, "SlowChaseSpeed", "2.f");
    Bind(self, source, self->slowChaseRange, "SlowChaseRange", "5.f");
    Bind(self, source, self->slowChaseTime, "SlowChaseTime", "2.f");
    Bind(self, source, self->extraLineTest, "ExtraLineTest", "false");
    Bind(self, source, self->chaseHintRefineGoalTolerance, "ChaseHintRefineGoalTolerance", "2.0");
    Bind(self, source, self->chaseHintGotoTolerance, "ChaseHintGotoTolerance", "0.1");
    self->background = true;
}
#endif

#ifdef RANGE_LoadStun
struct Stun : Behavior {
    Property* stunTime;
    char unknown3C[0x14];
    Timer timer;
};

void LoadStun(Stun* self, Source* source) {
    Bind(self, source, self->stunTime, "StunTime", "1.0");
    self->timer.Set(zero);
}
#endif

#ifdef RANGE_LoadRepel
struct Repel : Behavior {
    char unknown38[0x8];
    Property* repelRadius;
};

void LoadRepel(Repel* self, Source* source) {
    Bind(self, source, self->repelRadius, "RepelRadius", "5.f");
}
#endif

#ifdef RANGE_LoadTreasure
struct Treasure : Behavior {
    char unknown38[0x8];
    float gotoSpeed;
    float tolerance;
    float minimumTreasureDistance;
};

void LoadTreasure(Treasure* self, Source* source) {
    FloatConfig(self, source, self->gotoSpeed, "GotoSpeed", "5.f");
    FloatConfig(self, source, self->tolerance, "Tolerance", "2.f");
    FloatConfig(self, source, self->minimumTreasureDistance, "MinimumTreasureDistance", "2.f");
    self->minimumTreasureDistance *= self->minimumTreasureDistance;
}
#endif

#ifdef RANGE_LoadMelee
void LoadMelee(Melee* self, Source* source) {
    LoadAttack(self, source);
    Bind(self, source, self->rotateToFaceTarget, "RotateToFaceTarget", "true");
    Bind(self, source, self->interruptSamePriorityAttacks, "InterruptSamePriorityAttacks", "false");
    Bind(self, source, self->relinquishAttackSlot, "RelinquishAttackSlot", "-1");
}
#endif

#ifdef RANGE_LoadAirborne
struct Airborne : Behavior {
    char unknown38[0x28];
    Property* landTimeout;
    Property* timeInAir;
};

void LoadAirborne(Airborne* self, Source* source) {
    BindConfig(self, source, self->landTimeout, "LandTimeout", "5.0f");
    BindConfig(self, source, self->timeInAir, "TimeInAir", "0.034");
}
#endif

#ifdef RANGE_LoadPatrol
struct Patrol : Behavior {
    char unknown38[0x30];
    Property* movingTurnSpeedRatio;
    Property* decelerationRatio;
};

void LoadPatrol(Patrol* self, Source* source) {
    Bind(self, source, self->movingTurnSpeedRatio, "MovingTurnSpeedRatio", "0.1f");
    Bind(self, source, self->decelerationRatio, "DecelerationRatio", "1.0f");
}
#endif

#ifdef RANGE_LoadRangedAttack
void LoadRangedAttack(RangedAttack* self, Source* source) {
    LoadAttack(self, source);
    BooleanConfig(self, source, self->faceTargetDuringWindup, "FaceTargetDuringWindup", "false");
    BooleanConfig(self, source, self->supportsMultipleAttacks, "SupportsMultipleAttacks", "false");
    IntegerConfig(self, source, self->numberOfAttacksMin, "NumberOfAttacksMin", "1");
    IntegerConfig(self, source, self->numberOfAttacksMax, "NumberOfAttacksMax", "1");
    FloatConfig(self, source, self->idleTime, "IdleTime", "2");
    FloatConfig(self, source, self->idleSpeed, "IdleSpeed", "0");
}
#endif

#ifdef RANGE_LoadRunHome
struct RunHome : Behavior {
    float runHomeSpeed;
    float runHomeDestinationTolerance;
    bool runHomeSkipAnim;
};

void LoadRunHome(RunHome* self, Source* source) {
    FloatConfig(self, source, self->runHomeSpeed, "RunHomeSpeed", "5.f");
    FloatConfig(self, source, self->runHomeDestinationTolerance, "RunHomeDestinationTolerance", "1.f");
    BooleanConfig(self, source, self->runHomeSkipAnim, "RunHomeSkipAnim", "false");
}
#endif

#ifdef RANGE_LoadSleep
struct Sleep : Behavior {
    int state;
    char unknown3C[0x14];
    float minSleepTime;
    float maxSleepTime;
    char unknown58[0x4];
    bool useSleepTime;
    bool sleepOnStartup;
    bool faceTargetOnAwake;
    bool wakeOnFriendlyPaintStim;
};

void LoadSleep(Sleep* self, Source* source) {
    Float(self, source, self->minSleepTime, "MinSleepTime", "1.f");
    Float(self, source, self->maxSleepTime, "MaxSleepTime", "9.f");
    Boolean(self, source, self->useSleepTime, "UseSleepTime", "true");
    Boolean(self, source, self->sleepOnStartup, "SleepOnStartup", "false");
    Boolean(self, source, self->faceTargetOnAwake, "FaceTargetOnAwake", "false");
    Boolean(self, source, self->wakeOnFriendlyPaintStim, "WakeOnFriendlyPaintStim", "true");
    if (self->sleepOnStartup)
        self->state = 1;
}
#endif

#ifdef RANGE_LoadSpawn
struct Spawn : Behavior {
    bool started;
    char unknown39[0x3];
    Property* animationTimeOut;
};

void LoadSpawn(Spawn* self, Source* source) {
    self->started = false;
    BindConfig(self, source, self->animationTimeOut, "AnimationTimeOut", "5.0f");
}
#endif

#ifdef RANGE_LoadSplinePatrol
struct SplinePatrol : Behavior {
    char unknown38[0x8];
    Property* startAtNearestKnot;
    Property* getSpeedFromSplineFollower;
    Property* moveSpeed;
    Property* gotoTolerance;
};

void LoadSplinePatrol(SplinePatrol* self, Source* source) {
    Bind(self, source, self->startAtNearestKnot, "StartAtNearestKnot", "false");
    Bind(self, source, self->getSpeedFromSplineFollower, "GetSpeedFromSplineFollower", "true");
    Bind(self, source, self->moveSpeed, "MoveSpeed", "2.f");
    Bind(self, source, self->gotoTolerance, "GotoTolerance", "1.f");
}
#endif

#ifdef RANGE_LoadIdle
struct Idle : Behavior {
    char unknown38[0x4];
    Property* forceIdle;
};

void LoadIdle(Idle* self, Source* source) {
    BindConfig(self, source, self->forceIdle, "ForceIdle", "false");
}
#endif

#ifdef RANGE_LoadDistanceWait
struct DistanceWait : Behavior {
    char unknown38[0x18];
    float minimumTime;
    float maximumTime;
    float distance;
};

void LoadDistanceWait(DistanceWait* self, Source* source) {
    FloatConfig(self, source, self->distance, "Distance", "10.f");
    FloatConfig(self, source, self->minimumTime, "MinimumTime", "10.f");
    FloatConfig(self, source, self->maximumTime, "MaximumTime", "15.f");
    SetupDistanceWait(self);
}
#endif

#ifdef RANGE_LoadWander
struct Wander : Behavior {
    char unknown38[0x4c];
    Property* getSpeedFromBehaviorGraph;
    Property* moveSpeed;
    Property* runProb;
    Property* runSpeed;
    Property* idleTriggerTime;
    Property* idleDuration;
    Property* longIdleTime;
    Property* minimumWanderDistance;
};

void LoadWander(Wander* self, Source* source) {
    Bind(self, source, self->getSpeedFromBehaviorGraph, "GetSpeedFromBehaviorGraph", "false");
    Bind(self, source, self->moveSpeed, "MoveSpeed", "1.f");
    Bind(self, source, self->runProb, "RunProb", "0.f");
    Bind(self, source, self->runSpeed, "RunSpeed", "5.f");
    Bind(self, source, self->idleTriggerTime, "IdleTriggerTime", "15.f");
    Bind(self, source, self->idleDuration, "IdleDuration", "5.f");
    Bind(self, source, self->longIdleTime, "LongIdleTime", "5.f");
    Bind(self, source, self->minimumWanderDistance, "MinimumWanderDistance", "10.f");
}
#endif

#ifdef RANGE_LoadAttraction
struct Attraction : Behavior {
    char unknown38[0x8];
    float attractionViewDistanceMin;
    float attractionViewDistanceMax;
    char unknown48[0x4];
    float sleepTimer;
    bool requiresKynapse;
    bool alertBeforeIdle;
    bool enableHearFootstepSensorWhileWatching;
    char unknown53[0x49];
    Property* attractionFollowSpeed;
    Property* attractionFollowSpeedCombat;
    Property* cooldownAfterAttack;
};

void LoadAttraction(Attraction* self, Source* source) {
    FloatConfig(self, source, self->attractionViewDistanceMin, "AttractionViewDistance_Min", "2.f");
    FloatConfig(self, source, self->attractionViewDistanceMax, "AttractionViewDistance_Max", "4.f");
    FloatConfig(self, source, self->sleepTimer, "SleepTimer", "-1.0f");
    BooleanConfig(self, source, self->requiresKynapse, "RequiresKynapse", "true");
    BooleanConfig(self, source, self->enableHearFootstepSensorWhileWatching, "EnableHearFootstepSensorWhileWatching", "true");
    BooleanConfig(self, source, self->alertBeforeIdle, "AlertBeforeIdle", "true");
    BindConfig(self, source, self->attractionFollowSpeed, "AttractionFollowSpeed", "1.f");
    BindConfig(self, source, self->attractionFollowSpeedCombat, "AttractionFollowSpeedCombat", "1.f");
    BindConfig(self, source, self->cooldownAfterAttack, "CooldownAfterAttack", "25.f");
    if (self->attractionViewDistanceMax < self->attractionViewDistanceMin)
        self->attractionViewDistanceMax = self->attractionViewDistanceMin;
    self->background = true;
}
#endif

#ifdef RANGE_LoadPlayerReaction
struct PlayerReaction : Behavior {
    char unknown38[0x10];
    Property* turnToFacePlayer;
    Property* playStartupAnimation;
    Property* playResolveAnimation;
};

void LoadPlayerReaction(PlayerReaction* self, Source* source) {
    BindConfig(self, source, self->turnToFacePlayer, "TurnToFacePlayer", "false");
    BindConfig(self, source, self->playStartupAnimation, "PlayStartupAnimation", "false");
    BindConfig(self, source, self->playResolveAnimation, "PlayResolveAnimation", "false");
}
#endif

#ifdef RANGE_LoadFollow
struct Follow : Behavior {
    int state;
    Property* followSpeed;
    Property* minFollowDistance;
    Property* maxFollowDistance;
};

void LoadFollow(Follow* self, Source* source) {
    Bind(self, source, self->followSpeed, "FollowSpeed", "2.f");
    Bind(self, source, self->minFollowDistance, "MinFollowDistance", "2.f");
    Bind(self, source, self->maxFollowDistance, "MaxFollowDistance", "10.f");
    self->state = 0;
    self->background = true;
}
#endif

#ifdef RANGE_LoadSell
struct Sell : Behavior {
    int state;
    char unknown3C[0x18];
    Property* sellTalkTime;
};

void LoadSell(Sell* self, Source* source) {
    self->state = 0;
    BindConfig(self, source, self->sellTalkTime, "SellTalkTime", "2.0f");
}
#endif
}
