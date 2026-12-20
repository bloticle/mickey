# Contributing

Use the USA Wii revision 0 executables as the authority. Start with the [build instructions](README.md#setup) and [section inventory](sections.md).

1. Choose a function or contiguous group and record the module, section and offsets. Check existing splits for overlap.
2. Write readable C or C++. Keep names provisional until supported by retail references. Document the evidence for inferred types and source paths.
3. Compare instructions and relocations. Keep unmatched routines in [drafts](drafts) with the remaining differences documented.
4. Run `python rebuild.py --fresh` after editing splits or symbols. Run `python audit.py` only after a successful link. Include the regenerated README table, `docs/progress*.svg` banners and `sections.md` report with any relevant tests.

The optional sequel references can help identify names. Set `EM2_GCM` to the prototype disc path and `EM2_RPX` to the Wii U executable path, then run `python -m tools.references`. Check every layout, offset and behavior against the original game.

Keep disc images, extracted game data, proprietary tools, generated objects and personal paths out of submissions. Avoid binary patches, opcode arrays and assembly substitutions for compiler-generated code.

## Engine interfaces

Gameplay sources can include headers relative to [Code/Engine](Code/Engine). Use [ScriptArgs.h](Code/Engine/Scripting/ScriptArgs.h) for script callbacks, [EntityLookup.h](Code/Engine/Entities/EntityLookup.h) for entity resolution and [Name.h](Code/Engine/Name.h) for interned names. Extend the shared declaration when another caller confirms its signature.

The [engine bindings](config/engine_bindings.json) map shared symbols to Wii addresses. Each unit in [gameplay bindings](config/gameplay_bindings.json) imports the names it uses in its `$engine` field. Keep unit-specific symbols alongside that field. The build and script index use the same resolver.
