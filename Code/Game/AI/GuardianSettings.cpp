#include "Components/CachedObject.h"

struct GuardianValue : CachedObject {
    char unknown08[16];
    int integer;
    float number;
};

struct GuardianSettings {
    GuardianValue* maxHealth;
    GuardianValue* movementSpeed;
    GuardianValue* targetSpeed;
    GuardianValue* acceleration;
    GuardianValue* undulatingSpeed;
    GuardianValue* followingDistance;
    GuardianValue* damageToEnemies;
    GuardianValue* damageToToon;
    GuardianValue* damageFromCollision;
    GuardianValue* normalHorizAmplitude;
    GuardianValue* horizontalAmplitude;
    GuardianValue* horizontalAmplitudeSpeed;
    GuardianValue* horizontalFrequency;
    GuardianValue* normalVertAmplitude;
    GuardianValue* verticalAmplitude;
    GuardianValue* verticalAmplitudeSpeed;
    GuardianValue* verticalFrequency;
    GuardianValue* lengthOfUndulation;
    GuardianValue* intervalBetweenUndulations;
    GuardianValue* chanceToChangeDirections;
};

struct GuardianRuntime {
    char component[0x2C];
    char listener[8];
    GuardianValue* maxHealth;
    GuardianValue* movementSpeed;
    GuardianValue* targetSpeed;
    GuardianValue* undulatingSpeed;
    GuardianValue* followingDistance;
    GuardianValue* damageToEnemies;
    GuardianValue* damageToToon;
    GuardianValue* damageFromCollision;
    GuardianValue* springiness;
    GuardianValue* normalHorizAmplitude;
    GuardianValue* horizontalAmplitude;
    GuardianValue* horizontalFrequency;
    GuardianValue* normalVertAmplitude;
    GuardianValue* verticalAmplitude;
    GuardianValue* verticalFrequency;
    GuardianValue* lengthOfUndulation;
    GuardianValue* intervalBetweenUndulations;
    GuardianValue* chanceToChangeDirections;
    int health;
    char unknown80[0x6C];
    float normalSpeed, unknownF0, acceleration;
    float verticalBase, unknownFC, verticalRate;
    float horizontalBase, unknown108, horizontalRate;
    float speed, goalSpeed, speedRate;
    char state[0xD4];
};

inline void Assign(GuardianValue*& slot, GuardianValue* const& source) {
    GuardianValue* old = slot;
    if (old != source) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        slot = source;
        GuardianValue* next = slot;
        if (next)
            IncrementReference(next->references);
    }
}
inline void Release(GuardianValue** slot) {
    if (slot) {
        GuardianValue* value = *slot;
        if (value && !DecrementReference(value->references))
            value->DeleteThis();
    }
}

extern "C" {
void DestroyState(void*);
void DestroyListener(void*,int);
void DestroyComponent(void*,int);
void Free(void*);
void NiDeleteObject(void*,unsigned);

#ifdef RANGE_ApplyGuardianSettings
void ApplyGuardianSettings(GuardianRuntime* self, const GuardianSettings& values) {
    Assign(self->maxHealth,values.maxHealth);
    Assign(self->movementSpeed,values.movementSpeed);
    Assign(self->targetSpeed,values.targetSpeed);
    Assign(self->undulatingSpeed,values.undulatingSpeed);
    self->acceleration = values.acceleration->number;
    self->normalSpeed = self->movementSpeed->number;
    Assign(self->followingDistance,values.followingDistance);
    Assign(self->damageToEnemies,values.damageToEnemies);
    Assign(self->damageToToon,values.damageToToon);
    Assign(self->damageFromCollision,values.damageFromCollision);
    Assign(self->normalHorizAmplitude,values.normalHorizAmplitude);
    Assign(self->horizontalAmplitude,values.horizontalAmplitude);
    Assign(self->horizontalFrequency,values.horizontalFrequency);
    self->horizontalRate = values.horizontalAmplitudeSpeed->number;
    self->horizontalBase = self->normalHorizAmplitude->number;
    Assign(self->normalVertAmplitude,values.normalVertAmplitude);
    Assign(self->verticalAmplitude,values.verticalAmplitude);
    Assign(self->verticalFrequency,values.verticalFrequency);
    self->verticalRate = values.verticalAmplitudeSpeed->number;
    self->verticalBase = self->normalVertAmplitude->number;
    Assign(self->lengthOfUndulation,values.lengthOfUndulation);
    Assign(self->intervalBetweenUndulations,values.intervalBetweenUndulations);
    Assign(self->chanceToChangeDirections,values.chanceToChangeDirections);
    self->health = self->maxHealth->integer;
    self->speedRate = values.acceleration->number;
    self->speed = self->movementSpeed->number;
    self->goalSpeed = self->movementSpeed->number;
}
#endif

#ifdef RANGE_CopyGuardianSettings
GuardianSettings* CopyGuardianSettings(GuardianSettings* self, const GuardianSettings& values) {
    Assign(self->maxHealth,values.maxHealth);
    Assign(self->movementSpeed,values.movementSpeed);
    Assign(self->targetSpeed,values.targetSpeed);
    Assign(self->acceleration,values.acceleration);
    Assign(self->undulatingSpeed,values.undulatingSpeed);
    Assign(self->followingDistance,values.followingDistance);
    Assign(self->damageToEnemies,values.damageToEnemies);
    Assign(self->damageToToon,values.damageToToon);
    Assign(self->damageFromCollision,values.damageFromCollision);
    Assign(self->normalHorizAmplitude,values.normalHorizAmplitude);
    Assign(self->horizontalAmplitude,values.horizontalAmplitude);
    Assign(self->horizontalAmplitudeSpeed,values.horizontalAmplitudeSpeed);
    Assign(self->horizontalFrequency,values.horizontalFrequency);
    Assign(self->normalVertAmplitude,values.normalVertAmplitude);
    Assign(self->verticalAmplitude,values.verticalAmplitude);
    Assign(self->verticalAmplitudeSpeed,values.verticalAmplitudeSpeed);
    Assign(self->verticalFrequency,values.verticalFrequency);
    Assign(self->lengthOfUndulation,values.lengthOfUndulation);
    Assign(self->intervalBetweenUndulations,values.intervalBetweenUndulations);
    Assign(self->chanceToChangeDirections,values.chanceToChangeDirections);
    return self;
}
#endif

#ifdef RANGE_DestroyGuardianSettings
GuardianSettings* DestroyGuardianSettings(GuardianSettings* self, int deleting) {
    if (self) {
        Release(&self->chanceToChangeDirections);
        Release(&self->intervalBetweenUndulations);
        Release(&self->lengthOfUndulation);
        Release(&self->verticalFrequency);
        Release(&self->verticalAmplitudeSpeed);
        Release(&self->verticalAmplitude);
        Release(&self->normalVertAmplitude);
        Release(&self->horizontalFrequency);
        Release(&self->horizontalAmplitudeSpeed);
        Release(&self->horizontalAmplitude);
        Release(&self->normalHorizAmplitude);
        Release(&self->damageFromCollision);
        Release(&self->damageToToon);
        Release(&self->damageToEnemies);
        Release(&self->followingDistance);
        Release(&self->undulatingSpeed);
        Release(&self->acceleration);
        Release(&self->targetSpeed);
        Release(&self->movementSpeed);
        Release(&self->maxHealth);
        if (deleting > 0)
            Free(self);
    }
    return self;
}
#endif

#ifdef RANGE_DestroyGuardianController
GuardianRuntime* DestroyGuardianController(GuardianRuntime* self, int deleting) {
    if (self) {
        if (&self->state)
            DestroyState(self->state);
        Release(&self->chanceToChangeDirections);
        Release(&self->intervalBetweenUndulations);
        Release(&self->lengthOfUndulation);
        Release(&self->verticalFrequency);
        Release(&self->verticalAmplitude);
        Release(&self->normalVertAmplitude);
        Release(&self->horizontalFrequency);
        Release(&self->horizontalAmplitude);
        Release(&self->normalHorizAmplitude);
        Release(&self->springiness);
        Release(&self->damageFromCollision);
        Release(&self->damageToToon);
        Release(&self->damageToEnemies);
        Release(&self->followingDistance);
        Release(&self->undulatingSpeed);
        Release(&self->targetSpeed);
        Release(&self->movementSpeed);
        Release(&self->maxHealth);
        DestroyListener(self->listener,0);
        DestroyComponent(self,0);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(GuardianRuntime));
    }
    return self;
}
#endif
}
