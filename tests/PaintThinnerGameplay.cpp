#include <cassert>
#include <cmath>
#define PARTIAL_WAD
#define COUNTER_COMPONENT
#define COUNTER_PROPERTIES
#define COUNTER_VALUE
#define COUNTER_NORMALIZED
#define COUNTER_STATUS
#define COUNTER_TRANSITIONS
#define COUNTER_EFFECT
#include "../Code/Engine/Components/PaintThinnerCounterComponent.cpp"

// Only external property storage and the outgoing effect notification are mocked.
extern "C" {
const CounterConstants counterConstants = {0, 0, 0, 0, 0, 0, 1, 0, 0, -1};
const float fullCoverage = 1;
const float& ReadCounterValue(const CounterProperty<float>* p) { return p->value; }
const float& ReadFloatProperty(const CounterProperty<float>* p) { return p->value; }
const bool& ReadBoolProperty(const CounterProperty<bool>* p) { return p->value; }
const int& ReadEffectProperty(const CounterProperty<int>* p) { return p->value; }
void WriteFloatProperty(CounterProperty<float>* p, const float& v) { p->value = v; }
void WriteBoolProperty(CounterProperty<bool>* p, const bool& v) { p->value = v; }
void WriteEffectProperty(CounterProperty<int>* p, const int& v) { p->value = v; }
}
static int notifications;
static float lastValue;

void PaintThinnerCounterComponent::UpdateStatusEffect(float value, bool force) {
    assert(!force);
    ++notifications;
    lastValue = value;
}

int main() {
    PaintThinnerCounterComponent counter = {};
    counter.SetPaintThreshold(8);
    counter.SetThinnerThreshold(-4);
    counter.SetCounter(2);
    assert(counter.GetPaintedPercentage() == 0.5f);
    assert(counter.GetThinnedPercentage() == 0.5f);
    assert(lastValue == 0.25f && notifications == 1);
    counter.SetCounter(8);
    assert(counter.GetSelfStatus() == Painted);
    assert(counter.GetPaintedPercentage() == 1 && counter.IsAlive());
    counter.SetCounter(12);
    assert(counter.GetCounter() == 12 && lastValue == 1 && notifications == 2);
    counter.SetCounter(-2);
    assert(lastValue == -0.5f && notifications == 3);
    counter.SetCounter(-6);
    assert(counter.GetSelfStatus() == Thinned && !counter.IsAlive());
    assert(counter.GetThinnedPercentage() == 1 && lastValue == -1);
    counter.ResetCounter();
    assert(counter.GetSelfStatus() == Neutral && lastValue == 0);
    counter.SetPaintThreshold(0);
    counter.SetCounter(1);
    assert(counter.GetNormalizedCounterValue() == 0);
    counter.SetThinnerThreshold(0);
    counter.SetCounter(-1);
    assert(counter.GetNormalizedCounterValue() == 0);
    assert(std::isnan(counter.GetPaintedPercentage()));
}
