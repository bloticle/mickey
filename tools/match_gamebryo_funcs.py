"""Parallel automated Gamebryo 2.6 -> retail main.dol function matcher.

Compiles Gamebryo 2.6 CoreLibs/*.cpp with Wii MWCC 1.3 across 12 workers and
matches every emitted .text function against retail main.dol using both exact
bytes and reloc-masked PPC instruction words (>= 16 B).

Usage:
    python tools/match_gamebryo_funcs.py NiMain [NiAnimation ...]
    python tools/match_gamebryo_funcs.py ALL
"""
import collections
import concurrent.futures
import json
import re
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match_gamebryo_bulk as gb_bulk

DOL_PATH = ROOT / "orig/SEME4Q/sys/main.dol"


def load_dol_text_map():
    d = DOL_PATH.read_bytes()
    off = struct.unpack_from(">7I", d, 0)
    va = struct.unpack_from(">7I", d, 0x48)
    sz = struct.unpack_from(">7I", d, 0x90)
    segs = [(va[i], va[i] + sz[i], off[i]) for i in range(7) if sz[i]]
    return d, segs


def dol_read(d, segs, addr, size):
    for lo, hi, off in segs:
        if lo <= addr and addr + size <= hi:
            s = off + (addr - lo)
            return d[s : s + size]
    return None


def mask_word_ppc(w):
    """Mask out relocation-dependent fields in a PPC instruction word."""
    op = (w >> 26) & 0x3F
    if op == 18:  # b / bl
        return w & 0xFC000003
    if op in (14, 15, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54):
        return w & 0xFFFF0000
    return w


def build_retail_index():
    d, segs = load_dol_text_map()
    exact_idx = collections.defaultdict(list)
    masked_idx = collections.defaultdict(list)
    sym_re = re.compile(
        r"^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//\s*type:function.*?\bsize:0x([0-9A-Fa-f]+)"
    )
    count = 0
    for line in (ROOT / "config/symbols.txt").read_text().splitlines():
        m = sym_re.match(line)
        if not m:
            continue
        name = m.group(1)
        addr = int(m.group(2), 16)
        size = int(m.group(3), 16)
        if size < 4 or size % 4 != 0:
            continue
        raw = dol_read(d, segs, addr, size)
        if raw is None or len(raw) != size:
            continue
        words = struct.unpack(f">{size // 4}I", raw)
        masked = tuple(mask_word_ppc(w) for w in words)
        exact_idx[(size, words)].append((addr, name))
        masked_idx[(size, masked)].append((addr, name))
        count += 1
    return exact_idx, masked_idx, count


def parse_elf_funcs(obj_path):
    d = Path(obj_path).read_bytes()
    shoff = struct.unpack_from(">I", d, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 46)
    secs = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    shstr = d[secs[shstrndx][4] : secs[shstrndx][4] + secs[shstrndx][5]]

    def sec_name(idx):
        if idx <= 0 or idx >= len(secs):
            return ""
        o = secs[idx][0]
        return shstr[o : shstr.index(0, o)].decode(errors="ignore")

    funcs = []
    for st in secs:
        if st[1] != 2:
            continue
        tab = d[st[4] : st[4] + st[5]]
        strt = d[secs[st[6]][4] : secs[st[6]][4] + secs[st[6]][5]]
        for j in range(0, len(tab), 16):
            nm, val, sz, info, other, sh = struct.unpack_from(">IIIBBH", tab, j)
            if sz < 4 or sz % 4 != 0 or sec_name(sh) != ".text":
                continue
            if (info & 0xF) not in (0, 2):
                continue
            name = strt[nm : strt.index(0, nm)].decode(errors="ignore")
            if not name or name.startswith("$"):
                continue
            s_off = secs[sh][4] + val
            if s_off + sz > len(d):
                continue
            raw = d[s_off : s_off + sz]
            words = struct.unpack(f">{sz // 4}I", raw)
            masked = tuple(mask_word_ppc(w) for w in words)
            funcs.append((name, sz, words, masked))
    return funcs


def compile_one(args):
    core, f = args
    out_o = ROOT / f"build/_gbm_{core}_{f.stem}.o"
    r = subprocess.run(
        [str(gb_bulk.MW), *gb_bulk.BASE_FLAGS, "-c", str(f), "-o", str(out_o)],
        capture_output=True,
    )
    if r.returncode != 0 or not out_o.exists():
        out_o.unlink(missing_ok=True)
        return f.name, False, []
    try:
        funcs = parse_elf_funcs(out_o)
    finally:
        out_o.unlink(missing_ok=True)
    return f.name, True, funcs


def pick_best_hit(hits):
    # Prefer addresses inside Gamebryo region 0x803E0000..0x80590000
    gb_hits = [h for h in hits if 0x803E0000 <= h[0] < 0x80590000]
    return gb_hits[0] if gb_hits else hits[0]


def scan_corelib(core, exact_idx, masked_idx):
    t0 = time.time()
    src_dir = gb_bulk.GB / core
    if not src_dir.exists():
        return None
    files = sorted(src_dir.glob("*.cpp"))
    if not files:
        return None
    matches = []
    seen_retail = set()
    compiled_ok = 0
    total_funcs = 0
    total_compiled_bytes = 0

    with concurrent.futures.ThreadPoolExecutor(max_workers=12) as ex:
        for fname, ok, funcs in ex.map(compile_one, [(core, f) for f in files]):
            if not ok:
                continue
            compiled_ok += 1
            for name, sz, words, masked in funcs:
                total_funcs += 1
                total_compiled_bytes += sz
                hit = None
                kind = None
                if (sz, words) in exact_idx:
                    hit = pick_best_hit(exact_idx[(sz, words)])
                    kind = "exact_bytes"
                elif sz >= 16 and (sz, masked) in masked_idx:
                    hit = pick_best_hit(masked_idx[(sz, masked)])
                    kind = "exact_masked"
                if hit:
                    addr, rname = hit
                    if addr not in seen_retail:
                        seen_retail.add(addr)
                        matches.append(
                            {
                                "file": fname,
                                "gb_sym": name,
                                "retail_addr": f"0x{addr:08X}",
                                "retail_sym": rname,
                                "size": sz,
                                "kind": kind,
                            }
                        )

    total_bytes = sum(m["size"] for m in matches)
    gb_only_bytes = sum(m["size"] for m in matches if 0x803E0000 <= int(m["retail_addr"], 16) < 0x80590000)
    exact_bytes_n = sum(1 for m in matches if m["kind"] == "exact_bytes")
    masked_n = sum(1 for m in matches if m["kind"] == "exact_masked")
    out_json = ROOT / f"config/gamebryo_matches_{core}.json"
    out_json.write_text(
        json.dumps(
            {
                "corelib": core,
                "compiled_ok": compiled_ok,
                "total_files": len(files),
                "total_funcs_checked": total_funcs,
                "total_compiled_bytes": total_compiled_bytes,
                "unique_retail_matches": len(matches),
                "exact_bytes": exact_bytes_n,
                "exact_masked": masked_n,
                "matched_text_bytes": total_bytes,
                "gb_region_bytes": gb_only_bytes,
                "matches": matches,
            },
            indent=1,
        )
    )
    dt = time.time() - t0
    print(
        f"[{core:12s}] {compiled_ok:3d}/{len(files):3d} ok | {len(matches):4d} funcs "
        f"({exact_bytes_n:3d} exact, {masked_n:3d} masked) | {total_bytes:7,} B "
        f"(GB-region: {gb_only_bytes:7,} B) | {dt:.1f}s"
    )
    return total_bytes, gb_only_bytes, matches


def main():
    args = sys.argv[1:] or ["NiMain"]
    if args == ["ALL"]:
        cores = ["NiMain", "NiAnimation", "NiCollision", "NiMesh", "NiParticle", "NiSystem", "NiPortal", "NiFloodgate", "NiAudio"]
    else:
        cores = args
    print("Indexing retail main.dol functions...")
    exact_idx, masked_idx, count = build_retail_index()
    print(f"Indexed {count:,} retail functions. Running 12-worker parallel match...")
    grand_all = set()
    grand_bytes = 0
    grand_gb_bytes = 0
    for c in cores:
        res = scan_corelib(c, exact_idx, masked_idx)
        if res:
            _, _, ms = res
            for m in ms:
                a = int(m["retail_addr"], 16)
                if a not in grand_all:
                    grand_all.add(a)
                    grand_bytes += m["size"]
                    if 0x803E0000 <= a < 0x80590000:
                        grand_gb_bytes += m["size"]
    print(f"\nGRAND TOTAL (deduped): {len(grand_all):,} funcs = {grand_bytes:,} B (GB-region 0x803E..0x8059: {grand_gb_bytes:,} B)")


if __name__ == "__main__":
    main()
