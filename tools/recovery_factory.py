"""Compiler-guided recovery sweep for large source families.

The expensive part of matching work is usually the final mixed link.  This
tool keeps discovery at the object boundary.  It runs a small tournament of
compiler profiles on a pilot set, promotes the profiles that produce the most
retail evidence, then compiles the remaining translation units in parallel.
Every result is content-addressed, so a later run only recompiles changed
sources or profiles.

The default source family is the external Gamebryo 2.6 CoreLibs tree because
it is large, self-contained and already has a Wii MWCC shim in this checkout.
The same runner can be pointed at another source root with ``--root``.

Examples
--------
    python tools/recovery_factory.py --cores ALL --pilot 12
    python tools/recovery_factory.py --cores NiAnimation --full
    python tools/recovery_factory.py --root Code/ThirdParty/Gamebryo --cores NiMain
"""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import itertools
import json
import os
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import Any, Iterable

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match_gamebryo_bulk as gb  # noqa: E402
import match_gamebryo_funcs as matcher  # noqa: E402

CACHE_ROOT = ROOT / ".cache" / "recovery-factory"
EXTRA_INCLUDE_DIRS: list[Path] = []


@dataclass(frozen=True)
class Profile:
    name: str
    flags: tuple[str, ...]


def replace_flag(flags: Iterable[str], key: str, value: str) -> tuple[str, ...]:
    """Replace a two-token option, retaining the original order."""
    out = list(flags)
    for index in range(len(out) - 1):
        if out[index] == key:
            out[index + 1] = value
            return tuple(out)
    out.extend((key, value))
    return tuple(out)


def profile_pool(exhaustive: bool = False) -> list[Profile]:
    """Return deliberately small, high-value compiler variants.

    These switches are the ones that have changed matched output in this
    project.  They are kept as named profiles so a successful result becomes
    a reusable build rule instead of a one-off command line.
    """
    base = tuple(gb.BASE_FLAGS)
    variants = [
        ("retail", base),
        ("no_lmw", replace_flag(base, "-use_lmw_stmw", "off")),
        ("inline_auto", replace_flag(base, "-inline", "auto")),
        ("str_reuse", replace_flag(base, "-str", "reuse")),
        ("sdata8", replace_flag(replace_flag(base, "-sdata", "8"), "-sdata2", "8")),
        ("align16", replace_flag(base, "-func_align", "16")),
    ]
    if exhaustive:
        # Test all interactions between the five switches that have produced
        # differing output in earlier tournaments.  This stays small enough
        # for a full-source batch while catching interactions missed by the
        # one-switch-at-a-time pilot.
        modes = (
            ("lmw", ("on", "off")),
            ("inline", ("noauto", "auto")),
            ("align", ("4", "16")),
            ("str", ("pool,readonly", "reuse")),
            ("sdata", ("0", "8")),
        )
        for values in itertools.product(*(choices for _, choices in modes)):
            flags = tuple(base)
            name_parts = []
            for (key, _), value in zip(modes, values):
                option = {
                    "lmw": "-use_lmw_stmw",
                    "inline": "-inline",
                    "align": "-func_align",
                    "str": "-str",
                    "sdata": "-sdata",
                }[key]
                flags = replace_flag(flags, option, value)
                if key == "sdata":
                    flags = replace_flag(flags, "-sdata2", value)
                name_parts.append({
                    "lmw": "lmw" if value == "on" else "nolmw",
                    "inline": value,
                    "align": "a" + value,
                    "str": "pool" if value == "pool,readonly" else "reuse",
                    "sdata": "sd" + value,
                }[key])
            variants.append(("_".join(name_parts), flags))
    # Keep first occurrence only in case a future base profile already has a
    # switch duplicated by the local toolchain setup.
    seen: set[tuple[str, ...]] = set()
    result: list[Profile] = []
    for name, flags in variants:
        if flags not in seen:
            result.append(Profile(name, flags))
            seen.add(flags)
    return result


def source_files(root: Path, cores: list[str], recursive: bool = False) -> list[tuple[str, Path]]:
    if recursive:
        files = sorted(root.rglob("*.cpp"))
        selected: list[tuple[str, Path]] = []
        wanted = set(cores)
        for source in files:
            relative = source.relative_to(root)
            groups = relative.parts[:-1]
            core = "_".join(groups)
            if cores != ["ALL"] and core not in wanted and (groups[0] if groups else "") not in wanted:
                continue
            selected.append((core or root.name, source))
        return selected
    if cores == ["ALL"]:
        cores = sorted(p.name for p in root.iterdir() if p.is_dir())
    files: list[tuple[str, Path]] = []
    for core in cores:
        directory = root / core
        if not directory.is_dir():
            continue
        files.extend((core, path) for path in sorted(directory.glob("*.cpp")))
    return files


def compiler_digest() -> str:
    path = Path(gb.MW)
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else "missing"


def cache_key(core: str, source: Path, profile: Profile) -> str:
    h = hashlib.sha256()
    h.update(core.encode())
    h.update(source.as_posix().encode())
    h.update(source.read_bytes())
    h.update("\0".join(profile.flags).encode())
    h.update("\0".join(str(path) for path in EXTRA_INCLUDE_DIRS).encode())
    h.update(compiler_digest().encode())
    return h.hexdigest()


def cached_result(key: str) -> dict[str, Any] | None:
    path = CACHE_ROOT / f"{key}.json"
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None


def write_cache(key: str, result: dict[str, Any]) -> None:
    CACHE_ROOT.mkdir(parents=True, exist_ok=True)
    path = CACHE_ROOT / f"{key}.json"
    temporary = path.with_suffix(".tmp")
    temporary.write_text(json.dumps(result, sort_keys=True), encoding="utf-8")
    temporary.replace(path)


def score_functions(
    funcs: list[tuple[str, int, tuple[int, ...], tuple[int, ...]]],
    exact_idx: dict[Any, list[tuple[int, str]]],
    masked_idx: dict[Any, list[tuple[int, str]]],
) -> dict[str, Any]:
    matches: list[dict[str, Any]] = []
    exact_bytes = masked_bytes = 0
    for name, size, words, masked in funcs:
        hit = None
        kind = None
        if (size, words) in exact_idx:
            hit = exact_idx[(size, words)][0]
            kind = "exact_bytes"
            exact_bytes += size
        elif size >= 16 and (size, masked) in masked_idx:
            hit = masked_idx[(size, masked)][0]
            kind = "exact_masked"
            masked_bytes += size
        if hit:
            address, retail_name = hit
            matches.append(
                {
                    "source_symbol": name,
                    "retail_addr": f"0x{address:08X}",
                    "retail_symbol": retail_name,
                    "size": size,
                    "kind": kind,
                }
            )
    # Exact output gets a higher weight because it survives a full link.  A
    # masked hit is still useful evidence for type and source identity.
    return {
        "functions": len(funcs),
        "exact_functions": sum(m["kind"] == "exact_bytes" for m in matches),
        "masked_functions": sum(m["kind"] == "exact_masked" for m in matches),
        "exact_bytes": exact_bytes,
        "masked_bytes": masked_bytes,
        "score": exact_bytes * 4 + masked_bytes,
        "matches": matches,
    }


def compile_one(
    item: tuple[str, Path, Profile],
    exact_idx: dict[Any, list[tuple[int, str]]],
    masked_idx: dict[Any, list[tuple[int, str]]],
) -> dict[str, Any]:
    core, source, profile = item
    key = cache_key(core, source, profile)
    old = cached_result(key)
    if old is not None:
        old["cached"] = True
        return old
    with tempfile.TemporaryDirectory(prefix="mickey-recovery-") as temporary:
        output = Path(temporary) / f"{source.stem}.o"
        includes = [arg for path in EXTRA_INCLUDE_DIRS for arg in ("-i", str(path))]
        command = [str(gb.MW), *profile.flags, *includes, "-c", str(source), "-o", str(output)]
        completed = subprocess.run(command, capture_output=True)
        result: dict[str, Any] = {
            "core": core,
            "source": source.as_posix(),
            "profile": profile.name,
            "compiled": completed.returncode == 0 and output.is_file(),
            "cached": False,
        }
        if not result["compiled"]:
            error = (completed.stdout + completed.stderr).decode("utf-8", "replace")
            result["error"] = next((line.strip() for line in error.splitlines() if "Error" in line), error[-300:])
        else:
            result.update(score_functions(matcher.parse_elf_funcs(output), exact_idx, masked_idx))
        write_cache(key, result)
        return result


def run_batch(
    items: list[tuple[str, Path, Profile]],
    exact_idx: dict[Any, list[tuple[int, str]]],
    masked_idx: dict[Any, list[tuple[int, str]]],
    workers: int,
) -> list[dict[str, Any]]:
    if not items:
        return []
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as pool:
        return list(pool.map(lambda item: compile_one(item, exact_idx, masked_idx), items))


def profile_totals(records: list[dict[str, Any]]) -> dict[str, dict[str, int]]:
    totals: dict[str, dict[str, int]] = {}
    for record in records:
        total = totals.setdefault(record["profile"], {"compiled": 0, "exact_bytes": 0, "masked_bytes": 0, "score": 0})
        total["compiled"] += int(record.get("compiled", False))
        total["exact_bytes"] += record.get("exact_bytes", 0)
        total["masked_bytes"] += record.get("masked_bytes", 0)
        total["score"] += record.get("score", 0)
    return totals


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=gb.GB, help="source family root")
    parser.add_argument("--cores", nargs="+", default=["ALL"], help="subdirectories or ALL")
    parser.add_argument("--pilot", type=int, default=12, help="files used for profile tournament")
    parser.add_argument("--keep-profiles", type=int, default=2, help="profiles retained after pilot")
    parser.add_argument("--full", action="store_true", help="run every profile for every file")
    parser.add_argument("--profile-grid", action="store_true", help="test all 32 combinations of the known compiler switches")
    parser.add_argument("--recursive", action="store_true", help="scan nested source directories and add the root include paths")
    parser.add_argument("--workers", type=int, default=max(2, min(12, (os.cpu_count() or 4))))
    parser.add_argument("--output", type=Path, default=ROOT / "build/recovery-factory.json")
    args = parser.parse_args(argv)

    global EXTRA_INCLUDE_DIRS
    if args.recursive:
        EXTRA_INCLUDE_DIRS = [args.root.resolve()]
        EXTRA_INCLUDE_DIRS.extend(path.resolve() for path in args.root.iterdir() if path.is_dir())
    files = source_files(args.root, args.cores, args.recursive)
    if not files:
        parser.error(f"no .cpp files found below {args.root}")
    print(f"Indexing retail functions for {len(files):,} candidate source files...")
    exact_idx, masked_idx, indexed = matcher.build_retail_index()
    profiles = profile_pool(exhaustive=args.profile_grid)
    pilot_files = files[: max(0, args.pilot)]
    pilot_items = [(core, source, profile) for core, source in pilot_files for profile in profiles]
    print(f"Pilot tournament {len(pilot_files):,} files x {len(profiles):,} profiles")
    records = run_batch(pilot_items, exact_idx, masked_idx, args.workers)
    totals = profile_totals(records)
    ranked = sorted(totals, key=lambda name: (-totals[name]["score"], -totals[name]["exact_bytes"], name))
    selected = ranked if args.full else ranked[: max(1, args.keep_profiles)]
    print("Profile ranking")
    for name in ranked:
        value = totals[name]
        marker = "*" if name in selected else " "
        print(f" {marker} {name:12s} exact={value['exact_bytes']:7,} masked={value['masked_bytes']:7,} score={value['score']:8,}")
    selected_profiles = [next(profile for profile in profiles if profile.name == name) for name in selected]
    remaining = files if args.full else files[len(pilot_files) :]
    batch = [(core, source, profile) for core, source in remaining for profile in selected_profiles]
    print(f"Sweep {len(remaining):,} files x {len(selected_profiles):,} selected profiles")
    records.extend(run_batch(batch, exact_idx, masked_idx, args.workers))

    # Select the best profile result for each source, with exact bytes as the
    # primary criterion and total evidence as the tie breaker.
    best: dict[str, dict[str, Any]] = {}
    for record in records:
        if not record.get("compiled"):
            continue
        key = record["source"]
        if key not in best or (record.get("exact_bytes", 0), record.get("score", 0)) > (
            best[key].get("exact_bytes", 0), best[key].get("score", 0)
        ):
            best[key] = record
    selected_records = list(best.values())
    payload = {
        "version": 2 if args.profile_grid else 1,
        "source_root": str(args.root),
        "retail_index_functions": indexed,
        "profiles_tested": [profile.name for profile in profiles],
        "profiles_selected": selected,
        "records": records,
        "best_per_source": selected_records,
        "totals": profile_totals(records),
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(payload, indent=1, sort_keys=True), encoding="utf-8")
    exact = sum(record.get("exact_bytes", 0) for record in selected_records)
    masked = sum(record.get("masked_bytes", 0) for record in selected_records)
    print(f"BEST SOURCES {len(selected_records):,} | exact={exact:,} B | masked={masked:,} B | report={args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
