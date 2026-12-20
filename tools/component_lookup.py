"""Connect EM1 component lookups to interned names through retail dispatch tables."""
from collections import defaultdict
import json
from pathlib import Path
import re
from tools.component_names import trace
from tools.float_properties import descriptor_data
from tools.rel_diff import reference
from tools.references import prototype_module, wiiu_strings


def component_rows():
    module, text, refs, symbols = reference()
    _, data = descriptor_data()
    names = {int(getter, 16): name for name, _, _, _, getters in trace() for getter in getters}
    ids = json.loads(Path('config/component_identity.json').read_text())
    lookups = defaultdict(list)
    for key, (kind, label, *params) in ids.items():
        if kind == 'LOOKUP':
            lookups[symbols[label][2]].append(int(key[9:], 16))

    # The name getter precedes the type-byte accessor by 0x118 bytes in
    # these tables. Require two function pointers and matching accessor code.
    for slot, (target, section, kind, getter, field) in sorted(data.items()):
        if (target, section, kind, field) != (module, 1, 1, 0) or getter not in names:
            continue
        entry = data.get(slot + 0x118)
        if not entry or entry[:3] != (module, 1, 1):
            continue
        accessor = entry[3]
        hi, lo = refs.get(accessor), refs.get(accessor + 4)
        if not hi or hi[:3] != (module, 8, 6) or lo != (module, 8, 4, hi[3], 2):
            continue
        if (text[accessor:accessor+2] != b'\x3c\x60' or
                text[accessor+4:accessor+6] != b'\x88\x63' or
                text[accessor+8:accessor+12] != b'\x4e\x80\x00\x20'):
            continue
        yield names[getter], slot, getter, accessor, hi[3], sorted(lookups[hi[3]])


def reference_names():
    debug = prototype_module()
    sources = {m[1].decode() for m in re.finditer(rb'(?:^|[\x00/\\])([\w]+)\.cpp\x00', debug)}
    instances = set()
    for table in wiiu_strings():
        for match in re.finditer(rb'GetComponentByType__tm__\d+_(\d+)(\w+?)__16JPSGeneralEntityFv_PZ1Z\x00', table):
            if len(match[2]) == int(match[1]):
                instances.add(match[2].decode())
    return sources, instances


def report():
    sources, instances = reference_names()
    rows = list(component_rows())
    out = [
        '# Component lookup evidence', '',
        'Each row follows an EM1 [name getter](ComponentNames.md) through a pair of function pointers in REL .data. '
        'The second pointer sits 0x118 bytes after the first and targets a function that reads one byte from .bss. '
        'The [lookup](../Code/Engine/Components/ComponentLookup.h) uses that same byte as its type ID. '
        'A blank lookup means no specialization in the identity map uses that byte.', '',
        'All offsets are hexadecimal. The last two columns record independent EM2 evidence for the spelling. '
        'The prototype contains a matching .cpp basename and the Wii U build contains a JPSGeneralEntity::GetComponentByType specialization where marked. '
        'Neither establishes an EM1 directory or virtual slot.', '',
        'Regenerate with `python -m tools.component_lookup` after setting EM2_GCM and EM2_RPX.', '',
        '| Component | Name slot .data | Getter .text | ID reader .text | ID .bss | Lookup .text | Prototype | Wii U |',
        '| --- | ---: | ---: | ---: | ---: | --- | --- | --- |',
    ]
    for name, slot, getter, reader, storage, targets in sorted(rows):
        methods = ', '.join(f'{x:X}' for x in targets)
        out.append(f'| {name} | {slot:X} | {getter:X} | {reader:X} | {storage:X} | {methods} | '
                   f'{"yes" if name in sources else ""} | {"yes" if name in instances else ""} |')
    Path('docs/ComponentLookup.md').write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(len(rows), 'dispatch pairs,', sum(len(r[-1]) for r in rows), 'lookup links')


if __name__ == '__main__':
    report()
