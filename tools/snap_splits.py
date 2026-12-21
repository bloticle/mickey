"""Snap config/splits.txt section end addresses up to enclosing symbol ends in config/symbols.txt."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
syms = {}
for line in (ROOT / 'config/symbols.txt').read_text().splitlines():
    m = re.match(r'\S+\s*=\s*(\.\w+):0x([0-9A-Fa-f]+);\s*//.*?\bsize:0x([0-9A-Fa-f]+)', line)
    if m:
        sec, addr, size = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        syms.setdefault(sec, []).append((addr, addr + size))

def snap_end(sec, start, end):
    for s, e in syms.get(sec, ()):
        if s < end < e and s >= start:
            return e
    return end

splits_path = ROOT / 'config/splits.txt'
lines = splits_path.read_text().splitlines(keepends=True)
changed = 0
for i, line in enumerate(lines):
    m = re.match(r'^([ \t]+)(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)(\r?\n?)$', line)
    if not m:
        continue
    ind, sec, s, e, nl = m.group(1), m.group(2), int(m.group(3), 16), int(m.group(4), 16), m.group(5)
    ne = snap_end(sec, s, e)
    if ne != e:
        print(f'SNAP {sec}: 0x{s:08X}..0x{e:08X} -> 0x{ne:08X}')
        lines[i] = f'{ind}{sec} start:0x{s:08X} end:0x{ne:08X}{nl}'
        changed += 1

if changed:
    splits_path.write_text(''.join(lines))
print(f'Done ({changed} snapped)')
