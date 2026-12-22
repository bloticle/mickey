"""Report REL code-word matches and relocation diagnostics for isolated objects.

Local .text symbols are placed at their retail interval-relative addresses before
checking relocations. This resolves intra-object branches without requiring a
complete REL link. Other relocation issues are reported separately from code
word differences.
"""
import argparse
from pathlib import Path
import re
from struct import unpack_from

from check_rel import section
from tools import rel_diff


def local_text_symbols(obj, start):
    """Return defined object symbols mapped into the retail .text interval."""
    names = section(obj, b'.strtab')
    table = section(obj, b'.symtab')
    result = {}
    for offset in range(0, len(table), 16):
        name_offset, value, _, _, _, area = unpack_from('>IIIBBH', table, offset)
        if name_offset and area == 1:
            name = names[name_offset:].split(b'\0', 1)[0].decode(errors='replace')
            if name:
                result[name] = (rel_diff.reference()[0], 1, start + value)
    return result


def compare(obj, start, end):
    """Compare code with local .text branch targets resolved, then restore refs."""
    original = rel_diff.reference
    module, retail, refs, symbols = original()
    mapped = symbols.copy()
    mapped.update(local_text_symbols(obj, start))
    rel_diff.reference = lambda: (module, retail, refs, mapped)
    try:
        return rel_diff.compare(obj, start, end)
    finally:
        rel_diff.reference = original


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
