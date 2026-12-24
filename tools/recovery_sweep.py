"""Parallel, cached compiler tournament against every named retail function.

The sweep does not depend on callers or symbol references.  It compiles each
candidate translation unit under a small family-specific set of CodeWarrior
profiles, compares emitted functions with all known DOL and REL function
bodies, and deduplicates hits by retail address.  Exact and relocation-masked
evidence are reported separately.

Examples
--------
    python tools/recovery_sweep.py --workers 12
    python tools/recovery_sweep.py --family default --workers 12
    python tools/recovery_sweep.py --refresh --json build/recovery-sweep.json
"""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))

import match_gamebryo_funcs as matcher  # noqa: E402

COMPILER = ROOT / "local/Wii/1.3/mwcceppc.exe"
CACHE = ROOT / ".cache/recovery-sweep"
OUTPUT = ROOT / "build/recovery-sweep.json"


@dataclass(frozen=True)
class Profile:
    name: str
    flags: tuple[str, ...]


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def source_family(path: Path) -> str:
    text = path.as_posix()
    if "/ThirdParty/Gamebryo/" in text:
        return "gamebryo"
    if "/ThirdParty/Kynapse/" in text:
        return "kynapse"
    if "/ThirdParty/MSL/" in text:
        return "msl"
    if "/ThirdParty/zlib/" in text:
        return "zlib"
    if "/ThirdParty/Revolution/" in text:
        name = path.name.lower()
        if name.startswith("gx"):
            return "rvl_gx"
        if name.startswith(("dvd", "dvf")):
            return "rvl_dvd"
        if name.startswith("exi"):
            return "rvl_exi"
        return "rvl_os"
    if "/Scripting/Lua/" in text:
        return "lua"
    return "default"


def replace_option(flags: list[str], key: str, value: str) -> list[str]:
    result = list(flags)
    for i in range(len(result) - 1):
        if result[i] == key:
            result[i + 1] = value
            return result
    result.extend((key, value))
    return result


def option_value(flags: tuple[str, ...], key: str, fallback: str) -> str:
    for i, value in enumerate(flags[:-1]):
        if value == key:
            return flags[i + 1]
    return fallback


def base_flags(family: str, config: dict[str, Any]) -> tuple[str, ...]:
    if family == "default":
        return ("-proc", "gekko", "-O4,p", "-func_align", "4", "-fp", "hard",
                "-Cpp_exceptions", "off", "-RTTI", "off", "-use_lmw_stmw", "on",
                "-inline", "noauto", "-str", "pool,readonly", "-enum", "int",
                "-sdata", "0", "-sdata2", "0")
    return tuple(config[family]["flags"])


def profiles_for(family: str, config: dict[str, Any]) -> list[Profile]:
    base = base_flags(family, config)
    candidates: list[tuple[str, list[str]]] = [("base", list(base))]
    lmw = option_value(base, "-use_lmw_stmw", "on")
    candidates.append(("lmw_" + ("off" if lmw == "on" else "on"), replace_option(list(base), "-use_lmw_stmw", "off" if lmw == "on" else "on")))
    inline = option_value(base, "-inline", "noauto")
    candidates.append(("inline_variant", replace_option(list(base), "-inline", "auto" if "noauto" in inline else "noauto")))
    align = option_value(base, "-func_align", "4")
    candidates.append(("align_variant", replace_option(list(base), "-func_align", "16" if align != "16" else "4")))
    string_mode = option_value(base, "-str", "pool,readonly")
    candidates.append(("string_variant", replace_option(list(base), "-str", "reuse" if string_mode != "reuse" else "pool,readonly")))
    sdata = option_value(base, "-sdata", "0")
    candidates.append(("sdata_variant", replace_option(replace_option(list(base), "-sdata", "8" if sdata == "0" else "0"), "-sdata2", "8" if sdata == "0" else "0")))
    result: list[Profile] = []
    seen: set[tuple[str, ...]] = set()
    for name, flags in candidates:
        value = tuple(flags)
        if value not in seen:
            seen.add(value)
            result.append(Profile(name, value))
    return result


def retail_indices() -> tuple[dict[Any, list[tuple[int, str]]], dict[Any, list[tuple[int, str]]], dict[Any, list[tuple[int, str]]], dict[Any, list[tuple[int, str]]], int, int]:
    dol_exact, dol_masked, dol_count = matcher.build_retail_index()
    from tools.rel_diff import reference

    _, rel_text, _, _ = reference()
    rel_exact: dict[Any, list[tuple[int, str]]] = defaultdict(list)
    rel_masked: dict[Any, list[tuple[int, str]]] = defaultdict(list)
    pattern = re.compile(r"^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//\s*type:function.*?\bsize:0x([0-9A-Fa-f]+)")
    rel_count = 0
    for line in (ROOT / "config/rel-symbols.txt").read_text().splitlines():
        found = pattern.match(line)
        if not found:
            continue
        name, address_text, size_text = found.groups()
        address, size = int(address_text, 16), int(size_text, 16)
        if size < 4 or size & 3 or address + size > len(rel_text):
            continue
        words = struct.unpack(f">{size // 4}I", rel_text[address : address + size])
        masked = tuple(matcher.mask_word_ppc(word) for word in words)
        rel_exact[(size, words)].append((address, name))
        rel_masked[(size, masked)].append((address, name))
        rel_count += 1
    return dol_exact, dol_masked, rel_exact, rel_masked, dol_count, rel_count


def source_paths(family_filter: str | None) -> list[tuple[Path, str]]:
    paths = sorted(set(ROOT.joinpath("Code").rglob("*.cpp")) | set(ROOT.joinpath("Code").rglob("*.c")))
    result = []
    for path in paths:
        family = source_family(path)
        # Gamebryo has a dedicated runner with the Wii shim and its complete
        # header map.  That runner already covers 617 upstream translation units.
        if family == "gamebryo":
            continue
        if family_filter and family != family_filter:
            continue
        result.append((path, family))
    return result


def compiler_hash() -> str:
    return digest(COMPILER.read_bytes()) if COMPILER.is_file() else "missing"


def matching_functions(
    functions: list[tuple[str, int, tuple[int, ...], tuple[int, ...]]],
    indices: tuple[dict[Any, list[tuple[int, str]]], ...],
) -> dict[str, Any]:
    dol_exact, dol_masked, rel_exact, rel_masked = indices
    hits: list[dict[str, Any]] = []
    for name, size, words, masked in functions:
        for target, exact_index, masked_index in (
            ("dol", dol_exact, dol_masked),
            ("rel", rel_exact, rel_masked),
        ):
            exact = exact_index.get((size, words), [])
            if exact:
                address, retail_name = exact[0]
                hits.append({"target": target, "address": address, "size": size,
                             "kind": "exact", "source_symbol": name,
                             "retail_symbol": retail_name})
                continue
            masked_hits = masked_index.get((size, masked), []) if size >= 16 else []
            if masked_hits:
                address, retail_name = masked_hits[0]
                hits.append({"target": target, "address": address, "size": size,
                             "kind": "relocation_masked", "source_symbol": name,
                             "retail_symbol": retail_name})
    unique: dict[tuple[str, int], dict[str, Any]] = {}
    for hit in hits:
        key = hit["target"], hit["address"]
        prior = unique.get(key)
        if prior is None or (hit["kind"] == "exact") > (prior["kind"] == "exact"):
            unique[key] = hit
    values = list(unique.values())
    return {
        "functions": len(functions),
        "exact_bytes": sum(hit["size"] for hit in values if hit["kind"] == "exact"),
        "masked_bytes": sum(hit["size"] for hit in values if hit["kind"] == "relocation_masked"),
        "exact_functions": sum(hit["kind"] == "exact" for hit in values),
        "masked_functions": sum(hit["kind"] == "relocation_masked" for hit in values),
        "matches": values,
    }


def compile_one(
    item: tuple[Path, str, Profile],
    indices: tuple[dict[Any, list[tuple[int, str]]], ...],
    target_hash: str,
    refresh: bool,
) -> dict[str, Any]:
    source, family, profile = item
    source_hash = digest(source.read_bytes())
    include_roots = [ROOT / "Code", ROOT / "Code/Engine", ROOT / "Code/Game",
                     ROOT / "Code/ThirdParty", source.parent]
    if family.startswith("rvl_"):
        include_roots.append(ROOT / "Code/ThirdParty/Revolution")
    include_roots = list(dict.fromkeys(path.resolve() for path in include_roots))
    includes = ["-gccinc", *[arg for path in include_roots for arg in ("-i", str(path))]]
    key_data = [source.as_posix(), source_hash, family, profile.name, profile.flags,
                [path.as_posix() for path in include_roots], compiler_hash(), target_hash]
    key = hashlib.sha256(json.dumps(key_data, sort_keys=True).encode()).hexdigest()
    cache_path = CACHE / f"{key}.json"
    if not refresh and cache_path.is_file():
        try:
            value = json.loads(cache_path.read_text(encoding="utf-8"))
            value["cached"] = True
            return value
        except (OSError, json.JSONDecodeError):
            pass
    with tempfile.TemporaryDirectory(prefix="mickey-sweep-") as temporary:
        output = Path(temporary) / (source.stem + ".o")
        command = [str(COMPILER), *profile.flags, *includes, "-c", str(source), "-o", str(output)]
        try:
            completed = subprocess.run(command, capture_output=True, timeout=180)
        except subprocess.TimeoutExpired:
            record = {"source": source.relative_to(ROOT).as_posix(), "family": family,
                      "profile": profile.name, "compiled": False, "error": "timeout", "cached": False}
        else:
            record = {"source": source.relative_to(ROOT).as_posix(), "family": family,
                      "profile": profile.name, "compiled": completed.returncode == 0 and output.is_file(),
                      "cached": False}
            if record["compiled"]:
                try:
                    record.update(matching_functions(matcher.parse_elf_funcs(output), indices))
                except (OSError, ValueError, IndexError, struct.error) as exc:
                    record["compiled"] = False
                    record["error"] = f"parse:{type(exc).__name__}:{exc}"
            else:
                message = (completed.stdout + completed.stderr).decode("utf-8", "replace")
                record["error"] = next((line.strip() for line in message.splitlines() if "Error" in line), message[-240:])
    CACHE.mkdir(parents=True, exist_ok=True)
    cache_path.write_text(json.dumps(record, sort_keys=True), encoding="utf-8")
    return record


def aggregate(records: list[dict[str, Any]]) -> dict[str, Any]:
    best_by_source: dict[str, dict[str, Any]] = {}
    for record in records:
        if not record.get("compiled"):
            continue
        key = record["source"]
        old = best_by_source.get(key)
        score = (record.get("exact_bytes", 0), record.get("masked_bytes", 0))
        if old is None or score > (old.get("exact_bytes", 0), old.get("masked_bytes", 0)):
            best_by_source[key] = record
    unique: dict[tuple[str, int], dict[str, Any]] = {}
    for record in best_by_source.values():
        for hit in record.get("matches", []):
            key = hit["target"], hit["address"]
            old = unique.get(key)
            if old is None or (hit["kind"] == "exact") > (old["kind"] == "exact"):
                unique[key] = {**hit, "source": record["source"], "profile": record["profile"]}
    exact = [hit for hit in unique.values() if hit["kind"] == "exact"]
    masked = [hit for hit in unique.values() if hit["kind"] == "relocation_masked"]
    by_family: dict[str, dict[str, int]] = defaultdict(lambda: {"files": 0, "exact_bytes": 0, "masked_bytes": 0})
    for path, record in best_by_source.items():
        stat = by_family[record["family"]]
        stat["files"] += 1
    for hit in exact:
        by_family[source_family(ROOT / hit["source"])]["exact_bytes"] += hit["size"]
    for hit in masked:
        by_family[source_family(ROOT / hit["source"])]["masked_bytes"] += hit["size"]
    return {"best_per_source": list(best_by_source.values()), "unique_matches": list(unique.values()),
            "exact_bytes": sum(hit["size"] for hit in exact),
            "masked_bytes": sum(hit["size"] for hit in masked),
            "exact_functions": len(exact), "masked_functions": len(masked),
            "families": dict(by_family)}


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--family", help="limit to one compiler profile family")
    parser.add_argument("--workers", type=int, default=max(2, min(12, os.cpu_count() or 4)))
    parser.add_argument("--refresh", action="store_true", help="discard cached compile scores")
    parser.add_argument("--json", type=Path, default=OUTPUT)
    args = parser.parse_args(argv)
    config = json.loads((ROOT / "config/flags.json").read_text(encoding="utf-8"))
    dol_exact, dol_masked, rel_exact, rel_masked, dol_count, rel_count = retail_indices()
    indices = dol_exact, dol_masked, rel_exact, rel_masked
    retail_material = (ROOT / "orig/SEME4Q/sys/main.dol").read_bytes() + (ROOT / "orig/SEME4Q/files/MickeyF213923.213924.rel").read_bytes()
    target_hash = digest(retail_material)
    sources = source_paths(args.family)
    items: list[tuple[Path, str, Profile]] = []
    for source, family in sources:
        items.extend((source, family, profile) for profile in profiles_for(family, config))
    print(f"INDEX DOL={dol_count:,} REL={rel_count:,} retail functions")
    print(f"SWEEP {len(sources):,} source files x {len(items) // max(1, len(sources)):,} profiles = {len(items):,} compile candidates")
    records: list[dict[str, Any]] = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.workers)) as pool:
        futures = [pool.submit(compile_one, item, indices, target_hash, args.refresh) for item in items]
        for count, future in enumerate(concurrent.futures.as_completed(futures), 1):
            records.append(future.result())
            if count % 100 == 0 or count == len(futures):
                compiled = sum(bool(row.get("compiled")) for row in records)
                print(f"  {count:,}/{len(futures):,} profiles complete, {compiled:,} compiled")
    scored = aggregate(records)
    payload = {"version": 1, "retail_functions": {"dol": dol_count, "rel": rel_count},
               "source_files": len(sources), "compile_candidates": len(items),
               "compiled_profiles": sum(bool(row.get("compiled")) for row in records),
               "records": records, **scored}
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(payload, indent=1, sort_keys=True), encoding="utf-8")
    print(f"SWEEP HITS exact={scored['exact_bytes']:,} B/{scored['exact_functions']:,} functions; "
          f"relocation-masked={scored['masked_bytes']:,} B/{scored['masked_functions']:,} functions")
    print("Per-family best-source unique retail hits")
    for family, row in sorted(scored["families"].items(), key=lambda item: -item[1]["exact_bytes"]):
        print(f"  {family:12s} {row['exact_bytes']:9,} exact B  {row['masked_bytes']:9,} masked B  {row['files']:4,} sources")
    print(f"REPORT {args.json}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
