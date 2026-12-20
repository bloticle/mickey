# Gameplay drafts

These readable work-in-progress routines are excluded from the verified build and recovery totals. The names describe inferred behavior. The compiler still emits different instructions.

- [Brush stream selection and firing](Game/SceneApp/BrushStreamUpdate.cpp) follows the stream handles, adjusts aim, switches the active stream and checks the projectile interval. The current vector reduction takes three extra instructions. See [the retail trace](../docs/Brush.md).
- [Pickup update](Engine/Components/PlayerPickupUpdate.cpp) covers delayed activation, movement, detaching the pickup from a parent and the idle bobbing animation. Its direct calls are in retail order, but the compiled code is 28 bytes shorter and register allocation differs throughout.
- [Pickup attraction](Engine/Components/PlayerPickupAttraction.cpp) checks eligibility and distance before querying a pickup. The paired-single operations and temporary handle still differ.
- [Forced paint and thinner transitions](Engine/Components/ForceStatusChange.cpp) adjusts the counter and sends a status-change event. The stack temporary and register allocation differ around event dispatch.

Run `python drafts/check.py` for a length comparison. Full linked verification is required to promote any of these to a match.
