# Contributing

Use the USA Wii revision 0 executables as the authority. Start with the [build instructions](README.md#setup) and [section inventory](sections.md).

1. Choose a function or contiguous group and record the module, section and offsets. Check existing splits for overlap.
2. Write readable C or C++. Keep names provisional until supported by retail references. Document the evidence for inferred types and source paths.
3. Compare instructions and relocations. Keep unmatched routines in [drafts](drafts) with the remaining differences documented.
4. Run `python rebuild.py --fresh` after editing splits or symbols. Run `python audit.py` only after a successful link. Include the regenerated README table, `docs/progress*.svg` banners and `sections.md` report with any relevant tests.

The optional sequel references can help identify names. Set `EM2_GCM` to the prototype disc path and `EM2_RPX` to the Wii U executable path, then run `python -m tools.references`. Check every layout, offset and behavior against the original game.

Keep disc images, extracted game data, proprietary tools, generated objects and personal paths out of submissions. Avoid binary patches, opcode arrays and assembly substitutions for compiler-generated code.

## Automated trivial recovery

Run `python -m tools.integrate_trivial` to promote uncovered entries from the compiler-verified DOL and REL trivial catalogs into source ranges. The command excludes overlaps with existing source ranges, combines adjacent functions, and regenerates shared C++ implementations. Symbol identities and field types remain provisional.

After changing the catalogs, regenerate their implementations with `python tools/gen_all_trivial.py` and `python tools/gen_all_trivial_rel.py`, then rerun integration. Follow with `python rebuild.py --fresh` and `python audit.py`. Catalog comparisons alone do not establish linked recovery. Both complete outputs must pass retail hash verification before the progress reports are refreshed.

Run `python tests/trivial_integration.py` to check overlap handling, source ownership, repeatable generation, and build invalidation for both targets.

## Recovered range registry

Repeated functions are easiest to recover as one source that covers every instance. `python -m tools.clusters` groups unrecovered functions whose code differs only in relocated fields, and `python -m tools.asm fn_1_57B0` prints retail assembly for any symbol.

Register the ranges in a JSON file under [config/recovered](config/recovered). It records the source, compiler flags and symbol bindings for each range, as described in [tools/recovered.py](tools/recovered.py). [HandleDispatch.cpp](Code/Engine/Entities/HandleDispatch.cpp) with [handles.json](config/recovered/handles.json) is a small example.

1. `python -m tools.recovered check config/recovered/handles.json` compiles each range and compares code and relocations with retail.
2. `python -m tools.asm --diff HandleDispatch_57B0` shows the remaining instruction differences for one range.
3. `python -m tools.recovered integrate` adds passing ranges to the split files. Follow with `python rebuild.py`.

## Engine interfaces

Gameplay sources can include headers relative to [Code/Engine](Code/Engine). Use [ScriptArgs.h](Code/Engine/Scripting/ScriptArgs.h) for script callbacks, [EntityLookup.h](Code/Engine/Entities/EntityLookup.h) for entity resolution and [Name.h](Code/Engine/Name.h) for interned names. Extend the shared declaration when another caller confirms its signature.

The [engine bindings](config/engine_bindings.json) map shared symbols to Wii addresses. Each unit in [gameplay bindings](config/gameplay_bindings.json) imports the names it uses in its `$engine` field. Keep unit-specific symbols alongside that field. The build and script index use the same resolver.
