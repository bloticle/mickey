#include "Entities/EntityLookup.h"

namespace {
struct RefCounted { virtual void AddRef() = 0; int refs; };
struct Actor : RefCounted, EntityView {};
struct BrainOwner {
    char unknown00[0x28];
    Actor* actor;
    char unknown2c[0x2d];
    bool recentlyAttacked;
};
struct Context { BrainOwner* brain; };
struct Timer {
    virtual void Reset(float);
    virtual float Elapsed();
};
struct Settings { char unknown00[0x1c]; float delay; };
struct Reaction {
    char unknown00[0x38];
    int state;
    char unknown3c[4];
    Timer timer;
    char unknown44[0xc];
    bool enabled;
    Settings* settings;
};
struct AnimationTask { char unknown00[0x38]; Timer timer; };
struct Skeleton;
struct Entry {
    char unknown00[0x14];
    float lower, upper;
    char unknown1c[0x2c];
    bool enabled, triggered;
    char unknown4a[6];
    unsigned slot;
    char unknown54[0x1c];
    unsigned id;
};
struct Position { __vec2x32float__ xy, zw; } __attribute__((aligned(16)));
struct Slot { Position position; char unknown10[0x20]; };
struct Behaviors {
    Entry** entries;
    unsigned short count;
    Entry** secondary;
    unsigned short secondaryCount;
    char unknown0e[0x22];
    Slot slots[1];
    Entry* Get(unsigned short index) const { return entries[index]; }
};
}

extern "C" {
extern const float zero;
extern bool attackFlag;
Skeleton* GetSkeleton(EntityView*);
void SendAnimationEvent(Skeleton*, int);
int FindEntry(Behaviors*, unsigned);

#ifdef RANGE_ResetAnimationTimer
void ResetAnimationTimer(AnimationTask* task, Context* context) {
    Skeleton* skeleton = GetSkeleton(context->brain->actor);
    if (skeleton) SendAnimationEvent(skeleton, 194);
    task->timer.Reset(zero);
}
#endif

#ifdef RANGE_SetAttackFlag
void SetAttackFlag(void*, Context* context) {
    context->brain->recentlyAttacked = attackFlag;
    Skeleton* skeleton = GetSkeleton(context->brain->actor);
    if (skeleton) SendAnimationEvent(skeleton, 194);
}
#endif

#ifdef RANGE_ResetReaction
void ResetReaction(Reaction* self, Context* context) {
    self->state = 0;
    SendAnimationEvent(GetSkeleton(context->brain->actor), 193);
}
#endif

#ifdef RANGE_UpdateReaction
int UpdateReaction(Reaction* self, Context* context) {
    switch (self->state) {
    case 2:
        if (self->enabled) {
            float delay = self->settings->delay;
            if (self->timer.Elapsed() > delay) {
                SendAnimationEvent(GetSkeleton(context->brain->actor), 193);
                self->state = 1;
            }
        }
        break;
    case 3:
        return 2;
    }
    return 1;
}
#endif

#ifdef RANGE_GetEntryRange
bool GetEntryRange(Behaviors* self, unsigned id, float& lower, float& upper) {
    int index = FindEntry(self, id);
    if (index == -1) return false;
    lower = self->Get(index)->lower;
    upper = self->Get(index)->upper;
    return true;
}
#endif

#ifdef RANGE_SetEntryRange
void SetEntryRange(Behaviors* self, unsigned id, float lower, float upper) {
    int index = FindEntry(self, id);
    if (index != -1) {
        self->Get(index)->lower = lower;
        self->Get(index)->upper = upper;
    }
}
#endif

#ifdef RANGE_GetEntryPosition
bool GetEntryPosition(Behaviors* self, unsigned id, Position& out) {
    int index = FindEntry(self, id);
    if (index == -1) return false;
    out = self->slots[self->Get(index)->slot].position;
    return true;
}
#endif

#ifdef RANGE_FindEntry
int FindEntry(Behaviors* self, unsigned id) {
    for (int i = 0; i < self->count; ++i) {
        unsigned current = self->Get(i)->id;
        if (current == id) return i;
    }
    return -1;
}
#endif

#ifdef RANGE_FindSecondaryEntry
int FindSecondaryEntry(Behaviors* self, unsigned id) {
    for (int i = 0; i < self->secondaryCount; ++i) {
        unsigned current = self->secondary[(unsigned short)i]->id;
        if (current == id) return i;
    }
    return -1;
}
#endif

#ifdef RANGE_EnableEntry
void EnableEntry(Behaviors* self, unsigned id, bool enabled) {
    int index = FindEntry(self, id);
    if (index != -1) {
        if (self->Get(index)->enabled || enabled)
            self->Get(index)->triggered = false;
        self->Get(index)->enabled = enabled;
    }
}
#endif
}
