"""Group automated Gamebryo 2.6 function matches into contiguous retail DOL TU ranges.

Reads all config/gamebryo_matches_*.json, pairs matched functions against
config/symbols.txt in address order, and ranks TUs by exact matched .text bytes
and coverage percentage of their retail span.
"""
import collections
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def load_dol_funcs():
    funcs = []
    sym_re = re.compile(
        r"^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//\s*type:function.*?\bsize:0x([0-9A-Fa-f]+)"
    )
    for line in (ROOT / "config/symbols.txt").read_text().splitlines():
        m = sym_re.match(line)
        if m:
            funcs.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
    funcs.sort()
    return funcs


def main():
    dol_funcs = load_dol_funcs()
    addr_to_idx = {a: i for i, (a, s, n) in enumerate(dol_funcs)}
    by_tu = collections.defaultdict(list)
    seen = set()

    for jf in sorted((ROOT / "config").glob("gamebryo_matches_*.json")):
        d = json.loads(jf.read_text())
        core = d["corelib"]
        for m in d["matches"]:
            a = int(m["retail_addr"], 16)
            if not (0x803E0000 <= a < 0x80590000):
                continue
            if a in seen:
                continue
            seen.add(a)
            by_tu[(core, m["file"])].append(m)

    report = []
    for (core, fn), ms in by_tu.items():
        ms.sort(key=lambda x: int(x["retail_addr"], 16))
        addrs = [int(m["retail_addr"], 16) for m in ms]
        # Cluster addresses separated by <= 0x1000 bytes (handles inline gaps)
        clusters = []
        cur = [ms[0]]
        for m in ms[1:]:
            prev_end = int(cur[-1]["retail_addr"], 16) + cur[-1]["size"]
            if int(m["retail_addr"], 16) - prev_end <= 0x1000:
                cur.append(m)
            else:
                clusters.append(cur)
                cur = [m]
        clusters.append(cur)
        best = max(clusters, key=lambda c: sum(x["size"] for x in c))
        lo = int(best[0]["retail_addr"], 16)
        hi = int(best[-1]["retail_addr"], 16) + best[-1]["size"]
        matched_b = sum(x["size"] for x in best)
        exact_b = sum(x["size"] for x in best if x["kind"] == "exact_bytes")
        # Total retail bytes in [lo, hi)
        span_funcs = [f for f in dol_funcs if lo <= f[0] < hi]
        span_b = sum(f[1] for f in span_funcs)
        cov = (matched_b / span_b * 100.0) if span_b else 0.0
        report.append(
            {
                "corelib": core,
                "file": fn,
                "lo": f"0x{lo:08X}",
                "hi": f"0x{hi:08X}",
                "span_bytes": span_b,
                "matched_bytes": matched_b,
                "exact_bytes": exact_b,
                "matched_funcs": len(best),
                "span_funcs": len(span_funcs),
                "coverage_pct": round(cov, 1),
                "total_tu_matched_bytes": sum(x["size"] for x in ms),
            }
        )

    report.sort(key=lambda r: -r["matched_bytes"])
    out = ROOT / "config/gamebryo_tu_map.json"
    out.write_text(json.dumps(report, indent=1))

    tot_matched = sum(r["total_tu_matched_bytes"] for r in report)
    tot_100 = sum(r["span_bytes"] for r in report if r["coverage_pct"] == 100.0)
    tot_80 = sum(r["span_bytes"] for r in report if r["coverage_pct"] >= 80.0)
    print(f"Total TUs with GB-region hits: {len(report)}")
    print(f"Total deduped matched bytes in GB region: {tot_matched:,} B")
    print(f"Contiguous spans at 100% coverage: {tot_100:,} B ({sum(1 for r in report if r['coverage_pct']==100.0)} TUs)")
    print(f"Contiguous spans at >=80% coverage: {tot_80:,} B ({sum(1 for r in report if r['coverage_pct']>=80.0)} TUs)")
    print("\nTop 30 Gamebryo TUs by contiguous matched bytes:")
    for r in report[:30]:
        print(
            f"  {r['corelib']:11s} {r['file']:34s} {r['lo']}..{r['hi']} "
            f"{r['matched_bytes']:6,}/{r['span_bytes']:6,} B ({r['coverage_pct']:5.1f}%) "
            f"[{r['matched_funcs']}/{r['span_funcs']}f]"
        )


if __name__ == "__main__":
    main()
