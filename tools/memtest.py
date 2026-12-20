"""Check the memory routines before linking. The final DOL check resolves the call."""
from pathlib import Path
from check_rel import section, root
from rebuild import compile_unit


if __name__ == '__main__':
    Path('build').mkdir(exist_ok=True)
    compile_unit('src/memory.c', 'build/memory.o')
    code = section('build/memory.o', b'.init')
    retail = (root / 'sys/main.dol').read_bytes()[0x39C:0x480]
    call = 0xC8
    if code[:call] != retail[:call] or code[call+4:] != retail[call+4:]:
        raise SystemExit('Memory routines differ outside the branch relocation')
    if code[call:call+4] != bytes.fromhex('48000001'):
        raise SystemExit('Expected unresolved bl in memset')
    print('224 bytes match. The bl to __fill_mem requires link verification.')
