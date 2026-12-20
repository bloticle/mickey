# MouseTrap symbol index

Generate the local database with `python -m tools.engine_index` after extracting the verified USA revision 0 inputs. Regenerate it after changes to splits, symbols or bindings. Use `python -m tools.engine_index --references` with `EM2_GCM` and `EM2_RPX` set to include evidence from the two sequel builds. The database stays in `build/engine.sqlite`.

## Follow a system

These PowerShell commands query the last generated database.

```powershell
python -m tools.engine_index --query "SELECT * FROM conflicts"
python -m tools.engine_index --query "SELECT * FROM missing ORDER BY files DESC, callers DESC LIMIT 20"
python -m tools.engine_index --query "SELECT * FROM dependencies WHERE source LIKE '%HealthComponent.cpp'"
python -m tools.engine_index --query "SELECT printf('%X',offset), label, source FROM dispatch JOIN symbol ON target=address AND kind='function' WHERE component='HealthComponent' ORDER BY offset"
python -m tools.engine_index --query "SELECT method,signature FROM wiiu_method WHERE owner='HealthComponent'"
```

| Table or view | Evidence and limits |
| --- | --- |
| symbol | Configured DOL and REL labels with section, size and source owner where a split covers the symbol. Ownership alone does not prove a byte match. |
| binding, conflicts | Engine and gameplay JSON aliases. Different names for a single linker symbol merit review. A shared literal pool can legitimately have several views. |
| call, dependencies | Direct PowerPC branch-and-link instructions and unconditional branches to other known function starts. The latter include potential tail calls. Indirect calls and unresolved destinations are omitted. DOL addresses are virtual and REL code addresses are section offsets. |
| missing | Calls from source-owned symbols to unowned functions, grouped by target. Caller counts include repeated template instantiations. |
| relocation | REL .text and .data relocations, including the byte offset of the relocated field. DOL targets use virtual addresses. |
| component, dispatch | [Component evidence](ComponentLookup.md) and function pointers from the associated tables through offset 0x30C. These are observed byte offsets from the primary table address. Secondary headers occupy space within this range. |
| prototype_file, wiiu_method | Local prototype filename occurrences and a subset of directly encoded Wii U member symbols. The filenames seen so far are basenames. Directory placement, inheritance, slot order and identical implementations require independent EM1 evidence. |

## Health and property lookup

In the USA REL the constructor at 0x322140 writes the table at .data+0x1DD90 to the object and stores a secondary dispatch pointer at object offset 8. The paired name and type getters identify HealthComponent. The table has the following entries.

| Offset | REL .text | Observed behavior |
| --- | --- | --- |
| 0x1EC | 0x3239CC | Retains and returns the registered name |
| 0x274 | 0x45248 | Reads a Boolean property by name and index |
| 0x304 | 0x333E08 | Reads the fast lookup ID from .bss+0x282E0 |
| 0x308 | 0x322124 | Returns 11 descriptors |
| 0x30C | 0x32212C | Indexes the pointer array at .bss+0x28264 |

[Health](../Code/Engine/Components/HealthComponent.cpp) reads the name from descriptor 4. [ComponentProperties](../Code/Engine/Components/ComponentProperties.cpp) compares interned name pointers, checks for an instance value and then consults [inherited defaults](../Code/Engine/Components/PropertyDefaults.cpp). A missing scalar may fall back to the descriptor default at index zero. An empty array has no such element.

The index checks the table base reference, header gaps, function relocations and shared Boolean reader for every paired component. [Dispatch.h](../Code/Engine/Components/Dispatch.h) preserves unresolved slot positions for CodeWarrior. Those placeholders have no recovered signatures and the intermediate C++ bases only describe layout.

## Memory operators

The [Wii allocation routines](../Code/Engine/NiSystem/NiMemObject.cpp) cover DOL 0x804FFB1C through 0x804FFD90 exclusive. Their names describe the observed scalar and array operations. The scalar path writes flag 0x400 to the tag supplied by the caller. Both paths convert zero bytes to one, then select the fallback allocator or dispatch through the memory manager. The deallocation paths test the allocation origin before dispatching. The memory manager implementation and the remaining tag bits still need recovery.
