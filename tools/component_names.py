from collections import defaultdict
from bisect import bisect_right
import json
from pathlib import Path
from struct import unpack_from
from tools.float_properties import descriptor_data
from tools.rel_diff import reference


def trace():
    module, text, refs, symbols = reference()
    pool, _ = descriptor_data()
    starts = sorted(addr for mod, slot, addr in symbols.values() if (mod, slot) == (module, 1))
    getters = defaultdict(list)
    bindings = json.loads(Path('config/component_identity.json').read_text())
    for key, (method, storage, *_) in bindings.items():
        if method == 'COPY_NAME':
            getters[symbols[storage][2]].append(key.removeprefix('Identity_'))

    def word(at):
        return unpack_from('>I', text, at)[0]

    def signed(at):
        return unpack_from('>h', text, at + 2)[0]

    matches = defaultdict(set)
    for pc, ref in refs.items():
        if ref != (0, 4, 10, 0x8046F6C0, 0):
            continue
        # Compare the old name with the literal, then store the interned pointer.
        store = word(pc + 4)
        if store >> 21 != 0x483:
            continue
        if word(pc - 12) == 0x7C001840 and word(pc - 8) == 0x41820018:
            literal = pc - 16
            arg = 3
        elif (word(pc - 4) == 0x7C832378 and word(pc - 12) == 0x4182001C
              and word(pc - 36) == 0x7C072040
              and word(pc - 44) == (0x80E00000 | (store & 0x1FFFFF))):
            # Health registration schedules color initialization around the
            # r7/r4 comparison and moves the literal to r3 just before Intern.
            literal = pc - 48
            arg = 4
        else:
            continue
        if word(literal) >> 21 != (14 << 5 | arg):
            continue
        register = (store >> 16) & 31
        first = starts[bisect_right(starts, pc) - 1]
        base = None
        for at in range(pc - 4, first - 1, -4):
            if refs.get(at, ())[:3] == (module, 8, 4) and word(at) >> 21 == (14 << 5 | register):
                base = refs[at][3]
                break
        if base is None:
            continue
        storage = base + signed(pc + 4)
        if storage not in getters:
            continue

        # A negative low half may be paired with an adjusted high displacement.
        reg = (word(literal) >> 16) & 31
        offset = signed(literal)
        for at in range(literal - 4, max(first - 1, literal - 36), -4):
            op = word(at)
            if (op >> 21) & 31 != reg:
                continue
            if op >> 26 == 15 and (op >> 16) & 31 == reg:
                offset += signed(at) << 16
                continue
            if op >> 26 == 14 and refs.get(at, ())[:3] == (module, 2, 4):
                offset += refs[at][3]
                if 0 <= offset < len(pool):
                    raw = pool[offset:offset + 128].split(b'\0', 1)[0]
                    if raw and raw.isascii() and raw.decode().isprintable():
                        matches[storage].add((raw.decode(), first, offset))
            break

    # Some registration functions use AssignName instead of inlining Intern.
    # Trace the paired global bases in units owning a pooled BSS block.
    from tools.rel_batch import ranges
    units = dict(ranges())
    assign = symbols[json.loads(Path('config/engine_bindings.json').read_text())['AssignName']][2]
    for unit, spans in ranges('.bss'):
        if unit not in units:
            continue
        for first, end in units[unit]:
            bases = {}
            for pc in range(first, end, 4):
                op = word(pc)
                ref = refs.get(pc)
                if ref and ref[:3] in ((module, 8, 4), (module, 2, 4)) and op >> 26 == 14:
                    reg = (op >> 21) & 31
                    if reg >= 14 and (op >> 16) & 31 == reg:
                        bases[reg] = (ref[1], ref[3])
                if op != (0x48000001 | ((assign - pc) & 0x3fffffc)):
                    continue
                dst, src = word(pc - 8), word(pc - 4)
                if dst >> 21 != (14 << 5 | 3) or src >> 21 != (14 << 5 | 4):
                    continue
                area, block = bases.get((dst >> 16) & 31, (None, None))
                section, strings = bases.get((src >> 16) & 31, (None, None))
                if (area, section) != (8, 2):
                    continue
                storage = block + signed(pc - 8)
                offset = strings + signed(pc - 4)
                if storage not in getters or not any(lo <= storage < hi for lo, hi in spans):
                    continue
                raw = pool[offset:offset + 128].split(b'\0', 1)[0]
                if raw and raw.isascii() and raw.decode().isprintable():
                    matches[storage].add((raw.decode(), first, offset))

    for storage, entries in matches.items():
        if len(entries) == 1:
            name, first, offset = next(iter(entries))
            yield name, first, offset, storage, getters[storage]


def report():
    lines = [
        '# Component name getters', '',
        'The Wii registration code interns a literal and stores the result in BSS. Each linked [getter](../Code/Engine/Components/ComponentIdentity.cpp) retains and copies a name from the same slot. This table lists unique literal matches. A slot can have multiple getters.', '',
        'Offsets are hexadecimal and relative to the indicated REL section. Regenerate with `python -m tools.component_names`.', '',
        '| Name | Registration .text | Literal .rodata | Storage .bss | Getters .text |',
        '| --- | ---: | ---: | ---: | --- |',
    ]
    for name, first, offset, storage, getters in sorted(trace()):
        lines.append(f'| `{name}` | {first:X} | {offset:X} | {storage:X} | {", ".join(getters)} |')
    Path('docs/ComponentNames.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


if __name__ == '__main__':
    report()
