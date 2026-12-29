"""Trace behavior names and virtual dispatch through the original Wii REL."""
import json
from pathlib import Path
import re
from retail import root, manifest, sha
from tools.string_pools import type_offset
from tools.component_index import sections


def recover():
    rel, = [key for key in manifest if key.endswith('.rel')]
    path = root / rel
    if sha(path) != manifest[rel]['sha256']:
        raise ValueError('Retail REL hash differs')
    data = path.read_bytes()
    module, text, strings, refs = sections(data)
    _, _, _, pointers = sections(data, reference_section=7)
    boundaries = {int(base, 16): int(size, 16) for base, size in re.findall(
        r'= \.data:0x(\w+); // type:object size:0x(\w+)', Path('config/rel-symbols.txt').read_text())}
    classes = json.loads(Path('config/type_names.json').read_text())
    tables = {}
    for label, (a, pool, storage) in classes.items():
        delta = type_offset(label, pool)
        if strings[pool+delta:].split(b'\0', 1)[0] != label.encode('ascii'):
            raise ValueError(f'{label} name does not agree with retail')
        if text[a+156:a+160] != b'\x38\x63' + delta.to_bytes(2, 'big', signed=True):
            raise ValueError(f'{label} initializer displacement differs')
        for pc, section, offset in [(a+16, 8, storage), (a+84, 8, storage),
                                    (a+144, 2, pool), (a+164, 8, storage)]:
            if refs.get(pc) != (module, section, 6, offset, 2):
                raise ValueError(f'{label} address at {pc:X} differs')
        candidates = [pc-0x30 for pc, ref in pointers.items()
                      if ref == (module, 1, 1, a+68, 0) and pc-0x30 in boundaries]
        if len(candidates) != 1:
            raise ValueError(f'{label} has {len(candidates)} candidate dispatch tables')
        base, = candidates
        methods = {}
        for offset in range(8, boundaries[base], 4):
            ref = pointers.get(base + offset)
            if not ref:
                break
            if ref[:3] == (module, 1, 1):
                methods[offset] = ref[3]
        tables[label] = (base, a, pool+delta, methods)
    return tables


def name_literal(name, table, module, text, refs, pool, pointers):
    """Check the interned name copied by the virtual getter against its initializer."""
    getter = pointers.get(table + 0x30)
    if not getter or getter[:3] != (module, 1, 1):
        return None
    method = getter[3]
    storage = refs.get(method + 16)
    base = refs.get(method + 76)
    if not storage or storage[:3] != (module, 8, 6) or not base or base[:3] != (module, 2, 6):
        return None
    if refs.get(method + 96) != storage:
        return None
    # Names far into the pool need an extra addis before the signed addi.
    pc = method + 88
    offset = base[3]
    if text[pc:pc+2] == b'\x3c\x63':
        offset += int.from_bytes(text[pc+2:pc+4], 'big') << 16
        pc += 12
    if text[pc:pc+2] != b'\x38\x63':
        return None
    offset += int.from_bytes(text[pc+2:pc+4], 'big', signed=True)
    if pool.startswith(name.encode('ascii') + b'\0', offset):
        return offset
    return None


def behavior_lookups():
    """Follow the factory and name methods of the same retail dispatch table."""
    from tools.rel_diff import reference
    from tools.float_properties import descriptor_data
    from tools.rel_batch import ranges
    module, text, refs, _ = reference()
    pool, pointers = descriptor_data()
    bindings = json.loads(Path('config/gameplay_bindings.json').read_text())
    by_factory = {}
    for slot, ref in pointers.items():
        if ref[:3] != (module, 1, 1):
            continue
        factory = refs.get(ref[3])
        if factory and factory[:3] == (module, 1, 6):
            by_factory.setdefault(factory[3], []).append(slot - 8)
    for filename, spans in ranges():
        key = Path(filename).stem
        if not key.startswith('FindBehavior_'):
            continue
        name = key.removeprefix('FindBehavior_')
        (start, end), = spans
        factory = int(bindings[key]['CreateBehavior'].removeprefix('fn_1_'), 16)
        if refs.get(start + 16) != (module, 1, 6, factory, 2):
            raise ValueError(f'Unexpected factory in {key}')
        matches = []
        for table in by_factory.get(factory, []):
            offset = name_literal(name, table, module, text, refs, pool, pointers)
            if offset is not None:
                matches.append((table, offset))
        if len(matches) != 1:
            raise ValueError(f'{key} has {len(matches)} matching dispatch tables')
        yield name, start, factory, *matches[0]


def main():
    tables = recover()
    lines = ['# Retail behavior names', '',
             'Run `python -m tools.behavior_names` with the extracted USA revision 0 module. '
             'Each row links an interned string to two accessors and a dispatch table. '
             'The entry at table offset 0x30 points to the second accessor. '
             'The two accessors and the initializer reference the same storage.', '',
             'Offsets are hexadecimal and relative to the indicated REL section. '
             'A name identifies a behavior. Its remaining methods may still be unrecovered.', '',
             'The settings column follows the function pointer at table offset 0x10. '
             'Links open the corresponding loader where its source has been recovered.', '',
             '| Name | Literal (.rodata) | First accessor (.text) | Dispatch table (.data) | Settings (.text) |',
             '| --- | ---: | ---: | ---: | --- |']
    from tools.recovered import load
    loaders = {row['start']: (unit, row['source']) for unit, row in load().items()
               if row['module'] == 'rel' and unit.startswith('Load')}
    def loader(address):
        settings = f'{address:X}'
        if address in loaders:
            unit, source = loaders[address]
            for number, line in enumerate(Path(source).read_text().splitlines(), 1):
                if re.match(rf'void {unit}\(.*\) {{', line):
                    settings = f'[{unit}](../{source}#L{number})'
                    break
        return settings

    for label, (base, getter, name, methods) in sorted(tables.items()):
        settings = loader(methods[0x10])
        lines.append(f'| {label} | {name:X} | {getter:X} | {base:X} | {settings} |')
    from tools.rel_diff import reference
    from tools.float_properties import descriptor_data
    module, text, refs, symbols = reference()
    pool, pointers = descriptor_data()
    groups = json.loads(Path('config/behavior_dispatch.json').read_text())['groups']
    lines += ['', '## Names from a single virtual getter', '',
              'These initializers store the literal in the same location read by slot 0x30.', '',
              '| Name | Literal (.rodata) | Getter (.text) | Dispatch table (.data) | Settings (.text) |',
              '| --- | ---: | ---: | ---: | --- |']
    count = len(tables)
    for group in groups.values():
        for label, spec in group.items():
            if label in tables or 'overrides' not in spec:
                continue
            base = symbols[spec['table']][2]
            count += 1
            offset = name_literal(label, base, module, text, refs, pool, pointers)
            if offset is None:
                raise ValueError(f'Unconfirmed name for {label}')
            getter = pointers[base + 0x30][3]
            settings = loader(pointers[base + 0x10][3])
            lines.append(f'| {label} | {offset:X} | {getter:X} | {base:X} | {settings} |')
    lines += ['', '## Brain behavior lookups', '',
              'The [lookup loop](../Code/Game/AI/BehaviorLookup.cpp) compares a factory address with the result of the virtual method at table offset 0x08. The method at 0x30 and the adjacent name initializer identify the behavior through shared storage.', '',
              '| Behavior | Lookup (.text) | Factory (.text) | Table (.data) | Name (.rodata) |',
              '| --- | ---: | ---: | ---: | ---: |']
    for name, start, factory, table, offset in sorted(behavior_lookups()):
        lines.append(f'| {name} | {start:X} | {factory:X} | {table:X} | {offset:X} |')
    lines+=['','## Crawler spin and damage reactions','',
            'Entries below are .text offsets reached through each table. Some classes inherit common methods.','']
    for label in sorted(tables):
        if label != 'BeetleworxCrawlerSpin' and not label.endswith('DamageReaction'):
            continue
        methods = tables[label][3]
        offsets = (0x1C,0x20,0x24,0x4C,0x50,0x5C,0x70) if label == 'BeetleworxCrawlerSpin' else (0x24,0x68,0x6C,0x70,0x74)
        lines.append(f'- **{label}** ' + ', '.join(f'`+{i:02X} → {methods[i]:X}`' for i in offsets if i in methods))
    Path('docs/BehaviorNames.md').write_text('\n'.join(lines)+'\n', encoding='utf-8')
    print(count, 'retail behavior tables traced')


if __name__ == '__main__':
    main()
