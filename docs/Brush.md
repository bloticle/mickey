# Brush input and stream selection

All addresses below are section offsets in SEME4Q REL 1. The four recovered functions cover .text 0xA94F8 through 0xA964B. The first is a shared getter at +0x14 used by several vtables. Its field identity remains provisional.

## Paint and thinner input

The constructor at 0xA5E90 installs the .data 0x1108 table. Its section 2 relocations at 0xA6098 and 0xA609C load .rodata 0x780 into r29. Each string uses addis with 1 and a signed low displacement. The constructor passes each address to the same DOL string routine before storing its result.

| Retail input name | .rodata | Store instruction | Brush field | Effect on flags at +0x5C |
|---|---:|---:|---:|---|
| Start Paint Brush | 0x8D2A | 0xA60CC | 0xBC | Set 0x04 |
| Start Paint Brush Instant | 0x8D3C | 0xA60DC | 0xC0 | No comparison in this handler |
| End Paint Brush | 0x8D56 | 0xA60EC | 0xC4 | Clear 0x04 |
| Start Thinner Brush | 0x8D66 | 0xA60FC | 0xC8 | Set 0x08 |
| End Thinner Brush | 0x8D7A | 0xA610C | 0xCC | Clear 0x08 |

The table entries at .data 0x1120 and 0x1124 point to 0xA9500 and 0xA95E4. The first routine compares interned input pointers and returns whether it handled the input. The second reads a 16-bit event ID. Events 0x8024 and 0x8025 set and clear bit zero. Event 0x29 sets bit four. Their semantic names remain unknown.

## Update path

The table entry at .data 0x111C points to 0xA8DDC. The code at 0xA8EC4 through 0xA8ED0 computes 0x780 + 0x10000 − 0x764F = 0x9131, the exact MK_Hose_Nozzle string. At 0xA900C it calls 0xA958C with the motion state returned by 0x306758. States 1 and 2 pass, state 0 requires a zero word at motion offset 0x3A4 and all other states fail.

At 0xA94AC the update calls 0xA8990. Inside that routine 0xA8A8C through 0xA8AAC select PaintStream at 0x7D9D for zero and ThinnerStream at 0x7DA9 otherwise, followed by a lookup at 0xA8AC0. This establishes a stream lookup path. The projectile creation and firing cadence still need independent recovery.

## Reference evidence and verification

The early EM2 REL contains PaintStream, ThinnerStream, Brush, MK_Hose_Nozzle and Brush.cpp consecutively. The nozzle and filename begin at file offsets 0x55D288 and 0x55D297. Wii U symbols include ProcessInput__5BrushFRC13NiFixedStringfT2, ShouldBeBrushingInMotionState__5BrushCFi and ProcessEvent__5BrushFRCQ3_9MouseTrap12EventManager10sBaseEvent. These support the names and proposed signatures. The unused float parameters, event type details and original source directory remain provisional.

MWCC Wii 1.3 with the standard project compile flags produced 340 matching bytes of .text. These four functions contain no external calls or references requiring relocation.

## Stream lifecycle

The stream index helper at 0xA897C maps a zero selector to paint and any other value to thinner. At 0xA8C0C the update compares the old and selected stream indices. When they differ, it looks up the old stream, deactivates it, records the new index and initializes a countdown to two. That update also decrements the countdown. On the transition to zero, the selected stream is activated. The activation delay and the interval between projectiles are separate questions.

[Brush.cpp](../Code/Game/SceneApp/Brush.cpp) contains the input and motion handlers. [BrushContext.cpp](../Code/Game/SceneApp/BrushContext.cpp) switches modes. [BrushStop.cpp](../Code/Game/SceneApp/BrushStop.cpp) stops the two possible effects and restores motion state. [BrushStreams.cpp](../Code/Game/SceneApp/BrushStreams.cpp) sets up and releases stream lists. These are separate partial views of EM1 objects. Only the Brush.cpp basename is confirmed in the prototype. The Wii U GetName symbol points at Game/SceneApp and WAD_SceneApp1.
The routines at 0xA83A8 and 0xA8188 supply the two positions. The first receives an initial vector from +0x84 then +0x60 and a subsequent vertical adjustment. The second is passed to 0x296720. The vector difference is normalized only after a squared-length comparison to 0.001 and a length comparison to 0.0001. Names and higher-level types remain descriptive.

Switching from a different nonnegative index disables the old stream via 0x36A440 with arguments 0,0. A change sets +0x12C to 2. The current update decrements that counter when it is at least −2. Hitting zero resets and enables the new stream via 0x369258 and 0x36A440 with arguments 1,0.

The rate returned by virtual slot +0x74 is multiplied by the input delta. A failing non-null +0x90 check at 0xA8CC4 exits before the projectile loop. When countdown is at most −2 and elapsed time +0x154 has reached the interval at +0x13C then +0x1C, the function calls 0xAA030 once per configured count at +0xA0 then +0x18 and resets elapsed to zero. Otherwise elapsed increases by the input delta. The same meter routine runs with final argument zero after this path if still present. The meter semantics, original symbol name and class member types require further corroboration.
