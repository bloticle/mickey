from pathlib import Path
import json, sys, struct
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import rebuild
from rebuild import compile_unit
# Draft checks are standalone object builds.  The linker batches jobs by
# default, so disable that queue here or an isolated check has no output file.
rebuild._compile_jobs = None
from check_rel import section
from tools.gameplay_bindings import script_arguments
from tools.rel_diff import compare
from tools.string_pools import prepare

for path, method, size in [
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
    if method == 'CrawlerControl':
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

# Compile each draft with its source file's pooled strings and engine bindings.
sources = prepare()
engine = json.loads(Path('config/engine_bindings.json').read_text())
counts = script_arguments(json.loads(Path('config/gameplay_bindings.json').read_text()))
for filename, config in [
    ('Code/Game/AI/BrainMovement.cpp', 'drafts/Game/BrainMovement.json'),
    ('Code/Engine/Components/ArsenalComponent.cpp', 'drafts/Engine/ArsenalComponent.json'),
    ('Code/Engine/Components/ShooterComponent.cpp', 'drafts/Engine/ShooterComponent.json'),
    ('Code/Engine/Components/WeaponComponent.cpp', 'drafts/Engine/WeaponComponent.json'),
    ('Code/Engine/Components/InventoryComponent.cpp', 'drafts/Engine/InventoryComponent.json'),
    ('Code/Engine/Scripting/GameplayEvents.cpp', 'drafts/Engine/GameplayEvents.json'),
    ('Code/Engine/Scripting/SketchScripts.cpp', 'drafts/Engine/SketchScripts.json'),
    ('Code/Engine/Scripting/PropertyScripts.cpp', 'drafts/Engine/PropertyScripts.json'),
    ('Code/Engine/Scripting/PaintThinnerScripts.cpp', 'drafts/Engine/PaintThinnerScripts.json'),
    ('Code/Engine/Scripting/EntityScripts.cpp', 'drafts/Engine/EntityScripts.json'),
]:
    source = sources[filename]
    for method, draft in json.loads(Path(config).read_text()).items():
        start, end = int(draft['start'], 16), int(draft['end'], 16)
        bindings = draft['bindings'].copy()
        if '$argument' in bindings:
            bindings['expectedArgs'] = counts[bindings.pop('$argument')]
        for role in bindings.pop('$engine', '').split():
            bindings[role] = engine[role]
        output = Path('build') / ('draft_' + method + '.o')
        compile_unit(source, output, '-i', 'build/pooled/Code/Engine', '-i', 'Code/Engine',
                     '-sdata', '0', '-sdata2', '0', *draft.get('flags', ['-opt', 'noprop']),
                     '-DDRAFT_' + method,
                     *(f'-D{name}={label}' for name, label in bindings.items()))
        size, differences, errors = compare(output, start, end)
        print(method, size, 'bytes compiled,', end-start, 'retail,',
              len(differences), 'different words,', len(errors), 'relocation errors. Excluded.')
