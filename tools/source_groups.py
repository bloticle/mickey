"""Map independent retail link ranges to the source file that owns each one."""
import json
from pathlib import Path

property_readers = json.loads(Path('config/property_readers.json').read_text())
property_writers = json.loads(Path('config/property_writers.json').read_text())
property_bindings = json.loads(Path('config/property_bindings.json').read_text())


def descriptor_flags(unit):
    flags = ['-DRANGE_'+unit]
    for field, method, storage in property_bindings[unit]:
        flags.extend([f'-DGetDescriptor_{field}={method}', f'-DDescriptor_{field}={storage}'])
    return flags


groups = json.loads(Path('config/source_groups.json').read_text())
owners = {}
for source, ranges in groups.items():
    for unit in ranges:
        if unit in owners:
            raise ValueError(f'Duplicate range {unit}')
        owners[unit] = source


def source_for(name):
    key = Path(name).stem
    if name.startswith('unidentified/Registered_'):
        return 'unidentified/RegisteredFactories.cpp'
    if name.startswith('unidentified/destructors/Members_'):
        return 'unidentified/destructors/MemberCleanup.cpp'
    if key.startswith(('ArrayInsert_', 'ArrayAllocators_')):
        return 'Code/Engine/Containers/Array.cpp'
    if key.startswith('Scripts_'):
        return 'Code/Engine/Scripting/ScriptRegistry.cpp'
    if key.startswith(('TypeID_', 'Descriptors_', 'DescCount_')):
        return 'Code/Engine/Components/ComponentMetadata.cpp'
    if key in property_bindings:
        return 'Code/Engine/Components/PropertyBindings.cpp'
    if key in property_readers or key in property_writers:
        return 'Code/Engine/Components/ComponentProperties.cpp'
    if key.startswith('Identity_'):
        return 'Code/Engine/Components/ComponentIdentity.cpp'
    if name.startswith('Code/Engine/Containers/Hash'):
        return 'Code/Engine/Containers/HashTable.cpp'
    if key.startswith('FloatFactory_'):
        return 'Code/Engine/Components/FloatFactories.cpp'
    if key.startswith('TypeName_'):
        return 'Code/Engine/RegisteredTypeName.cpp'
    if key in owners:
        return owners[key]
    if key.startswith(('PropertyList_', 'PropertyCleanup_')):
        return 'Code/Engine/Components/PropertyNames.cpp'
    if key.startswith('Factory_'):
        return 'Code/Engine/Components/ComponentFactories.cpp'
    if name.startswith('Code/Engine/WadFiles/Counter'):
        return 'Code/Engine/Components/PaintThinnerCounterComponent.cpp'
    return name
