"""Report REL code-word matches and relocation diagnostics for isolated objects.

Local .text symbols are placed at their retail interval-relative addresses before
checking relocations. This resolves intra-object branches without requiring a
complete REL link. Other relocation issues are reported separately from code
word differences.
"""
import argparse
from pathlib import Path
import re
from tools.rel_diff import compare


def lua_ranges():
    text = Path('config/rel-splits.txt').read_text()
    pattern = (r'^Code/Engine/Scripting/Lua/([\w]+)\.cpp:\n'
               r'    \.text start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)')
    for name, begin, limit in re.findall(pattern, text, re.M):
        yield name, int(begin, 16), int(limit, 16)


def report(obj, start, end):
    size, differences, issues = compare(obj, start, end)
    expected = end - start
    code_exact = size == expected and not differences
    print(f'{Path(obj).stem}: {size}/{expected} bytes, '
          f'{"exact code" if code_exact else f"{len(differences)} differing words"}, '
          f'{len(issues)} relocation issues')
    for issue in issues[:12]:
        print(f'  relocation: {issue}')
    if len(issues) > 12:
        print(f'  ... {len(issues) - 12} more relocation issues')
    return code_exact, not issues


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('object', nargs='?', type=Path,
                        help='isolated object file to inspect')
    parser.add_argument('start', nargs='?', type=lambda value: int(value, 0))
    parser.add_argument('end', nargs='?', type=lambda value: int(value, 0))
    parser.add_argument('--lua', action='store_true',
                        help='scan Lua split objects under build/')
    args = parser.parse_args()
    if args.lua:
        if args.object or args.start is not None or args.end is not None:
            parser.error('--lua cannot be combined with object/start/end')
        totals = [0, 0, 0, 0]
        for name, start, end in lua_ranges():
            obj = Path('build') / f'{name}.o'
            if not obj.is_file():
                continue
            exact, clean = report(obj, start, end)
            totals[0] += 1
            totals[1] += end - start
            totals[2] += int(exact)
            totals[3] += (end - start) if exact else 0
        print(f'Lua total: {totals[2]}/{totals[0]} objects, '
              f'{totals[3]}/{totals[1]} code bytes exact')
        return
    if args.object is None or args.start is None or args.end is None:
        parser.error('provide object start end or use --lua')
    exact, clean = report(args.object, args.start, args.end)
    raise SystemExit(int(not (exact and clean)))


if __name__ == '__main__':
    main()
