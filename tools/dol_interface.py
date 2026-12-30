"""Resolve PowerPC relocations on a comparison copy of each DOL interface object."""
from pathlib import Path
import re
from struct import iter_unpack, unpack_from

from check_rel import section
from rebuild import interface_units
from retail import manifest, root, sha


def intervals():
    for line in Path('config/splits.txt').read_text().splitlines():
        if line.endswith(':'):
            unit = Path(line[:-1]).stem
        match = re.fullmatch(r'\s*(\.\w+) start:0x(\w+) end:0x(\w+)', line)
        if match and unit in interface_units:
            yield unit, match[1], int(match[2], 16), int(match[3], 16)


def resolve(obj, area, address, symbols):
    data = bytearray(section(obj, area.encode()))
    strings = section(obj, b'.strtab')
    table = section(obj, b'.symtab')
    sites = set()
    records = section(obj, ('.rela' + area).encode())
    for off, info, addend in iter_unpack('>IIi', records):
        index, kind = info >> 8, info & 255
        name = unpack_from('>I', table, index * 16)[0]
        label = strings[name:].split(b'\0', 1)[0].decode()
        target = symbols[label] + addend
        width = 4 if kind in (1, 10) else 2
        if off % width or off + width > len(data) or off in sites:
            raise ValueError(f'Invalid relocation site {area}+{off:X}')
        sites.add(off)
        word = int.from_bytes(data[off:off+width], 'big')
        if kind == 10 and area == '.text':
            delta = target - (address + off)
            if word not in (0x48000000, 0x48000001) or delta & 3 or not -(1<<25) <= delta < (1<<25):
                raise ValueError(f'Invalid REL24 branch to {label}')
            value = word | (delta & 0x3FFFFFC)
        elif kind == 1 and area in ('.data', '.rodata') and word == 0:
            value = target
        elif kind in (4, 6) and area == '.text' and word == 0 and off % 4 == 2:
            value = target & 0xFFFF if kind == 4 else ((target + 0x8000) >> 16) & 0xFFFF
        else:
            raise ValueError(f'Unexpected relocation {kind} at {area}+{off:X}')
        data[off:off+width] = value.to_bytes(width, 'big')
    return data, len(sites)


def verify_interface(folder=Path('build')):
    path = root / 'sys/main.dol'
    if sha(path) != manifest['sys/main.dol']['sha256']:
        raise ValueError('Unexpected retail DOL')
    dol = path.read_bytes()
    header = unpack_from('>54I', dol)
    symbols = {name: int(value, 16) for name, value in re.findall(
        r'^(\S+) = \S+:0x(\w+);', Path('config/symbols.txt').read_text(), re.M)}
    totals = {}
    for unit, area, start, end in intervals():
        offset, = [pos + start - base for pos, base, size in zip(header, header[18:], header[36:])
                   if base <= start < end <= base + size]
        actual, count = resolve(folder / (unit + '.o'), area, start, symbols)
        expected = dol[offset:offset+end-start]
        if actual != expected:
            diff = next((i for i, pair in enumerate(zip(actual, expected)) if pair[0] != pair[1]),
                        min(len(actual), len(expected)))
            raise ValueError(f'{unit} {area} differs at 0x{start+diff:08X}')
        totals[unit, area] = len(actual), count
    if {key for key, area in totals if area == '.text'} != interface_units:
        raise ValueError('Missing interface code split')
    return totals


if __name__ == '__main__':
    for (unit, area), (size, count) in verify_interface().items():
        print(f'{unit} {area} matches {size} bytes with {count} relocations')
