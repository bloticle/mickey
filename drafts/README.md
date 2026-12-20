# Gameplay drafts

The DRAFT_ sections in the owning source files are excluded from the verified build and recovery totals. The names describe inferred behavior. The compiler still emits different instructions.

- [Brush stream selection and firing](../Code/Game/SceneApp/Brush.cpp) follows the stream handles, adjusts aim, switches the active stream and checks the projectile interval. The current vector reduction takes three extra instructions. See [the retail trace](../docs/Brush.md).
- [Pickup update](../Code/Engine/Components/PlayerPickupComponent.cpp) covers delayed activation, movement, detaching the pickup from a parent and the idle bobbing animation. It compiles to the retail size of 1,416 bytes. All 33 direct call targets occur in order, but just 232 of 354 instruction words match at their original positions after local branch resolution.
- [Pickup attraction](../Code/Engine/Components/PlayerPickupComponent.cpp) checks eligibility and distance before querying a pickup. The paired-single operations and temporary handle still differ.
- [Forced paint and thinner transitions](../Code/Engine/Components/PaintThinnerCounterComponent.cpp) adjusts the counter and sends a status-change event. The stack temporary and register allocation differ around event dispatch.

- [Guardian targeting](../Code/Engine/Components/GuardianManagerComponent.cpp) tries the camera target first, then scans eligible enemies inside the seek range. Its distance reduction differs from retail.
- [Mantle query](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) tries the shape at two heights. The vector arithmetic and register allocation remain unmatched.

- [Health and damage](../Code/Engine/Components/HealthComponent.cpp) includes the two damage totals. The player-only notification now matches retail. The accumulator still differs in register selection.

- [Crawler control](../Code/Game/AI/BeetleworxCrawlerSpin.cpp) covers the first child check, impact distribution, phase changes and child membership. Actor entry search, child mode changes, deferred contacts and the phase group check are linked matching ranges.

Run `python drafts/check.py` for a length comparison. Full linked verification is required to promote any of these to a match.


## AI movement

[BrainMovement.cpp](../Code/Game/AI/BrainMovement.cpp) includes four pending callbacks alongside the linked routines. Run `python drafts/check.py` to compile them against the [retail targets and bindings](Game/BrainMovement.json). The two destination commands and the explosion command still differ in register allocation. The facing command now matches the temporary handle setup and still differs in event initialization. None of these four callbacks contributes to the recovery total.
- [Child bone invalidation](../Code/Engine/Animation/AnimationPose.cpp) at REL text offset 0x2E9764 synchronizes local transforms before changing child flags. The 156-byte loop differs in register allocation. It remains outside the matched pose code.

## Watch sketch

[SketchScripts.cpp](../Code/Engine/Scripting/SketchScripts.cpp) includes the deactivation callback and the sketch value getter. The callback rescales linear and angular velocity on the first body of each eligible actor. It calls the physics setters only when a spatial component changes by more than 0.001. The 22 direct calls between register save and restore target the same functions in order. CodeWarrior emits 1,324 bytes against 1,236 in retail and saves registers starting at r14 instead of r18. The paired-single math and temporary storage still differ. The getter reads the modifier flag two instructions later than retail. Run `python drafts/check.py` to compare both against their [retail ranges](Engine/SketchScripts.json).

## Damage events

The [effective amount callback](../Code/Engine/Scripting/GameplayEvents.cpp) compiles to the retail length of 372 bytes. Five instruction words differ because the compiler exchanges the registers for the stimulus pointer and the number of stimulus types. All relocations match. The [comparison](Engine/GameplayEvents.json) runs with the other gameplay drafts.

## Inventory

[InventoryComponent.cpp](../Code/Engine/Components/InventoryComponent.cpp) includes two pending routines. RemoveItem clamps the remaining amount to zero, reports changed counts and refreshes the power-up display. Ten words differ around the temporary handles and item name. ConsumeSketch decrements the indexed count and sends event 0x8018 when it reaches zero. Six words differ in the setup of the event and the format string. Both drafts compile to their [retail sizes](Engine/InventoryComponent.json) with matching relocations.
