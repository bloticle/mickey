from pathlib import Path
from struct import unpack_from
from retail import root, manifest
from rebuild import compile_unit

def section(obj, name):
    return section_info(obj, name)[1]

def section_info(obj, name):
    """Return the ELF section index and bytes, independent of section ordering."""
    buf = Path(obj).read_bytes()
    table = unpack_from('>I',buf,32)[0]
    stride, count, strings = unpack_from('>HHH',buf,46)
    def entry(i):
        return unpack_from('>10I',buf,table+stride*i)
    names = entry(strings)[4]
    for i in range(count):
        header = entry(i)
        if buf[names+header[0]:].split(b'\0',1)[0] == name:
            start, size = header[4:6]
            return i, buf[start:start+size]
    raise ValueError(name)

if __name__ == '__main__':
    compile_unit('rel_source.cpp','build/rel.o')
    rel = (root/next(k for k in manifest if k.endswith('.rel'))).read_bytes()
    table = unpack_from('>I',rel,16)[0]
    text = unpack_from('>I',rel,table+8)[0] & ~1
    code = section('build/rel.o',b'.text')
    if code != rel[text+0x25E0E8:text+0x25E150]:
        raise SystemExit(f'REL accessors differ ({len(code)} bytes)')
    print(f'{len(code)} bytes match across nine REL accessors before linking')
