"""Export a compiler-local literal for references from other Wii objects.

The input remains the compiler output used by the object verifier. Only the
linker's copy publishes the local symbol. Code, data and relocations are unchanged.
"""
from pathlib import Path
from struct import pack_into, unpack_from, iter_unpack

# Unit, section-relative address in the REL, size of the compiler literal.
EXPORTS = {
    'RandomIndex': (0xC8, 8),
    'CursorInput': (0xD8, 8),
    'WorldTimeScale': (0x10BA0, 8),
    'MovieVariableCalls': (0x10C48, 8),
    'AnimationTick': (0x1A678, 8),
    'SetNewInterval': (0x21360, 8),
    'BuyVendingItem': (0x24920, 8),
    'WeaponRefire': (0x24988, 8),
    'LuaPushInteger': (0x26D78, 8),
    'LobjectPart1': (0x28428, 0x100),
}
LOCAL_POOLS = {'ClockConversions': (0xF068, 16)}


def literal_table(obj, size):
    """Read local objects and their offsets within the compiler's constant pool."""
    buf = Path(obj).read_bytes()
    if buf[:6] != b'\x7fELF\x01\x02' or unpack_from('>HH', buf, 16) != (1, 20):
        raise ValueError(f'Expected a Wii PPC relocatable object in {obj}')
    table, = unpack_from('>I', buf, 32)
    stride, count, strings = unpack_from('>HHH', buf, 46)
    headers = [unpack_from('>10I', buf, table + i * stride) for i in range(count)]

    def contents(i):
        start, length = headers[i][4:6]
        return buf[start:start + length]

    names = contents(strings)
    sections = {names[h[0]:].split(b'\0', 1)[0]: i for i, h in enumerate(headers)}
    rodata = sections[b'.rodata']
    symtab = sections[b'.symtab']
    strtab = headers[symtab][6]
    if len(contents(rodata)) != size:
        raise ValueError(f'Unexpected literal pool in {obj}')
    symbols = contents(symtab)
    labels = contents(strtab)
    literals = {}
    for name, value, length, info, _, section in iter_unpack('>IIIBBH', symbols):
        if section == rodata and info == 1:
            label = labels[name:].split(b'\0', 1)[0].decode()
            if label in literals or not length or value + length > size:
                raise ValueError(f'Invalid literal {label} in {obj}')
            literals[label] = (value, length)
    return literals, rodata, table, stride, symtab, strtab, symbols, labels


def literal_symbol(obj):
    address, size = EXPORTS[Path(obj).stem]
    literals, *details = literal_table(obj, size)
    local, = [name for name, span in literals.items() if span == (0, size)]
    return local, address, size, *details


def link_object(obj):
    if Path(obj).stem not in EXPORTS:
        return obj
    _, address, size, area, table, stride, symtab, strtab, symbols, labels = literal_symbol(obj)
    # CodeWarrior keeps per-symbol metadata. Promote the last local symbol
    # in place so every symbol index, including the metadata index, is stable.
    output = bytearray(Path(obj).read_bytes())
    header = table + symtab * stride
    offset, = unpack_from('>I', output, header + 16)
    first_global, = unpack_from('>I', output, header + 28)
    index = first_global - 1
    entry = offset + 16 * index
    if unpack_from('>IIBBH', output, entry + 4) != (0, size, 1, 0, area):
        raise ValueError(f'Expected a trailing local constant in {obj}')
    pack_into('>I', output, header + 28, index)
    pack_into('>I', output, entry, len(labels))
    output[entry + 12] = 0x11  # STB_GLOBAL | STT_OBJECT
    labels += f'lbl_1_rodata_{address:X}'.encode() + b'\0'
    pack_into('>II', output, table + strtab * stride + 16, len(output), len(labels))
    output.extend(labels)
    target = Path(obj).with_suffix('.export.o')
    target.write_bytes(output)
    return str(target)
