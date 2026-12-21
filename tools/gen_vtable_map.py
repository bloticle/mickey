"""Scan sys/main.dol and files/MickeyF213923.213924.rel for C++ vtables (runs of >=3 code pointers).

Outputs summary counts and top large vtable regions so large middleware blocks
(Gamebryo, Havok, Wwise, Scaleform GFx, Kynapse) can be batch-scaffolded.
"""
import struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from retail import root as RETAIL_ROOT

def scan_dol():
    d = (RETAIL_ROOT / 'sys/main.dol').read_bytes()
    toffs = struct.unpack_from('>7I', d, 0)
    doffs = struct.unpack_from('>11I', d, 28)
    taddrs = struct.unpack_from('>7I', d, 72)
    daddrs = struct.unpack_from('>11I', d, 100)
    tszs = struct.unpack_from('>7I', d, 144)
    dszs = struct.unpack_from('>11I', d, 172)
    tlo, thi = 0x80006AE0, 0x8064A5A0
    # Scan .data (section 12: 0x8069EBA0, off 0x69AC80, sz 0x5D980)
    for addr, off, sz in zip(daddrs, doffs, dszs):
        if addr != 0x8069EBA0:
            continue
        blob = d[off:off + sz]
        vtables = []
        i = 0
        while i + 12 <= len(blob):
            # Look for >=3 consecutive valid .text pointers aligned to 4
            j = i
            while j + 4 <= len(blob):
                w = struct.unpack_from('>I', blob, j)[0]
                if tlo <= w < thi and (w & 3) == 0:
                    j += 4
                else:
                    break
            cnt = (j - i) // 4
            if cnt >= 3:
                vtables.append((addr + i, cnt, struct.unpack_from('>I', blob, i)[0]))
                i = j
            else:
                i += 4
        print(f'DOL .data vtable candidates (>=3 slots): {len(vtables)} total, {sum(c for _,c,_ in vtables)} method slots')
        # Bucket by target .text region (0x40000 = 256 KB)
        buckets = {}
        for va, cnt, first in vtables:
            b = first & ~0x3FFFF
            buckets[b] = buckets.get(b, 0) + cnt
        print('Top .text 256KB regions by vtable method slot count:')
        for b, cnt in sorted(buckets.items(), key=lambda x: -x[1])[:12]:
            print(f'  0x{b:08X}..0x{b+0x40000:08X}: {cnt:5d} slots')

if __name__ == '__main__':
    scan_dol()
