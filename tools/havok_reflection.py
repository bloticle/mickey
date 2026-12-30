"""Compile the Wii reflection records with their retail symbol bindings."""
import json
from functools import cache
from pathlib import Path

ROOT = Path('Code/ThirdParty/Havok/Reflection')


@cache
def groups():
    return json.loads(Path('config/havok_reflection.json').read_text())


def source(key):
    return (ROOT / (groups()[key]['group'] + '.cpp')).as_posix()


def flags(key):
    return ['-sdata', '0', '-sdata2', '0', '-i', ROOT.as_posix(), '-DRANGE_' + key,
            *(f'-D{name}={symbol}' for name, symbol in groups()[key]['symbols'].items())]


def verify(obj, start, expected):
    """Require exact linked values and the retail address of every definition."""
    from struct import iter_unpack
    from check_rel import section
    from tools.dol_interface import resolve
    from tools.recovered import dol_symbols

    symbols = dol_symbols()
    data, count = resolve(obj, '.rodata', start, symbols)
    if data != expected or not count:
        raise ValueError(f'Invalid reflection records in {obj}')
    names = section(obj, b'.strtab')
    definitions = set()
    for index, offset, size, info, _, area in iter_unpack('>IIIBBH', section(obj, b'.symtab')):
        if not area or info != 0x11:
            continue
        name = names[index:names.index(0, index)].decode()
        if symbols.get(name) != start + offset or offset + size > len(data):
            raise ValueError(f'Incorrect placement of {name} in {obj}')
        definitions.add(name)
    required = {name for name in groups()[obj.stem]['symbols'].values()
                if start <= symbols[name] < start + len(expected)}
    if not required or definitions != required:
        raise ValueError(f'Wrong reflection definitions in {obj}: {definitions ^ required}')
    return len(data), count
