from bisect import bisect_right
from itertools import groupby
from functools import cache
from pathlib import Path
import json
import struct
from tools.component_index import sections
from tools.rel_diff import reference
from retail import root, manifest


@cache
def descriptor_data():
    name, = [path for path in manifest if path.endswith('.rel')]
    _, _, pool, data = sections((root / name).read_bytes(), 7)
    return pool, data


def property_names():
    """Follow descriptor dispatch slot 0x0C to the float factory in the retail REL."""
    module, text, refs, symbols = reference()
    pool, data = descriptor_data()
    factories = json.loads(Path('config/float_factories.json').read_text())
    tables = {}
    for slot, (target, section, kind, offset, field) in data.items():
        key = f'FloatFactory_{offset:X}'
        if (target, section, kind, field) == (module, 1, 1, 0) and key in factories:
            tables[slot - 12] = key

    for name, key, table, pc, start in registrations(tables):
        value = symbols[factories[key][2]][2]
        default, = struct.unpack_from('>f', pool, value)
        yield name, key, table, pc, start, default


def registrations(tables):
    """Resolve descriptor table addresses to their first interned property name."""
    module, text, refs, _ = reference()
    pool, _ = descriptor_data()

    def word(pc):
        return struct.unpack_from('>I', text, pc)[0]

    for pc, (target, section, kind, table, field) in sorted(refs.items()):
        if (target, section, kind, field) != (module, 7, 6, 2) or table not in tables:
            continue
        if refs.get(pc + 4) != (module, 7, 4, table, 2):
            continue
        if word(pc) != 0x3C600000 or word(pc + 4) != 0x38630000:
            continue
        if word(pc + 8) & 0xFFE0FFFF != 0x90600000:
            continue
        # Follow the nearby literal load through the call to the name interner.
        registers = {}
        for at in range(pc + 12, pc + 44, 4):
            op = word(at)
            dest, src = (op >> 21) & 31, (op >> 16) & 31
            ref = refs.get(at)
            if ref == (0, 4, 10, 0x8046F6C0, 0):
                if registers.get(3) == ('null', 0):
                    yield None, tables[table], table, pc, None
                elif 3 in registers and registers[3][0] == 'address':
                    start = registers[3][1]
                    if not 0 <= start < len(pool):
                        break
                    raw = pool[start:start + 128].split(b'\0', 1)[0]
                    if raw and raw.isascii() and raw.decode().isprintable():
                        yield raw.decode(), tables[table], table, pc, start
                break
            if op == 0x38600000:
                registers[3] = ('null', 0)
            elif op >> 26 == 15 and src == 0 and ref and ref[:3] == (module, 2, 6):
                registers[dest] = ('high', ref[3])
            elif op >> 26 == 15 and src in registers and not ref:
                state, addr = registers[src]
                if state != 'address':
                    break
                registers[dest] = ('address', addr + (struct.unpack_from('>h', text, at + 2)[0] << 16))
            elif op >> 26 == 14 and src in registers:
                state, addr = registers[src]
                if state == 'high' and ref == (module, 2, 4, addr, 2):
                    registers[dest] = ('address', addr)
                elif state == 'address' and not ref:
                    registers[dest] = ('address', addr + struct.unpack_from('>h', text, at + 2)[0])
                else:
                    break
            elif op >> 26 != 36:
                break


def component_literal(first, stop):
    """Find the unique component identifier loaded before descriptor setup."""
    module, text, refs, _ = reference()
    pool, _ = descriptor_data()
    candidates = set()
    for at in range(first, stop, 4):
        ref = refs.get(at)
        if not ref or ref[:3] != (module, 2, 4):
            continue
        load, = struct.unpack_from('>I', text, at)
        if load >> 26 != 14:
            continue
        base = (load >> 21) & 31
        for pc in range(at + 4, min(at + 40, stop), 4):
            op, = struct.unpack_from('>I', text, pc)
            if op >> 26 != 14 or (op >> 16) & 31 != base:
                continue
            offset = ref[3] + struct.unpack_from('>h', text, pc + 2)[0]
            raw = pool[offset:offset + 128].split(b'\0', 1)[0]
            if raw.endswith((b'Component', b'ComponentGB')) and raw.isalnum():
                candidates.add((raw.decode(), offset))
            break
    if len(candidates) != 1:
        raise ValueError(f'Unresolved component registration at {first:X}')
    return candidates.pop()


def report():
    rows = list(property_names())
    expected = json.loads(Path('config/float_factories.json').read_text())
    if len(rows) != len(expected) or {row[1] for row in rows} != set(expected):
        raise ValueError('Expected one registration per float factory')
    lines = [
        '# Float property defaults', '',
        'These values come from the [factory constructors](../Code/Engine/Components/FloatFactories.cpp) in the USA Wii REL. A level, prefab or runtime update can override a default. Names preserve retail spelling. An unnamed registration passes null to the string interner.', '',
        'Each registration installs a descriptor table. Slot 0x0C points to the factory. The factory reads its initial float from .rodata. The offsets below are hexadecimal and relative to the indicated REL section. Values are rounded to seven significant digits for display.', '',
        'Regenerate with `python -m tools.float_properties` using the verified retail REL and [factory bindings](../config/float_factories.json).', '',
        'Groups use the unique component identifier referenced before the first factory registration in each function. Each heading gives the corresponding registration function and string offset.', '',
    ]
    module, _, _, symbols = reference()
    starts = sorted(addr for mod, slot, addr in symbols.values() if (mod, slot) == (module, 1))
    for first, group in groupby(rows, key=lambda row: starts[bisect_right(starts, row[3]) - 1]):
        properties = list(group)
        component, offset = component_literal(first, properties[0][3])
        lines.extend([
            f'## {component}', '',
            f'Registration function at .text+0x{first:X}, identifier at .rodata+0x{offset:X}.', '',
            '| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |',
            '| --- | ---: | ---: | ---: | ---: | ---: |',
        ])
        for name, key, table, pc, start, default in properties:
            label = f'`{name}`' if name else '*Unnamed*'
            literal = f'{start:X}' if start is not None else '—'
            address = key.removeprefix('FloatFactory_')
            lines.append(f'| {label} | {default:.7g} | {pc:X} | {table:X} | {literal} | {address} |')
        lines.append('')
    Path('docs/FloatProperties.md').write_text('\n'.join(lines), encoding='utf-8')


if __name__ == '__main__':
    report()
