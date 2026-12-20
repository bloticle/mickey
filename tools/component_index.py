"""Trace exact gameplay name literals to retail REL PowerPC address calculations."""
from pathlib import Path
import hashlib
import json
import re
import struct

ROOT = Path(__file__).resolve().parents[1]
REPORT = ROOT / 'docs/component-index.md'
QUEUE = ROOT / 'build/gameplay-workers/queue.json'


def names():
    if QUEUE.exists():
        return [(r['worker'], r['component']) for r in json.loads(QUEUE.read_text())]
    # Preserve reproducibility when the ignored worker queue is absent.
    return re.findall(r'^\| (\d+) \| (\w+) \|', REPORT.read_text(encoding='utf-8'), re.M)


def sections(data, reference_section=1):
    module, _, _, count, table = struct.unpack_from('>5I', data)
    def body(i):
        pos, length = struct.unpack_from('>2I', data, table + 8*i)
        start = pos & ~1
        return data[start:start+length]
    text, pool = body(1), body(2)
    imports, size = struct.unpack_from('>II', data, 40)
    refs = {}
    for entry in range(imports, imports+size, 8):
        target, pos = struct.unpack_from('>II', data, entry)
        source = None
        while True:
            step, kind, slot, addend = struct.unpack_from('>HBBI', data, pos)
            pos += 8
            if kind == 203:
                break
            if kind == 202:
                source, at = slot, 0
                continue
            at += step
            if source == reference_section and kind not in (0, 201):
                refs[at & ~3] = (target, slot, kind, addend, at % 4)
    return module, text, pool, refs


def trace(data, labels):
    module, text, pool, refs = sections(data)
    literals = {m.start(): m[0].decode() for m in re.finditer(
        rb'(?<![^\x00])[a-zA-Z_]\w*(?=\x00)', pool) if m[0].decode() in labels}
    words = [w for w, in struct.iter_unpack('>I', text)]
    hits = {name: [] for name in labels}
    for hi, (target, slot, kind, base, field) in sorted(refs.items()):
        ins = words[hi//4]
        if (target, slot, kind, field) != (module, 2, 6, 2) or ins & 0xfc1fffff != 0x3c000000:
            continue
        reg = (ins >> 21) & 31
        lo = None
        # Follow one register on a straight-line path. Stop on unmodelled instructions.
        for pc in range(hi+4, min(hi+100, len(text)), 4):
            w = words[pc//4]
            op, dest, src = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            if op == 14 and src == reg and reg:
                if lo is None and refs.get(pc) == (module, 2, 4, base, 2):
                    lo, reg = pc, dest
                    if base in literals:
                        hits[literals[base]].append((hi, lo, None, base, base))
                    continue
                if lo is not None and pc not in refs:
                    addr = base + ((w & 65535) ^ 32768) - 32768
                    if addr in literals:
                        hits[literals[addr]].append((hi, lo, pc, base, addr))
            if op in (10, 11, 36, 38, 44, 52, 54) or w == 0x60000000:
                continue
            if op not in (14, 15, 32, 34, 40, 42) or dest == reg:
                break
    return literals, hits


def main():
    manifest = json.loads((ROOT/'targets.json').read_text())['targets']
    path, spec = next((p,s) for p,s in manifest.items() if p.endswith('.rel'))
    data = (ROOT/'orig/SEME4Q'/path).read_bytes()
    if hashlib.sha256(data).hexdigest() != spec['sha256']:
        raise ValueError('Retail REL hash mismatch')
    rows = names()
    if not rows:
        raise ValueError('No gameplay queue')
    control = 'PaintThinnerCounterComponent'
    literals, hits = trace(data, {control} | {n for _, n in rows})
    if (0x3620e4, 0x3620ec, 0x3620f0, 0x21628, 0x22ca2) not in hits[control]:
        raise ValueError('PaintThinnerCounterComponent control failed')
    confirmed = sum(bool(hits[n]) for _, n in rows)
    out = ['# Gameplay component name references', '',
           f'{confirmed} of {len(rows)} queued names have verified address calculations in the retail SEME4Q REL. '
           'The names are candidate labels. A reference alone does not establish the enclosing function’s class or source file.', '',
           'Run `python tools/component_index.py` to regenerate. The script uses the worker queue when present and otherwise reuses the names in this table. '
           'All offsets are hexadecimal and relative to their respective sections. Each verified row follows a matching self-relocated HA/LO pair to section 2 and an exact NUL-delimited string. '
           'The final addi is omitted for a direct reference. The table shows the first observed calculation and the number of supported sites. '
           'The scan stops at branches, unknown instructions and register overwrites. Unresolved rows may still have other references.', '',
           '| Worker | Candidate | Evidence | .text lis / addi / final addi | .rodata base → literal | Sites |',
           '|---|---|---|---|---|---:|']
    for worker, name in rows:
        sites = hits[name]
        if sites:
            hi, lo, pc, base, addr = sites[0]
            status = 'Verified address'
            code = f'{hi:06X} / {lo:06X}' + (f' / {pc:06X}' if pc else '')
            source = f'{base:05X} → {addr:05X}'
        else:
            status = 'Tentative'
            code = 'Unresolved'
            source = ', '.join(f'{a:05X}' for a,n in literals.items() if n == name) or 'No exact literal'
        out.append(f'| {worker} | {name} | {status} | {code} | {source} | {len(sites)} |')
    REPORT.write_text('\n'.join(out)+'\n', encoding='utf-8')
    print(out[2])


if __name__ == '__main__':
    main()
