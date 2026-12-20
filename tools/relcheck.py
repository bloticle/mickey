"""Report self-relocations into empty or missing retail REL section slots."""
from pathlib import Path
from struct import unpack_from


def check(path):
    data = path.read_bytes()
    module, _, _, count, table = unpack_from(">5I", data)
    imports, size = unpack_from(">II", data, 40)
    sections = [unpack_from(">II", data, table + i * 8) for i in range(count)]
    findings = 0
    records = 0
    for entry in range(imports, imports + size, 8):
        target, pos = unpack_from(">II", data, entry)
        if target != module:
            continue
        source = None
        while True:
            delta, kind, slot, addend = unpack_from(">HBBI", data, pos)
            pos += 8
            if kind == 203:  # R_DOLPHIN_END
                break
            if kind == 202:  # R_DOLPHIN_SECTION
                source, offset = slot, 0
                continue
            if source is None:
                raise ValueError("Relocation before section marker")
            offset += delta
            if kind in (0, 201):  # NONE or NOP
                continue
            records += 1
            if slot < count and sections[slot][1]:
                continue
            findings += 1
            base = sections[source][0] & ~1
            file_offset = base + offset
            instruction = unpack_from(">I", data, file_offset & ~3)[0]
            name = {6: "ADDR16_HA", 4: "ADDR16_LO"}.get(kind, str(kind))
            print(f"record {pos-8:#x} {name} source {source}+{offset:#x} "
                  f"file {file_offset:#x} word {instruction:08x} "
                  f"target module {target} section {slot}+{addend:#x}")
    print(f"{findings} of {records} self-relocations target empty or absent sections")


if __name__ == "__main__":
    check(Path("orig/SEME4Q/files/MickeyF213923.213924.rel"))
