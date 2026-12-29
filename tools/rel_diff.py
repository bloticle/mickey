"""Compare a complete CodeWarrior .text section with one retail REL interval."""
import argparse
from bisect import bisect_left
import re
from functools import cache
from pathlib import Path
from struct import iter_unpack, unpack_from

from check_rel import section, section_info
from retail import root, manifest, sha
from tools.component_index import sections


@cache
def reference():
    name, = [k for k in manifest if k.endswith('.rel')]
    path = root / name
    if sha(path) != manifest[name]['sha256']:
        raise ValueError('Unexpected retail module')
    module, code, _, refs = sections(path.read_bytes())
    symbols = {}
    pattern = r'^(\S+) = (\.\w+):0x([A-Fa-f0-9]+);'
    slots = {'.text': 1, '.rodata': 2, '.ctors': 3, '.dtors': 4, '.data': 7, '.bss': 8}
    for file, ident in [('symbols.txt', 0), ('rel-symbols.txt', module)]:
        source = (Path('config') / file).read_text()
        for label, area, addr in re.findall(pattern, source, re.M):
            symbols[label] = (ident, slots.get(area), int(addr, 16))
    return module, code, refs, symbols


@cache
def relocation_offsets():
    return sorted(reference()[2])


def compare(obj, start, end, *, staged=False):
    module, retail, refs, symbols = reference()
    if not 0 <= start < end <= len(retail) or (start | end) & 3:
        raise ValueError('Expected aligned REL text offsets with an exclusive end')
    expected = retail[start:end]
    text_index, code = section_info(obj, b'.text')
    actual = bytearray(code)
    from tools.literal_exports import EXPORTS, LOCAL_POOLS, literal_table
    pools = EXPORTS | LOCAL_POOLS
    if Path(obj).stem in pools:
        address, size = pools[Path(obj).stem]
        from tools.rel_batch import ranges, literal_data
        owned = []
        for name, spans in ranges('.rodata'):
            if Path(name).stem == Path(obj).stem:
                owned.extend(spans)
            elif any(lo < address + size and address < hi for lo, hi in spans):
                raise ValueError(f'Literal for {obj} overlaps {name}')
        if (owned or not staged) and owned != [(address, address + size)]:
            raise ValueError(f'Incorrect literal split for {obj}')
        if section(obj, b'.rodata') != literal_data('.rodata')[address:address + size]:
            raise ValueError(f'Wrong compiler literal at .rodata+{address:X} in {obj}')
        literals, *_ = literal_table(obj, size)
        symbols = symbols.copy()
        for name, (offset, _) in literals.items():
            symbols[name] = (module, 2, address + offset)
    if Path(obj).stem == 'AnimationStartup':
        # CodeWarrior addresses the whole block through a local pool symbol.
        # Verify the split and every public BSS address before resolving it.
        from tools.rel_batch import ranges
        spans, = [r for name, r in ranges('.bss') if Path(name).stem == Path(obj).stem]
        (base, limit), = spans
        expected_bss = {name: addr - base for name, (mod, area, addr) in symbols.items()
                        if mod == module and area == 8 and base <= addr < limit}
        names = section(obj, b'.strtab')
        entries = {names[n:].split(b'\0', 1)[0].decode(): (value, size, area)
                   for n, value, size, _, _, area in iter_unpack('>IIIBBH', section(obj, b'.symtab'))}
        origin, _, pool = entries['...bss.0']
        buf = Path(obj).read_bytes()
        table = unpack_from('>I', buf, 32)[0]
        stride, count = unpack_from('>HH', buf, 46)
        if not 0 < pool < count or origin or not expected_bss:
            raise ValueError(f'Invalid BSS pool in {obj}')
        header = unpack_from('>10I', buf, table + stride * pool)
        if header[1] != 8 or header[5] != limit - base:  # SHT_NOBITS
            raise ValueError(f'Wrong BSS section type or size in {obj}')
        for name, offset in expected_bss.items():
            value, size, area = entries[name]
            if area != pool or value != offset or value + size > limit - base:
                raise ValueError(f'Wrong BSS layout for {name} in {obj}')
        symbols = {**symbols, '...bss.0': (module, 8, base)}
    offsets = relocation_offsets()
    remaining = set(offsets[bisect_left(offsets, start):bisect_left(offsets, end)])
    errors = []
    try:
        records = section(obj, b'.rela.text')
    except ValueError:
        records = b''
    if records:
        names = section(obj, b'.strtab')
        table = section(obj, b'.symtab')
    for off, info, addend in iter_unpack('>IIi', records):
        index, offset, length, binding, _, area = unpack_from('>IIIBBH', table, (info >> 8) * 16)
        label = names[index:].split(b'\0', 1)[0].decode()
        pc, kind = start + off, info & 255
        if area == text_index and binding == 2 and kind == 10:  # STB_LOCAL, STT_FUNC, REL24
            if offset + length > len(code) or not 0 <= offset + addend < len(code):
                errors.append(f'{pc:X} local branch target {label} outside .text')
                continue
            mod, slot, value = module, 1, start + offset
        elif label in symbols:
            mod, slot, value = symbols[label]
        else:
            errors.append(f'{pc:X} unknown target {label}')
            continue
        value += addend
        if mod == module and slot == 1 and kind == 10 and pc not in refs:
            displacement = value - pc
            if not -(1 << 25) <= displacement < (1 << 25) or displacement & 3 or off & 3:
                errors.append(f'{pc:X} invalid REL24 displacement')
                continue
            ins = int.from_bytes(actual[off:off+4], 'big')
            if ins & 0xfffffffe != 0x48000000:
                errors.append(f'{pc:X} invalid branch template')
                continue
            actual[off:off+4] = (ins | (displacement & 0x3fffffc)).to_bytes(4, 'big')
            continue
        word = pc & ~3
        ref = refs.get(word)
        # The DOL target is an absolute address, independent of segment numbering.
        if word not in remaining or ref != (mod, slot if mod else ref[1], kind, value, pc % 4):
            errors.append(f'{pc:X} wrong relocation for {label} + {addend:#x}')
        else:
            remaining.remove(word)
    errors.extend(f'{pc:X} missing retail relocation' for pc in sorted(remaining))
    differences = [start+i for i in range(0, max(len(actual), len(expected)), 4)
                   if actual[i:i+4] != expected[i:i+4]]
    return len(actual), differences, errors


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('object', type=Path)
    for arg in ('start', 'end'):
        parser.add_argument(arg, type=lambda value: int(value, 0))
    args = parser.parse_args()
    size, diff, issues = compare(args.object, args.start, args.end)
    print(f'{size}/{args.end-args.start} bytes, {len(diff)} differing words, {len(issues)} relocation issues')
    for pc in diff[:8]:
        print(f'Different word at .text+0x{pc:X}')
    for issue in issues[:8]:
        print(issue)
    raise SystemExit(int(bool(diff or issues)))
