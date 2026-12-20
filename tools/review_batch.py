"""Independently compile worker submissions before including them in the REL split."""
from struct import iter_unpack
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json, subprocess, sys
from check_rel import section
from rebuild import compile_unit
from retail import root, manifest

def validate(report):
    entry = json.loads(report.read_text(encoding='utf-8-sig'))
    if entry['matched'] is not True:
        return
    name = report.stem
    base = 0x280000 + int(name[1:]) * 0x8000
    start, end = entry['start'], entry['end']
    src = Path('src/swarm') / (name+'.cpp')
    obj = Path('build/review') / (name+'.o')
    if not (base <= start < end <= base+0x8000 and start%4==end%4==0):
        raise ValueError(name)
    if not boundaries.get(start) or end not in boundaries:
        print('Check function boundaries:',name)
        return
    try:
        compile_unit(src,obj)
    except subprocess.CalledProcessError:
        print('Review compiler flags:',name)
        return
    if section(obj,b'.text') != retail[0x144+start:0x144+end]:
        print('Review code:',name)
        return
    strings=section(obj,b'.strtab')
    aliases=[]
    for sym,value,size,info,other,idx in iter_unpack('>IIIBBH',section(obj,b'.symtab')):
        if info & 15 != 2 or not idx:
            continue
        original=strings[sym:].split(b'\0',1)[0].decode()
        expected=boundaries.get(start+value)
        if not expected or not re.fullmatch(r'[A-Za-z_]\w*',original):
            print('Review symbol:',name,original)
            return
        if expected!=original:
            aliases.append('-D'+original+'='+expected)
    return name,start,end,aliases

if __name__=='__main__':
    retail=(root/next(k for k in manifest if k.endswith('.rel'))).read_bytes()
    import re
    boundaries={int(x,16):symbol for symbol,x in re.findall(r'(\w+) = \.text:0x([0-9a-fA-F]+); // type:function',Path('config/rel-symbols.txt').read_text())}
    Path('build/review').mkdir(exist_ok=True)
    reports=sorted(Path('build/swarm').glob('r[0-9][0-9].json'))
    with ThreadPoolExecutor(6) as pool:
        passed=[item for item in pool.map(validate,reports) if item]
    print(len(reports),'reports,',len(passed),'verified,',sum(b-a for _,a,b,_ in passed),'bytes')
    if '--integrate' in sys.argv:
        path=Path('config/rel-splits.txt')
        text=path.read_text().split('\nswarm/')[0].rstrip()+'\n'
        reserved=[(int(a,16),int(b,16)) for a,b in re.findall(
            r'\.text start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)',text)]
        passed=[unit for unit in passed if not any(
            unit[1]<end and unit[2]>start for start,end in reserved)]
        Path('config/swarm_aliases.json').write_text(json.dumps({name:alias for name,_,_,alias in passed if alias},indent=2)+'\n')
        for name,start,end,_ in passed:
            text+=f'\nswarm/{name}.cpp:\n    .text start:0x{start:08X} end:0x{end:08X}\n'
        path.write_text(text)
