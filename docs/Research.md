# Build research

- 383 pack directories yielded 71,607 entries with no executable filenames. Nested archives, ARC files and unnamed payloads still need inspection.
- The initial DTK split generated 1,739 DOL and 141 REL object files. Recovered ranges are now tracked in the [section report](../sections.md). Four warnings correspond to two distinct self-relocations targeting empty section 6 at +0x1C2C. The HA/LO records at file offsets 0x521980 and 0x521988 must survive linking. Check their instructions at section 1 offsets 0x74 and 0x78 before relying on generated objects.
- The retail DOL contains 16 RVL SDK tags with `0x4302_145`. The local Wii 1.0 compiler reports 4.3 build 145. These tags describe linked SDK libraries. The REL contains no such tag, and the compiler revision for the game sources remains unconfirmed.

## Mixed-source build

Use the Wii/1.3 directory from the [compiler package](https://files.decomp.dev/compilers_20251118.zip) under local/Wii/1.3. The archive SHA-256 is 69b0d4980a2eccea4ae6e70b486714b5190cb6c75e3bc7b8fb5878a8854d0d1c. Keep the tools local. Both the compiler and linker report 4.3 build 172, built April 23, 2010. Check the installed pair with `local/Wii/1.3/mwcceppc.exe -version` and `local/Wii/1.3/mwldeppc.exe -version`.

Compiler comparisons need a function that distinguishes the candidate versions. For example, an earlier entity property wrapper draft at REL .text+0x144B94 produced the same 216-byte length and 21 differing words against the 220-byte retail range with Wii 1.0, 1.1, 1.3, 1.5, 1.6 and 1.7. This comparison used the wrapper alone with the standard reader flags and optimization level 4. It does not identify a preferred compiler. Using a chained null assignment for the stored entity and the returned interface produced the full 220 bytes on Wii 1.3.

Run `python rebuild.py --fresh` after extraction. It splits both targets, compiles recovered units, links the DOL and module, and checks the two output hashes. Use `python rebuild.py` for source-only edits. Run `python audit.py` to update section counts after a verified build and test rejection of altered copies.

### DOL

The runtime supplies exception registration and shutdown, memory filling and memset. Other recovered ranges include arena accessors, matrix operations and record accessors. The linker warns about legacy startup sources. Retail uses __ArenaLo equal to _db_stack_addr. The default linker script rounds this up by eight bytes. The verified link uses the retail relationship.

[PropertyInterface.cpp](../Code/Engine/Components/PropertyInterface.cpp) implements the secondary interface initialized by the REL component base. The constructor at 0x804288B8 installs the DOL table at 0x806CF4F0, clears the ID, assigns the next ID and initializes the name. The destructor at 0x80425A20 releases the name and conditionally frees the object. The ID allocator writes the next value to the caller before updating the counter at 0x806CFCC0.

The Wii table contains 51 function addresses. Gamebryo's NiEntityPropertyInterface suggests the method names, with one extra slot before the property addition methods on Wii. The typed methods at offsets 0x9C through 0x118 line up with the corresponding REL forwarding functions. The default methods return zero without changing the caller's output. Signatures for unresolved hooks and the final zero word's purpose remain provisional.

Run `python -m tools.dol_interface` after building to resolve the CodeWarrior object relocations in memory and compare every byte of the four code ranges and the writable table against the verified DOL. The check uses [linker bindings](../config/interface_bindings.json) at compile time and independently reads target addresses from the DOL symbol map at comparison time. It never changes the objects used by the linker.

### REL

The module includes recovered global destructor handling, exception registration, dispatch loops and record accessors. Section slots 5 and 6 are absent from the serialized payload but affect later indices. The linker script separates extab and extabindex. The Wii linker supplies an exception index terminator. The two retail references to section 6 offset 0x1C2C imply another 0x1C20 bytes preceding that terminator. config/rel_layout.c reserves this space as an explicit temporary assumption. No exception records from that reservation count as recovered. Replace the reservation with real compiler exception metadata as units are reconstructed.

The host tests use g++ on PATH. They check behavior with local fixtures. The full link remains the byte comparison.

The original source spelling, class identities, argument types and translation unit boundaries remain provisional. Matching code generation does not uniquely identify them. EM2 is not used to establish any verified byte counts.

## Comparing REL objects

Run `python -m tools.rel_diff build/BrushOrigin.o 0xA8188 0xA83A8` after building. Supply a complete object text range in REL section offsets with an exclusive end. The comparison resolves local PowerPC REL24 calls and checks import sites, relocation types, targets and addends. Unknown symbols fail the comparison. Use `python tests/rel_diff.py` to test deliberate code, branch and import mutations. A passing object comparison still requires the complete link and retail verification.

### Batch comparison

After a successful build, use `python -m tools.rel_batch --all` to check the text and relocations of every object listed in `config/rel-splits.txt`. To check related methods together, pass one or more source paths, for example `python -m tools.rel_batch Code/Engine/Containers/HashTable.cpp Code/Engine/Containers/Array.cpp`. The command follows the source mappings used by the progress report. It reads existing objects, so rebuild after source or compiler changes. Use full binary verification for module startup code outside the explicit splits, data, padding and relocation stream encoding.

### Integer conversion constants

CodeWarrior emits an eight-byte double in `.rodata` for some PowerPC integer conversions. The vending purchase routine at 0x3D5A24 uses the unsigned conversion constant at 0x24920. The integer movie setter and call share the signed constant at 0x10C48. Keeping the adjacent movie methods in one compilation unit lets the compiler emit that constant once.

[The export table](../tools/literal_exports.py) records the owner, offset and size. The [registry checker](../tools/recovered.py) verifies the emitted bytes and instruction relocations before adding the read-only range to the split. The linker copy exposes the compiler-local symbol for other objects. The original compiler output remains available for independent comparison.

After a rebuild, run `python -m tools.rel_batch Code/Engine/Components/VendingComponent.cpp Code/Game/SceneApp/MovieVariables.cpp Code/Engine/Scripting/Lua/lapi.cpp` to compare the code and read-only data. Run `python -m unittest tests.rel_local_diff` to check that changing just the conversion constant fails verification.

## Middleware references

Gamebryo 2.6 and Havok 2012.2 are comparison sources. Neither version is established as the exact revision used by the game.

- Gamebryo's `NiTransform` has rotation, translation and scale in the order used by the [brush attachment queries](../Code/Game/SceneApp/BrushAttachment.h). The node reference count and virtual deletion path also agree with the `NiRefObject` pattern. The Wii offsets and interrupt calls come from the REL.
- Havok's `hkpCollidable` stores a signed displacement back to its owner. The [ledge contact test](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) reads a signed byte at +0x10, adds it to the contact body address and checks a type byte at +0x18. The meaning of type 2 is still provisional.

## Behavior name recovery

The [behavior index](BehaviorNames.md) is derived from the original REL. Each entry in `config/type_names.json` records the .text start, .rodata pool base and .bss storage offset, in decimal. The shared [name implementation](../Code/Engine/RegisteredTypeName.cpp) covers two 68-byte copy functions, an 84-byte initializer and a 76-byte shutdown function. These 296 bytes per type exclude the literal itself and the underlying virtual table. The compiler emits the literal from the matching string pool. The virtual table still comes from the retail object.

## Array insertion and allocation

[Array.cpp](../Code/Engine/Containers/Array.cpp) implements the insertion loop shared by 110 Wii REL routines. Each entry has a four-byte stride. The element count and capacity occupy adjacent 16-bit fields at offsets 4 and 6. The code grows storage before moving elements backwards to open a slot. Growth normally doubles capacity and saturates at 65,535 above the halfway point. The original loop assumes a valid insertion position and space for another element.

At REL .text+0x89950, the resize and allocation calls target 0x11FB50 and 0x11FB8C. The same 572-byte routine appears elsewhere with different call targets. [The binding table](../config/array_insert.json) lists these two targets in that order for each instance. CodeWarrior requires `-use_lmw_stmw on` to reproduce the grouped register saves and restores. To compare this example after building, run `python -m tools.rel_diff build/ArrayInsert_89950.o 0x89950 0x89B8C`.

[ArrayAllocators.h](../Code/Engine/Containers/ArrayAllocators.h) records the order of allocator methods within contiguous ranges. Their calls to the Wii executable distinguish byte allocation, resize and release. Only the recovered resize methods establish the four-byte element stride. The byte allocator and release routines can also serve other element types. Exact type names and original translation unit boundaries remain unknown.

## Property descriptor cleanup

[PropertyNames.cpp](../Code/Engine/Components/PropertyNames.cpp) contains both enumeration and shutdown. The shutdown routines clear four interned strings at offsets 4 through 16 in each descriptor, dispatch the virtual destructor in mode 1, then clear two registration names. Each [binding](../config/property_cleanup.json) records the BSS base, descriptor pointer array offset, descriptor count and the two name offsets in release order.

For example, the loop at .text+0x6E788 starts at .bss+0x10 plus 0x4C8 and visits 70 pointers. The enumerator at .text+0x6E888 independently uses .bss+0x4D8 and the same count. The [float defaults](FloatProperties.md) are grouped by the component identifier loaded in the registration function. Those associations are inferred from the Wii code and may be refined as more types are recovered.

## Component identifier construction

The [component identity source](../Code/Engine/Components/ComponentIdentity.cpp) spans the DOL and REL. In the executable, 0x80428048 resets a four-byte path and sets its unsigned level to the maximum value. The constructor at 0x8042808C increments that level, copies all four bytes and writes the new byte only when the resulting index fits. The first increment wraps to zero. The two tail calls at 0x804280F4 and 0x804280F8 reach the reset function.

In the REL, 85 methods obtain this initial path using an interface at offset 8 or 20 and append a constant byte. Declaring a nontrivial copy constructor selects the Wii compiler's hidden return pointer for the eight-byte value. The copy constructor body remains unknown and these methods do not call it. The [method bindings](../config/component_identity.json) record the observed offsets and values. The name ComponentPath is descriptive.

## Chained hash tables

[HashTable.cpp](../Code/Engine/Containers/HashTable.cpp) reconstructs the common operations behind the [linked table specializations](../config/hash_tables.json). The table stores a hash callback at offset 4, an equality callback at 8, a free list at 12 and an array of bucket heads at 16. Its bucket count and capacity are 16-bit values. The key and value types are provisional.

The lookup at REL .text+0x12042C returns a four-word iterator containing the table, bucket, current node and previous node. The read-only lookup at 0x120360 omits the previous node. Both report a miss using the bucket count as an end index. Replacement at 0x138ECC puts an incoming node in the old node's position, recycles the old node and decrements the count. A new key goes at the head of the bucket. The replacement routine does not increment the count when it links a new key.

Cleanup walks live nodes before draining the free list. A table with a backing pool releases the pool once. Otherwise it releases individual allocations. The 55 specializations include 22 that destroy keys, four that destroy values, 11 that destroy both and 18 that destroy neither. When both are present, value cleanup runs first. The [host tests](../tests/HashTable.cpp) cover collisions, replacement, missing keys, an empty table, individual and pooled allocations, and destruction with and without releasing the table itself.

The same bucket deallocator ties initialization, rebuild and destruction together in each family. Run `python -m tools.hash_tables` to verify the dispatch slot at offset 8 against the REL and compare each clear operation with its replacement routine. They must agree on the link offset and the two cleanup callbacks. The link follows the payload at one of seven offsets ranging from 4 to 1,528 bytes. The contents of larger payloads are still unknown.

The rebuild at .text+0x138FC4 reserves a temporary array for the current entry count, then saves node pointers by walking a four-word iterator. It clears the bucket count, resizes the bucket array and reinserts the original nodes. The temporary array owns only pointers. This is why the same routine can serve tables whose nodes have different payload sizes. The iterator step at .text+0x13E2E8 follows a link at offset 8 and resets the previous node when moving to a different bucket. That offset is specific to the corresponding layout.

The host test rebuilds a two-bucket table with colliding keys into five buckets and back. It checks that the original nodes, values and free list survive. The test uses the recovered beginning iterator and supplies a local stand-in for temporary-array insertion. Full REL comparison checks the retail call targets independently.

The beginning iterator at .text+0x140888 returns the end iterator immediately for a zero-length bucket array. Otherwise it scans for the first nonempty bucket. CodeWarrior with `-opt nocse` reloads the count inside that loop as observed on Wii. The other traversal methods share a single link field but its offset ranges from 4 through 0x5F8. Each binding with an explicit `NODE_LINK_OFFSET` uses an opaque payload of the corresponding size.

## Parameter qualification and scheduling

Two independent REL comparisons changed when the source-level pointer qualifications changed. At .text+0x1EA0FC a pointer to a const property template lets CodeWarrior load the element count among the register saves. At .text+0x2F4DA0 and .text+0x2F4E4C a pointer to a mutable name places its load after the descriptor loads. Neither reader modifies its name argument. These signatures reproduce the Wii instruction order and relocation sites. The original declarations remain unconfirmed.

The scene graph serialization fallback at REL .text+0x3516F8 ends in a tail branch to .text+0x144910. CodeWarrior emits a final return instruction after that branch. The split tool gave the return its own label at .text+0x351728. No direct branch or indexed relocation targets this word. The source range extends through the return, ending at .text+0x35172C exclusive.

The movement notification at REL .text+0x18E7D8 ends with a virtual tail call followed by a return at 0x18E7F4. The return has no independent direct call or REL relocation targeting it. CodeWarrior emits both instructions from the listener check. The original split label remains in the symbol inventory. The movement lookup at 0x18AFA0 stays out of line so that both following wrappers call the same implementation.

## Message formatting

The [formatting helpers](../Code/Engine/Scripting/ScriptArgs.cpp) use a flag at offset 0x22 to avoid processing an already finalized buffer. GetMessage collapses doubled percent signs and adds the terminator in place. AppendItemName outputs the text of an interned name while the buffer is open.

The REL function at 0x147884 includes the return at 0x147898. CodeWarrior emits that instruction after a tail branch even though control has already left the function. No direct call or relocation to 0x147898 was found. The combined 24 bytes match the compiler output.

## Shared Wii strings

The first entry in the game string pool at .rodata+0x1A814 is the script argument error format. In `BrainScripts.cpp` and `GameplayEvents.cpp`, CodeWarrior Wii 1.3 with `-opt noprop` preserves the local format pointer in `CheckCount`. With propagation enabled, 50 callbacks move the low relocation for this pointer two instructions later. The source and flag combination reproduces the Wii instruction and relocation order. The exact original compiler options remain uncertain.


Call sites use ordinary C++ literals. [HealthComponent](../Code/Engine/Components/HealthComponent.cpp), for example, interns `"UPDATE"`, `"Player01"` and `"Health"`. Retail loads a shared base address and adds a different displacement for each. Letting each compilation unit emit its own literals changes both the instructions and the REL relocations.

Use quoted literals for shared read-only text in gameplay code. Run `python -m tools.string_pools` to check the strings against retail. The generated files under `build/pooled` contain the calculated offsets.

Writable names can require separate storage. [DeathRewardPalettes.cpp](../Code/Engine/Components/DeathRewardPalettes.cpp) defines two copies of each palette name. [PropertyDefaults.cpp](../Code/Engine/Components/PropertyDefaults.cpp) uses one during creation and the other when querying a default. Combining them would change the addresses used by those functions.

The [health sound table](../Code/Engine/Scripting/HealthScripts.cpp) uses six writable UTF-16 names at REL .data+0x23E7C. Splitting there aligned the table to the next eight-byte boundary and increased the linked section by eight bytes. The preceding word at 0x23E78 is a writable 1.0f divisor used by the animation routine at .text+0x2E912C. Compiling the divisor and the table together keeps the names at their observed addresses. This grouping reflects linker alignment. The original source file boundary is unknown.

The [pool configuration](../config/string_pools.json) selects a C++ file for each pool. The names describe the contents and the paths are provisional. Each file defines one character array in retail order. Adjacent literals are separated by an explicit null character. The compiler terminates the final string and fills the remaining array space with zeros.

| Source | REL pool base | Distinct strings | Linked bytes |
|---|---:|---:|---:|
| [EngineStrings.cpp](../Code/Game/SceneApp/EngineStrings.cpp) | 0x780 | 2,728 | 59,368 |
| [EffectStrings.cpp](../Code/Game/SceneApp/EffectStrings.cpp) | 0xFA20 | 352 | 4,464 |
| [BehaviorStrings.cpp](../Code/Game/SceneApp/BehaviorStrings.cpp) | 0x115AC | 2,223 | 37,128 |
| [GameStrings.cpp](../Code/Game/SceneApp/GameStrings.cpp) | 0x1A814 | 1,344 | 27,512 |
| [PlayerStrings.cpp](../Code/Game/SceneApp/PlayerStrings.cpp) | 0x21628 | 630 | 13,024 |
| [ComponentStrings.cpp](../Code/Game/SceneApp/ComponentStrings.cpp) | 0x24A38 | 445 | 8,456 |
| [LuaApiStrings.cpp](../Code/Engine/Scripting/Lua/LuaApiStrings.cpp) | 0x26D80 | 3 | 40 |

The linker aligns each section to eight bytes. BehaviorStrings and GameStrings include 108 and 68 bytes of preceding constants respectively to keep both pools at their original addresses. The grouping and field meanings of those constants are provisional. The seven sections cover 149,992 bytes including padding.

[The build](../tools/string_pools.py) computes offsets from the arrays and prepares compilation copies under `build/pooled`. Script registration groups select their own pools. The shared [type initializer](../Code/Engine/RegisteredTypeName.cpp) uses the 77 [type names](../config/type_names.json) as lookup keys. This step reads no retail binaries.

Run `python -m tools.string_pools` to compare the source strings to retail. After linking, `python -m tools.rel_batch --all` checks the complete compiled sections, including every terminator and padding byte. Run `python retail.py verify` to compare both linked files.

## Object construction and cleanup

The [lifecycle bindings](../config/object_lifecycle.json) describe 701 separate entry points. The address in each key is a REL text offset. These boundaries identify functions. Original file boundaries and class names remain unknown.

[PropertyConstruction.cpp](../Code/Engine/Components/PropertyConstruction.cpp) groups ten intermediate scalar constructors and 78 concrete property constructors into 26 contiguous ranges. The [engine index](Engine.md) follows the direct call to each intermediate constructor and checks that both the concrete constructor and the descriptor factory install the registered value table. The concrete constructor can set an explicit default after loading the table. The other path initializes the same value when a descriptor creates a standalone instance.

[ObjectConstruction.cpp](../src/unidentified/ObjectConstruction.cpp) covers 70 allocation callbacks and 26 constructors. The callbacks pass a zero-initialized tag to NiNewObject and skip construction when allocation fails. The constructors call a base initializer before installing a dispatch table. Constructor and table references are bound independently for each entry point.

[ObjectCleanup.cpp](../src/unidentified/destructors/ObjectCleanup.cpp) covers 605 deleting destructors. The release paths are a callback through REL data offset 0x45F60 for 307 functions, a direct call to DOL address 0x8000B8A4 for 159, and sized NiDeleteObject calls for 139. Only a positive deletion mode releases storage. The extra null check in some base calls is consistent with an inlined destructor. A subset clears the word at offset 0x100. Its role is unresolved.

The [compiler flags](../tools/source_groups.py) select these cases. Disabling scheduling reproduces the later null comparison in 214 callback destructors. Run `python -m tools.rel_batch src/unidentified/ObjectConstruction.cpp src/unidentified/destructors/ObjectCleanup.cpp` after building to check each instruction and relocation.

## Property dispatch tables

[PropertyTables.cpp](../Code/Engine/Components/PropertyTables.cpp) defines 910 pairs across 135 writable ranges totaling 109,200 bytes. Another 30 storage tables occupy 2,400 bytes across ten ranges. Six symbol sizes in the paired ranges and four in the storage ranges extended past their final tables. The splits preserve those tails separately as unrecovered data.

The [binding generator](../tools/property_tables.py) reads [property_tables.json](../config/property_tables.json) and emits linker aliases under `build/pooled/tables` without reading the retail binary. Each property row lists the value and descriptor offsets in .data, followed by .text offsets for value destruction, descriptor destruction, creation, access and default lookup. Each storage row lists its .data table offset and .text destructor offset. Shared methods are grouped by value type. Rebuilding the tables does not establish source coverage of every method they reference.

Run `python -m tools.rel_batch Code/Engine/Components/PropertyTables.cpp` after linking to check placement and all 24,170 pointer relocations. The negative test in `python tests/rel_diff.py` swaps two targets without changing the data bytes and requires the verifier to reject the object.

## Component dispatch tables

The [table builder](../tools/component_dispatch.py) supplies per-component linker aliases to the shared C++ layout. The 89 component tables occupy 72,968 bytes. Eight neighboring dispatch records account for another 432 bytes. Their owning types remain provisional. Some records begin four bytes into an eight-byte alignment boundary. The 86 compilation ranges keep adjacent records in link order so the compiler does not insert padding between them. These ranges do not establish the original source file boundaries.

Run `python -m tools.rel_batch Code/Engine/Components/ComponentDispatch.cpp` after linking. It checks all 73,400 writable bytes and 17,815 relocations. DOL code targets in the REL import records use section 4. REL code targets use section 1. The final binary comparison also checks the serialized relocation stream.

## AI dispatch recovery

[BehaviorDispatch.cpp](../Code/Game/AI/BehaviorDispatch.cpp) describes the common 23 methods after the two header words. The [bindings](../config/behavior_dispatch.json) cover 77 named tables from paired accessors and 13 more from the virtual getter and name initializer. The latter include the three Shadow Blot tables independently traced through factory lookups. Shared defaults compress repeated bindings and do not establish inheritance. Adjacent interfaces and aligned neighbors share link ranges. The 57 ranges occupy 11,024 bytes of REL `.data`. Run `python -m tools.rel_batch Code/Game/AI/BehaviorDispatch.cpp` after rebuilding to check symbol placement and relocation targets.

The ScriptedIdle table at `.data+0x13CCC` references `.text+0x1B8924` at slot `0x24`. The branch at `0x1B8920` and this second entry both land at `0x1B8928`. Separate labels preserve the two entry addresses.

## Scene registration and update dependencies

The USA REL routine at `.text+0x31690` produces 12,060 bytes with `-opt nolifetimes` for this unit. [TaskDependencies.cpp](../Code/Game/SceneApp/TaskDependencies.cpp) retains a separate declaration order for the first pair. Recheck all instruction and relocation sites with `python -m tools.recovered check config/recovered/update_dependencies.json`.

Nine asset deleters in [AssetRegistry.cpp](../Code/Game/SceneApp/AssetRegistry.cpp) use the same virtual delete expression. CodeWarrior emits a trailing return after the indirect tail call. Each 32-byte function previously ended four bytes early in the symbol map. No REL relocation points to any of those nine final words. The corrected ranges replace nine empty functions, so their combined net gain is 252 bytes.

## Main executable reflection

[ClassRegistration.cpp](../Code/ThirdParty/Havok/ClassRegistration.cpp) binds 28 Havok class names from the retail DOL to their reflection initializers. The class descriptor records the parent, object size, enums, members and defaults. The parallel type descriptor holds the finish and cleanup callbacks and the primary dispatch pointer. The temporary object models only the fields needed to obtain this pointer. The [registry](../config/recovered/havok_reflection.json) names each specialization after its own retail string.

### Reading Havok reflection records

The [Wii reflection types](../Code/ThirdParty/Havok/Reflection/Reflection.h) describe 656 fields in 176 member tables. Each 24-byte entry records a name, class and enum references, type and subtype, fixed array length, flags, byte offset and optional attributes. The 2012 Havok headers suggest type and flag names. Record sizes, field offsets and pointer targets come from the Wii DOL.

For a concrete example, find `Members_hkpWorld` in [Dynamics.cpp](../Code/ThirdParty/Havok/Reflection/Dynamics.cpp). The simulation pointer is at offset 8, gravity is a vector at 16 and the fixed island pointer at 32 is excluded from serialization. The [behavior tables](../Code/ThirdParty/Havok/Reflection/Behavior.cpp) include character setup, event data and animation generators.

Class names can be traced through calls to the class constructor at `0x8015B1A4`. Register 3 carries the class descriptor and register 4 points to its name. The caller stores the member table address at stack offset 8. Tables without a confirmed owner use the first member name as a provisional identifier. File groupings organize the records by subsystem and do not establish original translation unit boundaries.

The [symbol bindings](../config/havok_reflection.json) connect the declarations to 161 link ranges. The audit resolves all 1,684 pointer relocations on comparison copies, checks each exported label and compares 49,808 bytes of read-only data. Run `python tests/havok_reflection.py` after the build to exercise the pointer swap and export displacement checks.
