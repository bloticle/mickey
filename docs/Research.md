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
