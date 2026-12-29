"""Registry of recovered ranges, one JSON file per work area.

Each file in config/recovered maps a source to the retail ranges it reproduces, so
independent recovery work never edits the shared split or binding files by hand:

    {"Code/Engine/Containers/Foo.cpp": {
        "module": "rel",
        "flags": ["-opt", "noprop"],
        "pool": "lbl_1_rodata_780",
        "defines": {"Release": "fn_8000B8A4"},
        "units": {
            "FooInsert_1234": {"start": "0x1234", "end": "0x1300",
                               "flags": [], "defines": {"Insert": "fn_1_1234"}}}}}

"module" is "rel" (.text offsets) or "dol" (addresses).  "flags" and "pool" are
optional.  Unit names must be unique across the project.  A source may emit only
.text unless a compiler constant is registered in tools.literal_exports.

    python -m tools.recovered check config/recovered/foo.json    compile and compare
    python -m tools.recovered check config/recovered/foo.json --unit FooInsert_1234
    python -m tools.recovered integrate                          register passing ranges
"""
import argparse
from bisect import bisect_right
from concurrent.futures import ThreadPoolExecutor
from functools import cache
import json
import re
import subprocess
from pathlib import Path
from struct import iter_unpack, unpack_from

REGISTRY = Path('config/recovered')
SPLITS = {'rel': Path('config/rel-splits.txt'), 'dol': Path('config/splits.txt')}
BASE_FLAGS = ['-i', 'Code/Engine', '-sdata', '0', '-sdata2', '0']


def load(paths=None):
    """Return {unit: row} with the source, module and final compiler flags resolved."""
    units = {}
    for path in sorted(REGISTRY.glob('*.json')) if paths is None else map(Path, paths):
        for source, group in json.loads(path.read_text()).items():
            for name, row in group['units'].items():
                if name in units:
                    raise ValueError(f'Duplicate recovered unit {name} in {path}')
                defines = {**group.get('defines', {}), **row.get('defines', {})}
                options = [*group.get('flags', []), *row.get('flags', [])]
                if '-func_align' not in options:
                    options += ['-func_align', '4']  # -O4,s resets the alignment to 16
                units[name] = dict(
                    source=source, module=group['module'], pool=group.get('pool'), registry=str(path),
                    start=int(row['start'], 16), end=int(row['end'], 16),
                    flags=[*BASE_FLAGS, '-i', str(Path(source).parent), *options,
                           *(f'-D{k}={v}' for k, v in defines.items())])
    return units


@cache
def registered():
    return load()


def split_name(unit, row):
    return f"{Path(row['source']).parent.as_posix()}/{unit}.cpp"


def staged_source(row):
    if not row['pool']:
        return row['source']
    from tools.string_pools import prepare
    return prepare({row['source']: row['pool']})[row['source']]


@cache
def dol_symbols():
    text = Path('config/symbols.txt').read_text()
    return {name: int(addr, 16) for name, addr in
            re.findall(r'^(\S+) = \.\w+:0x([0-9A-Fa-f]+);', text, re.M)}


@cache
def small_data_bases():
    """Read r2 and r13 from the retail register setup (lis/ori pairs)."""
    from tools.check_tu import dol_slice
    code = dol_slice(0x80006400, 0x300)
    bases = {}
    for off in range(0, len(code) - 4, 4):
        high, low = unpack_from('>II', code, off)
        for reg in (2, 13):
            if high >> 16 == 0x3C00 | reg << 5 and low >> 16 == 0x6000 | reg << 5 | reg:
                bases.setdefault(reg, (high & 0xFFFF) << 16 | low & 0xFFFF)
    return bases


def compare_dol(obj, start, end):
    """Resolve every relocation to its final address and compare whole words."""
    from check_rel import section
    from tools.check_tu import dol_slice
    code = bytearray(section(obj, b'.text'))
    retail = dol_slice(start, end - start)
    symbols, errors = dol_symbols(), []
    try:
        records = section(obj, b'.rela.text')
    except ValueError:
        records = b''
    names, table = section(obj, b'.strtab'), section(obj, b'.symtab')
    for off, info, addend in iter_unpack('>IIi', records):
        index = unpack_from('>I', table, (info >> 8) * 16)[0]
        label = names[index:].split(b'\0', 1)[0].decode()
        kind = info & 255
        if label not in symbols:
            errors.append(f'{start + off:X} unknown target {label}')
            continue
        target = symbols[label] + addend
        at = off & ~3
        word = int.from_bytes(code[at:at + 4], 'big')
        if kind == 10:
            word = word & ~0x03FFFFFC | (target - start - off) & 0x03FFFFFC
        elif kind == 11:
            word = word & ~0xFFFC | (target - start - off) & 0xFFFC
        elif kind in (4, 5, 6):
            half = {4: target, 5: target >> 16, 6: (target + 0x8000) >> 16}[kind] & 0xFFFF
            word = word & ~0xFFFF | half
        elif kind == 109:
            for reg, base in small_data_bases().items():
                if -0x8000 <= target - base < 0x8000:
                    word = word & ~0x1FFFFF | reg << 16 | (target - base) & 0xFFFF
                    break
            else:
                errors.append(f'{start + off:X} {label} is outside small data')
                continue
        elif kind == 1:
            word = target & 0xFFFFFFFF
        else:
            errors.append(f'{start + off:X} unsupported relocation type {kind}')
            continue
        code[at:at + 4] = word.to_bytes(4, 'big')
    differences = [start + i for i in range(0, max(len(code), len(retail)), 4)
                   if code[i:i + 4] != retail[i:i + 4]]
    return len(code), differences, errors


def stray_sections(obj, start):
    """Sections or alignment that would change the linked layout."""
    data = Path(obj).read_bytes()
    table = unpack_from('>I', data, 32)[0]
    stride, count, names_at = unpack_from('>HHH', data, 46)
    heads = [unpack_from('>10I', data, table + i * stride) for i in range(count)]
    base = heads[names_at][4]
    label = lambda n: data[base + n:].split(b'\0', 1)[0].decode()
    stray = [label(h[0]) for h in heads if h[2] & 2 and h[5] and label(h[0]) != '.text']
    code = [h for h in heads if label(h[0]) == '.text' and h[5]]
    if any(start % h[8] for h in code):
        stray.append('.text with the wrong alignment')
    return stray


def has_code(obj):
    from check_rel import section
    try:
        return bool(section(obj, b'.text'))
    except ValueError:
        return False


def startup_symbol(obj):
    """Return the initializer whose .ctors entry belongs to this split unit, if any."""
    from check_rel import section
    try:
        records = section(obj, b'.rela.ctors')
    except ValueError:
        return None
    (_, info, addend), = iter_unpack('>IIi', records)
    if addend:
        raise ValueError(f'Unexpected start-up entry in {obj}')
    name = unpack_from('>I', section(obj, b'.symtab'), (info >> 8) * 16)[0]
    return section(obj, b'.strtab')[name:].split(b'\0', 1)[0].decode()


def startup_job(unit, out):
    """Compile the start-up entry separately so it links right after its function."""
    symbol = unit['object'] and startup_symbol(unit['object'])
    return symbol and ('src/startup_entry.cpp', out.removesuffix('.o') + '_entry.o', '-DStartupFunction=' + symbol,
                       '-DstartupEntry=startup_' + symbol)


def compare_unit(item):
    from tools.rel_diff import compare
    unit, row, source = item
    out = Path('build/recovered') / (unit + '.o')
    command = [Path('local/Wii/1.3/mwcceppc.exe'), '-proc', 'gekko', '-O4,p', '-func_align', '4', '-fp', 'hard',
               '-Cpp_exceptions', 'off', '-RTTI', 'off', '-i', str(Path('Code/Engine')), *row['flags'],
               '-c', source, '-o', out]
    out.unlink(missing_ok=True)
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode or not out.exists():
        return unit, False, (result.stdout + result.stderr).strip()[-900:]
    if not has_code(out):
        return unit, False, 'emits no code'
    from tools.literal_exports import EXPORTS
    stray = stray_sections(out, row['start'])
    if row['module'] == 'rel' and unit in EXPORTS and '.rodata' in stray:
        stray.remove('.rodata')
    if stray:
        return unit, False, 'emits ' + ', '.join(stray)
    if row['module'] == 'rel':
        size, diff, issues = compare(out, row['start'], row['end'], staged=True)
    else:
        size, diff, issues = compare_dol(out, row['start'], row['end'])
    if size != row['end'] - row['start'] or diff or issues:
        detail = f"{size}/{row['end'] - row['start']} bytes, {len(diff)} different words, {len(issues)} relocation issues"
        return unit, False, '; '.join([detail, *(f'word at {pc:X}' for pc in diff[:4]), *issues[:3]])
    return unit, True, ''


def layout_errors(units):
    """Reject ranges that overlap other source or cut through a function."""
    from tools.clusters import symbol_table
    errors = {}
    for module in SPLITS:
        rows = sorted((row['start'], row['end'], unit) for unit, row in units.items() if row['module'] == module)
        if not rows:
            continue
        functions = symbol_table(module)
        starts = [f[0] for f in functions]
        ends = {f[0] + f[1] for f in functions}
        owned = other_ranges(module, {split_name(unit, units[unit]) for _, _, unit in rows})
        firsts = [lo for lo, _ in owned]
        previous = 0, ''
        for start, end, unit in rows:
            if start < previous[0]:
                errors[unit] = f'overlaps {previous[1]}'
            at = bisect_right(starts, start) - 1
            if at < 0 or starts[at] != start:
                errors[unit] = f'0x{start:X} does not begin a function'
            elif end not in ends and end not in starts:
                errors[unit] = f'0x{end:X} does not end a function'
            at = bisect_right(firsts, end - 1) - 1
            if at >= 0 and owned[at][1] > start:
                errors[unit] = f'overlaps existing source at 0x{owned[at][0]:X}'
            previous = max(previous, (end, unit))
    return errors


def other_ranges(module, own):
    ranges = []
    for block in re.split(r'(?m)(?=^\S)', SPLITS[module].read_text()):
        name = block.split(':', 1)[0]
        if name == 'Sections' or name in own:
            continue
        ranges += [(int(a, 16), int(b, 16)) for a, b in
                   re.findall(r'^\s+\.text\s+start:0x(\w+)\s+end:0x(\w+)', block, re.M)]
    return sorted(ranges)


def check(paths=None, only=None, workers=4):
    units = load(paths)
    if only:
        units = {name: row for name, row in units.items() if name in only}
    errors = layout_errors(units)
    Path('build/recovered').mkdir(parents=True, exist_ok=True)
    sources = {row['source']: staged_source(row) for row in units.values()}
    with ThreadPoolExecutor(workers) as pool:
        results = list(pool.map(compare_unit, [(unit, row, sources[row['source']]) for unit, row in units.items()]))
    passed = {}
    for unit, ok, detail in results:
        if ok and unit not in errors:
            passed[unit] = units[unit]
        else:
            print(f'FAIL {unit}: {errors.get(unit, detail)}')
    size = sum(row['end'] - row['start'] for row in passed.values())
    print(f'{len(passed)}/{len(units)} units match, {size:,} bytes')
    return units, passed


def rel_export_errors(units, directory=Path('build/recovered')):
    """Check incoming references too. Matching instructions can still export the wrong name."""
    if not any(row['module'] == 'rel' for row in units.values()):
        return
    from check_rel import section
    from tools.rel_diff import reference
    module, _, _, symbols = reference()
    expected = {}
    for name, (owner, slot, address) in symbols.items():
        if owner == module and slot == 1:
            expected.setdefault(address, set()).add(name)
    for unit, row in units.items():
        if row['module'] != 'rel':
            continue
        obj = directory / (unit + '.o')
        strings = section(obj, b'.strtab')
        exports = {row['start']: set()}
        for n, offset, _, info, _, area in iter_unpack('>IIIBBH', section(obj, b'.symtab')):
            if not area or info not in (0x12, 0x22):  # defined global or weak function
                continue
            name = strings[n:].split(b'\0', 1)[0].decode()
            exports.setdefault(row['start'] + offset, set()).add(name)
        for address, names in exports.items():
            labels = expected.get(address)
            if labels and names.isdisjoint(labels):
                yield f'{unit} at {address:X} exports {sorted(names)}, expected one of {sorted(labels)}'


def integrate(paths=None, workers=4):
    from tools.literal_exports import EXPORTS
    all_units = load()
    units, passed = check(paths, workers=workers)
    if len(passed) != len(units):
        raise SystemExit('Remove or fix the failing units first')
    errors = list(rel_export_errors(passed))
    if errors:
        raise SystemExit('\n'.join(errors))
    target_units = all_units if paths is None else units
    for module, path in SPLITS.items():
        text = path.read_text()
        own = {split_name(unit, row): row for unit, row in target_units.items() if row['module'] == module}
        blocks = [block for block in re.split(r'(?m)(?=^\S)', text)
                  if block.split(':', 1)[0] not in own]
        body = ''.join(blocks).rstrip('\n') + '\n'
        for name, row in sorted(own.items(), key=lambda item: item[1]['start']):
            body += f"\n{name}:\n    .text start:0x{row['start']:08X} end:0x{row['end']:08X}\n"
            if module == 'rel' and Path(name).stem in EXPORTS:
                address, size = EXPORTS[Path(name).stem]
                body += f"    .rodata start:0x{address:08X} end:0x{address + size:08X}\n"
        if body != text:
            path.write_text(body, newline='\n')
    print('Registered. Run python rebuild.py to link and verify.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('command', choices=['check', 'integrate'])
    parser.add_argument('paths', nargs='*')
    parser.add_argument('--unit', action='append')
    parser.add_argument('--workers', type=int, default=2)
    args = parser.parse_args()
    if args.command == 'integrate':
        integrate(args.paths or None, args.workers)
    else:
        units, passed = check(args.paths or None, args.unit, args.workers)
        raise SystemExit(len(units) != len(passed) or not units)
