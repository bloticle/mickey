"""Cross-check provisional component names directly against the two supplied EM2 builds."""
from pathlib import Path
import struct, zlib, re, os

def prototype_module():
    with Path(os.environ.get('EM2_GCM', 'orig/EM2.gcm')).open('rb') as f:
        def read(at,n):
            f.seek(at)
            return f.read(n)
        def offset(at):
            return int.from_bytes(read(at,4),'big')*4
        table=offset(0x40004)
        for index in range(int.from_bytes(read(0x40000,4),'big')):
            partition,kind=struct.unpack('>II',read(table+index*8,8))
            if kind==0:
                start=partition*4
                break
        base=start+offset(start+0x2B8)
        if read(base,6)!=b'RABAZZ':
            raise ValueError('Unexpected development disc')
        fst=read(base+offset(base+0x424),offset(base+0x428))
        size=int.from_bytes(fst[8:12],'big')*12
        for name,pos,length in struct.iter_unpack('>III',fst[:size]):
            if name>>24==0 and fst[size+name:].split(b'\0',1)[0]==b'Mickey240490.240491.rel':
                return read(base+pos*4,length)
        raise ValueError('Debug REL not found')

def wiiu_strings():
    data=Path(os.environ.get('EM2_RPX', 'orig/Launch.rpx')).read_bytes()
    table=struct.unpack_from('>I',data,32)[0]
    stride,count=struct.unpack_from('>HH',data,46)
    for i in range(count):
        h=struct.unpack_from('>10I',data,table+i*stride)
        if h[1]!=3: continue
        raw=data[h[4]:h[4]+h[5]]
        yield zlib.decompress(raw[4:]) if h[2]&0x8000000 else raw

if __name__=='__main__':
    debug=prototype_module()
    name=b'PaintThinnerCounterComponent.cpp'
    at=debug.index(name)
    print(name.decode(), 'prototype REL file offset',hex(at))
    names=re.findall(r'^(\w+__28PaintThinnerCounterComponentC?F\w+) =',Path('config/rel-symbols.txt').read_text(),re.M)
    tables=list(wiiu_strings())
    found=[n for n in names if any(b'\0'+n.encode()+b'\0' in t for t in tables)]
    print(len(found),'of',len(names),'method labels corroborated by Wii U symbols')
    if len(found)!=25 or {n.split('__')[0] for n in set(names)-set(found)} != {'ComputeStatus','ForceStatusChange'}:
        raise ValueError(set(names)-set(found))
