"""Scan ALL functions in config/symbols.txt for main.dol (not just vtable slots)
and auto-generate verified 100% byte-exact C/C++ implementations for trivial
functions (<=12 bytes):
  - empty `blr`
  - `li r3, imm; blr`
  - `lwz/lbz/lhz/lha/lfs r3/f1, off(r3); blr`
  - `addi r3, r3, off; blr`
  - `stw/stb/sth/stfs r4/f1, off(r3); blr`
  - `lis r3, ha; addi/ori r3, r3, lo; blr` (const pointer / RTTI getter)
  - `lwz r3, off(r3); addi r3, r3, imm; blr`

Outputs:
  Code/AutoRecovered/AllTrivial_DOL.cpp
  config/all_trivial_dol.json
"""
import json, re, struct, subprocess, sys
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

def s16(x):
    return x - 0x10000 if x & 0x8000 else x

def ptr_offset(x):
    """Spell a signed PPC D-form displacement as ordinary pointer arithmetic."""
    x = s16(x)
    return f" - 0x{-x:X}" if x < 0 else f" + 0x{x:X}"

def decompile(words, name):
    n = len(words)
    if n == 1 and words[0] == 0x4E800020:
        return "empty_blr", f'extern "C" void {name}(void) {{}}\n'
    if n == 2 and words[1] == 0x4E800020:
        w = words[0]
        imm = s16(w & 0xFFFF)
        uimm = w & 0xFFFF
        offset = ptr_offset(uimm)
        op = w & 0xFFFF0000
        if op == 0x38600000:
            return "return_imm", f'extern "C" int {name}(void) {{ return {imm}; }}\n'
        if op == 0x80630000:
            return "getter_u32", f'extern "C" unsigned int {name}(const unsigned char* self) {{ return *(const unsigned int*)(self{offset}); }}\n'
        if op == 0x88630000:
            return "getter_u8", f'extern "C" unsigned char {name}(const unsigned char* self) {{ return *(const unsigned char*)(self{offset}); }}\n'
        if op == 0xA0630000:
            return "getter_u16", f'extern "C" unsigned short {name}(const unsigned char* self) {{ return *(const unsigned short*)(self{offset}); }}\n'
        if op == 0xA8630000:
            return "getter_s16", f'extern "C" short {name}(const unsigned char* self) {{ return *(const short*)(self{offset}); }}\n'
        if op == 0xC0230000:
            return "getter_f32", f'extern "C" float {name}(const unsigned char* self) {{ return *(const float*)(self{offset}); }}\n'
        if op == 0x38630000:
            return "this_plus_off", f'extern "C" unsigned char* {name}(unsigned char* self) {{ return self{offset}; }}\n'
        if op == 0x90830000:
            return "setter_u32", f'extern "C" void {name}(unsigned char* self, unsigned int v) {{ *(unsigned int*)(self{offset}) = v; }}\n'
        if op == 0x98830000:
            return "setter_u8", f'extern "C" void {name}(unsigned char* self, unsigned char v) {{ *(unsigned char*)(self{offset}) = v; }}\n'
        if op == 0xB0830000:
            return "setter_u16", f'extern "C" void {name}(unsigned char* self, unsigned short v) {{ *(unsigned short*)(self{offset}) = v; }}\n'
        if op == 0xD0230000:
            return "setter_f32", f'extern "C" void {name}(unsigned char* self, float v) {{ *(float*)(self{offset}) = v; }}\n'
    if n == 3 and words[2] == 0x4E800020:
        w0, w1 = words[0], words[1]
        # Absolute-address helpers generated from a constant pointer or global.
        # Addi uses a signed displacement while ori uses its unsigned immediate.
        if (w0 & 0xFFFF0000) == 0x3C600000:
            hi = w0 & 0xFFFF
            if (w1 & 0xFFFF0000) == 0x38630000:
                addr = ((hi << 16) + s16(w1 & 0xFFFF)) & 0xFFFFFFFF
                return "return_abs_ptr", f'extern "C" unsigned char* {name}(void) {{ return (unsigned char*)0x{addr:08X}; }}\n'
            if (w1 & 0xFFFF0000) == 0x60630000:
                addr = (hi << 16) | (w1 & 0xFFFF)
                return "return_abs_ptr", f'extern "C" unsigned char* {name}(void) {{ return (unsigned char*)0x{addr:08X}; }}\n'
            # Global scalar getters. The address is the lis base plus the
            # signed D-form displacement used by the load instruction.
            if (w1 & 0xFFFF0000) in (0x80630000, 0x88630000, 0xA0630000, 0xA8630000, 0xC0230000):
                addr = ((hi << 16) + s16(w1 & 0xFFFF)) & 0xFFFFFFFF
                typ = {
                    0x80630000: ("global_u32", "unsigned int"),
                    0x88630000: ("global_u8", "unsigned char"),
                    0xA0630000: ("global_u16", "unsigned short"),
                    0xA8630000: ("global_s16", "short"),
                    0xC0230000: ("global_f32", "float"),
                }[w1 & 0xFFFF0000]
                kind, ctype = typ
                return kind, f'extern "C" {ctype} {name}(void) {{ return *({ctype}*)0x{addr:08X}; }}\n'
        if (w0 & 0xFFFF0000) == 0x80630000 and (w1 & 0xFFFF0000) == 0x38630000:
            o0 = s16(w0 & 0xFFFF)
            o1 = s16(w1 & 0xFFFF)
            if o0 >= 0 and o1 >= 0:
                return "getter_then_add", f'extern "C" unsigned char* {name}(const unsigned char* self) {{ return *(unsigned char* const*)(self + 0x{o0:X}) + 0x{o1:X}; }}\n'
    return None, None

def main():
    taddr, text = load_text()
    items = []
    counts = Counter()
    for line in (ROOT / "config/symbols.txt").read_text().splitlines():
        m = re.match(r'^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//\s*type:function.*?\bsize:0x([0-9A-Fa-f]+)', line)
        if not m:
            continue
        name, addr, sz = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        if sz == 0 or sz > 12 or (sz & 3) != 0:
            continue
        off = addr - taddr
        if off < 0 or off + sz > len(text):
            continue
        words = struct.unpack_from(f">{sz // 4}I", text, off)
        kind, code = decompile(words, name)
        if code:
            items.append((addr, sz, name, kind, words, code))
            counts[kind] += 1

    print(f"Found {len(items)} trivial functions in main.dol ({sum(x[1] for x in items):,} B):")
    for k, v in counts.most_common():
        print(f"  {k:18s}: {v:5d}")

    out_dir = ROOT / "Code/AutoRecovered"
    out_dir.mkdir(parents=True, exist_ok=True)
    # Emit verified catalog (compile in chunks so MWCC stays fast)
    verified = []
    chunk_size = 1000
    for ci in range(0, len(items), chunk_size):
        chunk = items[ci:ci + chunk_size]
        cpp = out_dir / f"AllTrivial_DOL_{ci // chunk_size:02d}.cpp"
        obj = ROOT / f"build/_alltriv_{ci // chunk_size:02d}.o"
        cpp.write_text("// Auto-recovered trivial main.dol functions (verified 0-diff)\n" + "".join(x[5] for x in chunk))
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
        # Only expose implementations that survived the compiler check.
        verified_names = {row["name"] for row in chunk_verified}
        cpp.write_text(
            "// Auto-recovered trivial main.dol functions (verified 0-diff)\n"
            + "".join(item[5] for item in chunk if item[2] in verified_names)
        )

    (ROOT / "config/all_trivial_dol.json").write_text(json.dumps(verified, indent=1))
    print(f"VERIFIED 0-DIFF: {len(verified)}/{len(items)} functions ({sum(x['size'] for x in verified):,} B) across {(len(items) + chunk_size - 1) // chunk_size} files!")

if __name__ == "__main__":
    main()
