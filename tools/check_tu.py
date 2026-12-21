"""Compile a single C/C++ TU and verify it against retail sys/main.dol or REL.

Usage:
  python tools/check_tu.py <source.c> <lib_profile> <0xTEXT_START> <0xTEXT_END> [extra compiler flags...]
Profiles come from config/flags.json (lua, zlib, msl, rvl_os, rvl_gx, rvl_dvd, rvl_exi, kynapse).
"""
import json, struct, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from retail import root as RETAIL_ROOT

def parse_elf(path):
    d = Path(path).read_bytes()
    shoff = struct.unpack_from('>I', d, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('>HHH', d, 46)
    secs = [struct.unpack_from('>IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    shstr = d[secs[shstrndx][4]:secs[shstrndx][4] + secs[shstrndx][5]]
    out = {}
    for s in secs:
        name = shstr[s[0]:shstr.index(0, s[0])].decode()
        if name in ('.text', '.data', '.rodata', '.bss', '.sdata', '.sdata2', '.sbss') and s[5]:
            out[name] = d[s[4]:s[4] + s[5]] if s[1] != 8 else bytes(s[5])
    rel_text = []
    for s in secs:
        if s[1] == 4:
            name = shstr[s[0]:shstr.index(0, s[0])].decode()
            if name == '.rela.text':
                raw = d[s[4]:s[4] + s[5]]
                for j in range(0, len(raw), 12):
                    off, info, add = struct.unpack_from('>IIi', raw, j)
                    rel_text.append((off, info & 0xFF))
    return out, rel_text

def dol_slice(vaddr, size):
    d = (RETAIL_ROOT / 'sys/main.dol').read_bytes()
    toffs = struct.unpack_from('>7I', d, 0)
    doffs = struct.unpack_from('>11I', d, 28)
    taddrs = struct.unpack_from('>7I', d, 72)
    daddrs = struct.unpack_from('>11I', d, 100)
    tszs = struct.unpack_from('>7I', d, 144)
    dszs = struct.unpack_from('>11I', d, 172)
    for addr, off, sz in list(zip(taddrs, toffs, tszs)) + list(zip(daddrs, doffs, dszs)):
        if sz and addr <= vaddr and vaddr + size <= addr + sz:
            return d[off + (vaddr - addr):off + (vaddr - addr) + size]
    raise ValueError(f'Address 0x{vaddr:08X}..0x{vaddr+size:08X} not in main.dol')

def mask_for_reloc(rtype):
    if rtype == 109:  # R_PPC_EMB_SDA21
        return 0xFFE00000
    if rtype in (10, 11):  # REL24 / REL14
        return 0xFC000003
    if rtype in (4, 5, 6):  # ADDR16_LO/HI/HA
        return 0xFFFF0000
    return 0xFFFFFFFF

def main():
    if len(sys.argv) < 5:
        print(__doc__); sys.exit(2)
    src, profile = sys.argv[1], sys.argv[2]
    lo, hi = int(sys.argv[3], 16), int(sys.argv[4], 16)
    extra = sys.argv[5:]
    cfg = json.loads((ROOT / 'config/flags.json').read_text())[profile]
    import os
    out_obj = ROOT / f'build/_check_tu_{os.getpid()}_{Path(src).stem}.o'
    out_obj.parent.mkdir(exist_ok=True)
    cmd = [str(ROOT / cfg['compiler']), *cfg['flags'], *extra, '-c', src, '-o', str(out_obj)]
    subprocess.run(cmd, check=True)
    secs, rels = parse_elf(out_obj)
    got = secs.get('.text', b'')
    exp_len = hi - lo
    print(f'Sections: ' + ', '.join(f'{k}=0x{len(v):X}' for k, v in secs.items()))
    if len(got) != exp_len:
        print(f'SIZE MISMATCH: expected 0x{exp_len:X} ({exp_len} B), got 0x{len(got):X} ({len(got)} B), delta {len(got)-exp_len:+d}')
    if lo >= 0x80000000:
        ret = dol_slice(lo, min(len(got), exp_len))
        rmap = {off & ~3: rt for off, rt in rels}
        diffs = []
        for off in range(0, min(len(got), len(ret)), 4):
            bw = int.from_bytes(got[off:off+4], 'big')
            rw = int.from_bytes(ret[off:off+4], 'big')
            m = mask_for_reloc(rmap.get(off, 0))
            if (bw & m) != (rw & m):
                diffs.append((lo + off, rw, bw))
        if not diffs and len(got) == exp_len:
            print(f'EXACT MATCH: {exp_len} B, 0 diffs!')
        else:
            print(f'DIFFS: {len(diffs)} words')
            for a, rw, bw in diffs[:16]:
                print(f'  0x{a:08X}: ret={rw:08X} got={bw:08X}')

if __name__ == '__main__':
    main()
