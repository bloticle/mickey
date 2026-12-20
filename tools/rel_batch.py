"""Compare all REL objects built from one or more source files."""
import argparse
from pathlib import Path
import re
from struct import unpack_from, iter_unpack
from functools import cache
from bisect import bisect_left

from tools.rel_diff import compare
from tools.source_groups import source_for


def ranges(section='.text'):
    splits = Path('config/rel-splits.txt').read_text()
    for block in re.split(r'(?m)(?=^\S)', splits):
        if not block.strip() or block.lstrip().startswith('#'):
            continue
        name = block.split(':', 1)[0]
        if name == 'Sections':
            continue
        intervals = re.findall(re.escape(section) + r'\s+start:0x(\w+)\s+end:0x(\w+)', block)
        if intervals:
            yield name, [(int(a, 16), int(b, 16)) for a, b in intervals]


def owner_path(name):
    owner = source_for(name)
    return Path(owner) if owner.startswith('Code/') else Path('src') / owner


def literal_data(area):
    from retail import root, manifest, sha
    name, = [n for n in manifest if n.endswith('.rel')]
    path = root / name
    if sha(path) != manifest[name]['sha256']:
        raise ValueError('Unexpected retail module')
    module = path.read_bytes()
    table, = unpack_from('>I', module, 16)
    index = {'.rodata': 2, '.data': 7}[area]
    off, length = unpack_from('>II', module, table + 8 * index)
    off &= ~1
    return module[off:off + length]


@cache
def writable_offsets():
    from tools.float_properties import descriptor_data
    return sorted(descriptor_data()[1])


def verify_writable(obj, start, end):
    """Check pointer targets as well as the zero-filled bytes at their sites."""
    from check_rel import section
    from tools.float_properties import descriptor_data
    from tools.rel_diff import reference
    module, _, _, symbols = reference()
    pointers = descriptor_data()[1]
    offsets = writable_offsets()
    pending = set(offsets[bisect_left(offsets, start):bisect_left(offsets, end)])
    names = section(obj, b'.strtab')
    entries = []
    for index, value, size, info, _, area in iter_unpack('>IIIBBH', section(obj, b'.symtab')):
        name = names[index:].split(b'\0', 1)[0].decode()
        entries.append(name)
        if area and info == 0x11 and name.startswith('lbl_1_data_'):
            if symbols.get(name) != (module, 7, start + value) or start + value + size > end:
                return f'Incorrect writable symbol placement for {name}'
    try:
        records = section(obj, b'.rela.data')
    except ValueError:
        records = b''
    for offset, info, addend in iter_unpack('>IIi', records):
        label = entries[info >> 8]
        if label not in symbols:
            return f'Unknown writable relocation target {label}'
        target, area, address = symbols[label]
        site = start + offset
        # DOL .text is section 4 in the module import records. The symbol
        # reader uses the REL .text index (1) for both address spaces.
        if target == 0 and area == 1:
            area = 4
        expected = (target, area, info & 255, address + addend, 0)
        if site not in pending or pointers[site] != expected:
            return f'Incorrect relocation at .data+{site:X} to {label}'
        pending.remove(site)
    if pending:
        return f'Missing relocation at .data+{min(pending):X}'


def check(sources):
    requested = {Path(src).resolve() for src in sources}
    seen = set()
    failed = matched = total = 0
    for name, intervals in ranges():
        path = owner_path(name).resolve()
        if path not in requested:
            continue
        seen.add(path)
        obj = Path('build') / (Path(name).stem + '.o')
        if not path.is_file() or len(intervals) != 1 or not obj.is_file():
            print(f'{name} needs source, a built object and a single .text interval')
            failed += 1
            continue
        start, end = intervals[0]
        size, diff, issues = compare(obj, start, end)
        if size != end - start or diff or issues:
            failed += 1
            print(f'{name} at 0x{start:X} has {size}/{end-start} bytes, '
                  f'{len(diff)} different words and {len(issues)} relocation issues')
            if diff:
                print(f'  First difference at 0x{diff[0]:X}')
            if issues:
                print('  ' + issues[0])
        else:
            matched += 1
            total += size
    from check_rel import section
    totals = {'.rodata': 0, '.data': 0}
    for area in totals:
        retail = literal_data(area)
        for name, intervals in ranges(area):
            path = owner_path(name).resolve()
            if path not in requested:
                continue
            seen.add(path)
            obj = Path('build') / (Path(name).stem + '.o')
            if not path.is_file() or len(intervals) != 1 or not obj.is_file():
                print(f'{name} needs source, a built object and a single {area} interval')
                failed += 1
                continue
            start, end = intervals[0]
            actual = section(obj, area.encode())
            if area == '.data':
                issue = verify_writable(obj, start, end)
                if issue:
                    print(f'{name} {issue}')
                    failed += 1
                    continue
            if not 0 <= start < end <= len(retail) or actual != retail[start:end]:
                print(f'{name} {area} differs from retail at range {start:X}..{end:X}')
                failed += 1
            else:
                matched += 1
                totals[area] += len(actual)
    for path in sorted(requested - seen):
        print(f'No REL split found for {path.name}')
        failed += 1
    print(f'{matched} matching objects, {total:,} text bytes, {totals[".rodata"]:,} read-only bytes, {totals[".data"]:,} writable bytes, {failed} failures')
    return matched > 0 and failed == 0


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sources', nargs='*', type=Path)
    parser.add_argument('--all', action='store_true', help='check every explicit REL split')
    args = parser.parse_args()
    if args.all == bool(args.sources):
        parser.error('choose --all or specify source files')
    sources = {owner_path(name) for area in ('.text', '.rodata', '.data') for name, _ in ranges(area)} if args.all else args.sources
    raise SystemExit(int(not check(sources)))
