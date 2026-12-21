"""Generate -D name=symbol bindings for recovered SDK TUs by pairing global
function definitions (source order) with symbols.txt entries (address order)."""
import re, json, sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
syms = {}
for l in (root/'config/symbols.txt').read_text().splitlines():
    m = re.match(r'(\w+) = \.text:0x([0-9A-F]+); // type:function', l)
    if m: syms[int(m.group(2),16)] = m.group(1)

splits = (root/'config/splits.txt').read_text().replace('\r\n','\n')
ranges = {}
for m in re.finditer(r'^(Code/ThirdParty/\S+\.c):\n((?:[ \t]+.*\n)+)', splits, re.M):
    t = re.search(r'\.text start:0x([0-9A-F]+) end:0x([0-9A-F]+)', m.group(2))
    if t: ranges[m.group(1)] = (int(t.group(1),16), int(t.group(2),16))

fdef = re.compile(r'^(?!static|extern|typedef|#|return|else)[A-Za-z_][\w \*]*?[\s\*](\w+)\s*\([^;{]*\)\s*\{', re.M)
out = {}
print(len(syms), len(ranges), file=sys.stderr)
for tu, (lo, hi) in ranges.items():
    if not any(k in tu for k in sys.argv[1:] or ['']): continue
    src = re.sub(r'/\*.*?\*/', '', (root/tu).read_text(), flags=re.S)
    names = [m.group(1) for m in fdef.finditer(src) if not src[max(0,m.start()-0):m.start()].endswith('static ')]
    addrs = sorted(a for a in syms if lo <= a < hi)
    if len(names) != len(addrs):
        print('MISMATCH', tu, len(names), len(addrs), file=sys.stderr); continue
    for n, a in zip(names, addrs):
        s = syms[a]
        if s != n: out[n] = s
(root/'config/sdk_bindings.json').write_text(json.dumps(out, indent=1))
print(len(out), 'bindings')
