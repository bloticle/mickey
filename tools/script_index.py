"""Read script callback names from linked registration sites in the USA Wii REL."""
import json
from pathlib import Path
from struct import unpack_from

from tools.gameplay_bindings import gameplay_bindings
from tools.float_properties import descriptor_data
from tools.rel_batch import owner_path, ranges
from tools.rel_diff import reference


def callbacks():
    module, text, refs, symbols = reference()
    pool, _ = descriptor_data()
    groups = json.loads(Path('config/script_registry.json').read_text())
    gameplay = gameplay_bindings()
    groups['RegisterSceneScripts'] = gameplay['RegisterSceneScripts']
    motion = gameplay['MotionRegistration']
    groups['MotionRegistration'] = motion
    register = symbols[motion['RegisterFunction']][2]
    remaining = set(groups)
    # The USA REL has 602 direct branch-and-link calls to RegisterFunction.
    # Compare sites too, since several Lua names refer to the same callback.
    sites = {pc for pc in range(0, len(text) - 3, 4)
             if pc not in refs and unpack_from('>I', text, pc)[0] ==
             (0x48000001 | ((register - pc) & 0x03FFFFFC))}

    def word(pc):
        return unpack_from('>I', text, pc)[0]

    def literal_and_target(call):
        # Follow the two relocated addresses through the straight-line argument setup.
        regs = {}
        for pc in range(call - 36, call, 4):
            op = word(pc)
            dest, src = (op >> 21) & 31, (op >> 16) & 31
            reloc = refs.get(pc)
            if op >> 26 == 15 and not src and reloc and reloc[2] == 6:
                regs[dest] = ('high', *reloc[:2], reloc[3])
            elif op >> 26 in (14, 15) and src in regs:
                state, mod, slot, addr = regs[src]
                if state == 'high' and reloc == (mod, slot, 4, addr, 2):
                    regs[dest] = ('address', mod, slot, addr)
                elif state == 'address' and not reloc:
                    delta = unpack_from('>h', text, pc + 2)[0]
                    regs[dest] = ('address', mod, slot, addr + (delta << (16 if op >> 26 == 15 else 0)))
                else:
                    regs.pop(dest, None)
            elif op >> 26 == 32:
                regs.pop(dest, None)
        if (regs.get(4, ())[:3] != ('address', module, 2) or
                regs.get(5, ())[:3] != ('address', module, 1)):
            raise ValueError(f'Unresolved arguments at {call:X}')
        return regs[4][3], regs[5][3]

    for unit, intervals in ranges():
        group = Path(unit).stem
        if group not in groups:
            continue
        remaining.remove(group)
        (start, end), = intervals
        expected = groups[group]
        found = set()
        for pc in range(start, end, 4):
            instruction = word(pc)
            if instruction & 0xFC000003 != 0x48000001 or pc in refs:
                continue
            distance = ((instruction & 0x03FFFFFC) ^ 0x02000000) - 0x02000000
            if pc + distance != register:
                continue
            offset, target = literal_and_target(pc)
            if not 0 <= offset < len(pool):
                raise ValueError(f'Invalid literal address at {pc:X}')
            name = pool[offset:pool.index(b'\0', offset)].decode('ascii')
            label = f'fn_1_{target:X}'
            if label not in expected.values() or (group != 'MotionRegistration' and
                                                   expected.get('Script_' + name) != label):
                raise ValueError(f'Unexpected callback {name} at {pc:X}')
            sites.remove(pc)
            found.add(label)
            yield name, target, pc, offset
        entries = {v for k, v in expected.items()
                   if k.startswith(('Script_', 'MMC_', 'ScriptReturn'))}
        if not entries or entries != found:
            raise ValueError(f'Missing callbacks for {group}')
    if sites:
        raise ValueError(f'Uncovered script registration sites: {sorted(sites)}')
    if remaining:
        raise ValueError(f'Missing splits for {sorted(remaining)}')


def report():
    rows = sorted(callbacks(), key=lambda row: row[0].lower())
    linked = [(lo, hi, owner_path(unit)) for unit, spans in ranges() for lo, hi in spans]
    lines = [
        '# Wii script commands', '',
        f'This index covers {len(rows)} registrations from the [script registry](../Code/Engine/Scripting/ScriptRegistry.cpp), [scene scripts](../Code/Game/SceneApp/SceneScripts.cpp) and [motion controller](../Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp).', '',
        'Each row follows the Wii call to the registration function. The command comes from its string argument and the handler from its function pointer. A linked handler address opens the recovered source. Plain addresses still point into retail code.', '',
        'Offsets are hexadecimal and relative to the indicated REL section. Regenerate with `python -m tools.script_index`.', '',
        '| Command | Handler .text | Registration call .text | Name .rodata |',
        '| --- | ---: | ---: | ---: |',
    ]
    for name, target, call, offset in rows:
        handler = f'{target:X}'
        for lo, hi, path in linked:
            if lo <= target < hi:
                handler = f'[{handler}](../{path.as_posix()})'
                break
        lines.append(f'| `{name}` | {handler} | {call:X} | {offset:X} |')
    Path('docs/ScriptCommands.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


if __name__ == '__main__':
    report()
