"""Read retail assembly and compare it with a recovered unit.

    python -m tools.asm fn_1_A8188 [more symbols]     print retail functions or data objects
    python -m tools.asm --diff FooInsert_1234         diff the last checked object with retail
    python -m tools.asm --xref fn_1_A8188             list unrecovered functions that use a symbol

Run `python -m tools.recovered check` first so --diff has a current object.
"""
import argparse
import difflib
import json
import re
import subprocess
from pathlib import Path

SPLIT = Path('build/integrated')
CACHE = Path('build/asm_index.json')
HEAD = re.compile(r'^\.(?:fn|obj) "?([^",\s]+)"?, ')


def index():
    stamp = Path('build/.splits_sha').read_text().strip()
    if CACHE.exists():
        saved = json.loads(CACHE.read_text())
        if saved['stamp'] == stamp:
            return saved['symbols']
    symbols = {}
    for path in SPLIT.rglob('*.s'):
        for number, line in enumerate(path.read_text(encoding='utf-8', errors='replace').splitlines()):
            match = HEAD.match(line)
            if match:
                symbols[match[1]] = [path.as_posix(), number]
    CACHE.write_text(json.dumps(dict(stamp=stamp, symbols=symbols)))
    return symbols


def body(path, number):
    lines = Path(path).read_text(encoding='utf-8', errors='replace').splitlines()
    end = '.endfn' if lines[number].startswith('.fn') else '.endobj'
    for stop in range(number, len(lines)):
        if lines[stop].startswith(end):
            return lines[number:stop + 1]
    return lines[number:]


def instructions(lines):
    """Drop addresses and rename labels in order so equal code compares equal."""
    names, out = {}, []
    for line in lines:
        line = re.sub(r'^/\*.*?\*/\s*', '    ', line)
        if line.startswith(('.fn', '.endfn', '#')) or not line.strip():
            continue
        out.append(re.sub(r'\.L_\w+', lambda m: names.setdefault(m[0], f'.L{len(names)}'), line))
    return out


def diff(unit):
    from tools.clusters import symbol_table
    from tools.recovered import REGISTRY, load
    # Read only the owning file, so unfinished work elsewhere cannot interfere.
    path, = [p for p in REGISTRY.glob('*.json') if f'"{unit}"' in p.read_text()]
    row = load([path])[unit]
    listing = Path('build/recovered') / (unit + '.s')
    subprocess.run([Path('local/dtk.exe'), 'elf', 'disasm', Path('build/recovered') / (unit + '.o'), listing],
                   check=True, capture_output=True)
    ours = listing.read_text().splitlines()
    ours = ours[next(i for i, line in enumerate(ours) if line.startswith('.fn')):]
    ours = [line for line in ours if not line.startswith(('.text', '.balign', '.section'))]
    symbols, retail = index(), []
    for start, size, name in symbol_table(row['module']):
        if row['start'] <= start < row['end']:
            retail += body(*symbols[name])
    pairs = list(difflib.unified_diff(instructions(retail), instructions(ours), 'retail', 'ours', lineterm='', n=3))
    print('\n'.join(pairs) or 'Same instructions. Any remaining difference is in relocations.')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('symbols', nargs='*')
    parser.add_argument('--diff', metavar='UNIT')
    parser.add_argument('--xref', metavar='SYMBOL')
    args = parser.parse_args()
    if args.diff:
        diff(args.diff)
    if args.xref:
        from tools.clusters import build_index
        for rows in build_index().values():
            for name, row in rows.items():
                sites = [f'+{off:X}' for off, _, symbol, _ in row['refs'] if symbol == args.xref]
                if sites:
                    print(name, f"size {row['size']}", *sites)
    for symbol in args.symbols:
        if symbol not in index():
            print(f'{symbol} not found')
            continue
        # Offsets repeat the address column, so keep one of them to shorten the listing.
        print('\n'.join(re.sub(r'^/\* (\w+) \w+\s+([0-9A-F ]+?)\s*\*/\s*', r'\1  ', line)
                        for line in body(*index()[symbol])))


if __name__ == '__main__':
    main()
