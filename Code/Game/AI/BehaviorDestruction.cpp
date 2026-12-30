#include "Components/CachedObject.h"

// The Destroy slot at +0x40 in each named behavior table identifies these routines.
// Shared storage describes member placement only.
struct BeetleworxCannonRangedAttackStorage {
    char base[0x8C];
    CachedObject* settings[18];
    char unknownD4[0x14];
    CachedObject* extra;
    char unknownEC[0x4CC];
};
struct ChaseStorage {
    char base[0x40];
    CachedObject* settings[8];
    char unknown60[0x30];
};
typedef ChaseStorage MeleeSpatterChaseTargetStorage;
struct KamikazeChaseStorage : ChaseStorage {
    CachedObject* additional[8];
    char unknownB0[0x10];
};
struct FodderBlotlingWanderStorage {
    char base[0x84];
    CachedObject* settings[8];
    char unknownA4[4];
};
struct BeetleworxCannonBerserkStorage {
    char base[0x38];
    char listener[8];
    char unknown40[0x60];
    CachedObject* settings[13];
    char unknownD4[4];
};
struct BeetleworxCrawlerSpinStorage {
    char base[0x5C];
    char listener[8];
    CachedObject* settings[17];
    char memberA8[8];
    char memberB0[16];
    Name name;
    char unknownC4[12];
};
struct ChargeAttackStorage {
    char base[0x5C];
    char listener[8];
    char unknown64[0x58];
    char first[8];
    char second[8];
    char unknownCC[12];
    CachedObject* settings[19];
    char unknown124[12];
};

extern "C" {
void DestroyBehavior(void*,int);
void DestroyListener(void*,int);
void ReleaseMember(void*);
void ReleaseMemberA8(void*);
void ReleaseMemberB0(void*);
void NiDeleteObject(void*,unsigned);

inline void ReleaseEight(CachedObject** slots) {
    ReleaseSlot(&slots[7]);
    ReleaseSlot(&slots[6]);
    ReleaseSlot(&slots[5]);
    ReleaseSlot(&slots[4]);
    ReleaseSlot(&slots[3]);
    ReleaseSlot(&slots[2]);
    ReleaseSlot(&slots[1]);
    ReleaseSlot(&slots[0]);
}
inline void ReleaseMeleeSpatterChaseTarget(MeleeSpatterChaseTargetStorage* self) {
    if (self) {
        ReleaseEight(self->settings);
        DestroyBehavior(self,0);
    }
}
inline void ReleaseBehaviorBase(void* base) {
    if (base)
        DestroyBehavior(base,0);
}
inline void ReleaseIntermediate(void* base) {
    if (base)
        ReleaseBehaviorBase(base);
}

#ifdef RANGE_DeleteBeetleworxCannonRangedAttack
BeetleworxCannonRangedAttackStorage* DeleteBeetleworxCannonRangedAttack(BeetleworxCannonRangedAttackStorage* self, int deleting) {
    if (self) {
        ReleaseSlot(&self->extra);
        ReleaseSlot(&self->settings[17]);
        ReleaseSlot(&self->settings[16]);
        ReleaseEight(self->settings + 8);
        ReleaseEight(self->settings);
        ReleaseIntermediate(self);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(BeetleworxCannonRangedAttackStorage));
    }
    return self;
}
#endif

#ifdef RANGE_DeleteMeleeSpatterChaseTarget
MeleeSpatterChaseTargetStorage* DeleteMeleeSpatterChaseTarget(MeleeSpatterChaseTargetStorage* self, int deleting) {
    if (self) {
        ReleaseMeleeSpatterChaseTarget(self);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(MeleeSpatterChaseTargetStorage));
    }
    return self;
}
#endif

#ifdef RANGE_DeleteKamikazeChase
KamikazeChaseStorage* DeleteKamikazeChase(KamikazeChaseStorage* self, int deleting) {
    if (self) {
        ReleaseEight(self->additional);
        if (self) {
            ReleaseEight(self->settings);
            DestroyBehavior(self,0);
        }
        if (deleting > 0)
            NiDeleteObject(self,sizeof(KamikazeChaseStorage));
    }
    return self;
}
#endif

#ifdef RANGE_DeleteFodderBlotlingWander
FodderBlotlingWanderStorage* DeleteFodderBlotlingWander(FodderBlotlingWanderStorage* self, int deleting) {
    if (self) {
        if (self) {
            ReleaseEight(self->settings);
            DestroyBehavior(self,0);
        }
        if (deleting > 0)
            NiDeleteObject(self,sizeof(FodderBlotlingWanderStorage));
    }
    return self;
}
#endif

#ifdef RANGE_DeleteBeetleworxCannonBerserk
BeetleworxCannonBerserkStorage* DeleteBeetleworxCannonBerserk(BeetleworxCannonBerserkStorage* self, int deleting) {
    if (self) {
        ReleaseSlot(&self->settings[12]);
        ReleaseSlot(&self->settings[11]);
        ReleaseSlot(&self->settings[10]);
        ReleaseSlot(&self->settings[9]);
        ReleaseSlot(&self->settings[8]);
        ReleaseEight(self->settings);
        DestroyListener(self->listener,0);
        DestroyBehavior(self,0);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(BeetleworxCannonBerserkStorage));
    }
    return self;
}
#endif

#ifdef RANGE_DeleteBeetleworxCrawlerSpin
BeetleworxCrawlerSpinStorage* DeleteBeetleworxCrawlerSpin(BeetleworxCrawlerSpinStorage* self, int deleting) {
    if (self) {
        if (&self->name)
            ReleaseName(&self->name);
        if (&self->memberB0)
            ReleaseMemberB0(self->memberB0);
        if (&self->memberA8)
            ReleaseMemberA8(self->memberA8);
        ReleaseSlot(&self->settings[16]);
        ReleaseEight(self->settings + 8);
        ReleaseEight(self->settings);
        DestroyListener(self->listener,0);
        ReleaseBehaviorBase(self);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(BeetleworxCrawlerSpinStorage));
    }
    return self;
}
#endif

#ifdef RANGE_DeleteChargeAttack
ChargeAttackStorage* DeleteChargeAttack(ChargeAttackStorage* self, int deleting) {
    if (self) {
        ReleaseSlot(&self->settings[18]);
        ReleaseSlot(&self->settings[17]);
        ReleaseSlot(&self->settings[16]);
        ReleaseEight(self->settings + 8);
        ReleaseEight(self->settings);
        if (&self->second)
            ReleaseMember(self->second);
        if (&self->first)
            ReleaseMember(self->first);
        DestroyListener(self->listener,0);
        ReleaseBehaviorBase(self);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(ChargeAttackStorage));
    }
    return self;
}
#endif
}
