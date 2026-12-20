// SEME4Q REL .text [0x1EFD1C, 0x1EFF50). Partial layouts from observed accesses.
// The clock fields and time getter names remain provisional. The component
// interface is a secondary base at offset 8 in JPS components.
#pragma use_lmw_stmw on
struct NiFixedString;
struct EntityComponentView {
    virtual void unknown_08() = 0;
    virtual void unknown_0C() = 0;
    virtual void unknown_10() = 0;
    virtual void unknown_14() = 0;
    virtual void unknown_18() = 0;
    virtual void unknown_1C() = 0;
    virtual void unknown_20() = 0;
    virtual void unknown_24() = 0;
    virtual void unknown_28() = 0;
    virtual void unknown_2C() = 0;
    virtual void unknown_30() = 0;
    virtual void unknown_34() = 0;
    virtual void unknown_38() = 0;
    virtual void unknown_3C() = 0;
    virtual void unknown_40() = 0;
    virtual void unknown_44() = 0;
    virtual void unknown_48() = 0;
    virtual void unknown_4C() = 0;
    virtual void unknown_50() = 0;
    virtual void unknown_54() = 0;
    virtual void unknown_58() = 0;
    virtual void unknown_5C() = 0;
    virtual void unknown_60() = 0;
    virtual void unknown_64() = 0;
    virtual void unknown_68() = 0;
    virtual void unknown_6C() = 0;
    virtual void unknown_70() = 0;
    virtual void unknown_74() = 0;
    virtual void unknown_78() = 0;
    virtual void unknown_7C() = 0;
    virtual void unknown_80() = 0;
    virtual void unknown_84() = 0;
    virtual void unknown_88() = 0;
    virtual void unknown_8C() = 0;
    virtual void unknown_90() = 0;
    virtual void unknown_94() = 0;
    virtual void unknown_98() = 0;
    virtual void unknown_9C() = 0;
    virtual void unknown_A0() = 0;
    virtual void unknown_A4() = 0;
    virtual void unknown_A8() = 0;
    virtual void unknown_AC() = 0;
    virtual void unknown_B0() = 0;
    virtual void unknown_B4() = 0;
    virtual void unknown_B8() = 0;
    virtual void unknown_BC() = 0;
    virtual void unknown_C0() = 0;
    virtual void unknown_C4() = 0;
    virtual void unknown_C8() = 0;
    virtual void unknown_CC() = 0;
    virtual void unknown_D0() = 0;
    virtual void unknown_D4() = 0;
    virtual void unknown_D8() = 0;
    virtual void unknown_DC() = 0;
    virtual void unknown_E0() = 0;
    virtual void unknown_E4() = 0;
    virtual void unknown_E8() = 0;
    virtual void unknown_EC() = 0;
    virtual void unknown_F0() = 0;
    virtual void unknown_F4() = 0;
    virtual void unknown_F8() = 0;
    virtual void unknown_FC() = 0;
    virtual void unknown_100() = 0;
    virtual void unknown_104() = 0;
    virtual void unknown_108() = 0;
    virtual void unknown_10C() = 0;
    virtual void unknown_110() = 0;
    virtual void unknown_114() = 0;
    virtual void unknown_118() = 0;
    virtual void SetSourceFilename(const NiFixedString&) = 0;
    virtual void unknown_120() = 0;
    virtual void unknown_124() = 0;
    virtual void unknown_128() = 0;
    virtual void unknown_12C() = 0;
    virtual void unknown_130() = 0;
    virtual void unknown_134() = 0;
    virtual void unknown_138() = 0;
    virtual void unknown_13C() = 0;
    virtual void unknown_140() = 0;
    virtual void unknown_144() = 0;
    virtual void unknown_148() = 0;
    virtual void unknown_14C() = 0;
    virtual void unknown_150() = 0;
    virtual void unknown_154() = 0;
    virtual void unknown_158() = 0;
    virtual void unknown_15C() = 0;
    virtual void unknown_160() = 0;
    virtual void unknown_164() = 0;
    virtual void unknown_168() = 0;
    virtual void unknown_16C() = 0;
    virtual void unknown_170() = 0;
    virtual int IsJpsComponent() = 0;
};

struct RefObjectView { virtual void unknown() = 0; unsigned references; };

struct JPSComponentTimeView : RefObjectView, EntityComponentView {
    char unknown0C[20];
    unsigned char unused : 1;
    unsigned char paused : 1;
    unsigned char useDilatedTime : 1;
};

struct EntityTimeView {
    char reserved[24];
    EntityComponentView** components;
    unsigned capacity, count;
    char unknown[28];
    unsigned char useDilatedTime, paused;
};

struct EntityClockView {
    char reserved[16];
    double elapsed, scaledElapsed;
    char unknown[32];
    float delta, scaledDelta;
    char unknown2[16];
    float timeScale;
};
extern "C" {
// These constants belong to separate shared locations in the retail pool.
extern const float kEntityTimeZero;
extern const float kEntityTimeOne;
extern EntityClockView* g_entityClock;
void NiEntityInterface_SetSourceFilename(void*, const NiFixedString&);
void JPSGeneralEntity_SetSourceFilename(EntityTimeView* entity, const NiFixedString& file) {
    NiEntityInterface_SetSourceFilename(reinterpret_cast<char*>(entity) + 8, file);
    unsigned count = entity->count;
    for (unsigned i = 0; i < count; ++i)
        entity->components[i]->SetSourceFilename(file);
}

float JPSGeneralEntity_GetDeltaTime(EntityTimeView* entity) {
    float dt = kEntityTimeZero;
    if (!entity->paused)
        dt = entity->useDilatedTime ? g_entityClock->scaledDelta : g_entityClock->delta;
    return dt;
}

float JPSGeneralEntity_GetTime(EntityTimeView* entity) {
    return entity->useDilatedTime ? (float)g_entityClock->scaledElapsed : (float)g_entityClock->elapsed;
}

float JPSGeneralEntity_GetRelativeTimeDilationFactor(EntityTimeView* entity) {
    float factor = kEntityTimeOne;
    float scale = g_entityClock->timeScale;
    if (!entity->useDilatedTime && kEntityTimeZero != scale)
        factor /= scale;
    return factor;
}

void JPSGeneralEntity_SetUseDilatedTime(EntityTimeView* entity, bool state) {
    entity->useDilatedTime = state;
    unsigned offset;
    EntityComponentView* component;
    int count = entity->count;
    int i;
    for (i = 0, offset = 0; i < count; ++i, offset += sizeof(EntityComponentView*)) {
        component = *reinterpret_cast<EntityComponentView**>(reinterpret_cast<char*>(entity->components) + offset);
        if (component->IsJpsComponent())
            static_cast<JPSComponentTimeView*>(component)->useDilatedTime = state;
    }
}

void JPSGeneralEntity_SetIsPaused(EntityTimeView* entity, bool state) {
    entity->paused = state;
    unsigned offset;
    EntityComponentView* component;
    int count = entity->count;
    int i;
    for (i = 0, offset = 0; i < count; ++i, offset += sizeof(EntityComponentView*)) {
        component = *reinterpret_cast<EntityComponentView**>(reinterpret_cast<char*>(entity->components) + offset);
        if (component->IsJpsComponent())
            static_cast<JPSComponentTimeView*>(component)->paused = state;
    }
}
}
