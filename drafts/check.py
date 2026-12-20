from pathlib import Path
import sys, struct
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from rebuild import compile_unit
from check_rel import section

for path, size, extra in [
    ('Game/SceneApp/BrushStreamUpdate.cpp',1012,['-fp_contract','on']),
    ('Engine/Components/PlayerPickupUpdate.cpp',1416,[]),
    ('Engine/Components/PlayerPickupAttraction.cpp',544,['-use_lmw_stmw','off']),
    ('Engine/Components/ForceStatusChange.cpp',608,['-i','Code/Engine/Components']),
]:
    output=Path('build')/('draft_'+Path(path).stem+'.o')
    compile_unit(Path('drafts')/path,output,'-sdata','0','-sdata2','0',*extra)
    code_size=len(section(output,b'.text'))
    names=section(output,b'.strtab')
    for offset,_,length,_,_,_ in struct.iter_unpack('>IIIBBH',section(output,b'.symtab')):
        if names[offset:].startswith(b'ForceStatusChange__'):
            code_size=length
    print(path,code_size,'method bytes compiled,',size,'retail. Unmatched.')
