"""Zero-dependency local statement/declaration permuter for stubborn MWCC regalloc diffs.

Tries pairwise swaps of consecutive local variable declarations marked between
`/* PERM_BEGIN */` and `/* PERM_END */` (or auto-detects simple top-level local
declarations inside a target function) and keeps the lowest word-diff count.

Usage:
  python tools/permute_tu.py <source.c> <profile> <0xLO> <0xHI> [extra compiler flags...]
"""
import itertools, os, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

def score(src_path, profile, lo, hi, extra):
    r = subprocess.run(
        [sys.executable, str(ROOT / "tools/check_tu.py"), str(src_path), profile, lo, hi, *extra],
        capture_output=True, text=True,
    )
    out = r.stdout + r.stderr
    if "EXACT MATCH" in out:
        return 0, out
    m = re.search(r"DIFFS:\s*(\d+)\s*words", out)
    sm = re.search(r"SIZE MISMATCH:.*?delta\s*([+-]?\d+)", out)
    if not m:
        return 999999, out
    penalty = abs(int(sm.group(1))) * 100 if sm else 0
    return int(m.group(1)) + penalty, out

def main():
    if len(sys.argv) < 5:
        print(__doc__); sys.exit(2)
    src = Path(sys.argv[1])
    profile, lo, hi, extra = sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5:]
    text = src.read_text()
    m = re.search(r'/\*\s*PERM_BEGIN\s*\*/\r?\n(.*?)/\*\s*PERM_END\s*\*/', text, re.S)
    if not m:
        print("Add /* PERM_BEGIN */ ... /* PERM_END */ around declarations/statements to permute.")
        sys.exit(2)
    block = m.group(1)
    lines = [l for l in block.splitlines() if l.strip()]
    if len(lines) > 6:
        print(f"Warning: {len(lines)} lines > 6; limiting to adjacent swaps + rotations.")
        perms = [tuple(lines)]
        for i in range(len(lines)):
            for j in range(i + 1, len(lines)):
                p = list(lines)
                p[i], p[j] = p[j], p[i]
                perms.append(tuple(p))
    else:
        perms = list(itertools.permutations(lines))

    tmp = ROOT / f"build/_perm_{os.getpid()}_{src.name}"
    tmp.parent.mkdir(exist_ok=True)
    best_score, _ = score(src, profile, lo, hi, extra)
    best_perm = tuple(lines)
    print(f"Baseline score: {best_score} ({len(perms)} candidates)")
    for idx, perm in enumerate(perms):
        cand = text[:m.start(1)] + "\n".join(perm) + "\n" + text[m.end(1):]
        tmp.write_text(cand)
        sc, _ = score(tmp, profile, lo, hi, extra)
        if sc < best_score:
            best_score, best_perm = sc, perm
            print(f"  [{idx+1}/{len(perms)}] IMPROVED -> {best_score}")
            if best_score == 0:
                break
    tmp.unlink(missing_ok=True)
    if best_perm != tuple(lines):
        out_path = src.with_suffix(".best" + src.suffix)
        out_path.write_text(text[:m.start(1)] + "\n".join(best_perm) + "\n" + text[m.end(1):])
        print(f"Saved best ({best_score}) to {out_path}")
    else:
        print("No improvement found.")

if __name__ == "__main__":
    main()
