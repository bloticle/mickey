# Reading the gameplay code

All offsets below refer to the USA Wii release, SEME4Q revision 0, REL 1 `.text` unless noted. The source groups related functions for reading. Names and partial class layouts remain provisional.

## From scene startup to the update loop

[StartSceneTypes](../Code/Game/SceneApp/SceneTypes.cpp) registers 92 component factories and nine asset types. Follow the weapon registration into [ComponentInitialization.cpp](../Code/Engine/Components/ComponentInitialization.cpp) to see why the two creation paths return different pointers. The registration callback returns the secondary interface eight bytes into the object. The context factory returns the object itself. GuardianHint has another interface in front, putting its secondary interface at offset `0x14`.

[RegisterUpdateDependencies](../Code/Game/SceneApp/TaskDependencies.cpp) connects 34 task callbacks. It registers each of 125 distinct pairs for phases 0 through 5. For example, the Mickey motion controller pairs with both the Mickey player controller and the basic motion controller. The pickup component has 12 pairs, including dynamic rigid bodies, animation transforms and the scene graph. The pairs show scheduling constraints. They do not give a complete frame trace.

[NavigationSettings.cpp](../Code/Game/AI/NavigationSettings.cpp) shows how the game sizes the obstacle system's pools and populates mesh layers. Start at `ConfigureObstacleLayers` and follow `SetLimit` to see how each named setting becomes a pool size.

## How the world finds an entity

[World](../Code/Engine/Entities/EntityHandle.h) holds two [hash tables](../Code/Engine/Containers/HashTable.h). The first maps an unsigned ID to an entity interface. The second maps an interface back to its ID. The player handle sits at offset 0x68.

| World offset | Lookup | Table read | Missing result |
| --- | --- | --- | --- |
| 0x00 | [Resolve](../Code/Engine/Entities/EntityLookup.cpp) at 0x1238F4 | 0x1377BC | Null interface |
| 0x20 | [MakeHandle](../Code/Engine/Entities/EntityLookup.cpp) at 0x12397C | 0x137888 | Handle ID zero |

Both functions compare the read iterator with the table's end position. The owner must match the table, the bucket index must equal its 16-bit bucket count, and the current node must be null. A successful read takes the value from offset 4 in the node. The [hash table implementation](../Code/Engine/Containers/HashTable.cpp) shows how the read follows a bucket chain.

## How child entities are created and found

The [child script handlers](../Code/Engine/Scripting/ChildEntityScripts.cpp) resolve the owner and return a handle. The [ChildComponent implementation](../Code/Engine/Components/ChildComponent.cpp) does the search and manages the slots.

* **Lookup by name** at 0x311E18 rejects an empty name. When a name begins with `[`, it skips through `]` and takes the last dot-separated segment of the remainder. A plain name containing dots stays intact. The search returns the first matching child.
* **Lookup by index** at 0x311F74 checks the property array's length. Removal at 0x312B84 clears every matching slot without shrinking the array. Insertion at 0x312AB0 fills the first hole before appending. An index below the count can therefore return a null child.
* **Creation** at 0x31295C starts from the owner's position and rotation. A child with a parent component gets its parent set through that component. The detach branch sets the parent and then immediately clears it. A child without a parent component is added directly to the list only when detachment is off.
* **Initialization** at 0x3120B0 reads template names one at a time and skips missing templates. The pending list keeps children until the notification pass at 0x312860. The intermediate event loop at 0x312704 remains a draft.

## Following a script into the engine

| Where to start | What to look for |
| --- | --- |
| [ForceSpawnThenParent](../Code/Engine/Scripting/TemplateSpawnerScripts.cpp) and [SetParent](../Code/Engine/Components/JPSTransformationComponent.cpp) | The script asks the spawner for one child. During normal play the parent setter checks whether the parent changed and whether the change is allowed before removing the old link. |
| [TeamComponent](../Code/Engine/Components/TeamComponent.cpp) | Team 5 takes precedence and always counts as an opponent, even against another 5. Otherwise team 4 is neutral. The remaining pairs are opponents when exactly one member belongs to team 2. |
| [PhysicsRigidBodyComponent](../Code/Engine/Components/PhysicsRigidBodyComponent.cpp) | Linear, point and angular impulses skip keyframed and fixed bodies. Each remaining body is activated before its motion interface receives the impulse. |
| [SplineFollowerComponent](../Code/Engine/Components/SplineFollowerComponent.cpp) and [SplineKnotComponent](../Code/Engine/Components/SplineKnotComponent.cpp) | Follow the follower's segment changes into the knot code to see how it finds a previous segment and counts subdivisions on a branch. |
| [SetComponentDisabled](../Code/Engine/Components/ComponentControl.cpp) | The handler compares interned name pointers and stops at the first matching component. Success and a missing target both return zero script values. |

### Where does a nested conversation resume?

[ConversationManager.cpp](../Code/Engine/Scripting/ConversationManager.cpp) tests the branch options in order. For a sequence that checks a global, a nonzero value for its key rules it out before the engine even tests the actor condition.

[ConversationSequence.cpp](../Code/Engine/Scripting/ConversationSequence.cpp) saves the current sequence and the **next** step index on a stack. The nested sequence starts at step zero. When it returns, the engine restores the saved sequence and index, skipping the call that started the nested conversation.

### Which globals survive a reload?

[GlobalDataManager.cpp](../Code/Game/SceneApp/GlobalDataManager.cpp) reads the entire `GDMArray` from the archive. It then replaces every entry whose `save` flag is clear with the corresponding default value. Finding a value in the save file alone doesn't tell you what the script will see after loading.

There is another wrinkle when tracing a write. `Script_SetGlobal` passes a 16-bit signed value to the manager and returns the original script integer on success. A subsequent `Script_GetGlobal` reads back the short value. An empty or missing name yields `nil`.

## Interned names

[Name.h](../Code/Engine/Name.h) shares the one-pointer name type across gameplay, scripting and the component registry.
[Name.cpp](../Code/Engine/Name.cpp) skips the empty sentinel and strings below the active arena.
Managed strings have an eight-byte header immediately before the text. The first word counts references and the upper half of the second word caches the hash bucket.
The engine disables interrupts around each count update and restores the previous interrupt state. When a release leaves one reference, it calls the table routine at `8046FF50`.

Write strings directly at their call sites. The [pooling tool](../tools/string_pools.py) resolves literals in temporary build copies so independently compiled functions can share the same storage. The REL also contains two writable copies of `"%1%"` at `.data+0xDE94` and `.data+0xDE9C`. The inventory formatter uses the first copy. The damage stimulus starts with an empty alias at `.data+0xDE98`. The [string configuration](../config/string_pools.json) records which copy belongs to each source file.

## Entity controls

[EntityScripts.cpp](../Code/Engine/Scripting/EntityScripts.cpp) shows how the engine handles three different ways of taking an actor out of play.

* `Disable` skips the player and asks each component whether it can be disabled.
* `DisableMotion` reaches the physics and secondary motion components first. The player has a separate controller call and a flag that gets cleared on disable and set on enable.
* `SetAppCulled` visits the children recursively before setting the low bit in the parent's flags. `ClearAppCulled` walks the same tree.

The retail `SetSpeed` callback reads the speed and entity and returns without applying the speed. `SetPercentGameSpeed` passes the supplied float directly to the [game clock](../Code/Engine/GameClock.cpp).

### Script commands worth tracing

The [script index](ScriptCommands.md) connects each registration to its handler. These examples show where an argument changes the result and where the Wii handler simply consumes it.

| Commands | Wii behavior |
| --- | --- |
| [GetChildEntityByName and GetChildEntityByIndex](../Code/Engine/Scripting/ChildEntityScripts.cpp) | Both return a single handle. It stays zero if the owner, child list, or requested child is missing. |
| [SetParentEntity and SetParent](../Code/Engine/Scripting/EntityEffectScripts.cpp) | One takes a parent handle and the other looks up a parent by name. Both pass the resolved general entity to the parent component, including a null pointer when lookup fails. |
| [GetHeading](../Code/Engine/Scripting/TransformScripts.cpp) | The command reads basis axis 2 and computes `atan2(x, z)`. It returns no script values for a missing entity. |
| [Jigsaw_GetPercentagePainted](../Code/Engine/Scripting/JigsawEvents.cpp) | The first result is the stored fraction at offset 0x88. The second counts painted pieces and divides by the total. A missing owner or component returns two zeros. |
| [UseTurret and UnuseTurret](../Code/Game/SceneApp/GameStateScripts.cpp) | Both default the transition parameter to 1.0. UseTurret also defaults its optional flag to true. UnuseTurret consumes the handle but forwards only the float to game state. |
| [AudioSetSwitch and AudioSetState](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) | Both take a handle and two names. Only the switch resolves the handle and passes an entity to the audio system. |
| [SplineFollower_ClearDeadEndFlag and SplineFollower_ClearStopPosition](../Code/Engine/Scripting/SplineScripts.cpp) | Both return false if either the owner or its follower is missing. On success each clears one condition and returns true. |
| [AddPaintAmmo and AddThinnerAmmo](../Code/Engine/Scripting/ComponentScripts.cpp) | Both look up the entity's ammo component and pass the amount to the same routine. Paint selects slot 0 and thinner selects slot 1. Neither returns a value to the script. |
| [IsQuestGiver](../Code/Game/SceneApp/QuestGiverScripts.cpp) | A missing quest giver returns false. Otherwise the script reads the component's current state. |
| [AddPhysicsToWorld and RemovePhysicsFromWorld](../Code/Engine/Scripting/RigidBodyScripts.cpp) | Both resolve the owner and rigid body before passing the world's active simulation to the body. A missing owner or body makes the command a no-op. |
| [AIHintEnable and AIHintGetClosest](../Code/Game/AI/AIHintScripts.cpp) | The first resolves an entity and checks for a hint component before toggling it. The second takes a type and a position and returns the closest hint handle. |
| [FireSequencesOnRole, FireSequence and ForceSequence](../Code/Engine/Scripting/SequenceScripts.cpp) | Each pops a name and an owner handle. The sequence manager receives the same argument types through three separate entry points. |
| [AddAffectedEntity and RemoveAffectedEntity](../Code/Engine/Scripting/ForceScripts.cpp) | Both resolve two handles and call the same function at REL offset `0x3710F0`. Only the add handler checks that the affected entity resolved before calling it. |
| [AudioStopPlaying, AudioStopPlayingOn and AudioStopPlayingAll](../Code/Engine/Scripting/AudioPlaybackScripts.cpp) | The first passes a playback ID. The second resolves a handle and passes the entity. The third consumes a handle and calls the stop-all function without forwarding it. |
| [SetShadowScale and RestoreShadowScale](../Code/Engine/Scripting/RenderScripts.cpp) | The setter passes the first three components of the script vector to the shadow component. Both handlers skip the update if the component is missing. |
| [LoadMainMenu and InitGlobal](../Code/Game/SceneApp/GameStateScripts.cpp) | The first consumes a Boolean and a handle and returns no values. The second returns the integer it received and releases the supplied name. |

### Physics constraints

`SetConstraintEntities` at `0x262760` takes a constraint owner, a first endpoint and an optional second endpoint. The third argument defaults to null. When either endpoint is the player, the callback also writes the constraint pointer to the player's camera component. That write can clear a previous pointer if the owner has no constraint.

`GetConstraintEntity` at `0x267444` takes the owner and a reference entity. It returns the second endpoint when the reference equals the first endpoint. Every other reference selects the first endpoint, including an unrelated entity. A missing owner or constraint produces integer zero. A missing selected endpoint produces an empty entity handle.

`ZeroCharacterVelocity` at `0x26247C` passes a three-float zero vector and a true flag to the motion controller. The physics vector commands and `Reverse` remain [drafts](../drafts/Engine/EntityScripts.json). The [collider layout](../Code/Engine/Components/Collider.h) puts linear and angular velocity at body offsets `0x1B0` and `0x1C0`.

## Component identity

The [name getter index](ComponentNames.md) connects registration code to methods through their shared storage. For example, Mickey's player controller stores its name at .bss+0xA2C and copies it at .text+0x8842C. The motion controller uses .bss+0xB60 and .text+0x9625C.

The [shared component lookup](../Code/Engine/Components/ComponentLookup.h) starts with the entity interface at offset 8. The entity stores component pointers at 0x18, a fallback lookup source at 0x28 and a cached index map at 0x44. When the cache is missing, [FindTypeIndex](../Code/Engine/Components/ComponentLookup.cpp) follows the source recursively. The compiler inlines four recursive calls in the retail routine. Index 255 means absent. A non-null interface pointer is adjusted by 8 or 20 bytes to reach the component object.

The [dispatch table evidence](ComponentLookup.md) connects name getters to type IDs and lookup routines. For example, Health uses the name at .rodata+0x20EC4 and reads its type ID at .bss+0x282E0. Camera targets, brush projectiles and crawler effects all use the shared lookup.

The [script registry](../Code/Engine/Scripting/ScriptRegistry.cpp) lists script names beside their callbacks. Follow a name such as `"ShowHud"` into [Hud.cpp](../Code/Game/SceneApp/Hud.cpp) to see its argument checks and UI calls. The [pooling step](Research.md#shared-wii-strings) preserves the original string addresses.

## Health, lives and inventory

[HealthScripts.cpp](../Code/Engine/Scripting/HealthScripts.cpp) shows two ways scripts change health. SetHealth writes an integer property directly. Damage sends event 15 with the target handle and an amount for stimulus type 2. The event owns three lists for stimulus types, amounts and effective amounts. [EventArgs.h](../Code/Engine/Scripting/EventArgs.h) searches the type list and uses its index to read the corresponding result.

SubtractLife decrements a positive life count. It still writes the count and plays the loss sound when the count is already zero. The six writable sound names occupy 276 bytes in the REL, including the final alignment padding. The spelling "Play_Mickey_Losses_Life" comes directly from retail.

[InventoryScripts.cpp](../Code/Engine/Scripting/InventoryScripts.cpp) resolves the supplied entity for item operations. SetPaintMax and SetThinnerMax consume the handle argument but look up the player through the world. Each writes the segment amount and maximum before clamping the current supply. Raising the limit leaves the current supply unchanged.

[InventoryComponent.h](../Code/Engine/Components/InventoryComponent.h) ties those callbacks to the ticket counter, player pickup checks and default sketch grants. The first six descriptors form two groups of three for paint and thinner. The seventh holds the ticket count.

[InventoryComponent.cpp](../Code/Engine/Components/InventoryComponent.cpp) handles the underlying item counts. It looks up sketches by interned name in the Sketch collection. A missing sketch ends the write. Otherwise the component reads SketchMax at the same index and converts the capped amount to an integer for SketchCount. For ordinary items it appends "Max" to the item name, checks that property and writes a floating-point count.

### What happens when Mickey spends paint or thinner?

[AmmoRechargeComponent.cpp](../Code/Engine/Components/AmmoRechargeComponent.cpp) connects the [script callbacks](../Code/Engine/Scripting/ComponentScripts.cpp) to inventory. A setting can redirect both slots to paint.

* `ApplyAmmoCosts` at 0x2E4A0C checks stimulus type 13 for paint, then type 12 for thinner. Each cost is attempted independently, so the first can succeed even if the second fails.
* `SpendAmmo` at 0x2E45AC checks the balance. A successful check-only call leaves inventory untouched. A failed check can still play the dry sound when the owner has a camera component.
* `AddAmmo` at 0x2E474C caps a refill when the inventory item has a maximum. A zero or negative adjustment selects the penalty delay only when the new balance is **below** the threshold. At the threshold it uses the normal delay.

One detail matters if you trace the return value. Spending the last unit sets the balance to zero and returns negative zero. Both script callbacks discard that return value.

### How does the HUD hear about inventory changes?

[HUDInitialization.cpp](../Code/Game/SceneApp/HUDInitialization.cpp) handles `HUD_INITIALIZED`. It marks the HUD ready before looking up the player. If the player exists, it checks health and inventory independently. Health sends lives, maximum health and current health. Inventory sends paint capacity, paint balance, thinner capacity, thinner balance and E-tickets in that order.

[InventoryUpdates.cpp](../Code/Engine/Components/InventoryUpdates.cpp) skips unchanged values. If the inventory belongs to the player, the setter sends a message **before** writing the new value. Other owners still get the property write.

For example, changing the thinner balance to 25 sends `"UPDATE", "Player01", "Thinner", 25`. [PlayerUpdate.h](../Code/Engine/Scripting/PlayerUpdate.h) defines the four movie values and [MovieVariables.cpp](../Code/Game/SceneApp/MovieVariables.cpp) fills them in order, converting the final float to a double for the UI.

### Why does a vending list have twelve entries?

[VendingListItems](../Code/Engine/Components/VendingComponent.cpp) always appends twelve rows to three parallel lists. It reads the item, price and quantity for each occupied slot. Remaining slots get an empty name and the default cost and quantity. Items past the twelfth slot never enter this list.

### What happens when Mickey buys an item?

[BuyVendingItem](../Code/Engine/Components/VendingComponent.cpp) at 0x3D5A24 checks the requested index against the actual item count. An invalid index plays a different sound from an empty slot or an unaffordable item. With sufficient tickets and stock, the routine decrements quantity, deducts the price and then looks up the spawner.

The order matters. A missing spawner leaves both deductions in place. A missing inventory skips the transaction entirely. Both paths return true, so the return value alone cannot establish whether the player received an item.

### How does the game calculate damage?

[CalculateDamage](../Code/Engine/Components/VulnerabilityComponent.cpp) returns zero if the initial threshold test rejects the hit. Otherwise it scales the amount by direction, then by the response multiplier. A non-player source gets another scale factor unless the damage type is 3. In mode 1 the game subtracts the response threshold **after** all of those multiplications.

The response lookup checks the named set for a matching damage type before falling back to the component's default table. This distinction matters when the named set exists but only overrides a few types.

### What counts as weight on a pressure plate?

[PressurePlateComponent.cpp](../Code/Engine/Components/PressurePlateComponent.cpp) ignores contact with the trigger's own parent. For other contacts, the plate starts with the body's physics mass. A body of kind 4 with a physics component can override it through the entity's mass property. The plate repeats this lookup on exit and snaps the remaining weight to zero when it falls within the floating-point tolerance.

### Which actors can trip a trigger?

[TriggerAccepts](../Code/Engine/Components/TriggerComponent.cpp) accepts every contact when the tracked group list is empty. With filters configured, the actor needs a group component and at least one group name in common with the trigger. The comparison uses interned names.

The trigger owner is the instigator for all four event types. Enter (5), leave (6) and pulse (8) pass the contacting actor as the activator. Empty (7) passes zero. The enter and leave routines check the event suppression flag. The empty and pulse routines only check that the owner exists.

## Which power-up wins?

The inventory reads all four power-up amounts before choosing the first one with at least one unit. Registration stores in the retail REL establish the following priority. The order applies to both the active name query and the use action.

| Priority | Property | Descriptor offset | Registration store |
|---|---|---|---|
| 1 | BigBall | 0x20 | 0x342674 |
| 2 | SuperSaturated | 0x24 | 0x342734 |
| 3 | ThinnerShockwave | 0x28 | 0x3427F4 |
| 4 | LongRange | 0x2C | 0x3428B4 |

UsePowerup clears the selected amount to zero before passing its template and the inventory owner to the world. Other active power-ups keep their counts. The template table starts at REL .bss+0x2C1C0.

## AI targets and blackboard

The [brain scripts](../Code/Game/AI/BrainScripts.cpp) expose 14 pairs of blackboard getters and setters. A missing actor or brain makes every getter push integer zero, including the ones that normally return a handle, a boolean or a float. Setters leave the state alone in that case.

The [brain layout](../Code/Game/AI/Brain.h) distinguishes the current target at 0x54, the most valued target at 0x70 and the permanent target at 0xA8. The [permanent target routines](../Code/Game/AI/Brain.cpp) update the stored handle and pass the resolved entity to the target update routine. A direct blackboard write only copies the handle. The sight mask is 0x600001 when seeing through dynamic objects is enabled and 0x600003 when disabled.

The three adjacent fields starting at 0x78 use floating-point loads and stores. This includes `HasChaseStarted`, despite its name. The following `HasScaredPlayer` field at 0x84 uses a byte.

[Event layouts](../Code/Engine/Scripting/EventArgs.h) cover the fields read by the [motion and stimulus](../Code/Engine/Scripting/EventScripts.cpp), [AI, animation and damage](../Code/Engine/Scripting/GameplayEvents.cpp) and [jigsaw](../Code/Engine/Scripting/JigsawEvents.cpp) callbacks. Damage events follow a stimulus pointer at 0x18 to read the instigator, source and alias. Type and field names describe these accesses and may change as more code is recovered.

## How the robot arm chooses attacks

[RobotArmGeneralBehavior.cpp](../Code/Game/AI/RobotArmGeneralBehavior.cpp) uses a filename found in the early EM2 Wii debug build. The EM1 Wii REL registers ten commands at `0x5EA44`. Their callbacks resolve the owner, find its AI brain and look up the arm behavior before changing it.

* Each attack has a bit in a 32-bit mask and an entry in three arrays for angle, delay and cooldown. Enabling a higher index raises the highest recorded attack. Disabling it clears the bit and leaves the high index alone.
* The four configuration callbacks reject indices of 32 or greater. The retail comparison is signed and has no lower bound check. The C++ preserves that behavior.
* Smash stores a target handle, a float and an attack number. Electrocute stores an attack number and a flag. Both requests reset the same timer. In state 1 they also send animation event `0xC1` when the skeleton exists. In state 2 they set the current attack to `-1`.
* The spotlight status accepts 0, 1 or 2. Disabling the spotlight passes the stored status through to the update routine, so the setting survives a disable and enable cycle.

The [brain](../Code/Game/AI/Brain.h) stores a behavior array at offset `0x94` and its count at `0x98`. The [lookup](../Code/Game/AI/BehaviorLookup.cpp) compares each behavior's factory with the factory at `0x5C9B8`. The same loop serves [eleven behaviors](BehaviorNames.md#brain-behavior-lookups), including the Shadow Blot's ground and inhale behaviors.

## What enemies can see and hear

[SightSettings.cpp](../Code/Game/AI/SightSettings.cpp) loads three sets of cone angles and distances for vision. It also reads an optional eye offset. Attraction uses a separate loader with one cone and an explicit visibility switch. The hearing loaders distinguish alarms, footsteps and barks. These readers describe what can be configured. The decision to react happens elsewhere.

[AttackStates.cpp](../Code/Game/AI/AttackStates.cpp) shows how an event changes a melee attack. After calling the shared event processor, `MeleeEvent` checks for event kind 9. Action `0x1DA` sets phase 4 and action `0x7B` sets phase 7. Action `0x7A` is handled without assigning a new phase in that branch.

## How enemies read attack settings

Start with the [behavior index](BehaviorNames.md). Each settings link follows the retail dispatch table at offset `0x10`. Several enemies share a loader. For example, MeleeAttack and TheBlobMeleeAttack both call `LoadMelee`. The [shared property readers](../Code/Game/AI/BehaviorSettings.h) use the name returned by slot `0x30` for behavior properties and slot `0x34` for configuration values.

* [Charge attacks](../Code/Game/AI/BehaviorSettings.cpp#L85) can change how vulnerable the attacker is to paint, thinner and knockback during a charge. The loader also sets the fallback time for relinquishing the attack slot to `5000.f`.
* [Crawler spin](../Code/Game/AI/EnemySettings.cpp#L173) starts with the common attack settings. It reads the paint-in effects when the shared list is empty and binds the spin's speed and distance settings.
* [Kamikaze chase](../Code/Game/AI/BlotlingSettings.cpp#L203) loads ordinary chase settings first. Its bomb timer defaults to `6.f`. Two blend stages start at `0.3f` and `0.7f`, with target blends of `0.5f` and `1.0f`. These are fallback values and individual encounters can override them.

### Following a behavior through cleanup

The named tables also identify [seven destructors](../Code/Game/AI/BehaviorDestruction.cpp) through slot `0x40`. For example, `DeleteBeetleworxCrawlerSpin` releases cached settings, tears down the listener and frees storage only when the deletion argument is positive. The common chase storage describes fields shared by Melee Spatter and Kamikaze. Their inheritance relationship is still provisional.

[GuardianSettings.cpp](../Code/Game/AI/GuardianSettings.cpp) shows the difference between retaining a setting and copying its current value. The controller keeps the movement speed setting and copies its number into the runtime's normal speed.

## Conversation cameras

[CameraPass.cpp](../Code/Game/SceneApp/CameraPass.cpp) saves and restores the two participants separately. Follow `LoadFraming` and `UpdateConversation` to see how the camera handles different character heights. [FlyCamera.cpp](../Code/Game/SceneApp/FlyCamera.cpp) handles free camera controls.

## Choosing a weapon

[AttackBehavior.cpp](../Code/Game/AI/AttackBehavior.cpp) tracks the selected target and weapon separately. When an attack requires permission and targets the player, the attacker registers with the permission manager. Ending the attack stops the weapon if it still exists, clears the weapon handle and releases permission. The range query uses the fallback distance if the weapon reports a negative range.

### Which event prepares a volley?

[HandleRangedEvent](../Code/Game/AI/AttackActions.cpp) forwards the event to the common attack handler first. Event 9 with index 152 prepares a volley. Event 149 uses its index to prepare a single projectile. Both paths check for a shooter and remaining shots before writing the target to the shooter. The shared [attack layout](../Code/Game/AI/AttackBehavior.h) puts the target and weapon handles at 0x3C and 0x40.

### When does a stun expire?

[OnStun](../Code/Game/AI/CombatEvents.cpp) resets the timer when event 15 contains key 14. A second qualifying hit resets it again. The stun is still active at the exact duration boundary and ends once elapsed time exceeds that duration.

The [arsenal](../Code/Engine/Components/ArsenalComponent.cpp) looks for weapons on the owner's children. At `0x2FA6C8`, the selection loop calls a scoring function for each weapon. A score must be positive and strictly greater than the best score seen. A tie keeps the first candidate. If no candidate qualifies, the result is an empty handle.

The Lua command `ChooseBestWeapon` supplies a target and a weapon type. The [type lookup](../Code/Engine/Components/WeaponComponent.cpp) compares five interned names and returns 5 for an unknown name. Selection and activation are separate calls. Setting the active weapon by name checks that the child exists and has a weapon component before changing the property and updating the attack animation.

## What happens when a weapon fires?

The [weapon component](../Code/Engine/Components/WeaponComponent.cpp) contains the Lua commands, property accessors, firing logic and timer update. The early Wii prototype supplies the filename. The Wii U symbols suggest names for methods such as `GetShooterToUse` and `CanChargeTarget`. The branch conditions and field offsets come from EM1.

1. `FireWeapon` at `0x3DAEE0` returns false when the shot count is zero. Otherwise it requests a decrement. The value `-1` survives any adjustment, and other counts clamp at zero.
2. The component sets the attack animation variable when available and clears the previous hit flag and target handle.
3. Firing method 0 uses a shooter for weapon type 1. The lookup checks the owner first and then the target of its node. After firing, the shooter clears its target property. Method 1 enables a damage volume.
4. `StopFiringWeapon` at `0x3DB0D4` disables the volume for method 1 and updates the refire timer for every method. The timer interpolates between the configured minimum and maximum using a random integer divided by 32767. Each update subtracts the owner's delta time while the timer is positive.

The Lua wrappers for firing and stopping discard the engine's return value. The shot queries return `-1` if the owner or weapon is missing, so scripts see the same value as they would for unlimited ammunition. The range, angle and turnaround queries default to zero.

### Scripted projectiles

The [shooter](../Code/Engine/Components/ShooterComponent.cpp) tracks prepared projectile handles in a [list](../Code/Engine/Components/ShooterComponent.h) at offset `0x3C`. The weapon and entity scripts share this layout.

* Preparation refuses to overwrite a nonempty list. Batch preparation keeps successful entries and continues after a creation failure. The return value records whether every creation succeeded.
* Single preparation at `0x3B9090` rejects indices greater than the spawn count. An index equal to the count reaches the creation routine.
* Launch returns false for an empty list. Otherwise it tries every entry, including those after a failed launch or missing entity, then clears the count. The Lua command discards the success flag.
* Removal retains each resolved entity across the call that removes it from the world, releases the reference and clears the count.

The child enumeration and target point setter remain drafts. The early EM2 Wii build supplies the filenames for both components.

## Movement commands

The [spline knot traversal](../Code/Engine/Components/SplineKnotComponent.cpp) keeps a visited list so a closed path terminates at the last knot before a repeat. For interpolation, the first segment starts at the owner's position and the last ends at the next entity's position. Intermediate endpoints come from the selected branch or main path.

[FindSafePlace.cpp](../Code/Game/AI/FindSafePlace.cpp) shows how an actor records threats. It rejects itself and refuses new entries when its list is full. Each entry stores a squared radius unless the caller supplied the unlimited sentinel. Escape speed must be positive, and an actor-specific limit can cap it.

[SteeringParameters.cpp](../Code/Game/AI/SteeringParameters.cpp) reads path search settings including `MaxCandidatePerFrame`, `MaxDistPathNode` and `NbNodesToSkip`. A negative skip count leaves the previous value in place. The same file shows how `GetTargetPosition` resolves the supplied handle and returns a position vector. An unresolved handle produces no Lua results.

[Brain movement](../Code/Game/AI/BrainMovement.cpp) builds a type 12 event for `QueueBrainEvent`. Its required arguments are the actor handle and action number. An optional position and target handle default to zero. The callback checks that the actor resolves, then queues the command. `SendReachedPositionEvent` sends type 13 through a different entry point.

The movement controller limits a requested value to the configured maximum, updates its driver and lowers the current value when necessary. The driver ignores nonpositive requests. The exact units of the value and the names of the two adjacent float settings remain unconfirmed.

[Motion callbacks](../Code/Engine/Components/MotionScripts.cpp) control movement input, jump boost, backward movement, external velocity and turn rates. Enabling or disabling movement changes bit 1 in both input words. The turn-rate override sets both rates to the same value. Resetting reads two separate properties and multiplies each by a full turn in radians. The landing check compares velocity to `AIHardLandSpeed`, whose default is `-8.0`.

## Animation and Lua constants

[AnimationNames.cpp](../Code/Engine/Animation/AnimationNames.cpp) gives the animation IDs in retail order. Attributes, variables and events each start at zero. The tables contain 3 attributes, 73 variables and 543 events. For example, `VAR_In_Conversation` is variable 72 and `EVENT_PaintThinner` is event 542.

[AnimationScripts.cpp](../Code/Engine/Animation/AnimationScripts.cpp) connects the Lua calls to the skeleton and behavior graph. Event IDs above 542 return `INVALID_EVENT`. For a valid ID the lookup retains the interned name, and the Lua callback releases it after pushing the text. The [movement reset](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) sends event 17, `EVENT_Stop_Run_Skid`, when the skeleton is present and notification is requested.

The animation variable setters use a separate ID space. `SetNPCMood` writes variable 17, `VAR_Mood_Type`, and `SetNPCState` writes variable 48, `VAR_NPC_State`. When the graph and variable map exist, the setters send a change event even if no local slot matches the ID. The float setter converts NaN to zero. The getter paths return zero for an absent graph, map or slot.

The [script registry](../Code/Engine/Scripting/ScriptRegistry.cpp) also publishes integer constants for AI, motion states, stimulus types, moods and other systems. Its 129 assignments define 128 names. The motion state routine repeats one assignment in the Wii binary, so the source preserves both calls.

## Reading and writing entity properties

[PropertyScripts.cpp](../Code/Engine/Scripting/PropertyScripts.cpp) connects Lua to the [entity property interface](../Code/Engine/Entities/EntityProperties.h). The [health and lives scripts](../Code/Engine/Scripting/HealthScripts.cpp) use the same integer slots. Scene loading writes the boolean property `Loaded` through slot `0xE0`.

The getter takes an entity handle and a property name. The setter also takes a value. Both accept a final array index that defaults to zero. The callbacks pop that index first, resolve the owner and compare the interned type name before calling the typed accessor.

| Lua operation | Retail behavior |
| --- | --- |
| `GetPropertyInt` and `SetPropertyInt` | Select signed or unsigned 16-bit or 32-bit accessors based on the property's declared type. |
| `GetPropertyEntity` | Return no values for a missing owner or wrong type. If the type matches but the read fails, push an empty handle. |
| `SetPropertyVector` | Copy two components for a point, three for a 3D point or RGB color, and four for RGBA. Rotations pass through the game's rotation constructor. |
| `GetElementCount` | Return zero for a missing entity. The count starts at zero before the virtual call. |

The [script index](ScriptAPI.md) records both accepted argument counts when the two comparisons branch past the same error call. The vector getter is still a draft. Its rotation path returns the four stored floats in the order 1, 2, 3, 0.

## Property defaults

The [float property index](FloatProperties.md) traces 107 factory registrations. For example, the default for `DynamicRewardLifetime` is 20 and the default for `DynamicRewardPendingTime` is 1.3. The property name, descriptor table, constructor and default all come from the same retail module. These numbers describe initial state before any overrides.

To follow a property through the engine, start at [ComponentProperties](../Code/Engine/Components/ComponentProperties.cpp). A read checks the instance and then its [component template](../Code/Engine/Components/JPSComponentTemplate.cpp). A write can [create an instance value](../Code/Engine/Components/PropertyValue.cpp) from the inherited data before changing a single array element. [AnimationComponentGB](../Code/Engine/Components/AnimationComponentGB.cpp) handles sequence names and IDs directly from the animation manager. See the [dispatch queries](Engine.md#property-interface-coverage) to find the implementation used by a particular component.

## Source map

Each source file groups the recovered behavior for a class or closely related set of routines. The retail link still interleaves these methods with unrecovered code. The build selects ranges from the same source through [source groups](../config/source_groups.json). The ranges describe the current reconstruction and may cross original object boundaries.

| System | Read here | Still missing |
| --- | --- | --- |
| Beetleworx | [Crawler spin](../Code/Game/AI/BeetleworxCrawlerSpin.cpp) | Full spin update, phase changes and impact distribution |
| Damage reactions | [Reaction timer and type identifiers](../Code/Game/AI/DamageReaction.cpp) | Complete damage application and names for the ID domains |
| Brush | [Input, effects, aiming and streams](../Code/Game/SceneApp/Brush.cpp) | Complete firing update and shared object layout |
| Player motion | [Movement, ledges, fall damage and jump events](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) | Full movement loop and mantle query |
| Guardians | [Release, hint ranking, assignment and visibility](../Code/Engine/Components/GuardianManagerComponent.cpp) | Exact enemy targeting and controller updates |
| Pickups | [Properties, targeting and delayed activation](../Code/Engine/Components/PlayerPickupComponent.cpp) | Matching attraction and movement updates |
| Paint and thinner | [Coverage, counter events and transitions](../Code/Engine/Components/PaintThinnerCounterComponent.cpp) | Complete forced status changes |
| Health | [Player state and eligibility checks](../Code/Engine/Components/HealthComponent.cpp) | Damage application and state names |
| Component properties | [Typed reads and writes](../Code/Engine/Components/ComponentProperties.cpp), [property access rules](../Code/Engine/Components/PropertyAccess.cpp), [scalar](../Code/Engine/Components/ScalarProperty.cpp) and [array](../Code/Engine/Components/ArrayProperty.cpp) values | Name array resizing and assignment, point and name element initialization |
| Animation | [Sequence properties](../Code/Engine/Components/AnimationComponentGB.cpp) | Playback, event dispatch and sequence transitions |
| Entities | [Property dispatch and time](../Code/Engine/Entities/JPSGeneralEntity.cpp), [transforms](../Code/Engine/Entities/EntityTransform.cpp), [collision](../Code/Engine/Entities/EntityCollision.cpp) | Remaining physics and scene interfaces |

See [drafts](../drafts/README.md) for routines that compile but still differ from retail.

## What ends a double jump?

Start with [movement and height calculations](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) at `0x97678`. An active double jump ends immediately outside motion states 1 and 2. In those two states, the timer must exceed `LedgeGrabMinDoubleJumpTime` and the player's Y coordinate must fall more than 0.01 below the stored height. The property registration at `0x9431C` identifies the timer setting.

[OnDoubleJumpStop](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) at `0x96DD4` clears the byte at `+0x410` and sends event `0x8025`. [Brush input](Brush.md) handles that event by clearing bit zero. Paint and thinner use separate bits.

For landing damage, see [SendFallStim](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) at `0x9CA14`. When the owner has a health component, the routine truncates the amount to an integer and calls `0x324588`, which references the retail string `LoseHealth`. Otherwise it calls the base motion controller.

[Jump events](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) begin at `0x96C7C`. When `LedgeGrabAllowDuringDoubleJump` is false, the controller records the current height, marks the jump active, sends event `0xA5` and resets the timer. Both paths send event `0x8024` to the owner.

[Ledge checks](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) accept motion states 2, 3, 6, 7, 10 and 12. The collision switch at `0x99FD8` restores layer 3 when enabled. Disabling it selects layer 18 for body kind 5 and uses a collision filter otherwise.

## How are guardians selected?

[Hint selection](../Code/Engine/Components/GuardianManagerComponent.cpp) subtracts distance times a falloff factor from each valid hint's priority. Disabled hints cannot win. The strict comparison preserves the first candidate when scores tie.


The [guardian manager](../Code/Engine/Components/GuardianManagerComponent.cpp) validates hints at `0x85DC0`. Type 50 accepts any guardian type, but an existing resolved guardian disqualifies the hint. At `0x86BA4` the manager verifies both pending handles and attempts release. Only successful release assigns the hint, sends event `0x801B` and clears the pending pair.


Compare [the two release paths](../Code/Engine/Components/GuardianManagerComponent.cpp). At `0x8225C`, the manager reads the owner's position once and repeats the nearest-enemy lookup for each guardian. At `0x822FC`, it first asks [the idle scan](../Code/Engine/Components/GuardianManagerComponent.cpp) at `0x86CD8` for one guardian. A result of `-1` skips both targeting and release.

## What changes the camera?

[Camera controller](../Code/Game/SceneApp/CameraController.cpp) starts at `0xB904`. Follow the alternate pass from setup to teardown to see where the previous pass is saved and restored. The letterbox setter compares the requested state with the current state before toggling. The service can still block that toggle.

The [script handlers](../Code/Game/SceneApp/CameraController.cpp) start at REL .text+0xD7C8. The script stack returns the last argument first. For example, `SetCameraHint(owner, distance, yaw, pitch)` reads pitch first and consumes the owner last. It forwards the hint to the default pass on the global camera.

| Command | Effect on the default pass |
| --- | --- |
| `SetCameraHint` | Sets distance, yaw and pitch. Keeps offset and side. |
| `SetCameraHintDist` | Changes distance alone. |
| `SetCameraHintYaw`, `SetCameraHintPitch`, `SetCameraHintOffset`, `SetCameraHintSide` | Converts the selected field from degrees to radians and keeps the other four. |
| `ClearCameraHintAll` | Clears all five fields. The individual clear commands clear just one. |

The pass receives five floats in the order distance, yaw, pitch, offset and side. The wrappers use negative `FLT_MAX` for unchanged fields and positive `FLT_MAX` for cleared fields. Angle conversion multiplies by the single-precision value of pi before dividing by 180.

`StartCameraPivotSnap` treats a negative limit as a request to clear that limit. Zero passes through unchanged. `StartCameraSplinePass` stops the spline when its handle is empty.

Both reset commands clear the camera attributes and reset the default pass. `CameraReset` also looks up the subject of the pass and calls its reset routine if present. `CameraResetSD` consumes a handle and skips that lookup.

## Where do brush effects appear?

[Cursor update](../Code/Game/SceneApp/Brush.cpp) at `0xAA6A8` returns early without a context. An active brush supplies its origin to the cursor. The inactive path uses the default update. Both pass the configured range.

[Stream release](../Code/Game/SceneApp/Brush.cpp) begins with projectile lookup helpers at `0xA9DEC`. After release, the code checks the projectile again. When the flag at `+0x58` is set, a name beginning with lowercase `p` selects the paint handle. Other names select the thinner handle. If the effect resolves, the code copies the projectile entity's position to it before attempting activation.


[Facing](../Code/Game/SceneApp/Brush.cpp) and [origin](../Code/Game/SceneApp/Brush.cpp) start from the owner transform. With a brush attachment, they look for the nozzle in its skeleton or search the scene graph. The first routine extracts a direction from the rotation basis. The second retrieves the translation.

## How does ledge collision change?

The [collision helpers](../Code/Engine/Entities/EntityCollision.cpp) unpack a group above bit 16 and two five-bit indices starting at bits 5 and 10. When the original group is zero, the code assigns a new group to the first body. It still passes the previously read group to the other collider. Restoration reads the saved group and index, defaults both to zero if the record is missing and clears the ignored index.

## What happens when a projectile notifies its target?

The [projectile event routine](../Code/Engine/Components/ProjectileEvent.cpp) creates handles for the owner and target and dispatches event `0x38`. States 8 and 10 skip the following owner action. The symbolic names of those states are unresolved.

## Wii script commands

### How does the main menu populate a save slot?

[FrontEndMenus.cpp](../Code/Game/SceneApp/FrontEndMenus.cpp) checks for the preview asset before loading an image. A successful lookup assigns the image, clears the slot's dirty flag and selects the loaded preview path. A missing asset selects the fallback path. The start button also checks whether the save manager is ready before starting the game and resetting play time.

### When does the countdown change its ticking sound?

[UpdateTimer](../Code/Game/SceneApp/CountdownTimer.cpp) subtracts a positive frame delta while the timer is running. The normal tick lasts while time remaining exceeds the middle threshold. At that threshold the middle tick starts, and at the late threshold the last tick starts. With sound enabled, reaching zero selects the timeout sound and calls the expiry handler. The display code separately checks whether the seconds field changed before sending formatted text to the menu.

### What appears when a translation is missing?

[Translate](../Code/Engine/Localization/Language.cpp) normalizes a key and looks up its hash in the text table. Collisions advance to the next slot and wrap at the end. If lookup fails, either the global key display flag or the caller's fallback flag makes the engine return the original key. Otherwise it returns a null pointer.

The [command index](ScriptCommands.md) lists all 602 direct registrations in the Wii REL. Each row gives the callback and registration call offsets in the game REL. Linked callbacks have recovered source.

### Which controller gets the rumble request?

[Script_Rumble](../Code/Engine/Input/InputManager.cpp) reads an owner handle, a duration and an optional player index. It passes only the index and duration to the input manager. Omitting the index selects player zero. The update loop subtracts elapsed time from the timer and stops rumble when the result drops **below** zero.

[InputNames.cpp](../Code/Engine/Input/InputNames.cpp) maps control IDs to names. The list includes keyboard and gamepad labels alongside Wii gestures. A name in the table alone doesn't establish that a particular device works on Wii. [InputQueries.cpp](../Code/Engine/Input/InputQueries.cpp) shows how the engine samples motion and tracks button timing.

### How the engine reads a script argument

The [argument bridge](../Code/Engine/Scripting/ScriptArgs.cpp) sits between the gameplay handlers and the [Lua stack](../Code/Engine/Scripting/Lua/lapi.cpp). On Wii each Lua stack slot occupies 16 bytes. The type tag starts at offset 8. The engine reads the last argument at index -1 and usually removes it by setting the top to -2.

The bridge changes how scripts interpret some values. Lua treats numeric zero as true. The engine's boolean reader checks for numbers first and treats zero as false. It also compares strings against `true` and `false` before falling back to Lua's boolean conversion.

An entity argument can be a name or a pointer value. For a name, the engine looks up a handle in the entity directory and releases the temporary name. For a pointer, it uses the raw 32-bit value as the handle ID. An empty handle produces a null entity.

## How does the scripted reticle work?

The [3D cursor input handler](../Code/Engine/Components/Cursor3DComponent.cpp) at 0x72E60 converts normalized input into pixel coordinates while the cursor is active. It clamps each coordinate to the inclusive range from zero to the corresponding screen dimension. An axis whose dimension is zero keeps its previous coordinate.

[The HUD handlers](../Code/Game/SceneApp/Hud.cpp) write three integers to `_global.P1_CURSOR_DATA`. The first is the type value 7, followed by X and Y. Omitted coordinates default to zero. The two position commands use the same data but invoke different methods on `Cursor`.

| Script command | Movie method |
| --- | --- |
| `MoveScriptedReticleLocation` | `UpdateScriptedReticleDestination` |
| `SetScriptedReticleLocation` | `UpdateScriptedReticleLocation` |

At REL .text+0x7C60, `SetScriptedReticleType` selects the cursor ID from the mode and target strings.

| Mode | Unrecognized or missing target | Hostile | Friendly |
| --- | ---: | ---: | ---: |
| Hose | 4 | 5 | 6 |
| Shotgun or any other mode | 1 | 2 | 3 |

`ShowReticleOnly` and `HideReticleOnly` update the HUD and a separate flag at screen offset 0xBD. Both fade-in commands default to a duration of -1.0 when called without arguments. `ToggleDebugText` checks the argument count, then calls a function that immediately returns in the USA retail build.

## How do player scripts choose their target?

[The player controller](../Code/Engine/Components/MickeyPlayerControllerComponent.cpp) handles 13 commands in the block starting at REL .text+0x90CB8. The command names can be misleading.

- `PlayerHasPaintThinnerAbilities` and `PlayerHasSketchAbilities` are setters. They pass the inverse of the supplied boolean to the disable functions and return no values. The `SD` variants consume an extra entity argument but still use the player handle at world offset 0x68.
- `GetAutoTarget_Player` takes no arguments. It returns integer zero when the player entity or controller is missing. With a controller, it pushes a handle, including an empty handle if the target pointer at 0xE8 is null.
- `GetSketchCount` uses the supplied entity. The entity, player controller and inventory must all exist before the inventory lookup runs. Any failed check returns a count of zero.
- `SetStayInCombatIdle` writes a byte at controller offset 0xD0. The setter sits immediately before the script handlers at 0x90CB0.

## Which abilities change together?

The controller keeps three lists at offsets 0x1C8, 0x1D0 and 0x1D8. The names below describe how the retail commands use them. Each list contains pointers, with a 16-bit count at offset 4.

| Command | What the controller changes |
| --- | --- |
| `PlayerHasPaintThinnerAbilities` | Looks up `Blast` in the first list, then `Brush` and `Jump` in the second. Each successful lookup receives the same disabled flag. A missing entry skips only that call. |
| `PlayerHasSketchAbilities` | Applies the disabled flag to every entry in the third list. |
| `DisableAbilities_Player` | Walks the second list, then the first, calling each ability with the reason `All` and a zero argument. It skips the sketch list. |
| `EnableAbilities_Player` | Enables the second list, then the first. In both loops the value passed to the enable routine comes from the second list at the current index. |

The lookup at .text+0x8B138 first compares name pointers. If the pointers differ and both are non-null, it compares string contents. It releases the temporary name before returning the matching ability.

The separate sketch routine at .text+0x89E3C enables each sketch and looks up its name again for the inventory call. When the owner has an inventory, the routine passes an amount of 10.0 from .rodata+0x100. The script command `EnableAbilities_Player` does not call this routine.

## How do scripts control Mickey’s movement?

[The motion controller](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) registers four functions at .text+0x9C8A4. The handlers check the argument count, pop the last argument first and resolve an entity handle before looking up its motion controller.

| Wii script name | Handler | Effect |
| --- | --- | --- |
| `ReturnToLastSolidGround` | 0x9C364 | Calls the recovery routine at 0x9C11C on the resolved controller. |
| `SetStompHeightJumpMultiplier` | 0x9C49C | Forwards a float to the settings object at controller offset 0x64 when present. |
| `SetLedgeGrabEnabled` | 0x9C5E4 | Sets or clears bit 1 of the word at 0x454, preserving the other flags. |
| `SetWallPushingEnabled` | 0x9C754 | Writes the boolean at 0x498. |

The ledge and wall handlers explicitly reject a missing entity before component lookup. The other two call the lookup even when the resolved pointer is null. All four release the argument wrapper and return zero script results.

## How does a crawler enter and leave its spin?

The [retail behavior index](BehaviorNames.md) ties the name `BeetleworxCrawlerSpin` to the dispatch table at .data+0x51DC. Its [event handler](../Code/Game/AI/BeetleworxCrawlerSpin.cpp) enables spin for event 0x87 and disables it for 0x88. Event 0x6F sets a separate flag. The requirements list gets `ReachMostValuedTarget` only if it is absent.

On entry, the crawler prepares the owner, runs the base behavior and starts the entry action. When a motion controller exists, it receives the scaled setting from the behavior. Exit finishes motion first, switches off the effect and runs the base exit and exit action before clearing the deferred state.

The spin check resolves the actor's target handle before calling the behavior's context check. An unresolved target fails immediately. The normal spin effect uses a single interned name, released after either start or stop. Deferred spin instead walks a shared list of named effects and resolves the owner for each one.

When the first child is inactive, a spin request starts the deferred effects and sets a flag. Each deferred update applies contact to every valid child using the owner's position and forward axis. Cancelling a deferred spin also sends the toggle to colliders that already report inactive.

The actor entry search walks the collection at offset 0x88, resolving each entry's handle before comparing entity pointers. The crawler keeps a separate list of child handles. Its mode change visits each valid child collider and either resets the mode or sets it to 13.

Phases 5 through 7 form a group. The draft transition handler turns on the effect when entering phase 7 from outside that group. Leaving the group turns it off unless the destination is phase zero. The draft impact handler skips the originating child and reads the magnitude for the selected contact type.

## Why are there several damage IDs?

Paint and thinner exchange positions in two different virtual methods. In [DamageReaction.cpp](../Code/Game/AI/DamageReaction.cpp) the paint behavior returns 1 and 0 while thinner returns 0 and 1. Keeping those values separate avoids assuming they belong to one enumeration. The shared readiness test returns false if the timer has no ticks or if its remaining time is positive.
