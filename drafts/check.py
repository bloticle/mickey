from pathlib import Path
import sys, struct, json
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from rebuild import compile_unit
from check_rel import section

for path, method, size in [
    ('Code/Engine/Components/ComponentProperties.cpp', 'EntityReader', 856),
    ('Code/Game/AI/BeetleworxCrawlerSpin.cpp', 'CrawlerControl', 0x3C + 0x18C + 0x1A4 + 0x54),
    ('Code/Engine/Components/HealthComponent.cpp', 'HealthDamage', 0x324F04 - 0x324C28),
    ('Code/Game/SceneApp/Brush.cpp', 'BrushStreamUpdate', 1012),
    ('Code/Engine/Components/PlayerPickupComponent.cpp', 'PlayerPickupUpdate', 1416),
    ('Code/Engine/Components/PlayerPickupComponent.cpp', 'PlayerPickupAttraction', 544),
    ('Code/Engine/Components/PaintThinnerCounterComponent.cpp', 'ForceStatusChange', 608),
    ('Code/Engine/Components/GuardianManagerComponent.cpp', 'GuardianTarget', 456),
    ('Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp', 'MantleQuery', 536),
]:
    extra = ['-i', 'Code/Engine', '-i', 'Code/Engine/Components', '-DDRAFT_' + method]
    if method == 'EntityReader':
        from tools.source_groups import property_readers
        engine = json.loads(Path('config/engine_bindings.json').read_text())
        extra += ['-use_lmw_stmw', 'on']
        extra += [f'-D{k}={engine[k]}' for k in ('FindValue', 'world', 'MakeHandle', 'RetainName', 'ReleaseName')]
        extra += [f'-D{k}={v}' for k, v in property_readers['ReadEntityProperty'].items()]
    elif method == 'CrawlerControl':
        extra += ['-i', 'Code/Engine/Entities']
    elif method == 'BrushStreamUpdate':
        extra += ['-fp_contract', 'on']
    elif method == 'PlayerPickupAttraction':
        extra += ['-use_lmw_stmw', 'off']
    output = Path('build') / ('draft_' + method + '.o')
    output.parent.mkdir(exist_ok=True)
    compile_unit(path, output, '-sdata', '0', '-sdata2', '0', *extra)
    code_size=len(section(output,b'.text'))
    names=section(output,b'.strtab')
    for offset,_,length,_,_,_ in struct.iter_unpack('>IIIBBH',section(output,b'.symtab')):
        if names[offset:].startswith(b'ForceStatusChange__'):
            code_size=length
    print(method,code_size,'method bytes compiled,',size,'retail. Unmatched.')
    if method == 'EntityReader':
        from tools.rel_diff import compare
        _, words, errors = compare(output, 0x144B94, 0x144B94 + size)
        print('  Differing words', len(words), 'relocation diagnostics', len(errors))
