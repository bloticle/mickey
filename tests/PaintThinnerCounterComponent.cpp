#include <cassert>
#include "PaintThinnerCounterComponent.h"

// Fixture property reads for the component's status path.
static float value = 1, thinnerLimit = -4, paintLimit = 8;
static bool preserveState = false;
const float& PaintThinnerCounterComponent::GetCounter() const { return value; }
const float& PaintThinnerCounterComponent::GetPaintThreshold() const { return paintLimit; }
const float& PaintThinnerCounterComponent::GetThinnerThreshold() const { return thinnerLimit; }
const bool& PaintThinnerCounterComponent::GetPreserveStatus() const { return preserveState; }

int main() {
    PaintThinnerCounterComponent component = {};
    const int neutral = 0, painted = 1, thinned = 2;
    assert(component.GetSelfStatus() == neutral);
    value = 8;
    assert(component.GetSelfStatus() == painted);
    value = -4;
    assert(component.GetSelfStatus() == thinned);
    // Thinner at -4, paint at +8, initial balance at +2.
    assert(component.ComputeStatus(8, -4, 8, false, 2, neutral) == painted);
    assert(component.ComputeStatus(-4, -4, 8, false, 2, neutral) == thinned);
    assert(component.ComputeStatus(3, -4, 8, true, 2, painted) == painted);
    assert(component.ComputeStatus(2, -4, 8, true, 2, painted) == neutral);
    assert(component.ComputeStatus(1, -4, 8, true, 2, thinned) == thinned);
    assert(component.ComputeStatus(2, -4, 8, true, 2, thinned) == neutral);
    assert(component.ComputeStatus(3, -4, 8, false, 2, painted) == neutral);
    assert(component.ComputeStatus(1, -4, 8, false, 2, thinned) == neutral);
    assert(component.ComputeStatus(-5, -4, 8, true, 2, painted) == thinned);
    assert(component.ComputeStatus(9, -4, 8, true, 2, thinned) == painted);
}
