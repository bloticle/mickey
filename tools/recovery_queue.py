"""Build a whole-project recovery queue from retail evidence.

This is the cheap planning pass for the recovery factory.  It inventories both
the main DOL and the game REL, reuses already-built objects, verifies every
range that can be checked in isolation, and ranks the remaining source files
by verified bytes per estimated compile minute.  The output is deliberately
machine readable so a later compiler tournament can consume the same queue
without rescanning the disc or relinking the game.

Examples
--------
    python tools/recovery_queue.py --top 40
    python tools/recovery_queue.py --json build/recovery-queue.json --emit build/recovery-queue.ps1
    python tools/recovery_queue.py --refresh --family lua
"""

from __future__ import annotations

import argparse
import hashlib
from functools import cache
import json
import os
import re
import shlex
from collections import defaultdict
from dataclasses import dataclass, asdict
from pathlib import Path
from struct import unpack_from
from typing import Any, Iterable

ROOT = Path(__file__).resolve().parent.parent
import sys

sys.path.insert(0, str(ROOT))

AREAS = (".init", ".text", ".rodata", ".ctors", ".dtors", ".data", ".sdata", ".sbss", ".sdata2", ".bss")
# NOBITS sections reserve addresses in the linked image but have no bytes in
# the file.  Keep them in the manifest so layout can still be checked, while
# keeping byte progress comparable to the actual DOL/REL payload.
FILE_AREAS = tuple(area for area in AREAS if area not in (".sbss", ".bss"))
LAYOUT_AREAS = (".sbss", ".bss")
CACHE_VERSION = 4
CACHE = ROOT / ".cache" / "recovery-queue.json"


@cache
def sha256(path: Path) -> str | None:
    if not path.is_file():
        return None
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def parse_splits(path: Path, target: str) -> list[dict[str, Any]]:
    """Parse a split manifest while retaining all section intervals."""
    records: list[dict[str, Any]] = []
    for block in re.split(r"(?m)(?=^\S)", path.read_text(encoding="utf-8")):
        block = block.strip()
        if not block or block.startswith("#") or block.startswith("Sections:"):
            continue
        name, separator, body = block.partition(":")
        if not separator:
            continue
        areas: dict[str, list[tuple[int, int]]] = {}
        for area in AREAS:
            spans = [
                (int(start, 16), int(end, 16))
                for start, end in re.findall(
                    re.escape(area) + r"\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", body
                )
            ]
            if spans:
                areas[area] = spans
        if areas:
            records.append({"target": target, "unit": name, "areas": areas})
    return records


@cache
def dol_image() -> bytes:
    return (ROOT / "orig/SEME4Q/sys/main.dol").read_bytes()


@cache
def dol_sections() -> list[tuple[int, int, int]]:
    data = dol_image()
    offsets = unpack_from(">7I", data, 0)
    addresses = unpack_from(">7I", data, 0x48)
    sizes = unpack_from(">7I", data, 0x90)
    offsets += unpack_from(">11I", data, 0x1C)
    addresses += unpack_from(">11I", data, 0x64)
    sizes += unpack_from(">11I", data, 0xAC)
    return [(address, address + size, offset) for offset, address, size in zip(offsets, addresses, sizes) if size]


def dol_bytes(start: int, size: int) -> bytes:
    data = dol_image()
    for low, high, offset in dol_sections():
        if low <= start and start + size <= high:
            pos = offset + start - low
            return data[pos : pos + size]
    raise ValueError(f"DOL address is outside a section 0x{start:08X}..0x{start + size:08X}")


def rel_area(area: str) -> bytes:
    from tools.rel_batch import literal_data

    if area not in (".rodata", ".data"):
        raise ValueError(area)
    return literal_data(area)


def elf_sections(path: Path) -> dict[str, bytes]:
    data = path.read_bytes()
    if len(data) < 52 or data[:6] != b"\x7fELF\x01\x02":
        raise ValueError(f"not a big-endian Wii ELF object: {path}")
    shoff = unpack_from(">I", data, 32)[0]
    shentsize, shnum, shstrndx = unpack_from(">HHH", data, 46)
    headers = [unpack_from(">IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    strings = headers[shstrndx]
    names = data[strings[4] : strings[4] + strings[5]]
    result: dict[str, bytes] = {}
    for header in headers:
        offset, kind, size = header[4], header[1], header[5]
        name_offset = header[0]
        if name_offset >= len(names):
            continue
        end = names.find(b"\0", name_offset)
        name = names[name_offset:end].decode("utf-8", "replace")
        result[name] = bytes(size) if kind == 8 else data[offset : offset + size]
    return result


def relocation_masks(path: Path, section: str = ".text") -> set[int]:
    """Return instruction offsets whose immediate fields are link-dependent."""
    data = path.read_bytes()
    shoff = unpack_from(">I", data, 32)[0]
    shentsize, shnum, shstrndx = unpack_from(">HHH", data, 46)
    headers = [unpack_from(">IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    names = data[headers[shstrndx][4] : headers[shstrndx][4] + headers[shstrndx][5]]
    wanted = ".rela" + section
    for header in headers:
        name_offset = header[0]
        end = names.find(b"\0", name_offset) if name_offset < len(names) else -1
        if end < 0 or names[name_offset:end].decode("utf-8", "replace") != wanted:
            continue
        return {unpack_from(">I", data, header[4] + i)[0] & ~3 for i in range(0, header[5], 12)}
    return set()


def masked_dol_equal(actual: bytes, expected: bytes, obj: Path, section: str) -> tuple[int, int]:
    """Compare an object section to DOL, masking only relocation immediates."""
    masks = relocation_masks(obj, section)
    words = min(len(actual), len(expected)) // 4
    same = 0
    for index in range(words):
        offset = index * 4
        left = int.from_bytes(actual[offset : offset + 4], "big")
        right = int.from_bytes(expected[offset : offset + 4], "big")
        if offset in masks:
            # Relocation records identify a link-dependent word.  Keep the
            # opcode and compare the remaining instruction bits.
            if (left & 0xFC000000) == (right & 0xFC000000):
                same += 4
        elif left == right:
            same += 4
    return same, words * 4


def source_path(name: str) -> Path:
    from tools.source_groups import source_for

    owner = source_for(name)
    return ROOT / owner if owner.startswith("Code/") else ROOT / "src" / owner


def family(path: Path) -> str:
    text = path.as_posix()
    if "/ThirdParty/Gamebryo/" in text:
        return "gamebryo"
    if "/ThirdParty/Kynapse/" in text:
        return "kynapse"
    if "/ThirdParty/Revolution/" in text:
        return "revolution"
    if "/ThirdParty/MSL/" in text:
        return "msl"
    if "/ThirdParty/zlib/" in text:
        return "zlib"
    if "/Scripting/Lua/" in text:
        return "lua"
    if "/Engine/" in text:
        return "engine"
    if "/Game/" in text:
        return "game"
    if "/unidentified/" in text:
        return "unidentified"
    return "runtime"


def effort_minutes(source: Path, status: str, remaining: int, family_name: str) -> float:
    if remaining <= 0:
        return 0.05
    if status == "mismatch_object":
        return 0.20
    if status == "missing_object":
        return {"gamebryo": 0.75, "lua": 1.0, "zlib": 1.0, "msl": 1.0, "revolution": 1.5, "kynapse": 1.5}.get(family_name, 2.0)
    if not source.is_file():
        return 30.0
    return {"gamebryo": 0.75, "lua": 1.0, "zlib": 1.0, "msl": 1.0, "revolution": 1.5, "kynapse": 1.5, "engine": 2.0, "game": 2.5}.get(family_name, 3.0)


def verify_record(record: dict[str, Any], obj: Path) -> None:
    target = record["target"]
    areas = record["areas"]
    sections = elf_sections(obj)
    record["layout_bytes"] = 0
    record["layout_verified_bytes"] = 0
    record["verification_errors"] = []
    for area, spans in areas.items():
        expected_size = sum(end - start for start, end in spans)
        actual = sections.get(area, b"")
        result = {
            "expected_bytes": expected_size if area in FILE_AREAS else 0,
            "layout_bytes": expected_size if area in LAYOUT_AREAS else 0,
            "verified_bytes": 0,
            "layout_verified_bytes": 0,
            "kind": "missing_section",
        }
        if len(spans) != 1:
            result["kind"] = "multi_interval"
            if area in LAYOUT_AREAS:
                record["verification_errors"].append(f"{area}:multi_interval")
        elif area in LAYOUT_AREAS:
            # elf_sections represents SHT_NOBITS as zero-filled bytes, so its
            # length is the section's reserved size.  This is a layout check,
            # not file-byte evidence.
            if len(actual) == expected_size:
                result.update(layout_verified_bytes=expected_size, kind="layout_exact")
            else:
                result["kind"] = "layout_size_mismatch"
                record["verification_errors"].append(f"{area}:size")
        elif len(actual) != expected_size:
            result["kind"] = "size_mismatch"
            # The DOL linker aligns these data contributions to eight bytes.
            # Only credit bytes emitted by the compiler. The link must still
            # reproduce the trailing zeros before the whole range can pass.
            start, end = spans[0]
            if (
                target == "dol"
                and area in (".rodata", ".data", ".sdata", ".sdata2")
                and actual
                and start % 8 == 0
                and end % 8 == 0
                and 0 < expected_size - len(actual) < 8
                and not sections.get(".rela" + area)
                and not sections.get(".rel" + area)
            ):
                expected = dol_bytes(start, expected_size)
                if actual.ljust(expected_size, b"\0") == expected:
                    result.update(kind="exact_prefix", verified_bytes=len(actual),
                                  unverified_padding_bytes=expected_size - len(actual))
        else:
            start, end = spans[0]
            if target == "rel" and area == ".text":
                try:
                    from tools.rel_diff import compare

                    size, differences, issues = compare(obj, start, end)
                    if size == expected_size and not differences and not issues:
                        result.update(verified_bytes=expected_size, kind="exact")
                    else:
                        result.update(kind="mismatch", different_words=len(differences), relocation_issues=len(issues))
                except (OSError, ValueError, IndexError, KeyError) as exc:
                    result["kind"] = "uncheckable_" + type(exc).__name__
                    record["verification_errors"].append(f"{area}:{type(exc).__name__}")
            elif target == "rel" and area in (".rodata", ".data"):
                try:
                    from tools.recovery_atlas import safe_compare

                    verified, reason = safe_compare(obj, area, spans)
                    result.update(verified_bytes=verified, kind=reason)
                    if not verified and reason.startswith("uncheckable"):
                        record["verification_errors"].append(f"{area}:{reason}")
                except (OSError, ValueError, IndexError, KeyError) as exc:
                    result["kind"] = "uncheckable_" + type(exc).__name__
                    record["verification_errors"].append(f"{area}:{type(exc).__name__}")
            else:
                try:
                    expected = dol_bytes(start, expected_size) if target == "dol" else rel_area(area)[start:end]
                    if actual == expected:
                        result.update(verified_bytes=expected_size, kind="exact")
                    elif target == "dol" and area == ".text":
                        same, comparable = masked_dol_equal(actual, expected, obj, area)
                        result.update(verified_bytes=same, kind="reloc_masked", comparable_bytes=comparable)
                    else:
                        result["kind"] = "mismatch"
                except (OSError, ValueError, IndexError, KeyError) as exc:
                    result["kind"] = "uncheckable_" + type(exc).__name__
                    record["verification_errors"].append(f"{area}:{type(exc).__name__}")
        record["sections"][area] = result
        record["verified_bytes"] += result["verified_bytes"]
        record["layout_bytes"] += result["layout_bytes"]
        record["layout_verified_bytes"] += result["layout_verified_bytes"]


def build(refresh: bool = False, family_filter: str | None = None) -> dict[str, Any]:
    sha256.cache_clear()
    dol_image.cache_clear()
    dol_sections.cache_clear()
    entries = parse_splits(ROOT / "config/splits.txt", "dol") + parse_splits(ROOT / "config/rel-splits.txt", "rel")
    old: dict[str, Any] = {}
    if CACHE.is_file() and not refresh:
        try:
            old = json.loads(CACHE.read_text(encoding="utf-8")).get("units", {})
        except (OSError, json.JSONDecodeError):
            old = {}
    units: dict[str, dict[str, Any]] = {}
    for entry in entries:
        name = entry["unit"]
        source = source_path(name)
        family_name = family(source)
        if family_filter and family_name != family_filter.lower():
            continue
        key = entry["target"] + ":" + name
        # Both link drivers compile to build/<stem>.o. DTK's obj trees
        # contain retail splits and cannot establish source recovery.
        obj = ROOT / "build" / (Path(name).stem + ".o")
        expected = sum(end - start for area, spans in entry["areas"].items() if area in FILE_AREAS for start, end in spans)
        layout_bytes = sum(end - start for area, spans in entry["areas"].items() if area in LAYOUT_AREAS for start, end in spans)
        material = {"version": CACHE_VERSION, "target": entry["target"], "unit": name, "areas": entry["areas"], "source": sha256(source), "object": sha256(obj), "retail": sha256(ROOT / "targets.json")}
        cache_key = hashlib.sha256(json.dumps(material, sort_keys=True).encode()).hexdigest()
        if old.get(key, {}).get("cache_key") == cache_key:
            record = old[key]
            units[key] = record
            continue
        record = {
            "target": entry["target"], "unit": name, "source": source.relative_to(ROOT).as_posix(), "source_exists": source.is_file(),
            "source_sha256": material["source"], "object": obj.relative_to(ROOT).as_posix(), "object_exists": obj.is_file(),
            "object_sha256": material["object"], "areas": entry["areas"], "expected_bytes": expected,
            "layout_bytes": layout_bytes, "verified_bytes": 0, "layout_verified_bytes": 0,
            "remaining_bytes": expected, "sections": {}, "family": family_name, "cache_key": cache_key,
        }
        if not source.is_file():
            record["status"] = "missing_source"
        elif not obj.is_file():
            record["status"] = "missing_object"
        else:
            try:
                verify_record(record, obj)
                record["status"] = "matched" if record["verified_bytes"] == expected else "mismatch_object"
            except (OSError, ValueError, IndexError, KeyError) as exc:
                record["status"] = "uncheckable"
                record["error"] = f"{type(exc).__name__}: {exc}"
        record["remaining_bytes"] = max(0, expected - record["verified_bytes"])
        record["estimated_minutes"] = effort_minutes(source, record["status"], record["remaining_bytes"], family_name)
        record["bytes_per_minute"] = round(record["remaining_bytes"] / record["estimated_minutes"], 1) if record["estimated_minutes"] else 0
        units[key] = record

    source_rows: dict[str, dict[str, Any]] = {}
    for record in units.values():
        key = record["source"]
        row = source_rows.setdefault(key, {"source": key, "family": record["family"], "targets": set(), "units": [], "expected_bytes": 0, "verified_bytes": 0, "remaining_bytes": 0, "layout_bytes": 0, "layout_verified_bytes": 0, "estimated_minutes": 0.0})
        row["targets"].add(record["target"])
        row["units"].append(record["target"] + ":" + record["unit"])
        row["expected_bytes"] += record["expected_bytes"]
        row["verified_bytes"] += record["verified_bytes"]
        row["remaining_bytes"] += record["remaining_bytes"]
        row["layout_bytes"] += record.get("layout_bytes", 0)
        row["layout_verified_bytes"] += record.get("layout_verified_bytes", 0)
        row["estimated_minutes"] = max(row["estimated_minutes"], record["estimated_minutes"])
    sources = []
    for row in source_rows.values():
        row["targets"] = sorted(row["targets"])
        row["unit_count"] = len(row["units"])
        row["bytes_per_minute"] = round(row["remaining_bytes"] / row["estimated_minutes"], 1) if row["estimated_minutes"] else 0
        sources.append(row)
    sources.sort(key=lambda row: (-row["bytes_per_minute"], -row["remaining_bytes"], row["source"]))
    payload = {"version": CACHE_VERSION, "retail_targets": json.loads((ROOT / "targets.json").read_text(encoding="utf-8")), "units": units, "sources": sources}
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps(payload, indent=1, sort_keys=True), encoding="utf-8")
    return payload


def emit_commands(payload: dict[str, Any], path: Path, top: int) -> None:
    lines = ["# Generated by tools/recovery_queue.py", "$ErrorActionPreference = 'Stop'", ""]
    for row in payload["sources"][:top]:
        source = row["source"]
        if row["family"] == "gamebryo":
            core = Path(source).parent.name
            lines.append(f"# {row['remaining_bytes']:,} bytes across {row['unit_count']} units")
            lines.append(f"python tools/recovery_factory.py --root Code/ThirdParty/Gamebryo --cores {core} --pilot 8 --keep-profiles 2")
        elif row["targets"] == ["rel"]:
            lines.append(f"# {row['remaining_bytes']:,} bytes across {row['unit_count']} REL units")
            lines.append(f"python tools/rel_batch.py {shlex.quote(source)}")
        else:
            lines.append(f"# Probe {source} ({row['remaining_bytes']:,} bytes)")
            lines.append(f"python tools/recovery_queue.py --family {row['family']} --top 20")
        lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8")


def report(payload: dict[str, Any], top: int) -> None:
    records = list(payload["units"].values())
    expected = sum(record["expected_bytes"] for record in records)
    verified = sum(record["verified_bytes"] for record in records)
    exact = sum(
        section.get("verified_bytes", 0)
        for record in records
        for section in record.get("sections", {}).values()
        if section.get("kind") in ("exact", "exact_prefix")
    )
    relocation_masked = sum(
        section.get("verified_bytes", 0)
        for record in records
        for section in record.get("sections", {}).values()
        if section.get("kind") == "reloc_masked"
    )
    target_bytes = sum(target["size"] for target in payload["retail_targets"]["targets"].values())
    counts: dict[str, int] = defaultdict(int)
    for record in records:
        counts[record["status"]] += 1
    layout = sum(record.get("layout_bytes", 0) for record in records)
    layout_verified = sum(record.get("layout_verified_bytes", 0) for record in records)
    print(f"QUEUE {len(records):,} ranges | {verified:,}/{expected:,} range bytes verified ({verified / expected:.2%})")
    print(
        f"TARGET {exact:,}/{target_bytes:,} exact bytes ({exact / target_bytes:.2%}); "
        f"plus {relocation_masked:,} relocation-masked bytes gives "
        f"{verified / target_bytes:.2%} range-evidence coverage"
    )
    if layout:
        print(f"Layout {layout_verified:,}/{layout:,} BSS bytes sized ({layout_verified / layout:.2%})")
    print("Statuses " + ", ".join(f"{key}={value:,}" for key, value in sorted(counts.items())))
    print("\nHighest-value source batches")
    print("rank  bytes/min  remaining  units  family       source")
    for index, row in enumerate(payload["sources"][:top], 1):
        print(f"{index:4d}  {row['bytes_per_minute']:9,.1f}  {row['remaining_bytes']:9,}  {row['unit_count']:5d}  {row['family'][:10]:10s}  {row['source']}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--refresh", action="store_true", help="ignore the prior content-addressed scan")
    parser.add_argument("--family", help="limit the scan to one compiler/source family")
    parser.add_argument("--top", type=int, default=30)
    parser.add_argument("--json", type=Path, help="also write the queue to this path")
    parser.add_argument("--emit", type=Path, help="write a PowerShell batch for the highest-value sources")
    args = parser.parse_args(argv)
    payload = build(args.refresh, args.family)
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(payload, indent=1, sort_keys=True), encoding="utf-8")
    if args.emit:
        args.emit.parent.mkdir(parents=True, exist_ok=True)
        emit_commands(payload, args.emit, max(0, args.top))
    report(payload, max(0, args.top))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
