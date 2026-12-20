// Partial source. Unmatched methods are isolated at the end of this file.
#if !(defined(DRAFT_ForceStatusChange))
#ifdef RANGE_PaintThinnerEvents
#include "PaintThinnerEvents.h"

extern "C" {
extern Globals counterProperties;
extern float initialValue;
extern float minimumValue;
void ApplyStatusEvent(Actor*, Event*, int, float);
void HandleCounterEvent(Actor* actor, Event* event) {
    switch(event->type) {
    case 15: {
        bool active;
        float value = initialValue;
        actor->query(counterProperties.handle + 4, &active, 0);
        if (active || actor->amount > minimumValue)
            value = minimumValue;
        ApplyStatusEvent(actor, event, 1, value);
        break;
    }
    case 0x8048:
        actor->set(counterProperties.handle + 4, 1, 0);
        break;
    case 0x8049:
        actor->set(counterProperties.handle + 4, 0, 0);
        break;
    }
}
}
#else

#include "PaintThinnerCounterComponent.h"

// The register effect receives a nullable secondary base at owner + 8.
struct OwnerPrefix { unsigned char unknown[8]; };
struct EntityView { unsigned char unknown; };
struct CounterOwner : OwnerPrefix, EntityView {};

// EM1's linker places these methods in separate ranges among other components.
// The build selects one range at a time while the rest of the WAD is recovered.

#if !defined(PARTIAL_WAD) || defined(COUNTER_UPDATE)
extern "C" {
float GetOwnerDeltaTime(CounterOwner*);
void AdvanceRegisterEffect(void* effect, EntityView* entity, float elapsed);
extern const float zeroSeconds;
}

void PaintThinnerCounterComponent::Update(
    NiEntityPropertyInterface*, float, NiEntityErrorInterface*, NiExternalAssetManager*) {
    float elapsed = GetOwnerDeltaTime(owner);
    UpdateStatusEffect(GetNormalizedCounterValue(), false);

    if (invulnerableTimeLeft > zeroSeconds) {
        invulnerableTimeLeft -= elapsed;
        if (invulnerableTimeLeft < zeroSeconds)
            invulnerableTimeLeft = zeroSeconds;
    }

    if (UsesRegisterEffect()) {
        AdvanceRegisterEffect(effectState, owner, elapsed);
    }
    wasAliveLastUpdate = IsAlive();
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_STATUS)
bool PaintThinnerCounterComponent::IsAlive() const {
    return GetSelfStatus() != 2;
}

bool PaintThinnerCounterComponent::WasAliveLastUpdate() const {
    return wasAliveLastUpdate;
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_EFFECT)
bool PaintThinnerCounterComponent::UsesRegisterEffect() {
    return GetPaintThinnerEffect() == 0;
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_NORMALIZED)
// The status effect uses separate scales on either side of zero.
// EM1 returns zero when the corresponding threshold is zero.

struct CounterConstants {
    float zero, minimum, maximum, half;
    double unsignedBias, signedBias;
    float positive, pi, degrees, negative;
};

extern "C" const CounterConstants counterConstants;

inline float PaintRatio(float value, float threshold, const CounterConstants& limits) {
    return limits.zero != threshold ? value / threshold : limits.zero;
}

inline float ThinnerRatio(float value, float threshold, const CounterConstants& limits) {
    return limits.zero != threshold ? -(value / threshold) : limits.zero;
}

float PaintThinnerCounterComponent::GetNormalizedCounterValue() {
    const CounterConstants& limits = counterConstants;
    float value = GetCounter();
    float paint = GetPaintThreshold();
    float thinner = GetThinnerThreshold();

    if (value > limits.zero) {
        return limits.positive < PaintRatio(value, paint, limits)
            ? limits.positive : PaintRatio(value, paint, limits);
    }
    if (value < limits.zero) {
        return limits.negative > ThinnerRatio(value, thinner, limits)
            ? limits.negative : ThinnerRatio(value, thinner, limits);
    }
    return limits.zero;
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_COMPONENT)
extern "C" const float fullCoverage;

#pragma dont_inline on

float PaintThinnerCounterComponent::GetPaintedPercentage() const {
    float value = GetCounter();
    float paint = GetPaintThreshold();
    float thinner = GetThinnerThreshold();

    // EM1 clamps the counter before converting the interval to a fraction.
    float range = paint - thinner;
    float clamped = value < thinner ? thinner : value > paint ? paint : value;
    return (-thinner + clamped) / range;
}

float PaintThinnerCounterComponent::GetThinnedPercentage() const {
    return fullCoverage - GetPaintedPercentage();
}

float PaintThinnerCounterComponent::GetInvulnerableTimeLeft() {
    return invulnerableTimeLeft;
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_PROPERTIES)
extern "C" {
void WriteFloatProperty(CounterProperty<float>*, const float&);
const float& ReadFloatProperty(const CounterProperty<float>*);
void WriteBoolProperty(CounterProperty<bool>*, const bool&);
const bool& ReadBoolProperty(const CounterProperty<bool>*);
void WriteEffectProperty(CounterProperty<int>*, const int&);
const int& ReadEffectProperty(const CounterProperty<int>*);
}

void PaintThinnerCounterComponent::SetPaintThreshold(const float& threshold) {
    WriteFloatProperty(&paintThreshold, threshold);
}

const float& PaintThinnerCounterComponent::GetPaintThreshold() const {
    return ReadFloatProperty(&paintThreshold);
}

void PaintThinnerCounterComponent::SetThinnerThreshold(const float& threshold) {
    WriteFloatProperty(&thinnerThreshold, threshold);
}

const float& PaintThinnerCounterComponent::GetThinnerThreshold() const {
    return ReadFloatProperty(&thinnerThreshold);
}

void PaintThinnerCounterComponent::SetPreserveStatus(const bool& preserve) {
    WriteBoolProperty(&preserveStatus, preserve);
}

const bool& PaintThinnerCounterComponent::GetPreserveStatus() const {
    return ReadBoolProperty(&preserveStatus);
}

void PaintThinnerCounterComponent::SetPaintThinnerEffect(const int& effect) {
    WriteEffectProperty(&paintThinnerEffect, effect);
}

const int& PaintThinnerCounterComponent::GetPaintThinnerEffect() const {
    return ReadEffectProperty(&paintThinnerEffect);
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_VALUE)
extern "C" void WriteFloatProperty(CounterProperty<float>*, const float&);
extern "C" const float& ReadCounterValue(const CounterProperty<float>*);

#pragma dont_inline on
void PaintThinnerCounterComponent::SetCounter(const float& value) {
    float previous = GetNormalizedCounterValue();
    WriteFloatProperty(&counter, value);
    float current = GetNormalizedCounterValue();
    if (previous != current)
        UpdateStatusEffect(current, false);
}

const float& PaintThinnerCounterComponent::GetCounter() const {
    return ReadCounterValue(&counter);
}

void PaintThinnerCounterComponent::ResetCounter() {
    SetCounter(startingCounter);
}
#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_TRANSITIONS)
enum { Neutral, Painted, Thinned };

int PaintThinnerCounterComponent::ComputeStatus(float value, float thinner, float paint, bool preserve, float start, int previous) const {
    if (value >= paint)
        return Painted;
    if (value <= thinner)
        return Thinned;
    if (preserve) {
        if (previous == Painted)
            return value > start ? Painted : Neutral;
        if (previous == Thinned)
            return value < start ? Thinned : Neutral;
        return previous;
    }
    return Neutral;
}

int PaintThinnerCounterComponent::GetSelfStatus() const {
    float value = GetCounter();
    float thinner = GetThinnerThreshold();
    float paint = GetPaintThreshold();
    bool preserve = GetPreserveStatus();
    return ComputeStatus(value, thinner, paint, preserve, startingCounter, previousStatus);
}

void PaintThinnerCounterComponent::SetOneShot(bool on) { oneShot = on; }
bool PaintThinnerCounterComponent::IsOneShot() { return oneShot; }
void PaintThinnerCounterComponent::SetPlayResistEffect(bool on) { playResistEffect = on; }

#endif

#if !defined(PARTIAL_WAD) || defined(COUNTER_RESET)
extern "C" unsigned entityHandleType;
extern "C" void InitializeHandle(EntityHandle*, unsigned, EntityView*);

struct EntityHandle {
    unsigned value;
    EntityHandle& Bind(EntityView* entity) {
        unsigned type = entityHandleType;
        if (!entity) {
            value = 0;
            return *this;
        }
        InitializeHandle(this, type, entity);
        return *this;
    }
};

void PaintThinnerCounterComponent::ResetStatus() {
    EntityHandle source;
    ForceStatusChange(GetSelfStatus(), source.Bind(owner));
}
#endif

#endif

#elif defined(DRAFT_ForceStatusChange)

// Unmatched. Excluded from retail builds and progress totals.
#include "PaintThinnerCounterComponent.h"
struct OwnerPrefix { unsigned char unknown[8]; };
struct EntityView { unsigned char unknown; };
struct CounterOwner : OwnerPrefix, EntityView {};
extern "C" unsigned entityHandleType;
extern "C" void InitializeHandle(EntityHandle*, unsigned, EntityView*);

struct EntityHandle {
    unsigned value;

    EntityHandle& Bind(EntityView* entity) {
        unsigned type = entityHandleType;
        if (!entity) {
            value = 0;
            return *this;
        }
        InitializeHandle(this, type, entity);
        return *this;
    }
};


extern "C" const float statusMargin;
struct Event {
    unsigned fields[3];
    Event(int type, const EntityHandle& owner, const EntityHandle& source);
    virtual ~Event();
};
struct Payload {
    unsigned fields[3];
    virtual void Unknown0();


    virtual ~Payload();
};
struct EventHandle { unsigned value; EventHandle(); };
struct StatusEvent : Event {
    int before, after;
    EventHandle other;
    Payload* payload;
    StatusEvent(const EntityHandle& owner, const EntityHandle& source)
        : Event(0x75, owner, source), payload(0) {}
    ~StatusEvent() { delete payload; }
};
struct EventManager {
    void Send(Event& event, bool flag);
};
extern "C" EventManager* eventManager;
enum { Neutral, Painted, Thinned };

void PaintThinnerCounterComponent::ForceStatusChange(int status, const EntityHandle& source) {
    if (previousStatus == status)
        return;
    float original = GetCounter();
    float paint = GetPaintThreshold();
    float thinner = GetThinnerThreshold();
    bool preserve = GetPreserveStatus();
    float value = original;
    if (preserve) {
        switch (status) {
        case Painted:
            if (value < startingCounter) value = startingCounter;
            break;
        case Thinned:
            if (value > startingCounter) value = startingCounter;
            break;
        case Neutral:
            if (value >= paint) value = paint - statusMargin;
            else if (value <= thinner) value = statusMargin + thinner;
            break;
        }
    } else {
        switch (status) {
        case Painted: value = paint; break;
        case Thinned: value = thinner; break;
        case Neutral: value = startingCounter; break;
        }
    }
    if (original != value)
        SetCounter(value);

    EntityHandle self;
    StatusEvent event(self.Bind(owner), source);
    event.before = previousStatus;
    event.after = status;
    eventManager->Send(event, false);
    previousStatus = status;
}

#endif
