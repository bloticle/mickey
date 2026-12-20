# PaintThinnerCounterComponent

Start with [the percentage calculation](../Code/Engine/Components/PaintThinnerCounterComponent.cpp). The component measures how far its current counter lies between two thresholds. A value at or below the thinner threshold gives zero paint. A value at or above the paint threshold gives full paint. Halfway between them gives equal amounts of paint and thinner. This assumes the paint threshold is higher.

EM1 clamps the counter, subtracts the thinner threshold and divides by the distance between thresholds. It computes the thinned fraction by subtracting the painted fraction from 1.0. The retail function has no separate check for equal thresholds. The reconstruction preserves that behavior.

## How the names were recovered

The EM1 module registers the string PaintThinnerCounterComponent. At text offset 0x3620F0 it adds 0x167A to the string pool at read-only data offset 0x21628. The result, 0x22CA2, points to the component name. The adjacent strings include CounterStart, PaintThreshold, ThinnerThreshold, InvulnerableDuration, PreserveStatus and PaintThinnerEffect.

| EM1 REL text offset | Observed behavior | Inferred name |
|---|---|---|
| 0x362048–0x362067 | Two pairs of floating-point property wrappers at object offsets 0x3C and 0x44 | Paint and thinner threshold setters and getters |
| 0x362068–0x362087 | One byte property at 0x4C and one word property at 0x54 | PreserveStatus and PaintThinnerEffect accessors |
| 0x363838 | Clamps and normalizes the counter between the thresholds | GetPaintedPercentage |
| 0x3638D0 | Returns one minus the preceding function | GetThinnedPercentage |
| 0x3638FC | Returns the float at 0x60, which the update routine decrements at 0x363690 | GetInvulnerableTimeLeft |
| 0x3652F8 | Returns the value from the property at 0x34 | GetCounter |

The early EM2 Wii disc contains PaintThinnerCounterComponent.cpp at file offset 0x59715D of Mickey240490.240491.rel. The EM2 Wii U Launch.rpx provides corroborating method signatures. Run `python -m tools.references` to repeat the checks using the supplied images.

The Wii U symbol table associates component property vtables with WadComponent1. Its recorded compilation path is Code/Engine/WadFiles/WadComponent1.cpp. Both the exact EM1 subfolder and the internal arrangement of that compilation unit remain unknown. Code/Engine/Components is a provisional location. The build compiles selected ranges from one component file to preserve the positions of intervening unrecovered functions.

## Status and feedback

The signed effect strength and the percentage are different. For a counter of 2, a thinner threshold of -4 and a paint threshold of 8, the object is half painted. Its signed effect strength is only +0.25. Each side scales relative to zero and caps at +1 or -1. A zero threshold contributes zero strength on that side. SetCounter stores the new raw value and refreshes the status effect only when the signed strength changes.

The two endpoints count as painted and thinned respectively. With PreserveStatus enabled, an already painted object remains painted while its value stays above the starting counter. A thinned object behaves symmetrically below the starting counter. Equality returns it to neutral. With preservation disabled, intermediate values return neutral. IsAlive returns false for the thinned state.

The update routine reads elapsed time from its owner, updates the effect, counts down invulnerability to a minimum of zero and records whether the component was alive. The field names and structure layout describe only observed accesses. The label ComputeStatus is descriptive. ForceStatusChange uses a provisional handle signature that differs from the Wii U method.

See [boundary tests](../tests/PaintThinnerCounterComponent.cpp) and [gameplay tests](../tests/PaintThinnerGameplay.cpp).
