"""Inventory named entries only. Does not inspect payloads or nested archives."""
from collections import Counter
from pathlib import Path
import struct

ROOT = Path("orig/SEME4Q/files")


def members(stream):
    header = stream.read(64)
    if header[:4] == b"PACK":
        endian = ">" if header[4:8] == b"\0\0\0\1" else "<"
        version, _, start = struct.unpack_from(endian + "III", header, 4)
        stream.seek(start)
        count, = struct.unpack(endian + "I", stream.read(4))
        if version != 1 or count != 1:
            raise ValueError("unknown legacy PACK table")
        stream.seek(20, 1)
        name, folder = struct.unpack("64s64s", stream.read(128))
        yield folder.split(b"\0")[0], name.split(b"\0")[0]
        return
    magic, version, _, start, end = struct.unpack_from(">4sIIII", header)
    if magic != b" KAP" or version != 2 or not start < end <= 64 << 20:
        raise ValueError("unknown archive header")
    stream.seek(start)
    table = stream.read(end)
    count, = struct.unpack_from(">I", table)
    strings = table[4 + 24 * count:]

    def string(at):
        return strings[at:strings.index(b"\0", at)]

    for i in range(count):
        folder, name = struct.unpack_from(">12xI4xI", table, 4 + 24 * i)
        yield string(folder), string(name)


def main():
    kinds = Counter()
    failures = hits = total = 0
    for path in ROOT.rglob("*"):
        if path.suffix.lower() not in {".pak", ".pak_wii"}:
            continue
        total += 1
        try:
            with path.open("rb") as stream:
                entries = list(members(stream))
        except (OSError, ValueError, struct.error) as exc:
            failures += 1
            print(path, exc)
            continue
        for folder, name in entries:
            suffix = name.rpartition(b".")[2].lower()
            kinds[suffix] += 1
            if suffix in {b"dol", b"rel", b"rso", b"elf"}:
                hits += 1
                print(path, folder, name)
    print(total, "packs,", failures, "failed,", kinds.total(), "entries,", hits, "candidates")
    print(kinds.most_common(15))
    return int(bool(failures or hits or not total))


if __name__ == "__main__":
    raise SystemExit(main())
