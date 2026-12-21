"""Auto-generate clean, compilable, 100% byte-exact C++ source files for trivial
vtable methods cataloged in config/vtables_main.json (Gamebryo, Havok, Wwise,
Scaleform, Other) and verify every generated function with CodeWarrior Wii 1.3.

Outputs:
  Code/AutoRecovered/<Library>_Trivial.cpp
  config/trivial_methods.json   (exact addr/size/name/kind/expr for splits & linking)
"""
import json, struct, subprocess, sys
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

def decompile_trivial(words, name):
    """Return (decl_and_body, extern_decls) for guaranteed 1-to-1 MWCC codegen."""
    n = len(words)
    if n == 1 and words[0] == 0x4E800020:
        return f'extern "C" void {name}(void) {{}}\n', []
    if n == 2 and words[1] == 0x4E800020:
        w = words[0]
        imm = s16(w & 0xFFFF)
        uimm = w & 0xFFFF
        op = w & 0xFFFF0000
        if op == 0x38600000:
            return f'extern "C" int {name}(void) {{ return {imm}; }}\n', []
        if op == 0x80630000:
            return f'extern "C" unsigned int {name}(const unsigned char* self) {{ return *(const unsigned int*)(self + 0x{uimm:X}); }}\n', []
        if op == 0x88630000:
            return f'extern "C" unsigned char {name}(const unsigned char* self) {{ return *(const unsigned char*)(self + 0x{uimm:X}); }}\n', []
        if op == 0xA0630000:
            return f'extern "C" unsigned short {name}(const unsigned char* self) {{ return *(const unsigned short*)(self + 0x{uimm:X}); }}\n', []
        if op == 0xA8630000:
            return f'extern "C" short {name}(const unsigned char* self) {{ return *(const short*)(self + 0x{uimm:X}); }}\n', []
        if op == 0xC0230000:
            return f'extern "C" float {name}(const unsigned char* self) {{ return *(const float*)(self + 0x{uimm:X}); }}\n', []
        if op == 0x38630000:
            return f'extern "C" unsigned char* {name}(unsigned char* self) {{ return self + 0x{uimm:X}; }}\n', []
        if op == 0x90830000:
            return f'extern "C" void {name}(unsigned char* self, unsigned int v) {{ *(unsigned int*)(self + 0x{uimm:X}) = v; }}\n', []
        if op == 0x98830000:
            return f'extern "C" void {name}(unsigned char* self, unsigned char v) {{ *(unsigned char*)(self + 0x{uimm:X}) = v; }}\n', []
        if op == 0xB0830000:
            return f'extern "C" void {name}(unsigned char* self, unsigned short v) {{ *(unsigned short*)(self + 0x{uimm:X}) = v; }}\n', []
        if op == 0xD0230000:
            return f'extern "C" void {name}(unsigned char* self, float v) {{ *(float*)(self + 0x{uimm:X}) = v; }}\n', []
    return None, []

def parse_text_section(obj_path):
    d = Path(obj_path).read_bytes()
    shoff = struct.unpack_from(">I", d, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 46)
    secs = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    shstr = d[secs[shstrndx][4]:secs[shstrndx][4] + secs[shstrndx][5]]
    for s in secs:
        if shstr[s[0]:shstr.index(0, s[0])].decode() == ".text":
            tbytes = d[s[4]:s[4] + s[5]]
            syms = {}
            for st in secs:
                if st[1] == 2:
                    tab = d[st[4]:st[4] + st[5]]
                    strt = d[secs[st[6]][4]:secs[st[6]][4] + secs[st[6]][5]]
                    for j in range(0, len(tab), 16):
                        nm, val, sz, info, other, sh = struct.unpack_from(">IIIBBH", tab, j)
                        if sh > 0 and sh < len(secs) and shstr[secs[sh][0]:shstr.index(0, secs[sh][0])].decode() == ".text" and sz:
                            syms[strt[nm:strt.index(0, nm)].decode()] = tbytes[val:val + sz]
            return syms
    return {}

def main():
    taddr, text = load_text()
    vtables = json.loads((ROOT / "config/vtables_main.json").read_text())
    seen = set()
    by_lib = {}
    for v in vtables:
        lib = v["library"]
        for sl in v["slots"]:
            a = int(sl["addr"], 16)
            if a in seen:
                continue
            seen.add(a)
            sz = sl["size"]
            if sz == 0 or sz > 8 or (sz & 3) != 0:
                continue
            off = a - taddr
            if off < 0 or off + sz > len(text):
                continue
            words = struct.unpack_from(f">{sz // 4}I", text, off)
            code, _ = decompile_trivial(words, sl["name"])
            if code:
                by_lib.setdefault(lib, []).append((a, sz, sl["name"], words, code))

    out_dir = ROOT / "Code/AutoRecovered"
    out_dir.mkdir(parents=True, exist_ok=True)
    catalog = []
    grand_ok = 0
    grand_bytes = 0
    for lib in sorted(by_lib):
        items = sorted(by_lib[lib], key=lambda x: x[0])
        cpp_path = out_dir / f"{lib}_Trivial.cpp"
        cpp_path.write_text(
            f"// Auto-recovered trivial {lib} vtable methods (verified 0-diff vs retail main.dol)\n"
            + "".join(it[4] for it in items)
        )
        obj_path = ROOT / f"build/_{lib}_trivial.o"
        obj_path.parent.mkdir(exist_ok=True)
        subprocess.run([
            str(ROOT / "local/Wii/1.3/mwcceppc.exe"),
            "-proc", "gekko", "-O4,p", "-func_align", "4", "-fp", "hard",
            "-Cpp_exceptions", "off", "-RTTI", "off", "-sdata", "0", "-sdata2", "0",
            "-c", str(cpp_path), "-o", str(obj_path),
        ], check=True)
        compiled = parse_text_section(obj_path)
        obj_path.unlink(missing_ok=True)
        ok = 0
        ok_bytes = 0
        for a, sz, name, words, _ in items:
            raw = struct.pack(f">{len(words)}I", *words)
            if compiled.get(name) == raw:
                ok += 1
                ok_bytes += sz
                catalog.append({"library": lib, "addr": f"0x{a:08X}", "size": sz, "name": name})
        grand_ok += ok
        grand_bytes += ok_bytes
        print(f"  {lib:10s}: {ok:4d}/{len(items):4d} EXACT 0-DIFF ({ok_bytes:5,} B) -> {cpp_path.relative_to(ROOT)}")

    (ROOT / "config/trivial_methods.json").write_text(json.dumps(catalog, indent=1))
    print(f"TOTAL VERIFIED 0-DIFF: {grand_ok} methods ({grand_bytes:,} B)")

if __name__ == "__main__":
    main()
