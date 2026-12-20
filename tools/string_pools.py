"""Pool named C++ literals for the Wii link. Only build copies contain offsets."""
import json
from pathlib import Path
import re

ROOT = Path('build/pooled')
GAME_POOL = 'lbl_1_rodata_1A814'
GAME_SOURCE = Path('Code/Game/SceneApp/GameStrings.cpp')
TOKEN = re.compile(r'(?m)^[ \t]*#include[^\n]*|//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"')


def game_offsets():
    offsets = {}
    cursor = 0
    for line in GAME_SOURCE.read_text().splitlines():
        line = line.strip().rstrip(';')
        if not line.startswith('"'):
            continue
        if not line.endswith(r'\0"'):
            raise ValueError(f'Expected a terminated game string: {line}')
        value = json.loads(line[:-3] + '"')
        if value in offsets:
            raise ValueError(f'Duplicate game string: {value}')
        offsets[value] = cursor
        cursor += len(value.encode('ascii')) + 1
    if cursor + 1 != 0x6B34:
        raise ValueError('Unexpected game string pool size')
    return offsets


def registered_type_source(name, base, offset):
    """Specialize the shared initializer for one key in type_names.json."""
    label = f'lbl_1_rodata_{base:X}'
    target = ROOT / 'RegisteredTypeName' / (name + '.cpp')
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(
        f'extern "C" const char {label}[];\n'
        f'#define REGISTERED_TYPE_NAME ({label} + {offset})\n'
        '#include "RegisteredTypeName.cpp"\n')
    return str(target)


def prepare():
    config = json.loads(Path('config/string_pools.json').read_text())
    registry = json.loads(Path('config/script_registry.json').read_text())
    pools = config['pools']
    pools[GAME_POOL] = game_offsets()
    staged = {}
    for filename, pool in config['sources'].items():
        path = Path(filename)
        source = path.read_text()
        selected = pool
        used = set()

        def translate(match):
            token = match[0]
            if not token.startswith('"') or token == '"C"':
                return token
            literal = json.loads(token)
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
    offsets = json.loads(Path('config/string_pools.json').read_text())['pools']
    offsets[GAME_POOL] = game_offsets()
    for label, strings in offsets.items():
        base = int(label.split('_')[-1], 16)
        for value, offset in strings.items():
            if not pool.startswith(value.encode('ascii') + b'\0', base + offset):
                raise ValueError(f'Wrong pool entry for {value!r} at {base+offset:X}')
    print(len(prepare()), 'source files,', sum(map(len, offsets.values())), 'verified strings')
