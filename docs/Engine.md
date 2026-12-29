# MouseTrap symbol index

Generate the local database with `python -m tools.engine_index` after extracting the verified USA revision 0 inputs. Regenerate it after changes to splits, symbols or bindings. Use `python -m tools.engine_index --references` with `EM2_GCM` and `EM2_RPX` set to include evidence from the two sequel builds. The database stays in `build/engine.sqlite`.

## Follow a system

These PowerShell commands query the last generated database.

```powershell
python -m tools.engine_index --component HealthComponent
python -m tools.engine_index --query "SELECT * FROM conflicts"
python -m tools.engine_index --query "SELECT * FROM missing ORDER BY files DESC, callers DESC LIMIT 20"
python -m tools.engine_index --query "SELECT * FROM dependencies WHERE source LIKE '%HealthComponent.cpp'"
python -m tools.engine_index --query "SELECT printf('%X',offset), label, source FROM dispatch JOIN symbol ON target=address AND kind='function' WHERE component='HealthComponent' ORDER BY offset"
python -m tools.engine_index --query "SELECT method,signature FROM wiiu_method WHERE owner='HealthComponent'"
```

| Table or view | Evidence and limits |
| --- | --- |
| symbol | Configured DOL and REL labels with section, size and source owner where a split covers the symbol. Ownership alone does not prove a byte match. |
| script_registration, script_check | Join on callback to find a Lua name's argument checks. A nonzero `minimum` makes `arguments` a lower bound. A populated `alternate` gives a second accepted count. These paired checks use immediate constants and have no writable `storage` address. |
| binding, conflicts | Engine and gameplay JSON aliases. Different names for a single linker symbol merit review. A shared literal pool can legitimately have several views. |
| call, dependencies | Direct PowerPC branch-and-link instructions and unconditional branches to other known function starts. The latter include potential tail calls. Indirect calls and unresolved destinations are omitted. DOL addresses are virtual and REL code addresses are section offsets. |
| missing | Calls from source-owned symbols to unowned functions, grouped by target. Caller counts include repeated template instantiations. |
| relocation | REL .text and .data relocations, including the byte offset of the relocated field. DOL targets use virtual addresses. |
| component, dispatch | [Component evidence](ComponentLookup.md) and function pointers from the associated tables through offset 0x310. These are observed byte offsets from the primary table address. Secondary headers occupy space within this range. |
| metadata, component_methods | The three metadata methods for each dispatch table, with source paths. Storage offsets are relative to .bss. A count with a base method is the increment added to the base count. |
| property_method, reader, writer, property_override | Base methods for property queries, typed reads and typed writes. The component_methods view only attaches these names when the target also matches the indexed slot. |
| interface_forward | Paired secondary and primary method slots with the adjusting entry and the implementation it branches to. |
| component_field | Property offsets independently observed in the registration and context creation paths. |
| property_constructor | Concrete value constructors, their intermediate initializers and any explicit default assignment. |
| property_storage | Constructors, destructors and observed base constructor calls for unregistered value tables. |
| value_descriptor, value_method, descriptor_method | Property registrations and dispatch targets for each value and descriptor. Method offsets are relative to their respective tables. |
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

[Health](../Code/Engine/Components/HealthComponent.cpp) reads the name from descriptor 4. [ComponentProperties](../Code/Engine/Components/ComponentProperties.cpp) compares interned name pointers, checks for an instance value and then consults [inherited defaults](../Code/Engine/Components/JPSComponentTemplate.cpp). A missing scalar may fall back to the descriptor default at index zero. An empty array has no such element.

The index checks the table base reference, header gaps, function relocations and shared Boolean reader for every paired component. [Dispatch.h](../Code/Engine/Components/Dispatch.h) preserves unresolved slot positions for CodeWarrior. Those placeholders have no recovered signatures and the intermediate C++ bases only describe layout.

## Property interface coverage

Across the 89 indexed component tables, 17 query methods, 15 typed readers and 15 typed writers account for 4,183 dispatch entries and 58 distinct function targets. This count includes reuse across tables. It excludes the separate raw data slots at 0x2AC and 0x2EC. Source ownership can be checked with the query below. Use the linked binary comparison to verify the resulting bytes.

```sql
SELECT count(*) AS slots, count(source) AS owned, count(method) AS named,
       count(DISTINCT target) AS unique_targets
FROM component_methods
WHERE offset BETWEEN 0x22C AND 0x2A8 OR offset BETWEEN 0x2B0 AND 0x2E8
```

## Property descriptions and collections

The [property interface](../Code/Engine/Components/ComponentProperties.h) has 17 observed slots from 0x22C to 0x26C. The Gamebryo NiEntityPropertyInterface declarations suggest the operation names. The offsets and behaviors below come from the Wii dispatch tables and code. These names remain provisional where only a constant return or an unused parameter is visible.

- The display name, semantic type and description come from the descriptor. The primitive type comes from its virtual method at 0x1C. The category comes from the component's name at 0x24 after a successful descriptor lookup. The external asset query reads one byte at 0x14 of the descriptor.
- The base uniqueness, serialization and inheritance methods return success without writing the output byte. Callers cannot infer a true output flag from the return code.
- [GetElementCount](../Code/Engine/Components/PropertyValue.cpp) reports one for a scalar. For an array it checks the instance, then the inherited template, then returns zero elements. A missing descriptor fails the query.
- SetElementCount reports success for an existing scalar but writes zero to its result byte. For an array it obtains a writable instance, resizes it and writes one. It uses the same instance creation code as a typed write.

The index records 1,513 property query slots across 89 tables. There are 18 deviations from the shared methods. AnimationComponentGB accounts for two of them. The remaining entries use [five read-only implementations and two serialization implementations](../Code/Engine/Components/PropertyAccess.cpp), some shared across components.

The camera checks eight writable names first. It accepts a ninth as read-only and treats other recognized properties as read-only. The light component marks three scene descriptors read-only before falling back to the scene graph rules. The effects component uses its own access table for indices below 21. Names for individual camera fields still need identification.

The index verifies all 11 distinct overrides across the property queries and typed readers. For example, the camera and animation serialization overrides both delegate to the scene graph function at 0x3516F8, which delegates to the common function at 0x144910. BaseSerializable in the animation bindings means the former. In the scene graph bindings it means the latter.

```sql
SELECT p.method, d.component, printf('0x%X', d.target) AS implementation, s.source
FROM dispatch d JOIN property_method p USING (offset)
JOIN symbol s ON s.address=d.target AND s.kind='function'
WHERE p.address <> d.target ORDER BY p.offset, d.target
```

## Typed property readers

The [reader implementation](../Code/Engine/Components/ComponentProperties.cpp) covers all 15 typed slots from 0x270 through 0x2A8. Each specialization uses the [bindings](../config/property_readers.json) for its inherited default, array storage and scalar access. Arrays use a 16-bit element index after a full-width bounds check. The inherited handlers cover all 15 reader types in a single range starting at REL .text+0x1EA8D8. The matrix handler at .text+0x1EB008 treats the nine stored floats as three columns. It scales the first by -1.0 (REL .rodata+0x10BD0) and copies the other two unchanged. The empty default constructor mirrors the Gamebryo NiMatrix3 pattern. Retail copies that temporary before overwriting every element. The object handler writes zero on a successful lookup even if the lookup returns a value.

Both name paths use [CopyInternedName](../Code/Engine/Name.h). The name variant retains the incoming pointer before releasing the previous name. Its scalar helper follows the separate name retain routine in the REL.

The index joins each method by both offset and target. In the 89 indexed tables, 1,333 of the 1,335 entries in this interval use the shared readers. The unsigned and name slots of [AnimationComponentGB](../Code/Engine/Components/AnimationComponentGB.cpp) use component-specific code at 0x2F4E4C and 0x2F4DA0. The two arrays expose sequence IDs and names. They share an element count and both skip serialization. The four overrides at slots 0x258, 0x264, 0x27C and 0x288 delegate other properties to their base implementations. The aggregate type labels remain provisional. The instructions establish their element widths and copy behavior.

All 89 tables point to the entity wrapper at .text+0x144B94. Its name lookup, descriptor lookup, array read and scalar read occupy .text+0x144C70 through .text+0x144EEC exclusive. The array accessor is at .text+0x14CE68. The wrapper converts the result to the entity interface at offset 8. If the world no longer has a handle for that interface, it clears the output and writes a null entity back to the component. A failed lookup returns zero without changing the output.

Find overrides with this query.

```sql
SELECT d.component, r.method, printf('%X', d.target) AS override_address
FROM dispatch d JOIN reader r ON d.offset = r.offset
WHERE d.target <> r.address
```

## Writing component properties

[ComponentProperties](../Code/Engine/Components/ComponentProperties.cpp) implements the 15 writer slots at 0x2B0 through 0x2E8. All 89 indexed tables agree on these targets. The [Wii bindings](../config/property_writers.json) select each entry point, typed body and pair of virtual calls. Scalar numbers travel by value. Names and larger aggregates arrive by address. The entity writer converts the interface pointer back to the object at offset -8, preserving null.

[GetWritableValue](../Code/Engine/Components/PropertyValue.cpp) looks up the descriptor by interned name. It returns an existing instance value if present. Otherwise it tries to copy the inherited property into a newly created value. If there is no inherited property, the descriptor creates an empty instance value. Each new value is appended once. [TransferEntry](../Code/Engine/Components/JPSComponentTemplate.cpp) copies the first item into a scalar. For an array it sets the length first, then initializes the elements through slot 0x3C. Empty entries cause no initialization calls. A missing descriptor fails the write.

Arrays grow to index + 1 when necessary. Scalar writes accept only index zero. The index check happens after the writable value lookup, so even a failed scalar write can create an instance value.

The engine index checks the direct calls or tail branches from each writer to its typed body and the three direct calls from the body. The final array and scalar writes use virtual dispatch at 0x40 and 0x4C respectively.

```sql
SELECT method, printf('0x%X', offset) AS slot, printf('0x%X', target) AS entry,
       count(*) AS tables_using_entry
FROM component_methods WHERE method LIKE 'Write%'
GROUP BY method, offset, target ORDER BY offset
```

## Concrete value classes

[PropertyBindings](../Code/Engine/Components/PropertyBindings.cpp) covers 910 descriptor getters. Each loads a distinct pointer from REL .bss. [ScalarProperty](../Code/Engine/Components/ScalarProperty.cpp) covers 12 families, including interned names, entity references, points, colors and matrices. The aggregate type names are provisional. The scalar clone uses the descriptor factory, then copies the stored value. Access to a live component goes through callback pointers at offsets 0x18 and 0x1C on the descriptor.

The [registration trace](../tools/property_bindings.py) checks the value table's slot 0x44 and its forwarding method at 0x34. It follows references to the value table back to the factory, checks the descriptor table around slot 0x0C and looks for a name sent to the Wii string interner. 875 property names were resolved. 877 rows have a component name inferred from the registration function. Unknown or ambiguous identifiers retain an address suffix. These names and the contiguous link ranges do not establish original file boundaries.

Run `python -m tools.property_bindings` to check the source and symbol aliases against the local retail evidence. Use `--write` to regenerate the two files after reviewing identification changes. The normal compilation uses the checked-in source and aliases. Rebuild the index to query the registration chain.

```sql
SELECT component, property_name, specialization, printf('%X', getter) AS getter_text,
       printf('%X', storage) AS pointer_bss, printf('%X', factory) AS factory_text
FROM value_descriptor WHERE component = 'HealthComponent' ORDER BY storage
```

The index identifies all 910 bindings by the primitive-name method in dispatch slot 0x18. It verifies the other recovered method addresses against the same retail table. For example, HealthComponent uses IntScalar for Health, FloatScalar for InvulnerableDuration and BoolScalar for InfiniteHealth. A specialization describes shared behavior. It does not establish the original C++ type name.

[ArrayProperty](../Code/Engine/Components/ArrayProperty.cpp) covers eight array families. Each array stores a data pointer, a 16-bit count and a 16-bit capacity. Growing an array fills the new slots with its type-specific default. Interned names require reference management. The inner name resize function at REL .text+0x13BAA0 still comes from the retail object. Its wrapper and element construction match independently.

All eight array families clone through slot 0x30. The descriptor creates a new value and the clone copies the live entries. Ordinary arrays compact their storage to the source count. Name arrays call a separate sizing routine and copy interned references through a helper. The ordinary growth path can reserve extra capacity, so copying the allocated block would be incorrect.

The index checks the clone and element callbacks on 128 array properties. The Hardware Light Affected Entities property on JPSLightComponent has its own element writer at REL .text+0x3A6FD0. Its two address relocations load the same descriptor storage as the getter at 0x3A6FF0. The writer calls the callback at descriptor offset 0x20 directly. [JPSLightComponent.cpp](../Code/Engine/Components/JPSLightComponent.cpp) implements this override. The name initializer looks up the destination slot and calls the name assignment helper at REL .text+0x13B8FC. That helper still uses retail code. Five point arrays share the unrecovered element initializer at REL .text+0x33CDE8.

The value tables contain 16,380 method pointers to 2,141 distinct functions. The index checks both read and write targets across all 12 scalar and eight array families. To inspect the value methods in the query below, replace `JOIN descriptor_method m USING (descriptor_table)` with `JOIN value_method m USING (value_table)`. A recovered entry point can still call unrecovered helpers.

## Property descriptor methods

Each of the 910 descriptor tables has eight method pointers. Together they reference 2,159 distinct functions. Rebuilding the engine index verifies that each pointer targets a function with a source owner. The [dispatch tables](../Code/Engine/Components/PropertyTables.cpp) pair each descriptor with an 18-method value table. Both start with two zero words whose meanings are provisional. The generic method pointers store addresses only. Calls use typed interfaces. The index checks source ownership and size for both tables in each pair. The 910 registrations describe the currently traced set, so these counts do not establish coverage of every possible game property.

Use the following query to see the implementation behind a property. The getter and the descriptor methods belong to different dispatch tables.

```sql
SELECT v.component, v.property_name, v.specialization, m.method,
       printf('%X', m.address) AS rel_text, s.source
FROM value_descriptor v
JOIN descriptor_method m USING (descriptor_table)
JOIN symbol s ON s.address = m.address AND s.kind = 'function'
WHERE v.component = 'PlayerPickupComponent' AND v.property_name = 'ShouldBob'
ORDER BY m.offset
```

### Component dispatch

[ComponentDispatch.cpp](../Code/Engine/Components/ComponentDispatch.cpp) describes the base table and 89 concrete tables. Each record starts with the primary header, destructor and deletion callback. The secondary table begins at byte 0x10. The component's primary methods resume at 0x1A0. [Component bindings](../config/component_dispatch.json) record the shared defaults, overrides, additional slots and any extra interfaces. Two JPSSceneGraphComponent tables use address suffixes to distinguish them. Names beginning with Hook indicate unresolved roles.

The [index](../tools/engine_index.py) checks 68 pairs of methods per table. Each secondary entry adjusts the component pointer by eight bytes and branches to the function in the corresponding primary slot. The class name and name getters receive their result storage in r3, so they adjust r4. Other tracked methods adjust r3. The 6,120 pairs reference 487 distinct [forwarding functions](../Code/Engine/Components/InterfaceForwarding.cpp). Offsets in the following query are relative to the start of the respective interface.

```sql
SELECT component, method, printf('%X', interface_slot) AS secondary_offset,
       printf('%X', primary_slot) AS primary_offset, printf('%X', entry) AS forwarder,
       printf('%X', implementation) AS target
FROM interface_forward WHERE component = 'PlayerPickupComponent'
ORDER BY interface_slot
```

The primary slots at 0x1F8, 0x1FC and 0x204 are provisionally named Initialize, Update and BuildVisibleSet. PaintThinnerCounterComponent’s frame update and the shared base methods establish the latter two slots. The earlier slot leads to setup code, including the health component’s damage settings. Of its 72 distinct implementations, 64 call the base routine at REL .text+0x1440B0 directly. Wii U symbols suggest the same Initialize signature for 62 component names also found in this Wii inventory. The Wii parameter types remain provisional.

The forwarding functions recover the eight-byte adjustment and branch. Their targets can still depend on retail code. To find those targets, join `interface_forward.implementation` to `symbol.address` with `kind='function'` and filter for a null source.

### Component creation

[ComponentInitialization.cpp](../Code/Engine/Components/ComponentInitialization.cpp) covers the registration and context creation paths for seven components. Both paths allocate the same size and initialize properties in the same order. The registration callback returns the object’s secondary interface at offset 8 on success. The other path forwards the second argument to the base constructor and returns the full object. Both return null if allocation fails. The purpose of the forwarded argument remains unknown.

| Component | Size | Registration callback | Context callback |
| --- | ---: | ---: | ---: |
| AudioController | 0x58 | 0x203620 | 0x2FDFC8 |
| LOD | 0x60 | 0x2040F0 | 0x357ADC |
| Targetable | 0x48 | 0x2042C8 | 0x3C7934 |
| PlayerPickup | 0x74 | 0x20455C | 0x389F20 |
| Health | 0x84 | 0x204B78 | 0x322140 |
| Rotator | 0x58 | 0x204E08 | 0x3B2630 |
| SplineFollower | 0xD0 | 0x2054E0 | 0x3BB320 |

The callback addresses are REL .text offsets. Field names outside the registered properties remain provisional. PlayerPickup constructs its attraction flag, radius, speed and bobbing flag before clearing the timers and target handle. SplineFollower sets up its initial speed, hold time, orientation, rotation limit, look-at entity and easing flag.

The [shared base initializer](../Code/Engine/Components/ComponentHeader.cpp) temporarily installs the reference-counted object table, clears the object reference count and increments the global object count with interrupts disabled. It then initializes the secondary interface, installs the component dispatch pointers, clears the property array and owner, sets bits 3 through 7 of the flags byte to 0x20 and retains the category name. Both paths leave the low three flag bits intact. Neither reads the additional context argument.

The [context factories](../Code/Engine/Components/ComponentFactories.cpp) at slot 0x310 allocate the full object and pass their second argument to a separate constructor. The index verifies 35 of these calls against the retail slot and constructor target. The purpose of that argument remains provisional.

For 20 of those components, the [default and context constructors](../Code/Engine/Components/ComponentConstruction.cpp) install the same tables and initialize the same fields. Neither constructor reads the context in these pairs. The shared code initializes the property array, clears the owner and defaults, and retains the component type. The constructor bodies are compiled separately at both retail locations. LogicTimer starts with zero remaining time and its alternate flag set. Explode starts with zero delay and no pending explosion.

The index checks the dispatch table against the component name slot and follows calls into property constructors. It records a field only when both creation paths agree on its offset and its value table. The offset points to the property wrapper, including its dispatch pointer.

```sql
SELECT f.component, printf('%X', f.offset) AS field_offset,
       v.property_name, v.specialization, c.explicit_default
FROM component_field f JOIN value_descriptor v USING (value_table)
JOIN property_constructor c USING (value_table)
WHERE f.component = 'PlayerPickupComponent' ORDER BY f.offset
```

[ReferenceCount.cpp](../Code/Engine/ReferenceCount.cpp) implements 24 matching reference initializers. Each stores the incoming pointer and retains a non-null target by incrementing the word at offset 4 under interrupt protection. These routines assume fresh storage. They do not release an old pointer. The pointed-to classes remain uncertain.

### Value construction and cleanup

[PropertyStorage.cpp](../Code/Engine/Components/PropertyStorage.cpp) initializes twelve scalar types and releases name and array storage. A name retains its initial reference before releasing the temporary. Ordinary arrays clear the live count, free the buffer if present and reset capacity. Name arrays delegate element cleanup to a separate helper.

The 30 storage tables contain a zero at slot 0x44. They cover 20 value families before a concrete property supplies a registered descriptor. Ten scalar families have a second table installed after a direct call to the first constructor. For example, the float constructor at REL .text+0x125364 calls 0x13AF78, replacing the table at .data+0xD6D0 with 0xD450. The Base and Derived labels describe the observed construction order. Original class names remain unknown.

```sql
SELECT specialization, printf('%X', constructor) AS constructor_text,
       printf('%X', base_constructor) AS base_text
FROM property_storage WHERE base_constructor IS NOT NULL
ORDER BY constructor
```

[PropertyConstruction.cpp](../Code/Engine/Components/PropertyConstruction.cpp) also covers 78 concrete constructors. Thirteen load a float from a different address than their descriptor factory. The index compares the four bytes at both locations and at the default reader's constant. Five constructors set a boolean explicitly. The index compares their immediate values with the descriptor readers. A null `explicit_default` means the constructor leaves the initializer's value in place.

For example, BasicMotionControllerComponent sets GroundControlAccel to 5, GroundControlAccelStop to 15, Character Gravity Up to -30 and Max Move Speed to 6. These are construction defaults. Individual instances can override them.

```sql
SELECT v.component, v.property_name, c.explicit_default,
       printf('%X', c.constructor) AS constructor_text
FROM property_constructor c JOIN value_descriptor v USING (value_table)
WHERE c.explicit_default IS NOT NULL
ORDER BY v.component, v.property_name
```

[PropertyDefaults.cpp](../Code/Engine/Components/PropertyDefaults.cpp) pairs factory initialization with the default reported to callers. [DescriptorMethods.cpp](../Code/Engine/Components/DescriptorMethods.cpp) handles property access and copying, including the owner adjustment used for secondary interfaces. [DeathRewardPalettes.cpp](../Code/Engine/Components/DeathRewardPalettes.cpp) preserves separate writable names for the factory and default accessor. The two copies of each name have distinct addresses. The neighboring component name shares the aligned section.

[PropertyMetadata](../Code/Engine/Components/PropertyMetadata.h) implements the five shared descriptor queries. The semantic type, name, display label and description occupy slots 0x1C through 0x28. The external asset flag follows at 0x2C. Slot 0x34 forwards to the concrete descriptor getter at 0x44.

## Component initialization and lifetime

[ApplyDefaults](../Code/Engine/Components/PropertyValue.cpp) walks each descriptor. For an accessor it looks up the inherited entry and assigns into the value supplied by the descriptor. Entity pointers take a separate assignment path that receives the owner interface at offset 8. Entity properties without accessors get their own inserted instance when a template entry exists. InitializeProperties then trims excess array capacity, freeing storage for an empty array.

The [component reference operations](../Code/Engine/Components/ComponentProperties.cpp) disable interrupts around the reference count change. When a release reaches zero, the code restores the interrupt state before dispatching deletion through slot 0x0C.

## Entity templates and inherited properties

[JPSEntityTemplate](../Code/Engine/Components/JPSEntityTemplate.cpp) owns an array of component templates. On the last release it releases its parent, destroys the component templates in reverse order and frees their storage. The Wii deletion calls use sizes 0x28 for the entity template and 0x1C for the [component template](../Code/Engine/Components/JPSComponentTemplate.h).

The component template walks properties of type 15 to fix up entity pointers. A zero ID clears the cached pointer. A nonzero ID that fails to resolve stops the current property's loop, leaving later elements alone. A read through DefaultEntity performs a fresh lookup. The four-byte ID and pointer fields are separate in the Wii data.

The early debug build contains JPSEntityTemplate.cpp and JPSTemplateManager.cpp. The Wii U names provide additional evidence for the property, component and entity template types. In particular, the GetPropertyData overloads include both NiObject and JPSGeneralEntity pointer outputs. The paths here are reconstructed. The names of the two ID fields and the exact original class boundaries remain provisional.

The index keeps MouseTrap-qualified Wii U methods separate from unqualified owners. Use this query after building it with --references.

```sql
SELECT owner, method, count(*) AS signatures
FROM wiiu_method
WHERE owner IN ('MouseTrap::JPSPropertyTemplate', 'MouseTrap::JPSComponentTemplate',
                'MouseTrap::JPSEntityTemplate', 'MouseTrap::JPSTemplateManager')
GROUP BY owner, method ORDER BY owner, method
```

## Component metadata

The [shared implementation](../Code/Engine/Components/ComponentMetadata.cpp) handles three observed slots across 89 tables. The [bindings](../config/component_metadata.json) associate each implementation with the type byte, descriptor array or count from EM1. Build splits group adjacent count and lookup functions when possible. Two components can reuse the same functions. These splits do not establish original object boundaries.

| Offset | Provisional method | Distinct retail functions |
| --- | --- | ---: |
| 0x304 | GetFastLookupID | 88 |
| 0x308 | GetPropertyDescCount | 84 |
| 0x30C | GetPropertyDescription | 84 |

The Wii U method spellings agree with the behavior of these EM1 functions. The Wii U index contains a direct name match for 75 of the 88 component types on the first method and 71 on each of the other two. Names without an exact counterpart remain provisional. The index checks each method against the dispatch table of its named component and verifies the corresponding .bss references. A table can delegate some indices to another table. These are examples from retail.

- OutlinableHealthComponent delegates the first 11 descriptions to HealthComponent and supplies its twelfth locally.
- MickeyPlayerControllerComponent delegates index zero to the reader used by BasicPlayerControllerComponent. The next three descriptions come from its own table at .bss+0xA14.
- MickeyPlayerMotionControllerComponent reports 96 descriptions. It handles the first 49 locally at .bss+0xA90 and subtracts 49 before delegating to the 47-entry BasicMotionControllerComponent reader.
- JPSLightComponent calls the base count at runtime before selecting one of its own 13 additional entries.

This query traces delegation through actual shared method addresses. Multiple components can use the same reader, so a match alone cannot establish inheritance.

```sql
SELECT DISTINCT child.component, reader.component, child.method
FROM component_methods child
JOIN component_methods reader ON child.base_method = reader.target
ORDER BY child.component, reader.component
```

The compiler emits a final return instruction after the motion controller's tail branch. That instruction at .text+0x956C8 has its own split-tool label. No direct callers or REL .text or .data relocations target it. The matched C++ output covers it with the preceding function.

## Component updates

The [frame updates](../Code/Engine/Components/ComponentUpdate.cpp) are grouped by their observed slot at 0x1FC. The engine index checks each binding against the component's secondary forwarder and primary target. The scene graph and light tables share the implementation at .text+0x35127C. Field names describing flags and timers are provisional.

The weapon at .text+0x3D9FD4 subtracts frame time only while its countdown is positive. It can overshoot zero. The explosion at .text+0x31A818 checks its delay before subtracting frame time. The logic timer at .text+0x360B88 checks after subtraction, fires and selects the next interval in the same update. The template spawner at .text+0x3CB2C0 checks its stop condition again after each individual spawn.

CodeWarrior emits a return after the physics phantom tail branch. No direct call or text or data relocation independently targets .text+0x377A58. The next dispatch target begins at .text+0x377A5C.

The camera initializer at .text+0x346420 interns nine strings from .rodata+0x21628 into slots starting at .bss+0x2C288. The [property checks](../Code/Engine/Components/PropertyAccess.cpp) compare the interned pointers. The read-only and serialization checks both use the Scene Root Pointer name at .bss+0x2C2F8.

## Logic components

The [logic components](../Code/Engine/Components/LogicComponents.cpp) send events with a handle to the owning entity. These names describe observed behavior. The meanings of the alternating timer outputs at the receiver remain provisional.

| Component | Output IDs and conditions |
|---|---|
| Branch | 76 if BranchValue is true, 77 otherwise |
| Branch listener | 81 if all resolved branches are true, 82 if all are false. Mixed values and empty sets produce no event. |
| Compare | 74 for equality. The lower path sends 72 then 75. The remaining path sends 73 then 75. |
| Relay | 78 |
| Counter | 79 at the minimum, 80 at the maximum |
| Case | 83 plus the selected case number. Random selection uses the remainder after division by the case count. |
| Timer | 100 followed by 101 or 102. The first firing selects 102. The alternate flag flips after dispatch. |

The [33 logic script callbacks](../Code/Engine/Scripting/LogicScripts.cpp) take an entity handle as the first argument. Two-argument calls pop the value before the handle. An unresolved handle skips the operation. The callbacks share the [argument checker](../Code/Engine/Scripting/ScriptArgs.h) and use the diagnostic string from the player string pool at .rodata+0x21628.

CounterAdd and CounterMultiply test the maximum first. CounterSubtract, CounterDivide and CounterSetValue test the minimum first. Equality triggers the corresponding event, so these paths differ when the bounds coincide. CounterDivide exits on zero input. CounterSetValueNoFire clamps the result without sending either event.

TimerEnable and TimerDisable write the disabled property directly. TimerForceFire sends the events without selecting another interval. TimerReset selects a new interval without firing. RelayTrigger reads the disabled property before emitting the relay event.

The [timer properties](../Code/Engine/Components/LogicTimer.h) are ordered by the descriptor array at .bss+0x2CAA8. Initialization and expiration both select an interval. Random mode interpolates between the minimum and maximum with a divisor of 32767 and a fused multiply-add.

CodeWarrior generates an eight-byte signed conversion constant for the integer-to-float cast. Other units reference the same constant at .rodata+0x21360. The [link helper](../tools/literal_exports.py) exports the compiler's local object by name in a separate link input. The original object supplies the text, relocations and constant for independent comparison. The link helper reads no retail data.

The [weapon refire timer](../Code/Engine/Components/WeaponComponent.cpp) at `.text+0x3DAFE8` emits another copy at `.rodata+0x24988`. The address loads at `.text+0x3C1140`, `0x3CBB40` and `0x3DB074` all reference this copy. Its eight bytes end before the three adjacent angle constants at `.rodata+0x24990`. The timer uses `__fmadds` to preserve the operand order of the retail fused multiply-add.

## Property descriptor accessors

[DescriptorAccessors.cpp](../Code/Engine/Components/DescriptorAccessors.cpp) covers 43 constructors and 20 groups of storage methods. A descriptor starts with a dispatch pointer, four interned names and an external asset flag. It stores the write and read functions at 0x18 and 0x1C. Collection descriptors also store an indexed writer at 0x20. The constructors differ in when they assign the dispatch pointer.

[Descriptor bindings](../config/descriptor_methods.json) identify each constructor by the offset of its dispatch table in the Wii REL data section. Storage groups use the read method offset in the text section. These offsets identify distinct implementations while the original template and property names remain uncertain.

## Scene scripts and managers

The [Lua script reference](ScriptAPI.md) lists 602 names from direct registration calls to 595 distinct callbacks. Seven names share implementations with other bindings. Error messages sometimes use a different name. For example, the callback registered as `SaveGameToMemory` reports `SceneApp::IScriptSaveCheckpoint`.

[Scene registration](../Code/Game/SceneApp/SceneScripts.cpp) passes quoted Lua names to the registry. The [pooling step](../tools/string_pools.py) resolves each literal within its configured pool and writes offsets only to generated files under `build/pooled`. This preserves the shared address and relocation target for each name. Interned names are runtime objects and comparisons use their identity.

All 24 callbacks registered directly by the scene application have source. The NIF callbacks resolve an entity handle and write its `Loaded` property through the [entity interface](../Code/Engine/Entities/EntityProperties.h). The Lua setter supplies a boolean. The load and unload wrappers supply true and false respectively. Each formats a diagnostic with the entity name.

`SaveGameToMemory` accepts a checkpoint name and pops up to four optional values in reverse order. With entity lookup enabled, a missing target ends the callback before the save call. The fifth argument is read but never passed to the save routine. The [shared argument checks](../Code/Engine/Scripting/ScriptArgs.h) preserve the separate minimum and exact count diagnostics.

The index identifies 520 exact and 30 minimum argument checks against writable counts. [ScriptArguments.cpp](../Code/Engine/Scripting/ScriptArguments.cpp) defines 500 counts in 43 aligned ranges. The remaining 50 need adjacent data recovered before their ranges can be linked independently. Field and registration group names are provisional.

[Player score](../Code/Game/SceneApp/PlayerScore.cpp) covers combat intensity bias, playthrough selection, playstyle queries and level tracking. Hero points enter the score adjustment unchanged. Scrapper points negate the amount. Both paths test the same playstyle enable byte at offset 0x58 before changing the score at offset 0xB0. The start and end tracking events use IDs 0x800A and 0x800B.

[Collectibles](../Code/Game/SceneApp/Collectibles.cpp) covers the callbacks for granting and checking collectibles, incrementing their counts, granting all collectibles, checking unlocked extras and unlocking all extras. The collection manager implementations remain separate recovery targets.

[Objectives](../Code/Game/SceneApp/Objectives.cpp) maintains an array of pointers to 12-byte entries. Creating a second objective with the same name resets its count and updates its target. Incrementing an unknown objective does nothing. Completion requires an existing entry and an exact count. Removing an entry fills the gap with the last pointer. The single-objective clear path requests a refresh even when lookup fails.

The [countdown timer](../Code/Game/SceneApp/CountdownTimer.cpp) opens the Timer menu and reports Ticking only for positive remaining time. Pausing does not change the remaining time. Negative sound thresholds request TimerMidSFX and TimerLateSFX settings with defaults of 10 and 5. The timer start routine uses CodeWarrior `-opt noprop` to retain the shared constant base across calls. CloseTimer at .text+0x2112B8 remains outside the source splits pending a register allocation match.

The return instructions at .text+0x16CFC, 0x211434 and 0x211454 belong to the preceding conditional tail calls. No independent direct call or REL code or data relocation targets them. The compiled functions include these returns.

## Memory operators

The [Wii allocation routines](../Code/Engine/NiSystem/NiMemObject.cpp) cover DOL 0x804FFB1C through 0x804FFD90 exclusive. Their names describe the observed scalar and array operations. The scalar path writes flag 0x400 to the tag supplied by the caller. Both paths convert zero bytes to one, then select the fallback allocator or dispatch through the memory manager. The deallocation paths test the allocation origin before dispatching. The memory manager implementation and the remaining tag bits still need recovery.

## Animation component lifecycle

[StartAnimation](../Code/Engine/Animation/AnimationComponent.cpp) at REL text offset 0x2E4FC0 interns 543 names in event ID order. The [event list](../Code/Engine/Animation/AnimationEventList.h) also drives [BuildEvents](../Code/Engine/Animation/AnimationNames.cpp). The two paths share literal addresses through the game string pool.

Startup registers twelve properties. The file path and animation list use external assets. ClearRootTranslation and ClearRootRotation install custom readers and writers for the two settings. The component registers update callbacks for groups 0 through 5, builds the visible set in group 6, and registers pose generation and transform updates for groups 0 through 5. The last two callbacks walk the visible list for their group.

Shutdown at 0x2E7994 releases the event names and diagnostic names, clears four names on each descriptor, destroys all twelve descriptors, and releases the component and category names.

The compiler pools globals in REL BSS from 0x26C60 through 0x2789C exclusive. The [prefix declarations](../config/animation_bss.h) preserve the layout of earlier globals whose types remain unknown. The [object comparison](../tools/rel_diff.py) checks the pool extent and every mapped symbol offset before resolving the local pool reference. This storage contributes no bytes to file progress.

## Animation update and pose generation

The [animation tick](../Code/Engine/Animation/AnimationPose.cpp) passes the interface and time to the scene graph update first. When the graph and activity checks pass, it sets variable 16, named VAR_RandomNumber in the [variable list](../Code/Engine/Animation/AnimationNames.cpp), to the random integer divided by 32,767. A positive time step or either of two clock flags lets the graph advance. The pause script writes the first flag at offset 0x66. The second flag at offset 0x64 selects single-frame stepping.

The visibility test at 0x2E9804 can request one pending pose when a newly visible component has no generated pose. The pose callback at 0x2E9010 accepts a pending request even when the visible flag is clear. It decrements the count, clears the track weights and validity bits, runs the graph generator and copies the first track's vector. The transform update at 0x2E912C remains unrecovered.

The [property name implementation](../Code/Engine/Components/PropertyNames.cpp) handles fixed names, individual descriptor fields and loops over a descriptor table. For inherited lists it calls the parent enumerator first. AnimationComponent inherits 15 scene graph properties and adds 12 of its own. The [path bindings](../config/component_identity.json) also record the parent method when a component extends a path by one level.

## World and sketch scripts

[WorldScripts.cpp](../Code/Engine/Scripting/WorldScripts.cpp) handles the current trigger context, entity queries, ticket counts, clock control and user events. GetGameTime returns the scaled frame delta. GetElapsedTime returns the accumulated scaled time converted to a float. The [shared clock](../Code/Engine/GameClock.h) also supplies the unscaled fields used by entities that opt out of time dilation.

[UpdateClock](../Code/Engine/GameClock.cpp) samples the Wii time base every frame. Pausing or waiting for a single step clears both gameplay deltas while real time continues to accumulate. A requested step defaults to 30 Hz when no frame rate is configured. The clock caps the sample interval before applying the time scale, then converts whole ticks back to seconds. Timers can measure scaled, unscaled or real time.

The [watch sketch](../Code/Engine/Scripting/SketchScripts.cpp) resolves the current script owner and applies the watch flag recursively to child entities. A positive scale other than 1 changes the time scale and sends event 120. The pause and resume paths skip the player. Resume checks each affected component before clearing its pause flag. The component saves its previous pause bit before the watch sets the active pause bit.

[SetTimeScale](../Code/Engine/GameClock.cpp) updates the game clock and, when the frame rate is nonzero, sets the simulation step to the scale divided by the frame rate. Both watch channels remember their starting value and the remaining transition time. Resetting the player's sketch evaluates its indexed default and clears the modifier.

The [deactivation draft](../drafts/README.md#watch-sketch) at 0x3B238 follows the actor loop through velocity adjustment, event 121 and the reset of "Sketch_Watch".

[EnvironmentScripts.cpp](../Code/Engine/Scripting/EnvironmentScripts.cpp) preserves the Wii fog and bloom callbacks. They check the argument count, consume the supplied values and return zero Lua results.

## Event cloning

[CloneEvent.cpp](../Code/Engine/Events/CloneEvent.cpp) covers six Wii REL functions. The base clone at `0x12A334` allocates 16 bytes, copies the event type and both handles, and installs the base dispatch table. Each named clone allocates 20 bytes and passes a fixed type to the [event initializer](../Code/Engine/Events/EventObjectHelpers.cpp). It then installs its own dispatch table and copies the interned name at offset `0x10` through `NameCopy_1EA98`. All six return null on allocation failure.

The [registry](../config/recovered/event_clones.json) pairs each type with its dispatch table. The four adjacent clones use types 3, 4, 0 and 2 in address order. The fifth uses type 161. The event names remain unidentified.
