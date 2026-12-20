// Retail behavior tables select three identifiers through offsets 0x68,
// 0x70 and 0x74. Their meanings differ, so keep the three domains distinct.
struct DamageReaction;
extern "C" {
#ifdef RANGE_ReactionBase
struct Timer {
    virtual void Reset();
    virtual float Remaining();
    unsigned unknown;
    unsigned long long ticks;
};
struct DamageReaction {
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual int IsReady();
    char unknown04[0x40-4];
    Timer timer;
};
extern const float zeroTime;
int ReactionCategory(DamageReaction*) { return 0x20; }
int ReactionFlag20(DamageReaction*) { return 1; }
int ReactionFlag24(DamageReaction*) { return 1; }
int CanReact(DamageReaction* self) { return self->IsReady(); }
int IsWaiting(DamageReaction* self) { return !self->IsReady(); }
int TimerReady(DamageReaction* self) {
    if (self->timer.ticks == 0 || self->timer.Remaining() > zeroTime)
        return 0;
    return 1;
}
#endif

#ifdef RANGE_PaintReaction
int PaintId(DamageReaction*) { return 1; }
int PaintIndex(DamageReaction*) { return 0; }
int PaintResult(DamageReaction*) { return 5; }
#endif
#ifdef RANGE_ThinnerReaction
int ThinnerId(DamageReaction*) { return 0; }
int ThinnerIndex(DamageReaction*) { return 1; }
int ThinnerResult(DamageReaction*) { return 6; }
#endif
#ifdef RANGE_PhysicalReaction
int PhysicalId(DamageReaction*) { return 2; }
int PhysicalIndex(DamageReaction*) { return 2; }
int PhysicalResult(DamageReaction*) { return 7; }
#endif
#ifdef RANGE_KnockbackReaction
int KnockbackId(DamageReaction*) { return 3; }
int KnockbackIndex(DamageReaction*) { return 10; }
int KnockbackResult(DamageReaction*) { return 11; }
#endif
#ifdef RANGE_SpinReaction
int SpinId(DamageReaction*) { return 8; }
int SpinIndex(DamageReaction*) { return 3; }
int SpinResult(DamageReaction*) { return 8; }
#endif
#ifdef RANGE_AnvilReaction
int AnvilIndex(DamageReaction*) { return 4; }
int AnvilResult(DamageReaction*) { return 9; }
int AnvilEvent(DamageReaction*) { return 0x8023; }
#endif
}
