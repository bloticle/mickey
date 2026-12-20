# Player pickup behavior

[Pickup configuration](../Code/Engine/Components/PlayerPickupComponent.cpp) and [target handling](../Code/Engine/Components/PlayerPickupComponent.cpp) describe different ranges of the same retail component. The directory and target-file split are provisional.

The EM1 registration at REL text 0x388648 computes the component name from read-only data 0x21628 + 0x2E6F. The adjacent names include AutoAttracts, AutoAttractRadius, AutoAttractSpeed and ShouldBob. Wii U symbols support the corresponding byte, float, float and byte accessor pairs. EM1's attraction test at 0x389464 calls the first two getters. Its update at 0x389694 reads speed and the bobbing flag.

The start callback checks whether the current target still resolves. If it does, the callback leaves it alone. The stop callback clears the target only when the departing entity's handle matches the stored handle. A separate activation routine stores a delay and marks activation pending.

The full update remains under investigation. At 0x38978C the game reads elapsed time from the owning entity. The update compares elapsed time at +0x58 with the delay at +0x5C while the pending flag at +0x60 is set. The bobbing path at 0x389B7C advances phase and wraps it by approximately 2π before writing vertical position.

The [update draft](../Code/Engine/Components/PlayerPickupComponent.cpp) follows all 33 direct calls in retail order. The pending path returns even on the frame that clears the delay flag. Movement starts on a later update. While idle, the pickup adds elapsed time times frequency to its phase and subtracts one turn only if phase exceeds a full turn. Vertical position is the baseline plus amplitude times sine of phase. The draft remains outside the verified link.
