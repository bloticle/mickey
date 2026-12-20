"""Bind named C++ property tables to the Wii linker symbols."""
from pathlib import Path
import json
import re

SOURCE = Path('Code/Engine/Components/PropertyTables.cpp')
FAMILY_METHODS = (
    'IsArray', 'Size', 'Resize', 'PrimitiveType', 'SemanticType', 'Name',
    'DisplayName', 'Description', 'ExternalAsset', 'Clone', 'GetDescriptor',
    'InitScalar', 'InitElement', 'WriteElement', 'Read', 'Write',
    'DescriptorType', 'DescriptorArray',
)
PROPERTY_METHODS = ('DestroyValue', 'DestroyDescriptor', 'CreateValue', 'Access', 'ReadDefault')


def prepare():
    config = json.loads(Path('config/property_tables.json').read_text())
    getters = {key: symbol for group in json.loads(Path('config/property_bindings.json').read_text()).values()
               for key, symbol, _ in group}
    folder = Path('build/pooled/tables')
    folder.mkdir(parents=True, exist_ok=True)
    units = {}
    seen = set()
    for unit, body in re.findall(r'#ifdef (PropertyTables_\w+)\n(.*?)#endif', SOURCE.read_text(), re.S):
        methods = {}
        objects = {}
        for role, key, family, variant in re.findall(r'(\w+)_TABLE\((\w+), (\w+), (\w+)\)', body):
            if (role, key) in seen:
                raise ValueError(f'Duplicate {role} table for {key}')
            seen.add((role, key))
            if role == 'STORAGE':
                value, destroy = config['storage'][key]
                objects[key + '_ValueTable'] = value
                methods[key + '_DestroyValue'] = f'fn_1_{destroy:X}'
            else:
                value, descriptor, *addresses = config['properties'][key]
                objects[key + '_ValueTable'] = value
                objects[key + '_DescriptorTable'] = descriptor
                methods[key + '_RegisteredDescriptor'] = getters[key]
                for name, addr in zip(PROPERTY_METHODS, addresses, strict=True):
                    methods[key + '_' + name] = f'fn_1_{addr:X}'
            for name, addr in zip(FAMILY_METHODS, config['families'][family], strict=True):
                methods[family + '_' + name] = f'fn_1_{addr:X}'
            if role == 'DESCRIPTOR':
                prefix = family if variant == 'Bound' else 'Unbound'
                has, copy = config['accessors'][prefix]
                methods[prefix + '_HasAccessor'] = f'fn_1_{has:X}'
                methods[prefix + '_CopyProperty'] = f'fn_1_{copy:X}'
            elif variant == 'WriteAffectedEntity':
                methods[variant] = 'fn_1_3A6FD0'
        lines = [f'#define {unit}']
        lines += [f'extern "C" void {symbol}();' for symbol in sorted(set(methods.values()))]
        lines += [f'#define {key} {symbol}' for key, symbol in methods.items()]
        lines += [f'#define {key} lbl_1_data_{addr:X}' for key, addr in objects.items()]
        lines.append('#include "PropertyTables.cpp"')
        path = folder / (unit + '.cpp')
        path.write_text('\n'.join(lines) + '\n')
        units[unit] = str(path)
    expected = {(role, key) for key in getters for role in ('VALUE', 'DESCRIPTOR')}
    expected.update(('STORAGE', key) for key in config['storage'])
    if seen != expected:
        raise ValueError('Missing or unexpected property dispatch table')
    return units
