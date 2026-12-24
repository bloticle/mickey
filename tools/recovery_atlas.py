"""Build a cached, object-level recovery atlas for the retail REL.

The expensive operation in a decompilation loop is a full link.  This tool
keeps the loop at the object boundary.  It inventories every explicit split,
hashes the candidate source and object, verifies sections that can already be
checked, and ranks the remaining work by expected verified bytes per minute.
Only changed candidates are rescanned on later runs.

Examples
--------
    python tools/recovery_atlas.py
    python tools/recovery_atlas.py --refresh --top 40
    python tools/recovery_atlas.py --json build/recovery-atlas.json
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from pathlib import Path
from struct import unpack_from
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

AREAS = (".text", ".rodata", ".data")
CACHE = ROOT / ".cache" / "recovery-atlas.json"


def digest(path: Path) -> str | None:
    if not path.is_file():
        return None
    return hashlib.sha256(path.read_bytes()).hexdigest()


def parse_ranges(path: Path = ROOT / "config/rel-splits.txt") -> dict[str, dict[str, list[tuple[int, int]]]]:
    """Return ``unit -> section -> intervals`` from the split manifest."""
    text = path.read_text(encoding="utf-8")
    result: dict[str, dict[str, list[tuple[int, int]]]] = {}
    for block in re.split(r"(?m)(?=^\S)", text):
        block = block.strip()
        if not block or block.startswith("#"):
            continue
        name, _, body = block.partition(":")
        if name == "Sections":
            continue
        areas: dict[str, list[tuple[int, int]]] = {}
        for area in AREAS:
            spans = [
                (int(a, 16), int(b, 16))
                for a, b in re.findall(
                    re.escape(area) + r"\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)",
                    body,
                )
            ]
            if spans:
                areas[area] = spans
        if areas:
            result[name] = areas
    return result


def owner_path(name: str) -> Path:
    from tools.source_groups import source_for

    owner = source_for(name)
    return ROOT / owner if owner.startswith("Code/") else ROOT / "src" / owner


def object_path(name: str) -> Path:
    return ROOT / "build" / (Path(name).stem + ".o")


def elf_sections(path: Path) -> dict[str, bytes]:
    """Read section payloads from a big-endian Wii ELF relocatable."""
    data = path.read_bytes()
    if len(data) < 52 or data[:6] != b"\x7fELF\x01\x02":
        raise ValueError(f"not a big-endian ELF object: {path}")
    shoff = unpack_from(">I", data, 32)[0]
    shentsize, shnum, shstrndx = unpack_from(">HHH", data, 46)
    sections = [
        unpack_from(">IIIIIIIIII", data, shoff + i * shentsize)
        for i in range(shnum)
    ]
    shstr = sections[shstrndx]
    names = data[shstr[4] : shstr[4] + shstr[5]]
    result: dict[str, bytes] = {}
    for section in sections:
        name_offset, kind, _, _, offset, size, *_ = section
        if name_offset >= len(names):
            continue
        end = names.find(b"\0", name_offset)
        name = names[name_offset:end].decode("utf-8", "replace")
        # SHT_NOBITS has no bytes in the file, while its size is still useful.
        result[name] = b"" if kind == 8 else data[offset : offset + size]
    return result


def elf_summary(path: Path) -> dict[str, int]:
    sections = elf_sections(path)
    return {
        "text_bytes": len(sections.get(".text", b"")),
        "rodata_bytes": len(sections.get(".rodata", b"")),
        "data_bytes": len(sections.get(".data", b"")),
        "reloc_text_bytes": len(sections.get(".rela.text", b"")),
        "reloc_data_bytes": len(sections.get(".rela.data", b"")),
    }


def retail_section(area: str) -> bytes:
    from tools.rel_batch import literal_data

    return literal_data(area)


def safe_compare(obj: Path, area: str, spans: list[tuple[int, int]]) -> tuple[int, str]:
    """Return verified bytes and a compact reason for one section."""
    expected = sum(end - start for start, end in spans)
    if len(spans) != 1:
        return 0, "multi_interval"
    start, end = spans[0]
    try:
        if area == ".text":
            from tools.rel_diff import compare

            actual, different, issues = compare(obj, start, end)
            if actual == expected and not different and not issues:
                return expected, "exact"
            return 0, f"mismatch:{len(different)}w/{len(issues)}r"
        from check_rel import section

        actual = section(obj, area.encode())
        if area == ".data":
            from tools.rel_batch import verify_writable

            issue = verify_writable(obj, start, end)
            if issue:
                return 0, f"mismatch:{issue}"
        if actual == retail_section(area)[start:end]:
            return expected, "exact"
        return 0, "mismatch:bytes"
    except (OSError, ValueError, IndexError, KeyError) as exc:
        return 0, f"uncheckable:{type(exc).__name__}"


def source_class(source: Path) -> str:
    text = source.as_posix()
    if "ThirdParty/Gamebryo" in text:
        return "upstream_gamebryo"
    if "/Scripting/Lua/" in text:
        return "upstream_lua"
    if "AutoRecovered" in text or "/unidentified/" in text:
        return "generated_or_unidentified"
    if "/Engine/" in text or "/Game/" in text:
        return "game_source"
    return "runtime_or_platform"


def estimate_minutes(source: Path, obj: Path, status: str, remaining: int) -> float:
    """Conservative effort estimate used only for queue ordering."""
    if remaining <= 0:
        return 0.05
    if obj.is_file() and status == "mismatch":
        return 0.25
    if obj.is_file():
        return 0.10
    if not source.is_file():
        return 30.0
    category = source_class(source)
    return {
        "upstream_gamebryo": 0.75,
        "upstream_lua": 1.00,
        "game_source": 2.00,
        "runtime_or_platform": 3.00,
        "generated_or_unidentified": 4.00,
    }[category]


def scan_one(name: str, areas: dict[str, list[tuple[int, int]]], old: dict[str, Any] | None) -> dict[str, Any]:
    source = owner_path(name)
    obj = object_path(name)
    source_hash = digest(source)
    object_hash = digest(obj)
    key_material = json.dumps(
        {"source": source_hash, "object": object_hash, "areas": areas, "retail": digest(ROOT / "targets.json")},
        sort_keys=True,
    ).encode()
    key = hashlib.sha256(key_material).hexdigest()
    if old and old.get("cache_key") == key:
        return old

    expected = sum(end - start for spans in areas.values() for start, end in spans)
    record: dict[str, Any] = {
        "unit": name,
        "source": source.relative_to(ROOT).as_posix(),
        "source_class": source_class(source),
        "source_exists": source.is_file(),
        "source_sha256": source_hash,
        "object": obj.relative_to(ROOT).as_posix(),
        "object_exists": obj.is_file(),
        "object_sha256": object_hash,
        "areas": areas,
        "expected_bytes": expected,
        "verified_bytes": 0,
        "sections": {},
        "cache_key": key,
    }
    if obj.is_file():
        try:
            record["object_summary"] = elf_summary(obj)
        except ValueError as exc:
            record["object_error"] = str(exc)

    if not source.is_file():
        record["status"] = "missing_source"
    elif not obj.is_file():
        record["status"] = "missing_object"
    else:
        for area, spans in areas.items():
            verified, reason = safe_compare(obj, area, spans)
            record["sections"][area] = {"verified_bytes": verified, "reason": reason}
            record["verified_bytes"] += verified
        record["status"] = "matched" if record["verified_bytes"] == expected else "mismatch"

    record["remaining_bytes"] = expected - record["verified_bytes"]
    minutes = estimate_minutes(source, obj, record["status"], record["remaining_bytes"])
    record["estimated_minutes"] = minutes
    record["bytes_per_minute"] = round(record["remaining_bytes"] / minutes, 1) if minutes else 0
    return record


def scan(refresh: bool = False) -> dict[str, Any]:
    ranges = parse_ranges()
    old_records: dict[str, Any] = {}
    if CACHE.is_file() and not refresh:
        try:
            old_records = json.loads(CACHE.read_text(encoding="utf-8")).get("records", {})
        except (OSError, json.JSONDecodeError):
            old_records = {}
    records = {
        name: scan_one(name, areas, old_records.get(name))
        for name, areas in ranges.items()
    }
    payload = {
        "version": 1,
        "retail": "orig/SEME4Q/files/MickeyF213923.213924.rel",
        "records": records,
    }
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps(payload, indent=1, sort_keys=True), encoding="utf-8")
    return payload


def print_report(payload: dict[str, Any], top: int) -> None:
    records = list(payload["records"].values())
    matched = [r for r in records if r["status"] == "matched"]
    candidates = sorted(
        (r for r in records if r["remaining_bytes"] > 0 and r["source_exists"]),
        key=lambda r: (-r["bytes_per_minute"], -r["remaining_bytes"], r["unit"]),
    )
    expected = sum(r["expected_bytes"] for r in records)
    verified = sum(r["verified_bytes"] for r in records)
    print(
        f"ATLAS {len(records):,} units | {verified:,}/{expected:,} explicit bytes verified "
        f"({verified / expected * 100:.2f}%) | {len(matched):,} complete"
        if expected
        else f"ATLAS {len(records):,} units"
    )
    print("\nHighest-value next candidates")
    print("rank  bytes/min  remaining  source class              unit")
    for index, record in enumerate(candidates[:top], 1):
        print(
            f"{index:4d}  {record['bytes_per_minute']:9,.1f}  {record['remaining_bytes']:9,}  "
            f"{record['source_class'][:24]:24s}  {record['unit']}"
        )
    counts: dict[str, int] = {}
    for record in records:
        counts[record["status"]] = counts.get(record["status"], 0) + 1
    print("\nStatuses")
    print("  " + ", ".join(f"{key}={value:,}" for key, value in sorted(counts.items())))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--refresh", action="store_true", help="ignore the previous cache")
    parser.add_argument("--top", type=int, default=25, help="number of ranked candidates to print")
    parser.add_argument("--json", type=Path, help="also write the atlas to this path")
    args = parser.parse_args(argv)
    payload = scan(args.refresh)
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(payload, indent=1, sort_keys=True), encoding="utf-8")
    print_report(payload, max(0, args.top))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
