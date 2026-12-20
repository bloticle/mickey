"""Cross-check hash table ownership and lifetime against the Wii dispatch tables."""
import json
from pathlib import Path

from tools.float_properties import descriptor_data
from tools.rel_diff import reference


def verify():
    module, _, _, symbols = reference()
    _, pointers = descriptor_data()
    tables = json.loads(Path('config/hash_tables.json').read_text())

    def index(methods, field):
        rows = [row for name, row in tables.items() if name.split('_')[0] in methods]
        result = {row[field]: row for row in rows}
        if not rows or len(result) != len(rows):
            raise ValueError(f'Expected unique {field} for {methods}')
        return result

    init = index({'HashInit'}, 'FreeBuckets')
    destroy = index({'HashDestroy'}, 'FreeBuckets')
    rebuild = index({'HashRebuild'}, 'FreeBuckets')
    clear = index({'HashClear', 'HashErase'}, 'Clear')
    replace = index({'HashReplace'}, 'Replace')
    if not init.keys() == destroy.keys() == rebuild.keys():
        raise ValueError('Mismatched bucket allocator families')
    for allocator, row in destroy.items():
        if row['dispatch'] != init[allocator]['dispatch']:
            raise ValueError(f'{allocator} has inconsistent dispatch tables')
        table = symbols[row['dispatch']][2]
        destructor = symbols[row['DestroyTable']][2]
        if pointers.get(table + 8) != (module, 1, 1, destructor, 0):
            raise ValueError(f'{allocator} destructor does not match retail')
        cleanup = clear[row['Clear']]
        replacement = replace[rebuild[allocator]['Replace']]
        for key, default in [('NODE_LINK_OFFSET', 8), ('DestroyKey', None), ('DestroyValue', None)]:
            if cleanup.get(key, default) != replacement.get(key, default):
                raise ValueError(f'{allocator} uses inconsistent {key} during node cleanup')
    return len(init)


if __name__ == '__main__':
    print(verify(), 'hash table families verified')
