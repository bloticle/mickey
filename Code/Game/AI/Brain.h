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

struct Brain {
    char unknown00[0x54];
    Blackboard blackboard;
    char unknown88[0x20];
    Handle permanentTarget;
    unsigned sightMask;
};

extern "C" {
void ClearTarget(Brain*);
unsigned GetSightMask(Brain*);
void SetSightMask(Brain*, unsigned);
void SetPermanentTarget(Brain*, Handle);
}
