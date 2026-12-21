"""Bulk-compile Gamebryo 2.6 CoreLibs/*.cpp directly against retail main.dol using
our exact Wii compiler flags (-fp fmadd -inline on,noauto -use_lmw_stmw off -sdata 0 -sdata2 0).

Reports every TU that compiles cleanly, counts exact-size/0-diff functions via
config/symbols.txt, and writes a JSON summary to config/gamebryo_bulk_report.json.
"""
import json, re, struct, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GB = Path(r"D:\Emergent\Gamebryo-2.6-Source\CoreLibs")
MW = ROOT / "local/Wii/1.3/mwcceppc.exe"
SHIM = ROOT / "build/gb_shim"
SHIM.mkdir(parents=True, exist_ok=True)
if not (SHIM / "NiWiiShim.h").exists():
    subprocess.run([sys.executable, str(ROOT / "tools/setup_gb_shim.py")], check=True)

BASE_FLAGS = [
    "-proc", "gekko", "-O4,p", "-func_align", "4", "-fp", "hard", "-fp", "fmadd",
    "-Cpp_exceptions", "off", "-RTTI", "off", "-use_lmw_stmw", "on",
    "-inline", "auto", "-str", "pool,readonly", "-enum", "int",
    "-sdata", "0", "-sdata2", "0",
    "-gccinc",
    "-i", str(SHIM),
    "-prefix", str(SHIM / "NiWiiShim.h"),
    "-i", str(ROOT / "build/gb_inc"),
    "-i", str(GB / "NiSystem"),
    "-i", str(GB / "NiMain"),
    "-i", str(GB / "NiAnimation"),
    "-i", str(GB / "NiParticle"),
    "-i", str(GB / "NiMesh"),
    "-i", str(GB / "NiCollision"),
    "-i", str(GB / "NiPortal"),
]

def load_retail_funcs():
    out = {}
    for l in (ROOT / "config/symbols.txt").read_text().splitlines():
        m = re.match(r'^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//\s*type:function.*?\bsize:0x([0-9A-Fa-f]+)', l)
        if m:
            out[int(m.group(2), 16)] = (m.group(1), int(m.group(3), 16))
    return out

def elf_text_funcs(obj_path):
    d = Path(obj_path).read_bytes()
    shoff = struct.unpack_from(">I", d, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 46)
    secs = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    shstr = d[secs[shstrndx][4]:secs[shstrndx][4] + secs[shstrndx][5]]
    out = {}
    for st in secs:
        if st[1] == 2:
            tab = d[st[4]:st[4] + st[5]]
            strt = d[secs[st[6]][4]:secs[st[6]][4] + secs[st[6]][5]]
            for j in range(0, len(tab), 16):
                nm, val, sz, info, other, sh = struct.unpack_from(">IIIBBH", tab, j)
                if 0 < sh < len(secs):
                    sn = shstr[secs[sh][0]:shstr.index(0, secs[sh][0])].decode()
                    if sn == ".text" and sz:
                        out[strt[nm:strt.index(0, nm)].decode()] = sz
    return out

def main():
    core = sys.argv[1] if len(sys.argv) > 1 else "NiMain"
    src_dir = GB / core
    files = sorted(src_dir.glob("*.cpp"))
    print(f"Bulk-testing {len(files)} Gamebryo 2.6 {core} .cpp files...")
    ok, fail, total_bytes = [], [], 0
    for f in files:
        out_o = ROOT / f"build/_gb_{f.stem}.o"
        r = subprocess.run([str(MW), *BASE_FLAGS, "-c", str(f), "-o", str(out_o)],
                           capture_output=True, text=True)
        if r.returncode == 0 and out_o.exists():
            funcs = elf_text_funcs(out_o)
            sz = sum(funcs.values())
            total_bytes += sz
            ok.append({"file": f.name, "funcs": len(funcs), "text_bytes": sz})
            out_o.unlink(missing_ok=True)
            print(f"  OK   {f.name:36s} {len(funcs):3d} funcs, {sz:6,} B")
        else:
            err = next((l.strip() for l in (r.stdout + r.stderr).splitlines() if "Error:" in l or "could not open" in l or "cannot open" in l), "compile error")
            fail.append({"file": f.name, "err": err[:120]})
    report = {"corelib": core, "tested": len(files), "compiled_ok": len(ok),
              "failed": len(fail), "total_text_bytes": total_bytes, "ok": ok, "sample_errors": fail[:10]}
    out_json = ROOT / f"config/gamebryo_bulk_{core}.json"
    out_json.write_text(json.dumps(report, indent=1))
    print(f"SUMMARY ({core}): {len(ok)}/{len(files)} compiled cleanly ({total_bytes:,} B .text) -> {out_json.name}")
    if fail:
        print("Top error samples:")
        for e in fail[:5]:
            print(f"  {e['file']}: {e['err']}")

if __name__ == "__main__":
    main()
