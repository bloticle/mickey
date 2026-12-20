#include "Brain.h"

extern "C" {
void UpdateTarget(Brain*, EntityView*);

void ClearTarget(Brain* brain) {
    brain->permanentTarget.id = 0;
    UpdateTarget(brain, 0);
}

unsigned GetSightMask(Brain* brain) {
    return brain->sightMask;
}

void SetSightMask(Brain* brain, unsigned mask) {
    brain->sightMask = mask;
}

void SetPermanentTarget(Brain* brain, Handle target) {
    brain->permanentTarget = target;
    World* registry = world;
    UpdateTarget(brain, target.id == 0 ? 0 : Resolve(registry, target));
}
}
