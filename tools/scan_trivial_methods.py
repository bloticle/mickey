"""Scan all verified vtable methods in config/vtables_main.json for trivial patterns
that can be automatically recovered to 100% byte-exact C++ (return const, getters,
setters, empty stubs, `return this + off`, etc.).
"""
import json, struct, sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from retail import root as RETAIL_ROOT

def load_text():
    d = (RETAIL_ROOT / "sys/main.dol").read_bytes()
    toffs = struct.unpack_from(">7I", d, 0)
    taddrs = struct.unpack_from(">7I", d, 72)
    tszs = struct.unpack_from(">7I", d, 144)
    for addr, off, sz in zip(taddrs, toffs, tszs):
        if addr == 0x80006AE0:
            return addr, d[off:off + sz]
    raise RuntimeError("SEC 1 not found")

def classify_method(words):
    n = len(words)
    if n == 1 and words[0] == 0x4E800020:
        return "empty_blr"
    if n == 2 and words[1] == 0x4E800020:
        w = words[0]
        if (w & 0xFFFF0000) == 0x38600000:
            return "return_imm"
        if (w & 0xFFFF0000) == 0x80630000:
            return "getter_u32"
        if (w & 0xFFFF0000) == 0x88630000:
            return "getter_u8"
        if (w & 0xFFFF0000) == 0xA0630000:
            return "getter_u16"
        if (w & 0xFFFF0000) == 0xA8630000:
            return "getter_s16"
        if (w & 0xFFFF0000) == 0xC0230000:
            return "getter_f32"
        if (w & 0xFFFF0000) == 0x38630000:
            return "return_this_plus_off"
        if (w & 0xFFFF0000) == 0x90830000:
            return "setter_u32"
        if (w & 0xFFFF0000) == 0x98830000:
            return "setter_u8"
        if (w & 0xFFFF0000) == 0xB0830000:
            return "setter_u16"
        if (w & 0xFFFF0000) == 0xD0230000:
            return "setter_f32"
        if (w & 0xFC000000) == 0x48000000:
            return "tail_call"
    if n == 3 and words[2] == 0x4E800020:
        if (words[0] & 0xFFFF0000) == 0x3C600000 and (words[1] & 0xFFFF0000) in (0x38630000, 0x60630000):
            return "return_ptr_or_rtti"
        if (words[0] & 0xFFFF0000) == 0x80630000 and (words[1] & 0xFFFF0000) == 0x38630000:
            return "getter_then_add"
    return None

def main():
    taddr, text = load_text()
    vtables = json.loads((ROOT / "config/vtables_main.json").read_text())
    seen = set()
    by_lib = {}
    bytes_by_lib = {}
    total_methods = 0
    total_bytes = 0
    for v in vtables:
        lib = v["library"]
        for sl in v["slots"]:
            a = int(sl["addr"], 16)
            if a in seen:
                continue
            seen.add(a)
            sz = sl["size"]
            if sz == 0 or sz > 12 or (sz & 3) != 0:
                continue
            off = a - taddr
            if off < 0 or off + sz > len(text):
                continue
            words = struct.unpack_from(f">{sz // 4}I", text, off)
            kind = classify_method(words)
            if kind:
                by_lib.setdefault(lib, Counter())[kind] += 1
                bytes_by_lib[lib] = bytes_by_lib.get(lib, 0) + sz
                total_methods += 1
                total_bytes += sz
    print(f"Found {total_methods} unique TRIVIAL vtable methods ({total_bytes:,} B) ready for instant auto-recovery:")
    for lib in sorted(by_lib, key=lambda l: -bytes_by_lib[l]):
        cnt = sum(by_lib[lib].values())
        print(f"  {lib:10s}: {cnt:4d} methods ({bytes_by_lib[lib]:6,} B) — {dict(by_lib[lib].most_common(5))}")

if __name__ == "__main__":
    main()
