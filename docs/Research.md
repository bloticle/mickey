# Build research

- 383 pack directories yielded 71,607 entries with no executable filenames. Nested archives, ARC files and unnamed payloads still need inspection.
- The initial DTK split generated 1,739 DOL and 141 REL object files. Recovered ranges are now tracked in the [section report](../sections.md). Four warnings correspond to two distinct self-relocations targeting empty section 6 at +0x1C2C. The HA/LO records at file offsets 0x521980 and 0x521988 must survive linking. Check their instructions at section 1 offsets 0x74 and 0x78 before relying on generated objects.
- All 16 SDK tags identify 0x4302_145. The compiler used below produces matching code for the exception unit. Its historical use is unconfirmed.

## Mixed-source build

Use the Wii/1.3 directory from the [compiler package](https://files.decomp.dev/compilers_20251118.zip) under local/Wii/1.3. The archive SHA-256 is 69b0d4980a2eccea4ae6e70b486714b5190cb6c75e3bc7b8fb5878a8854d0d1c. Keep the tools local. The compiler reports 4.3 build 172.

Run `python rebuild.py --fresh` after extraction. It splits both targets, compiles recovered units, links the DOL and module, and checks the two output hashes. Use `python rebuild.py` for source-only edits. Run `python audit.py` to update section counts after a verified build and test rejection of altered copies.

### DOL

The runtime supplies exception registration and shutdown, memory filling and memset. Other recovered ranges include arena accessors, matrix operations and record accessors. The linker warns about legacy startup sources. Retail uses __ArenaLo equal to _db_stack_addr. The default linker script rounds this up by eight bytes. The verified link uses the retail relationship.

### REL

The module includes recovered global destructor handling, exception registration, dispatch loops and record accessors. Section slots 5 and 6 are absent from the serialized payload but affect later indices. The linker script separates extab and extabindex. The Wii linker supplies an exception index terminator. The two retail references to section 6 offset 0x1C2C imply another 0x1C20 bytes preceding that terminator. config/rel_layout.c reserves this space as an explicit temporary assumption. No exception records from that reservation count as recovered. Replace the reservation with real compiler exception metadata as units are reconstructed.

The host tests use g++ on PATH. They check behavior with local fixtures. The full link remains the byte comparison.

The original source spelling, class identities, argument types and translation unit boundaries remain provisional. Matching code generation does not uniquely identify them. EM2 is not used to establish any verified byte counts.

## Comparing REL objects

Run `python -m tools.rel_diff build/BrushOrigin.o 0xA8188 0xA83A8` after building. Supply a complete object text range in REL section offsets with an exclusive end. The comparison resolves local PowerPC REL24 calls and checks import sites, relocation types, targets and addends. Unknown symbols fail the comparison. Use `python tests/rel_diff.py` to test deliberate code, branch and import mutations. A passing object comparison still requires the complete link and retail verification.

## Middleware references

Gamebryo 2.6 and Havok 2012.2 are comparison sources. Neither version is established as the exact revision used by the game.

- Gamebryo's `NiTransform` has rotation, translation and scale in the order used by the [brush attachment queries](../Code/Game/SceneApp/BrushAttachment.h). The node reference count and virtual deletion path also agree with the `NiRefObject` pattern. The Wii offsets and interrupt calls come from the REL.
- Havok's `hkpCollidable` stores a signed displacement back to its owner. The [ledge contact test](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) reads a signed byte at +0x10, adds it to the contact body address and checks a type byte at +0x18. The meaning of type 2 is still provisional.

## Behavior name recovery

The [behavior index](BehaviorNames.md) is derived from the original REL. Each entry in `config/type_names.json` records the .text start, .rodata pool base, signed string displacement and .bss storage offset, in decimal. The shared [name implementation](../Code/Engine/RegisteredTypeName.cpp) covers two 68-byte copy functions, an 84-byte initializer and a 76-byte shutdown function. These 296 bytes per type exclude the literal itself and the underlying virtual table. The build still carries those as retail data.
