"""Pool named C++ literals for the Wii link. Only build copies contain offsets."""
from functools import cache
import json
from pathlib import Path
import re

ROOT = Path('build/pooled')
CONFIG = json.loads(Path('config/string_pools.json').read_text())
TOKEN = re.compile(r'(?m)^[ \t]*#include[^\n]*|//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"')


@cache
def pool_offsets(filename):
    """Read one C++ array. Only the final literal has an implicit terminator."""
    source = Path(filename).read_text()
    decl = re.search(r'extern "C" const char \w+\[(\d+)\] =\n', source)
    if not decl:
        raise ValueError(f'Expected a sized string array in {filename}')
    size = int(decl[1])
    lines = source[decl.end():].strip().splitlines()
    offsets = {}
    cursor = 0
    for i, line in enumerate(lines):
        literal = line.strip()
        final = i == len(lines) - 1
        ending = '";' if final else r'\0"'
        if not literal.endswith(ending):
            raise ValueError(f'Invalid string in {filename}: {line}')
        value = json.loads(literal[:-len(ending)] + '"')
        if value and value in offsets:
            raise ValueError(f'Duplicate string in {filename}: {value}')
        offsets.setdefault(value, cursor)
        cursor += len(value.encode('ascii')) + 1
    if not 0 <= size - cursor < 8:
        raise ValueError(f'Unexpected padding in {filename}: {size - cursor}')
    return offsets


def pool_flags():
    flags = {}
    for label, path in CONFIG['pools'].items():
        key = Path(path).stem
        variable = key[0].lower() + key[1:]
        flags[key] = ['-sdata', '0', '-sdata2', '0', f'-D{variable}={label}']
    flags['GameStrings'].append('-DsceneConstants=lbl_1_rodata_1A7D0')
    flags['BehaviorStrings'].append('-DbehaviorConstants=lbl_1_rodata_11540')
    return flags


def type_offset(name, base):
    return pool_offsets(CONFIG['pools'][f'lbl_1_rodata_{base:X}'])[name]


def registered_type_source(name, base):
    """Specialize the shared initializer for one key in type_names.json."""
    label = f'lbl_1_rodata_{base:X}'
    offset = type_offset(name, base)
    target = ROOT / 'RegisteredTypeName' / (name + '.cpp')
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(
        f'extern "C" const char {label}[];\n'
        f'#define REGISTERED_TYPE_NAME ({label} + {offset})\n'
        '#include "RegisteredTypeName.cpp"\n')
    return str(target)


def prepare(sources=None):
    registry = json.loads(Path('config/script_registry.json').read_text())
    pools = {label: pool_offsets(path) for label, path in CONFIG['pools'].items()}
    staged = {}
    for filename, pool in (sources or CONFIG['sources']).items():
        path = Path(filename)
        source = path.read_text()
        selected = pool
        writable = CONFIG['data_literals'].get(filename, {})
        used = set()

        def translate(match):
            token = match[0]
            if not token.startswith('"') or token == '"C"':
                return token
            literal = json.loads(token)
            # Short writable strings can have identical copies in different units.
            if literal in writable:
                label = writable[literal]
                used.add(label)
                return label
            if selected not in pools or literal not in pools[selected]:
                return token
            used.add(selected)
            return f'({selected} + {pools[selected][literal]:#x})'

        # One registry file holds several independently compiled registration groups.
        output = []
        for part in re.split(r'(?m)(?=^#ifdef Scripts_)', source):
            unit = re.match(r'#ifdef (Scripts_\w+)', part)
            if pool == 'registration' and unit:
                selected = registry[unit[1]]['scriptNames']
            output.append(TOKEN.sub(translate, part))
        unused = set(writable.values()) - used
        if unused:
            raise ValueError(f'Unused writable strings in {filename}: {sorted(unused)}')
        if not used:
            raise ValueError(f'No pooled literals in {filename}')
        target = ROOT / path
        target.parent.mkdir(parents=True, exist_ok=True)
        declarations = ''.join(f'extern "C" const char {label}[];\n' for label in sorted(used))
        target.write_text(declarations + ''.join(output))
        staged[filename] = str(target)
    return staged


if __name__ == '__main__':
    from tools.float_properties import descriptor_data
    pool, _ = descriptor_data()
    offsets = {label: pool_offsets(path) for label, path in CONFIG['pools'].items()}
    for label, strings in offsets.items():
        base = int(label.split('_')[-1], 16)
        for value, offset in strings.items():
            if not pool.startswith(value.encode('ascii') + b'\0', base + offset):
                raise ValueError(f'Wrong pool entry for {value!r} at {base+offset:X}')
    from struct import unpack_from
    from retail import manifest, root
    name, = [path for path in manifest if path.endswith('.rel')]
    module = (root / name).read_bytes()
    table, = unpack_from('>I', module, 16)
    data, length = unpack_from('>II', module, table + 7 * 8)
    for filename, literals in CONFIG['data_literals'].items():
        for value, label in literals.items():
            offset = int(label.removeprefix('lbl_1_data_'), 16)
            if not module.startswith(value.encode('ascii') + b'\0', data + offset, data + length):
                raise ValueError(f'Wrong writable string for {filename} at {label}')
    count = sum(map(len, offsets.values())) + sum(map(len, CONFIG['data_literals'].values()))
    print(len(prepare()), 'source files,', count, 'verified strings')
