"""Compare all REL objects built from one or more source files."""
import argparse
from pathlib import Path
import re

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
    data_size = 0
    for name, intervals in ranges('.rodata'):
        path = owner_path(name).resolve()
        if path not in requested:
            continue
        seen.add(path)
        from check_rel import section
        from tools.float_properties import descriptor_data
        obj = Path('build') / (Path(name).stem + '.o')
        if not path.is_file() or len(intervals) != 1 or not obj.is_file():
            print(f'{name} needs source, a built object and a single .rodata interval')
            failed += 1
            continue
        start, end = intervals[0]
        actual = section(obj, b'.rodata')
        if actual != descriptor_data()[0][start:end]:
            print(f'{name} .rodata differs from retail at range {start:X}..{end:X}')
            failed += 1
        else:
            matched += 1
            data_size += len(actual)
    for path in sorted(requested - seen):
        print(f'No REL split found for {path.name}')
        failed += 1
    print(f'{matched} matching objects, {total:,} text bytes, {data_size:,} read-only data bytes, {failed} failures')
    return matched > 0 and failed == 0


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sources', nargs='*', type=Path)
    parser.add_argument('--all', action='store_true', help='check every explicit REL split')
    args = parser.parse_args()
    if args.all == bool(args.sources):
        parser.error('choose --all or specify source files')
    sources = {owner_path(name) for area in ('.text', '.rodata') for name, _ in ranges(area)} if args.all else args.sources
    raise SystemExit(int(not check(sources)))
