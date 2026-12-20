"""Trace value implementations to their descriptor factories and retail registrations."""
from bisect import bisect_right
from collections import defaultdict
from itertools import groupby
from pathlib import Path
import re

from tools.rel_diff import reference
from tools.float_properties import descriptor_data, registrations, component_literal


def bindings():
    module, code, refs, symbols = reference()
    _, data = descriptor_data()
    starts = sorted({v for m, section, v in symbols.values() if (m, section) == (module, 1)})
    pointers = defaultdict(list)
    for site, (m, section, kind, address, field) in data.items():
        if (m, section, kind, field) == (module, 1, 1, 0):
            pointers[address].append(site)
    def function(pc):
        return starts[bisect_right(starts, pc) - 1]

    loads = defaultdict(set)
    for pc, (m, section, kind, table, field) in refs.items():
        if (m, section, kind, field) == (module, 7, 6, 2):
            loads[table].add(function(pc))
    tables = {}
    found = []
    for address, end in zip(starts, starts[1:]):
        if end - address != 12 or len(pointers[address]) != 1:
            continue
        # A value table has a descriptor getter at 0x44 and a forwarding method
        # at 0x34 that dispatches through it. Check every intervening function slot.
        table = pointers[address][0] - 0x44
        if not all(data.get(table + i, ())[:3] == (module, 1, 1) for i in range(8, 0x50, 4)):
            continue
        forward = data[table + 0x34][3]
        if code[forward:forward+16] != bytes.fromhex('81830000818C00447D8903A64E800420'):
            continue
        high = refs.get(address)
        if not high or high[:3] != (module, 8, 6) or refs.get(address+4) != (module, 8, 4, high[3], 2):
            continue
        if code[address:end] != bytes.fromhex('3C600000806300004E800020'):
            continue
        factories = [f for f in loads[table] if len(pointers[f]) == 1 and
                     all(data.get(pointers[f][0]+i, ())[:3] == (module, 1, 1)
                         for i in range(-4, 28, 4))]
        if len(factories) != 1:
            found.append((address, high[3], table, None, None))
            continue
        factory, = factories
        descriptor = pointers[factory][0] - 12
        tables[descriptor] = address
        found.append((address, high[3], table, factory, descriptor))
    names = {}
    for name, address, descriptor, pc, literal in registrations(tables):
        start = function(pc)
        try:
            owner, _ = component_literal(start, pc)
        except ValueError:
            owner = None
        if address in names:
            raise ValueError(f'Ambiguous registration for {address:X}')
        names[address] = owner, name, pc, literal
    for row in found:
        yield (*row, *names.get(row[0], (None,)*4))

def groups():
    # Keep contiguous methods together without assuming original object boundaries.
    for _, batch in groupby(enumerate(bindings()), lambda x: x[1][0] - 12*x[0]):
        rows = [row for _, row in batch]
        yield f'PropertyBindings_{rows[0][0]:X}', rows


def sources():
    import json
    text = ['#include "Components/PropertyDescriptor.h"', '',
            '// One shared descriptor pointer per concrete value class.',
            '// The registration index supplies names. Address suffixes mark ambiguous names.',
            '#define PROPERTY(key) \\',
            '    extern PropertyDescriptor* Descriptor_##key; \\',
            '    PropertyDescriptor* GetDescriptor_##key() { return Descriptor_##key; }',
            '', 'extern "C" {']
    config = {}
    keys = set()
    for unit, rows in groups():
        text.extend(['', '#ifdef RANGE_' + unit])
        config[unit] = []
        for address, storage, _, _, _, component, name, _, _ in rows:
            owner = component or 'Unknown'
            field = re.sub('[^A-Za-z0-9_]+', '_', name or 'Unnamed').strip('_')
            key = f'{owner}_{field}'
            if not component or not field or not name or key in keys:
                key += f'_{address:X}'
            keys.add(key)
            text.append(f'PROPERTY({key})')
            config[unit].append([key, f'fn_1_{address:X}', f'lbl_1_bss_{storage:X}'])
        text.append('#endif')
    text.append('}')
    return {
        Path('Code/Engine/Components/PropertyBindings.cpp'): '\n'.join(text)+'\n',
        Path('config/property_bindings.json'): '{\n' + ',\n'.join(
            f'  "{unit}": [\n' + ',\n'.join('    '+json.dumps(row) for row in rows) + '\n  ]'
            for unit, rows in config.items()) + '\n}\n',
    }


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true', help='regenerate source and symbol aliases')
    args = parser.parse_args()
    for path, contents in sources().items():
        if args.write:
            path.write_text(contents, encoding='utf-8')
        elif path.read_text(encoding='utf-8') != contents:
            raise SystemExit(f'Registration evidence differs for {path}')
        print(path)
