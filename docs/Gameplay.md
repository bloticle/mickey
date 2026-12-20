# Reading the gameplay code

All offsets below refer to the USA Wii release, SEME4Q revision 0, REL 1 `.text` unless noted. The source groups related functions for reading. Names and partial class layouts remain provisional.

## What ends a double jump?

Start with [movement and height calculations](../Code/Engine/Components/MickeyPlayerMotionHeights.cpp) at `0x97678`. An active double jump ends immediately outside motion states 1 and 2. In those two states, the timer must exceed `LedgeGrabMinDoubleJumpTime` and the player's Y coordinate must fall more than 0.01 below the stored height. The property registration at `0x9431C` identifies the timer setting.

[OnDoubleJumpStop](../Code/Engine/Components/MickeyPlayerMotionStop.cpp) at `0x96DD4` clears the byte at `+0x410` and sends event `0x8025`. [Brush input](Brush.md) handles that event by clearing bit zero. Paint and thinner use separate bits.

For landing damage, see [SendFallStim](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) at `0x9CA14`. When the owner has a health component, the routine truncates the amount to an integer and calls `0x324588`, which references the retail string `LoseHealth`. Otherwise it calls the base motion controller.

## How are guardians selected?

Compare [the two release paths](../Code/Engine/Components/GuardianManagerComponent.cpp). At `0x8225C`, the manager reads the owner's position once and repeats the nearest-enemy lookup for each guardian. At `0x822FC`, it first asks [the idle scan](../Code/Engine/Components/GuardianManagerIdle.cpp) at `0x86CD8` for one guardian. A result of `-1` skips both targeting and release.

## What changes the camera?

[Camera controller](../Code/Game/SceneApp/CameraController.cpp) starts at `0xB904`. Follow the alternate pass from setup to teardown to see where the previous pass is saved and restored. The letterbox setter compares the requested state with the current state before toggling. The service can still block that toggle.

## Where do brush effects appear?

[Cursor update](../Code/Game/SceneApp/BrushCursor.cpp) at `0xAA6A8` returns early without a context. An active brush supplies its origin to the cursor. The inactive path uses the default update. Both pass the configured range.

[Stream release](../Code/Game/SceneApp/BrushRelease.cpp) begins with projectile lookup helpers at `0xA9DEC`. After release, the code checks the projectile again. When the flag at `+0x58` is set, a name beginning with lowercase `p` selects the paint handle. Other names select the thinner handle. If the effect resolves, the code copies the projectile entity's position to it before attempting activation.
