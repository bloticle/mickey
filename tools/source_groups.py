"""Map independent retail link ranges to the source file that owns each one."""
import json
from pathlib import Path
from tools.recovered import registered as recovered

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


lifecycle = json.loads(Path('config/object_lifecycle.json').read_text())


def lifecycle_flags(unit):
    row = lifecycle[unit]
    method = unit.split('_')[0]
    flags = ['-sdata', '0', '-sdata2', '0', f'-D{method}=' + row['symbol']]
    if method == 'Construct':
        return flags + ['-DInitializeBase=' + row['base'], '-DdispatchTable=' + row['table']]
    if 'size' in row:
        flags.append(f"-DOBJECT_SIZE={row['size']}")
    if method == 'CreateInstance':
        return flags + ['-DFACTORY', '-DConstruct=' + row['constructor']]
    if row['release'] == 'callback':
        flags += ['-DCALLBACK_RELEASE', '-DreleaseStorage=lbl_1_data_45F60']
    elif row['release'] == 'scalar':
        flags.append('-DreleaseStorage=fn_8000B8A4')
    if 'base' in row:
        flags.append('-DBASE_CLEANUP=' + row['base'])
    if row.get('inline_base'):
        flags.append('-DINLINE_BASE')
    if 'member' in row:
        flags += ['-DMEMBER_CLEANUP=' + row['member'], f"-DMEMBER_OFFSET={row['member_offset']}"]
    if 'clear_slot' in row:
        flags.append(f"-DCLEAR_SLOT={row['clear_slot']}")
    if not row.get('schedule', True):
        flags += ['-schedule', 'off']
    return flags


def source_for(name):
    key = Path(name).stem
    if key.startswith(('TrivialDOL_', 'TrivialREL_')):
        target = 'DOL' if key.startswith('TrivialDOL_') else 'REL'
        return f'Code/AutoRecovered/LinkedTrivial_{target}.cpp'
    if key in recovered():
        return recovered()[key]['source']
    if key.startswith('Forward_'):
        return 'Code/Engine/Components/InterfaceForwarding.cpp'
    if key.startswith('HkReflection_'):
        from tools.havok_reflection import source
        return source(key)
    if key.startswith('BehaviorTable_'):
        return 'Code/Game/AI/BehaviorDispatch.cpp'
    if key.startswith('Dispatch_'):
        return 'Code/Engine/Components/ComponentDispatch.cpp'
    if key.startswith('PropertyTables_'):
        return 'Code/Engine/Components/PropertyTables.cpp'
    if key in lifecycle:
        if key.startswith('DestroyObject_'):
            return 'unidentified/destructors/ObjectCleanup.cpp'
        return 'unidentified/ObjectConstruction.cpp'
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
    if key.startswith(('PropertyList_', 'CollectNames_', 'PropertyCleanup_')):
        return 'Code/Engine/Components/PropertyNames.cpp'
    if key.startswith('Factory_'):
        return 'Code/Engine/Components/ComponentFactories.cpp'
    if name.startswith('Code/Engine/WadFiles/Counter'):
        return 'Code/Engine/Components/PaintThinnerCounterComponent.cpp'
    return name
