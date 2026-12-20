# Gameplay drafts

The DRAFT_ sections at the end of the owning class files are excluded from the verified build and recovery totals. The names describe inferred behavior. The compiler still emits different instructions.

- [Entity property wrapper](../Code/Engine/Components/ComponentProperties.cpp) at REL .text+0x144B94 converts the result to the entity interface at offset 8. If the world no longer has a handle for that interface, the wrapper clears the output and writes a null pointer back to the property. The compiler shares one zero between two stores. Retail loads zero twice. This shifts the four matching inner routines by one word in the draft comparison.
- [Property transfer](../Code/Engine/Components/JPSComponentTemplate.cpp) at REL .text+0x1EA0FC sends the first element to scalar targets and resizes array targets before filling each element. CodeWarrior schedules the element-count load later than retail.
- [Animation sequence properties](../Code/Engine/Components/AnimationComponentGB.cpp) expose two arrays sharing a count. One returns interned names and the other resolves IDs from those names. Both skip serialization. The two indexed readers load the requested name earlier than retail, shifting the descriptor relocations.
- [Brush stream selection and firing](../Code/Game/SceneApp/Brush.cpp) follows the stream handles, adjusts aim, switches the active stream and checks the projectile interval. The current vector reduction takes three extra instructions. See [the retail trace](../docs/Brush.md).
- [Pickup update](../Code/Engine/Components/PlayerPickupComponent.cpp) covers delayed activation, movement, detaching the pickup from a parent and the idle bobbing animation. It compiles to the retail size of 1,416 bytes. All 33 direct call targets occur in order, but just 232 of 354 instruction words match at their original positions after local branch resolution.
- [Pickup attraction](../Code/Engine/Components/PlayerPickupComponent.cpp) checks eligibility and distance before querying a pickup. The paired-single operations and temporary handle still differ.
- [Forced paint and thinner transitions](../Code/Engine/Components/PaintThinnerCounterComponent.cpp) adjusts the counter and sends a status-change event. The stack temporary and register allocation differ around event dispatch.

- [Guardian targeting](../Code/Engine/Components/GuardianManagerComponent.cpp) tries the camera target first, then scans eligible enemies inside the seek range. Its distance reduction differs from retail.
- [Mantle query](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) tries the shape at two heights. The vector arithmetic and register allocation remain unmatched.

- [Health and damage](../Code/Engine/Components/HealthComponent.cpp) includes the two damage totals. The player-only notification now matches retail. The accumulator still differs in register selection.

- [Crawler control](../Code/Game/AI/BeetleworxCrawlerSpin.cpp) covers the first child check, impact distribution, phase changes and child membership. Actor entry search, child mode changes, deferred contacts and the phase group check are linked matching ranges.

Run `python drafts/check.py` for a length comparison and a retail instruction and relocation comparison for the animation readers, entity reader and property transfer. Full linked verification is required to promote any of these to a match.
