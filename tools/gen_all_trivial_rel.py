"""Scan ALL functions in config/rel-symbols.txt for MickeyF213923.213924.rel
and auto-generate verified 100% byte-exact C/C++ implementations for trivial
functions (<=12 bytes).
"""
import json, re, struct, subprocess, sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from retail import root as RETAIL_ROOT, manifest
from tools.gen_all_trivial import decompile

def load_rel_text():
    rel_name = next(k for k in manifest if k.endswith(".rel"))
    data = (RETAIL_ROOT / rel_name).read_bytes()
    num_sec, sec_off = struct.unpack_from(">II", data, 12)
    t_off, t_len = struct.unpack_from(">II", data, sec_off + 1 * 8)
    t_off &= ~1
    return data[t_off:t_off + t_len]

def main():
    text = load_rel_text()
    items = []
    counts = Counter()
    for line in (ROOT / "config/rel-symbols.txt").read_text().splitlines():
        m = re.match(r'^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//\s*type:function.*?\bsize:0x([0-9A-Fa-f]+)', line)
        if not m:
            continue
        name, addr, sz = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        if sz == 0 or sz > 12 or (sz & 3) != 0 or addr + sz > len(text):
            continue
        words = struct.unpack_from(f">{sz // 4}I", text, addr)
        kind, code = decompile(words, name)
        if code:
            items.append((addr, sz, name, kind, words, code))
            counts[kind] += 1

    print(f"Found {len(items)} trivial functions in REL ({sum(x[1] for x in items):,} B):")
    for k, v in counts.most_common():
        print(f"  {k:18s}: {v:5d}")

    out_dir = ROOT / "Code/AutoRecovered"
    out_dir.mkdir(parents=True, exist_ok=True)
    verified = []
    chunk_size = 1000
    for ci in range(0, len(items), chunk_size):
        chunk = items[ci:ci + chunk_size]
        cpp = out_dir / f"AllTrivial_REL_{ci // chunk_size:02d}.cpp"
        obj = ROOT / f"build/_alltriv_rel_{ci // chunk_size:02d}.o"
        cpp.write_text("// Auto-recovered trivial REL functions (verified 0-diff)\n" + "".join(x[5] for x in chunk))
        subprocess.run([
            str(ROOT / "local/Wii/1.3/mwcceppc.exe"),
            "-proc", "gekko", "-O4,p", "-func_align", "4", "-fp", "hard",
            "-Cpp_exceptions", "off", "-RTTI", "off", "-sdata", "0", "-sdata2", "0",
            "-c", str(cpp), "-o", str(obj),
        ], check=True)
        d = obj.read_bytes()
        obj.unlink(missing_ok=True)
        shoff = struct.unpack_from(">I", d, 32)[0]
        shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 46)
        secs = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
        shstr = d[secs[shstrndx][4]:secs[shstrndx][4] + secs[shstrndx][5]]
        tsec = [s for s in secs if shstr[s[0]:s[0] + 10].split(b"\0")[0].decode() == ".text"][0]
        tbytes = d[tsec[4]:tsec[4] + tsec[5]]
        syms = {}
        for st in secs:
            if st[1] == 2:
                tab = d[st[4]:st[4] + st[5]]
                strt = d[secs[st[6]][4]:secs[st[6]][4] + secs[st[6]][5]]
                for j in range(0, len(tab), 16):
                    nm, val, sz, info, other, sh = struct.unpack_from(">IIIBBH", tab, j)
                    if 0 < sh < len(secs) and shstr[secs[sh][0]:secs[sh][0] + 10].split(b"\0")[0].decode() == ".text" and sz:
                        syms[strt[nm:strt.index(0, nm)].decode()] = tbytes[val:val + sz]
        chunk_verified = []
        for addr, sz, name, kind, words, _ in chunk:
            if syms.get(name) == struct.pack(f">{len(words)}I", *words):
                row = {"addr": f"0x{addr:08X}", "size": sz, "name": name, "kind": kind}
                verified.append(row)
                chunk_verified.append(row)
        # Keep generated source honest. Any candidate whose isolated object
        # did not emit the exact retail bytes is removed from the source file,
        # so later integration cannot accidentally compile an unverified body.
        verified_names = {row["name"] for row in chunk_verified}
        cpp.write_text(
            "// Auto-recovered trivial REL functions (verified 0-diff)\n"
            + "".join(item[5] for item in chunk if item[2] in verified_names)
        )

    (ROOT / "config/all_trivial_rel.json").write_text(json.dumps(verified, indent=1))
    print(f"VERIFIED 0-DIFF: {len(verified)}/{len(items)} functions ({sum(x['size'] for x in verified):,} B) across {(len(items) + chunk_size - 1) // chunk_size} files!")

if __name__ == "__main__":
    main()
