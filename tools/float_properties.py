from pathlib import Path
import json
import struct
from tools.component_index import sections
from tools.rel_diff import reference
from retail import root, manifest


def property_names():
    """Follow descriptor dispatch slot 0x0C to the float factory in the retail REL."""
    module, text, refs, symbols = reference()
    name, = [path for path in manifest if path.endswith('.rel')]
    _, _, pool, data = sections((root / name).read_bytes(), 7)
    factories = json.loads(Path('config/float_factories.json').read_text())
    tables = {}
    for slot, (target, section, kind, offset, field) in data.items():
        key = f'FloatFactory_{offset:X}'
        if (target, section, kind, field) == (module, 1, 1, 0) and key in factories:
            tables[slot - 12] = key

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
                    key = tables[table]
                    value = symbols[factories[key][2]][2]
                    default, = struct.unpack_from('>f', pool, value)
                    yield None, key, table, pc, None, default
                elif 3 in registers and registers[3][0] == 'address':
                    start = registers[3][1]
                    raw = pool[start:start + 128].split(b'\0', 1)[0]
                    if raw and raw.isascii() and raw.decode().isprintable():
                        key = tables[table]
                        value = symbols[factories[key][2]][2]
                        default, = struct.unpack_from('>f', pool, value)
                        yield raw.decode(), key, table, pc, start, default
                break
            if op == 0x38600000:
                registers[3] = ('null', 0)
            elif op >> 26 == 15 and src == 0 and ref and ref[:3] == (module, 2, 6):
                registers[dest] = ('high', ref[3])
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
        '| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |',
        '| --- | ---: | ---: | ---: | ---: | ---: |',
    ]
    for name, key, table, pc, start, default in rows:
        label = f'`{name}`' if name else '*Unnamed*'
        literal = f'{start:X}' if start is not None else '—'
        address = key.removeprefix('FloatFactory_')
        lines.append(f'| {label} | {default:.7g} | {pc:X} | {table:X} | {literal} | {address} |')
    Path('docs/FloatProperties.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


if __name__ == '__main__':
    report()
