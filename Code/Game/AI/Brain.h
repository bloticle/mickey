#pragma once
#include "Entities/EntityLookup.h"

struct Blackboard {
    Handle target;
    bool reevaluateRequired, recentlyAttacked;
    Handle targetHint, repellent, attraction, stun;
    bool canSeePlayer;
    Handle mostValuedTarget;
    bool canReachMostValuedTarget;
    float lastAttackedTime, kamikazeChaseStarted, hasChaseStarted;
    bool hasScaredPlayer;
};

struct Behavior;
typedef Behavior* (*BehaviorFactory)();
struct Behavior {
    virtual BehaviorFactory GetFactory() = 0;
    char unknown04[0x0C];
    float timer;
};

struct Brain {
    char unknown00[0x54];
    Blackboard blackboard;
    char unknown88[0x0C];
    Behavior** behaviors;
    unsigned short behaviorCount;
    char unknown9A[0x0E];
    Handle permanentTarget;
    unsigned sightMask;

    Behavior* BehaviorAt(unsigned short index) const {
        return behaviors[index];
    }
};

extern "C" {
Brain* FindBrain(EntityView*);
void ClearTarget(Brain*);
unsigned GetSightMask(Brain*);
void SetSightMask(Brain*, unsigned);
void SetPermanentTarget(Brain*, Handle);
}
