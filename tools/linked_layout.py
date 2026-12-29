"""Verify the SEME4Q linked memory layout against the hash-checked Wii images."""
from collections import Counter
from pathlib import Path
import re
from struct import iter_unpack, pack, unpack_from
from typing import NamedTuple

from retail import manifest, verify


class Region(NamedTuple):
    name: str
    address: int
    size: int
    alignment: int


# Order of the startup copy table, paired with DOL header slots.
COPY = (('.init', 0), ('extab', 7), ('extabindex', 8), ('.text', 1),
        ('.ctors', 9), ('.dtors', 10), ('.rodata', 11), ('.data', 12),
        ('.sdata', 13), ('.sdata2', 14))
CLEAR = ('.sbss', '.sbss2', '.bss')


def elf_sections(data, file_type):
    """Read the big-endian ELF32 section table without treating NOBITS as file data."""
    if data[:7] != b'\x7fELF\x01\x02\x01' or unpack_from('>HH', data, 16) != (file_type, 20):
        raise ValueError('Expected a Wii PowerPC ELF32 link')
    offset, = unpack_from('>I', data, 32)
    stride, count, strings = unpack_from('>HHH', data, 46)
    if stride != 40 or strings >= count or offset + stride * count > len(data):
        raise ValueError('Invalid ELF section table')
    headers = list(iter_unpack('>10I', data[offset:offset + stride * count]))
    start, length = headers[strings][4:6]
    names = data[start:start + length]
    regions = {}
    for index, (pos, kind, flags, address, off, size, _, _, align, _) in enumerate(headers):
        if not (flags & 2 and size):
            continue
        name = names[pos:names.index(b'\0', pos)].decode('ascii')
        if name in regions or not align or align & (align - 1) or address % align:
            raise ValueError(f'Invalid linked section {name}')
        if kind != 8 and off + size > len(data):
            raise ValueError(f'Truncated section {name}')
        regions[name] = (Region(name, address, size, align), kind, index, off)
    return regions


def check_dol(elf, dol):
    sections = elf_sections(elf, 2)
    if sections.keys() != set(CLEAR).union(name for name, _ in COPY):
        raise ValueError('Unexpected DOL allocated section set')
    header = unpack_from('>56I', dol)
    copied = bytearray()
    for name, slot in COPY:
        region, kind, _, offset = sections[name]
        start, address, size = (header[slot + n] for n in (0, 18, 36))
        if kind != 1 or region.address != address or ((region.size + 31) & ~31) != size:
            raise ValueError(f'DOL slot {slot} disagrees with linked {name}')
        if dol[start:start + region.size] != elf[offset:offset + region.size]:
            raise ValueError(f'DOL contents differ from linked {name}')
        copied.extend(pack('>III', address, address, region.size))
    copied.extend(bytes(12))

    cleared = []
    for name in CLEAR:
        region, kind, _, _ = sections[name]
        if kind != 8:
            raise ValueError(f'{name} is not SHT_NOBITS')
        cleared.append(region)
    start, size = header[54:56]
    if cleared[0].address != start or cleared[-1].address + cleared[-1].size != start + size:
        raise ValueError('DOL BSS envelope differs from linked addresses')

    # The DOL header spans initialized .sdata2 as well. Only these three ranges
    # are zeroed by __init_data. Both tables end with a null entry.
    zeroed = b''.join(pack('>II', r.address, r.size) for r in cleared) + bytes(8)
    init_end = header[0] + sections['.init'][0].size
    if dol[init_end - len(zeroed):init_end] != zeroed:
        raise ValueError('Linked BSS disagrees with _bss_init_info')
    copy_end = init_end - len(zeroed)
    if dol[copy_end - len(copied):copy_end] != copied:
        raise ValueError('Linked sections disagree with _rom_copy_info')
    return cleared


def check_rel(plf, rel):
    sections = elf_sections(plf, 1)
    if {name for name, (_, kind, _, _) in sections.items() if kind == 8} != {'.bss'}:
        raise ValueError('Expected one REL BSS section')
    region, _, slot, _ = sections['.bss']
    count, table = unpack_from('>II', rel, 12)
    size, = unpack_from('>I', rel, 32)
    alignment, = unpack_from('>I', rel, 68)
    memory = []
    for index in range(count):
        offset, length = unpack_from('>II', rel, table + index * 8)
        if offset == 0 and length:
            memory.append((index, length))
    if memory != [(slot, size)] or (region.address, region.size, region.alignment) != (0, size, alignment):
        raise ValueError('REL BSS slot, offset, size or alignment disagrees with PLF')
    return region


def source_storage(splits, sources, regions):
    """Count object reservations inside assigned ranges, without split padding."""
    layout = {r.name: r for r in regions}
    totals = Counter()
    seen = set()
    spans = []
    for line in splits.splitlines():
        if line.endswith(':'):
            name = line[:-1]
        match = re.fullmatch(r'\s+(\.s?bss2?) start:0x(\w+) end:0x(\w+)', line)
        if not match:
            continue
        area, lo, hi = match[1], int(match[2], 16), int(match[3], 16)
        region = layout[area]
        if (name, area) in seen or not region.address <= lo < hi <= region.address + region.size:
            raise ValueError(f'Invalid {area} assignment for {name}')
        obj = sources[name]
        reserved, kind, _, _ = elf_sections(obj.read_bytes(), 1)[area]
        if kind != 8 or reserved.size > hi - lo or lo % reserved.alignment:
            raise ValueError(f'Invalid {area} reservation in {obj}')
        seen.add((name, area))
        spans.append((lo, hi))
        totals[area] += reserved.size
    spans.sort()
    if any(a[1] > b[0] for a, b in zip(spans, spans[1:])):
        raise ValueError('Overlapping BSS assignments')
    return totals


def verify_layout(build=Path('build')):
    outputs = build / 'SEME4Q'
    if verify(outputs):
        raise ValueError('Layout comparison requires matching retail hashes')
    target, = [Path(name) for name in manifest if name.endswith('.rel')]
    dol = check_dol((build / 'main.elf').read_bytes(), (outputs / 'sys/main.dol').read_bytes())
    rel = check_rel((build / target.with_suffix('.plf').name).read_bytes(), (outputs / target).read_bytes())
    return dol, rel


if __name__ == '__main__':
    dol, rel = verify_layout()
    for area in dol:
        print(f'DOL {area.name} 0x{area.address:08X} {area.size:,} bytes')
    print(f'REL {rel.name} +0x{rel.address:X} {rel.size:,} bytes, alignment {rel.alignment}')
