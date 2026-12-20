"""Local symbol and dependency index for the two SEME4Q binaries."""
import argparse
from bisect import bisect_right
from collections import defaultdict
import json
from pathlib import Path
import re
import sqlite3
from struct import iter_unpack, unpack_from

from retail import root, verify
from tools.component_lookup import component_rows, reference_names
from tools.float_properties import descriptor_data
from tools.references import prototype_module, wiiu_strings
from tools.rel_batch import owner_path, ranges
from tools.rel_diff import reference

DATABASE = Path('build/engine.sqlite')
SCHEMA = """
CREATE TABLE symbol(binary TEXT, section TEXT, address INTEGER, label TEXT,
                    kind TEXT, size INTEGER, source TEXT);
CREATE INDEX by_label ON symbol(label);
CREATE INDEX by_address ON symbol(binary, section, address);
CREATE UNIQUE INDEX function_at ON symbol(address) WHERE kind='function';
CREATE TABLE binding(unit TEXT, name TEXT, label TEXT);
CREATE INDEX by_target ON binding(label);
CREATE TABLE call(caller INTEGER, site INTEGER PRIMARY KEY, target INTEGER, kind TEXT);
CREATE INDEX by_callee ON call(target);
CREATE INDEX by_caller ON call(caller);
CREATE TABLE relocation(section TEXT, site INTEGER, module INTEGER,
                        slot INTEGER, kind INTEGER, target INTEGER);
CREATE INDEX by_reference ON relocation(module, slot, target);
CREATE TABLE component(name TEXT, name_slot INTEGER, getter INTEGER, reader INTEGER,
                       type_byte INTEGER, lookup INTEGER, prototype_cpp INTEGER, wiiu_lookup INTEGER);
CREATE TABLE dispatch(component TEXT, base INTEGER, offset INTEGER, target INTEGER,
                      PRIMARY KEY(base, offset));
CREATE INDEX dispatch_target ON dispatch(target);
CREATE TABLE interface_forward(component TEXT, base INTEGER, method TEXT, interface_slot INTEGER,
                               primary_slot INTEGER, entry INTEGER, implementation INTEGER,
                               PRIMARY KEY(base, interface_slot));
CREATE TABLE metadata(method TEXT, address INTEGER PRIMARY KEY, unit TEXT,
                      storage INTEGER, property_count INTEGER, base_method INTEGER);
CREATE TABLE reader(offset INTEGER PRIMARY KEY, method TEXT, address INTEGER UNIQUE,
                    inherited INTEGER, array_accessor INTEGER);
CREATE TABLE writer(offset INTEGER PRIMARY KEY, method TEXT, address INTEGER UNIQUE,
                    by_name INTEGER, array_write INTEGER, scalar_write INTEGER);
CREATE TABLE property_method(offset INTEGER PRIMARY KEY, method TEXT UNIQUE, address INTEGER UNIQUE);
CREATE TABLE value_descriptor(getter INTEGER PRIMARY KEY, storage INTEGER UNIQUE,
                              value_table INTEGER UNIQUE, factory INTEGER, descriptor_table INTEGER,
                              component TEXT, property_name TEXT, registration INTEGER, literal INTEGER, specialization TEXT);
CREATE TABLE component_field(component TEXT, offset INTEGER, value_table INTEGER UNIQUE,
                             factory INTEGER, context_factory INTEGER, PRIMARY KEY(component, offset));
CREATE TABLE property_constructor(value_table INTEGER PRIMARY KEY, constructor INTEGER UNIQUE,
                                  initializer INTEGER, explicit_default REAL);
CREATE TABLE property_storage(storage_table INTEGER PRIMARY KEY, specialization TEXT,
                              constructor INTEGER UNIQUE, destructor INTEGER, base_constructor INTEGER);
CREATE TABLE value_method(value_table INTEGER, offset INTEGER, method TEXT,
                          address INTEGER, PRIMARY KEY(value_table, offset));
CREATE TABLE descriptor_method(descriptor_table INTEGER, offset INTEGER, method TEXT,
                               address INTEGER, PRIMARY KEY(descriptor_table, offset));
CREATE INDEX properties_by_owner ON value_descriptor(component, property_name);
CREATE TABLE property_override(offset INTEGER, address INTEGER, method TEXT,
                               PRIMARY KEY(offset,address));
CREATE VIEW component_methods AS
    SELECT d.component, d.base, d.offset, coalesce(m.method,r.method,w.method,p.method,o.method) AS method, s.label, d.target, s.source,
           m.storage, m.property_count, m.base_method
    FROM dispatch d JOIN symbol s ON d.target=s.address AND s.kind='function'
                    LEFT JOIN metadata m ON m.address=d.target
                    LEFT JOIN reader r ON r.offset=d.offset AND r.address=d.target
                    LEFT JOIN writer w ON w.offset=d.offset AND w.address=d.target
                    LEFT JOIN property_method p ON p.offset=d.offset AND p.address=d.target
                    LEFT JOIN property_override o ON o.offset=d.offset AND o.address=d.target;
CREATE TABLE prototype_file(filename TEXT, file_offset INTEGER);
CREATE TABLE wiiu_method(owner TEXT, method TEXT, signature TEXT, PRIMARY KEY(owner, signature));
CREATE VIEW conflicts AS
    SELECT label, group_concat(DISTINCT name) AS spellings
    FROM binding GROUP BY label HAVING count(DISTINCT name) > 1;
CREATE VIEW dependencies AS
    SELECT src.source, src.label AS caller, c.site, c.kind, dst.binary, dst.label AS target,
           dst.address, dst.source AS implementation
    FROM call c JOIN symbol src ON src.address=c.caller AND src.kind='function'
                JOIN symbol dst ON dst.address=c.target AND dst.kind='function';
CREATE VIEW missing AS
    SELECT target, binary, address, count(DISTINCT source) AS files,
           count(DISTINCT caller) AS callers, count(*) AS sites
    FROM dependencies WHERE source IS NOT NULL AND implementation IS NULL
    GROUP BY target, binary, address;
"""


def ownership():
    from rebuild import interface_units, interface_source
    spans = defaultdict(list)
    for area in ('.text', '.rodata', '.data'):
        for name, intervals in ranges(area):
            for start, end in intervals:
                spans['REL', area].append((start, end, owner_path(name).as_posix()))
    for line in Path('config/splits.txt').read_text().splitlines():
        if line.endswith(':'):
            name = line[:-1]
            if Path(name).stem in interface_units:
                name = interface_source
            if name.startswith('math_'):
                name = 'math_group.cpp'
            path = name if name.startswith('Code/') else 'src/' + name
        m = re.fullmatch(r'\s*(\S+)\s+start:0x(\w+) end:0x(\w+)', line)
        if m:
            spans['DOL', m[1]].append((int(m[2], 16), int(m[3], 16), path))
    for intervals in spans.values():
        intervals.sort()
        for i, (start, end, path) in enumerate(intervals):
            if start >= end or (i and intervals[i-1][1] > start) or not Path(path).is_file():
                raise ValueError((path, start, end))
    return spans


def symbols():
    spans = ownership()
    pattern = re.compile(r'(\S+) = (\S+):0x(\w+); // type:(\w+)(?: size:0x(\w+))?')
    for binary, filename in [('REL', 'rel-symbols.txt'), ('DOL', 'symbols.txt')]:
        for line in (Path('config') / filename).read_text().splitlines():
            m = pattern.match(line)
            if not m:
                raise ValueError(line)
            label, section, address, kind, size = m.groups()
            address, size = int(address, 16), int(size or '0', 16)
            intervals = spans[binary, section]
            i = bisect_right(intervals, (address, float('inf'))) - 1
            source = None
            if i >= 0 and address + max(1, size) <= intervals[i][1]:
                source = intervals[i][2]
            yield binary, section, address, label, kind, size, source


def calls(db):
    # DOL addresses are virtual, REL offsets are section-relative. Their code
    # intervals are disjoint in this build. Skip dynamic and indirect branches.
    module, text, refs, _ = reference()
    dol = (root / 'sys/main.dol').read_bytes()
    segments = []
    for i in range(7):
        offset, address, size = (unpack_from('>I', dol, j + 4*i)[0] for j in (0, 72, 144))
        if size:
            segments.append((address, address + size, offset - address))
    functions = dict(db.execute("SELECT address,size FROM symbol WHERE kind='function'"))
    for start, size in functions.items():
        is_rel = start < len(text)
        code, offset = (text, start) if is_rel else (
            dol, start + next(delta for a, b, delta in segments if a <= start and start + size <= b))
        for i, (op,) in enumerate(iter_unpack('>I', code[offset:offset+size])):
            if op >> 26 != 18:
                continue
            pc = start + 4*i
            if is_rel and pc in refs:
                mod, slot, kind, target, _ = refs[pc]
                if kind != 10 or not (mod == 0 or (mod == module and slot == 1)):
                    continue
            else:
                disp = ((op & 0x3FFFFFC) ^ 0x2000000) - 0x2000000
                target = (disp if op & 2 else pc + disp) & 0xFFFFFFFF
            if target in functions and (op & 1 or target != start):
                yield start, pc, target, 'call' if op & 1 else 'branch'


def bindings():
    config = Path('config')
    for name, label in json.loads((config / 'engine_bindings.json').read_text()).items():
        yield '$engine', name, label
    from tools.gameplay_bindings import script_arguments
    units = json.loads((config / 'gameplay_bindings.json').read_text())
    counts = script_arguments(units)
    for unit, bindings in units.items():
        if '$argument' in bindings:
            argument = bindings.pop('$argument')
            yield unit, argument, counts[argument]
        for name, label in bindings.items():
            if name not in ('$engine', 'SCALAR_TYPE'):
                yield unit, name, label


def dispatch_rows(components):
    module, _, refs, _ = reference()
    _, data = descriptor_data()
    bases = {v[3] for v in refs.values() if v[:3] == (module, 7, 4)}
    seen = set()
    for name, slot, getter, reader, _, _ in components:
        base = slot - 0x1EC
        if base in seen:
            continue
        seen.add(base)
        # Require a code reference to the base, both header gaps and all
        # function relocations through the context factory. Later entries
        # vary by component and are deliberately left out.
        if base not in bases:
            raise ValueError(f'{name} has no reference to .data+{base:X}')
        for offset in range(0, 0x314, 4):
            ref = data.get(base + offset)
            if offset in (0, 4, 0x10, 0x14):
                if ref:
                    raise ValueError(f'{name} has an unexpected header relocation')
                continue
            if not ref or ref[:3] not in ((module, 1, 1), (0, 4, 1)) or ref[4]:
                raise ValueError(f'Invalid dispatch slot for {name} at {offset:X}')
            expected = {0x1EC: getter, 0x274: 0x45248, 0x304: reader}
            if offset in expected and ref[3] != expected[offset]:
                raise ValueError(f'Unexpected method for {name} at {offset:X}')
            yield name, base, offset, ref[3]


def check_context_factories(db):
    """Check the factory slot, constructor call and installed dispatch table."""
    symbols = reference()[3]
    units = json.loads(Path('config/gameplay_bindings.json').read_text())
    for unit, bindings in units.items():
        if not unit.startswith('ContextFactory_'):
            continue
        component = unit.removeprefix('ContextFactory_')
        factory = symbols[bindings['Create' + component + 'WithContext']][2]
        constructor_name = 'Construct' + component + 'WithContext'
        constructor = symbols[bindings[constructor_name]][2]
        row = db.execute('''SELECT d.base FROM dispatch d JOIN call c ON c.caller=d.target
                            WHERE d.component=? AND d.offset=0x310 AND d.target=? AND c.target=?''',
                         (component, factory, constructor)).fetchone()
        if not row:
            raise ValueError(f'Wrong factory or constructor for {component}')
        context = units.get('ContextCtor_' + component)
        default = units.get('DefaultCtor_' + component)
        if not context and not default:
            continue
        if not context or not default or symbols[context[constructor_name]][2] != constructor:
            raise ValueError(f'Unpaired constructors for {component}')
        for role in ('componentDispatch', 'componentType'):
            if context[role] != default[role]:
                raise ValueError(f'Inconsistent {role} for {component}')
        if symbols[context['componentDispatch']][2] != row[0]:
            raise ValueError(f'Incorrect dispatch table for {component}')


def index_interface_dispatch(db):
    """Check both sides of each component's secondary-to-primary method pair."""
    from tools.component_dispatch import SOURCE
    config = json.loads(Path('config/component_dispatch.json').read_text())
    module, code, _, symbols = reference()
    _, pointers = descriptor_data()
    offsets = dict(zip(config['base'], [8, 12, *range(0x18, 0x318, 4)], strict=True))
    components = dict(db.execute('SELECT DISTINCT base, component FROM dispatch'))
    observed = set()
    for key, entry in config['components'].items():
        base = symbols[entry['table']][2]
        owner = components.get(base, 'ComponentBase')
        if key != owner and key != f'{owner}_{base:X}':
            raise ValueError(f'Check dispatch identity for {key} at .data+{base:X}')
        if base in observed or not db.execute("""SELECT 1 FROM symbol WHERE binary='REL'
                AND section='.data' AND address=? AND source=? AND size>=0x318""",
                (base, SOURCE.as_posix())).fetchone():
            raise ValueError(f'Check dispatch ownership for {key}')
        observed.add(base)
        methods = config['base'] | entry['overrides']
        for name, slot in offsets.items():
            method = name[3:]
            if not name.startswith('Via') or method not in methods:
                continue
            direct = offsets[method]
            via = symbols[methods[name]][2]
            target = symbols[methods[method]][2]
            for offset, address in ((slot, via), (direct, target)):
                if pointers[base + offset] != (module, 1, 1, address, 0):
                    raise ValueError(f'Wrong {name} dispatch for {key}')
            adjust, branch = unpack_from('>II', code, via)
            # The two name getters take an implicit result pointer before this.
            expected = 0x3884FFF8 if method in ('GetClassName', 'GetName') else 0x3863FFF8
            delta = target - (via + 4)
            if adjust != expected or not -(1 << 25) <= delta < (1 << 25) or branch != (0x48000000 | (delta & 0x3FFFFFC)):
                raise ValueError(f'Wrong interface adjustment or branch for {key}.{method}')
            db.execute('INSERT INTO interface_forward VALUES (?,?,?,?,?,?,?)',
                       (owner, base, method, slot - 0x10, direct, via, target))
    missing = db.execute('''SELECT DISTINCT f.entry FROM interface_forward f
                            LEFT JOIN symbol s ON f.entry=s.address AND s.kind='function'
                              AND s.size=8 AND s.source='Code/Engine/Components/InterfaceForwarding.cpp'
                            WHERE s.source IS NULL''').fetchall()
    if missing:
        raise ValueError(f'Unowned component forwarders: {missing[:5]}')
    if observed != set(components) | {0xE520}:
        raise ValueError('Component dispatch inventory differs from retail')

    # A short no-op or tail call can match several components byte for byte.
    # Check ownership against the actual primary target of the Update slot.
    mismatches = db.execute('''SELECT s.label, b.unit FROM symbol s
        LEFT JOIN binding b ON b.label=s.label AND b.unit LIKE 'Update%'
            AND b.name IN (b.unit, 'EmptyUpdate', 'ForwardUpdate')
        WHERE s.kind='function' AND s.source='Code/Engine/Components/ComponentUpdate.cpp'
        AND NOT EXISTS (SELECT 1 FROM interface_forward f WHERE f.method='Update'
            AND f.implementation=s.address AND b.unit='Update' || f.component)''').fetchall()
    if mismatches:
        raise ValueError(f'Incorrect component update bindings: {mismatches[:5]}')


def index_metadata(db):
    module, _, refs, symbols = reference()
    slots = {'GetFastLookupID': 0x304, 'GetPropertyDescCount': 0x308, 'GetPropertyDescription': 0x30C}
    data = json.loads(Path('config/component_metadata.json').read_text())
    for unit, bindings in data.items():
        owner = unit.split('_', 1)[1]
        for method, offset in slots.items():
            if method not in bindings:
                continue
            addr = symbols[bindings[method]][2]
            row = db.execute("""SELECT s.size FROM dispatch d JOIN symbol s
                                ON d.target=s.address AND s.kind='function'
                                WHERE d.component=? AND d.offset=? AND d.target=?""",
                             (owner, offset, addr)).fetchone()
            if not row:
                raise ValueError(f'{unit} has no dispatch evidence for {method}')
            storage, count, base = None, None, None
            if method == 'GetPropertyDescCount':
                count = bindings['PROPERTY_COUNT']
                if 'BasePropertyCount' in bindings:
                    base = symbols[bindings['BasePropertyCount']][2]
            else:
                label = bindings['fastLookupID' if offset == 0x304 else 'descriptions']
                storage = symbols[label][2]
                if not any(refs.get(pc) == (module, 8, 4, storage, 2)
                           for pc in range(addr, addr + row[0], 4)):
                    raise ValueError(f'{unit} does not reference {label}')
                if 'BaseProperty' in bindings:
                    base = symbols[bindings['BaseProperty']][2]
            db.execute('INSERT INTO metadata VALUES (?,?,?,?,?,?)',
                       (method, addr, unit, storage, count, base))
    for method, offset in slots.items():
        missing = db.execute("""SELECT component FROM component_methods
                                WHERE offset=? AND method IS NOT ?""", (offset, method)).fetchall()
        if missing:
            raise ValueError(f'Unmapped {method} for {missing}')


def index_readers(db):
    from tools.source_groups import property_readers
    symbols = reference()[3]
    header = Path('Code/Engine/Components/ComponentProperties.h').read_text()
    methods = re.findall(r'virtual int (Read\w+)\(const Name\*', header)
    if len(methods) != 15:
        raise ValueError('Review the property reader range in ComponentProperties.h')
    for i, method in enumerate(methods):
        slot = 0x270 + i * 4
        fields = property_readers[method + 'Property']
        entry, inherited, accessor = (symbols[fields[key]][2]
                                      for key in ('ReadProperty', 'ReadInherited', 'GetItems'))
        targets = db.execute('SELECT DISTINCT target FROM dispatch WHERE offset=?', (slot,))
        if entry not in {row[0] for row in targets}:
            raise ValueError(f'{method} is absent from dispatch offset {slot:X}')
        db.execute('INSERT INTO reader VALUES (?,?,?,?,?)', (slot, method, entry, inherited, accessor))


def typed_descriptors(rows):
    """Identify each property family by its primitive getter and check its other slots."""
    from tools.gameplay_bindings import gameplay_bindings
    module, _, refs, symbols = reference()
    _, pointers = descriptor_data()
    units = gameplay_bindings()
    units['NameCollection'].update(units.pop('NameCollectionAccess'))
    units['NameCollection'].update(units.pop('NameCollectionElement'))
    families = {}
    for unit, methods in units.items():
        if 'SCALAR_TYPE' not in methods or 'PrimitiveName' not in methods:
            continue
        if unit.endswith('Collection'):
            for part in (unit + 'Init', unit + 'Writer'):
                if part in units and 'WriteElement' in units[part]:
                    methods['WriteElement'] = units[part]['WriteElement']
        else:
            for suffix in ('Callbacks', 'Read', 'Write'):
                methods.update(units.get(unit + suffix, {}))
        getter = symbols[methods['PrimitiveName']][2]
        if getter in families:
            raise ValueError(f'Ambiguous property family for {getter:X}')
        families[getter] = unit
    common = {
        0x0C: 'IsArrayValue', 0x18: 'PrimitiveName', 0x1C: 'SemanticType',
        0x20: 'PropertyName', 0x24: 'DisplayName', 0x28: 'Description',
        0x2C: 'ExternalAsset', 0x34: 'GetDescriptor'
    }
    scalar = {
        0x10: 'ScalarSize', 0x14: 'ResizeScalar', 0x30: 'CloneValue',
        0x38: 'InitScalar', 0x3C: 'InitElement', 0x40: 'WriteElement',
        0x48: 'ReadScalar', 0x4C: 'WriteScalar'
    }
    collection = {
        0x10: 'CollectionSize', 0x14: 'ResizeCollection', 0x30: 'CloneCollection',
        0x38: 'InitScalar', 0x3C: 'InitElement', 0x40: 'WriteElement',
        0x48: 'ReadCollection', 0x4C: 'WriteCollection'
    }
    for row in rows:
        table = row[2]
        unit = families[pointers[table + 0x18][3]]
        methods = units[unit]
        slots = collection if unit.endswith('Collection') else scalar
        for slot, name in {**common, **slots}.items():
            if name == 'WriteElement' and row[5:7] == ('JPSLightComponent', 'Hardware Light Affected Entities'):
                # This override loads the registered descriptor directly, bypassing slot 0x44.
                address = symbols['fn_1_3A6FD0'][2]
                if refs.get(address) != (module, 8, 6, row[1], 2) or refs.get(address + 8) != (module, 8, 4, row[1], 2):
                    raise ValueError('Hardware light writer references the wrong descriptor')
            elif name == 'InitElement' and unit == 'Point3Collection':
                base = symbols[methods['collectionDispatch']][2]
                address = pointers[base + slot][3]
            else:
                address = symbols[methods[name]][2]
            if pointers.get(table + slot) != (module, 1, 1, address, 0):
                raise ValueError(f'{unit} {name} differs at .data+{table + slot:X}')
        yield (*row, unit)


def index_value_descriptors(db):
    from tools.property_bindings import bindings
    from tools.source_groups import property_bindings
    symbols = reference()[3]
    expected = {(symbols[method][2], symbols[storage][2])
                for group in property_bindings.values() for _, method, storage in group}
    db.executemany('INSERT INTO value_descriptor VALUES (?,?,?,?,?,?,?,?,?,?)', typed_descriptors(bindings()))
    from tools.property_tables import SOURCE
    for column, width in [('value_table', 80), ('descriptor_table', 40)]:
        missing = db.execute(f"""SELECT v.{column} FROM value_descriptor v
                                  LEFT JOIN symbol s ON s.address=v.{column} AND s.binary='REL'
                                  AND s.section='.data' AND s.size=? AND s.source=?
                                  WHERE s.source IS NULL""", (width, SOURCE.as_posix())).fetchall()
        if missing:
            raise ValueError(f'Check {column} ownership: {missing[:5]}')
    module = reference()[0]
    _, pointers = descriptor_data()
    value_methods = ('Destroy', 'IsArray', 'Size', 'Resize', 'PrimitiveType',
                     'SemanticType', 'Name', 'DisplayName', 'Description', 'ExternalAsset',
                     'Clone', 'GetDescriptor', 'InitScalar', 'InitElement', 'WriteElement',
                     'RegisteredDescriptor', 'Read', 'Write')
    for table, getter in db.execute('SELECT value_table, getter FROM value_descriptor'):
        for slot, name in enumerate(value_methods, 2):
            offset = slot * 4
            target, section, kind, address, field = pointers[table + offset]
            if (target, section, kind, field) != (module, 1, 1, 0):
                raise ValueError(f'Invalid {name} pointer at .data+{table + offset:X}')
            if name == 'RegisteredDescriptor' and address != getter:
                raise ValueError(f'Value getter mismatch at .data+{table:X}')
            db.execute('INSERT INTO value_method VALUES (?,?,?,?)', (table, offset, name, address))
    missing = db.execute('''SELECT DISTINCT m.address FROM value_method m
                            JOIN value_descriptor v USING (value_table)
                            LEFT JOIN symbol s ON s.address=m.address AND s.kind='function'
                              AND s.binary='REL' AND s.section='.text'
                            WHERE s.source IS NULL
                              AND NOT (v.specialization='Point3Collection'
                                       AND m.method='InitElement' AND m.address=0x33CDE8)''').fetchall()
    if missing:
        raise ValueError(f'Unowned value methods: {missing[:5]}')
    methods = ('Destroy', 'CreateValue', 'HasAccessor', 'CopyProperty', 'Access',
               'PrimitiveType', 'IsArray', 'ReadDefault')
    for table, factory in db.execute('SELECT descriptor_table, factory FROM value_descriptor'):
        for slot, name in enumerate(methods, 2):
            offset = slot * 4
            target, section, kind, address, field = pointers[table + offset]
            if (target, section, kind, field) != (module, 1, 1, 0):
                raise ValueError(f'Invalid {name} pointer at .data+{table + offset:X}')
            if name == 'CreateValue' and address != factory:
                raise ValueError(f'Descriptor factory mismatch at .data+{table:X}')
            db.execute('INSERT INTO descriptor_method VALUES (?,?,?,?)', (table, offset, name, address))
    missing = db.execute("""SELECT DISTINCT m.address FROM descriptor_method m
                            LEFT JOIN symbol s ON s.address=m.address AND s.kind='function'
                            WHERE s.source IS NULL""").fetchall()
    if missing:
        raise ValueError(f'Unowned descriptor methods: {missing[:5]}')
    observed = set(db.execute('SELECT getter,storage FROM value_descriptor'))
    if observed != expected:
        raise ValueError(f'Check descriptor getter bindings: {sorted(observed ^ expected)[:5]}')
    missing = db.execute("""SELECT getter FROM value_descriptor v
                            LEFT JOIN symbol s ON s.address=v.getter AND s.kind='function'
                            WHERE s.source IS NULL OR s.size<>12""").fetchall()
    if missing:
        raise ValueError(f'Check descriptor split boundaries: {missing[:5]}')


def index_property_storage(db):
    """Find the constructors that install the unregistered value tables."""
    from tools.property_tables import SOURCE
    module = reference()[0]
    _, pointers = descriptor_data()
    families = dict(db.execute("""SELECT DISTINCT m.address, v.specialization
                                  FROM value_method m JOIN value_descriptor v USING (value_table)
                                  WHERE m.method='PrimitiveType'"""))
    storage = json.loads(Path('config/property_tables.json').read_text())['storage']
    for key, (table, destroy) in storage.items():
        family = families[pointers[table + 0x18][3]]
        if key not in ('Base' + family, 'Derived' + family):
            raise ValueError(f'Unexpected property family at .data+{table:X}')
        if table + 0x44 in pointers or pointers[table + 8] != (module, 1, 1, destroy, 0):
            raise ValueError(f'Check storage dispatch for {key}')
        if not db.execute("""SELECT 1 FROM symbol WHERE binary='REL' AND section='.data'
                             AND address=? AND size=80 AND source=?""", (table, SOURCE.as_posix())).fetchone():
            raise ValueError(f'Check storage table ownership for {key}')
        owners = db.execute("""SELECT s.address FROM relocation r JOIN symbol s
                              ON r.site>=s.address AND r.site<s.address+s.size
                              WHERE r.section='.text' AND r.module=? AND r.slot=7 AND r.kind=6
                              AND r.target=? AND s.kind='function' AND s.source IS NOT NULL""",
                            (module, table)).fetchall()
        if len(owners) != 1:
            raise ValueError(f'Expected one constructor for {key}, found {owners}')
        db.execute('INSERT INTO property_storage VALUES (?,?,?,?,NULL)',
                   (table, family, owners[0][0], destroy))
    for key, (table, _) in storage.items():
        if key.startswith('Derived'):
            base = storage['Base' + key[len('Derived'):]][0]
            row = db.execute("""SELECT b.constructor FROM property_storage d
                                JOIN call c ON c.caller=d.constructor
                                JOIN property_storage b ON b.constructor=c.target
                                WHERE d.storage_table=? AND b.storage_table=?""", (table, base)).fetchone()
            if not row:
                raise ValueError(f'Missing base constructor call for {key}')
            db.execute('UPDATE property_storage SET base_constructor=? WHERE storage_table=?', (row[0], table))


def index_property_constructors(db):
    """Check concrete constructors against independent factory and descriptor paths."""
    module, code, refs, symbols = reference()
    pool, _ = descriptor_data()
    properties = json.loads(Path('config/property_tables.json').read_text())['properties']
    for name, label in db.execute("SELECT name,label FROM binding WHERE unit GLOB 'Construct*' AND name GLOB 'Construct_*'"):
        key = name[len('Construct_'):]
        if key not in properties:
            continue
        table, descriptor, *_, read = properties[key]
        address = symbols[label][2]
        rows = db.execute("""SELECT s.size, c.target, v.specialization, v.factory, f.size
                             FROM symbol s JOIN call c ON c.caller=s.address
                             JOIN property_storage p ON p.constructor=c.target
                             JOIN value_descriptor v ON v.specialization=p.specialization
                             JOIN symbol f ON f.address=v.factory AND f.kind='function'
                             WHERE s.kind='function' AND s.address=? AND v.value_table=?
                             AND v.descriptor_table=? AND p.base_constructor IS NOT NULL
                             AND s.source='Code/Engine/Components/PropertyConstruction.cpp'""",
                          (address, table, descriptor)).fetchall()
        if len(rows) != 1:
            raise ValueError(f'Unexpected storage constructor for {key}')
        size, initializer, family, factory, factory_size = rows[0]
        def targets(start, length, section):
            return [refs[pc][3] for pc in range(start, start + length, 4)
                    if pc in refs and refs[pc][:3] == (module, section, 6)]
        if targets(address, size, 7) != [table] or targets(factory, factory_size, 7) != [table]:
            raise ValueError(f'Constructor and factory table mismatch for {key}')
        default = None
        if family == 'FloatScalar' and size == 72:
            first, = targets(address, size, 2)
            second, = targets(factory, factory_size, 2)
            third, = targets(read, 16, 2)
            if not pool[first:first+4] == pool[second:second+4] == pool[third:third+4]:
                raise ValueError(f'Inconsistent float default for {key}')
            default = unpack_from('>f', pool, first)[0]
        elif family == 'BoolScalar' and size == 68:
            # Constructor and default reader both load the byte as an immediate.
            immediate = unpack_from('>I', code, address + 28)[0]
            if immediate not in (0x38000000, 0x38000001) or unpack_from('>I', code, read)[0] != immediate:
                raise ValueError(f'Inconsistent boolean default for {key}')
            default = immediate & 1
        elif size != 60:
            raise ValueError(f'Unknown property constructor shape for {key}')
        db.execute('INSERT INTO property_constructor VALUES (?,?,?,?)',
                   (table, address, initializer, default))


def index_component_fields(db):
    """Require both creation paths to place each concrete property at the same offset."""
    module, code, refs, symbols = reference()
    source = 'Code/Engine/Components/ComponentInitialization.cpp'
    fields = defaultdict(dict)
    for unit, role, label in db.execute("""SELECT b.unit, b.name, b.label FROM binding b
                                         JOIN symbol s ON b.label=s.label WHERE s.source=?
                                         AND b.name IN ('CreateComponent','CreateWithContext')""", (source,)):
        address = symbols[label][2]
        table, = db.execute("SELECT label FROM binding WHERE unit=? AND name='componentDispatch'",
                            (unit,)).fetchone()
        base = symbols[table][2]
        component, = db.execute('SELECT DISTINCT name FROM component WHERE name_slot=?',
                                (base + 0x1EC,)).fetchone()
        calls = db.execute("""SELECT c.site, p.value_table, v.component FROM call c
                              JOIN property_constructor p ON p.constructor=c.target
                              JOIN value_descriptor v USING (value_table)
                              WHERE c.caller=? ORDER BY c.site""", (address,)).fetchall()
        if not calls or not any(refs.get(i) == (module, 7, 6, base, 2)
                                for i in range(address, calls[0][0], 4)):
            raise ValueError(f'Missing property initialization or dispatch table in {unit}')
        for site, value_table, owner in calls:
            # These factories hold the allocation in r30. Find the addi that
            # supplies the member address in r3 since the previous call.
            for pc in range(site - 4, address, -4):
                word = unpack_from('>I', code, pc)[0]
                if word >> 16 == 0x387E:
                    offset = word & 0xFFFF
                    break
                if word >> 26 == 18:
                    raise ValueError(f'No member address before call at {site:X}')
            else:
                raise ValueError(f'No property offset for {unit}')
            key = component, offset
            if component != owner or role in fields[key]:
                raise ValueError(f'Conflicting property at {component}+{offset:X}')
            fields[key][role] = value_table, address
    for (component, offset), pair in fields.items():
        table, factory = pair['CreateComponent']
        other, context = pair['CreateWithContext']
        if table != other:
            raise ValueError(f'Property mismatch at {component}+{offset:X}')
        db.execute('INSERT INTO component_field VALUES (?,?,?,?,?)',
                   (component, offset, table, factory, context))


def index_property_methods(db):
    from tools.gameplay_bindings import gameplay_bindings
    header = Path('Code/Engine/Components/ComponentProperties.h').read_text()
    declaration = header.split('struct PropertyInfo :', 1)[1].split('};', 1)[0]
    methods = re.findall(r'virtual int (\w+)\(', declaration)
    if len(methods) != 17:
        raise ValueError('Review the property interface at slots 0x22C through 0x26C')
    bindings = gameplay_bindings()
    symbols = reference()[3]
    for i, method in enumerate(methods):
        slot = 0x22C + 4 * i
        labels = [bindings[unit][method] for unit in ('PropertyInfo', 'PropertyCounts')
                  if method in bindings[unit]]
        label, = labels
        entry = symbols[label][2]
        if not db.execute('SELECT 1 FROM dispatch WHERE offset=? AND target=?', (slot, entry)).fetchone():
            raise ValueError(f'{method} is absent from dispatch offset {slot:X}')
        db.execute('INSERT INTO property_method VALUES (?,?,?)', (slot, method, entry))


def index_property_overrides(db):
    from tools.gameplay_bindings import gameplay_bindings
    bindings = gameplay_bindings()
    symbols = reference()[3]
    # These are distinct implementations of the shared interface slots.
    overrides = {
        'IsPropertyReadOnly': [('CameraReadOnly', 'CameraReadOnly'), ('LightReadOnly', 'LightReadOnly'),
                               ('PrefabReadOnly', 'PrefabReadOnly'), ('SceneReadOnly', 'SceneReadOnly'),
                               ('EffectsReadOnly', 'EffectsReadOnly')],
        'IsPropertySerializable': [('CameraReadOnly', 'CameraSerializable'),
                                   ('SceneSerializable', 'SceneSerializable'),
                                   ('AnimationComponentGB', 'IsPropertySerializable')],
        'GetElementCount': [('AnimationComponentGB', 'GetElementCount')],
        'ReadName': [('AnimationComponentGB', 'ReadSequenceName')],
        'ReadUnsigned': [('AnimationComponentGB', 'ReadSequenceID')],
    }
    rows = db.execute("""SELECT offset,method,address FROM property_method
                         UNION ALL SELECT offset,method,address FROM reader""")
    for slot, method, base in rows:
        targets = db.execute('SELECT DISTINCT target FROM dispatch WHERE offset=?', (slot,))
        actual = {row[0] for row in targets} - {base}
        expected = {symbols[bindings[unit][name]][2] for unit, name in overrides.get(method, [])}
        if actual != expected:
            raise ValueError(f'Review {method} overrides at slot {slot:X}')
        db.executemany('INSERT INTO property_override VALUES (?,?,?)',
                       ((slot, address, method) for address in sorted(actual)))


def index_writers(db):
    from tools.source_groups import property_writers, property_readers
    symbols = reference()[3]
    header = Path('Code/Engine/Components/ComponentProperties.h').read_text()
    methods = re.findall(r'virtual int (Write\w+)\(const Name\*', header)
    if len(methods) != 15 or len(methods) != len(property_writers):
        raise ValueError('Review the property writer range in ComponentProperties.h')
    lookup = db.execute("SELECT label FROM binding WHERE unit='$engine' AND name='GetWritableValue'").fetchone()[0]
    for i, method in enumerate(methods):
        slot = 0x2B0 + 4 * i
        fields = property_writers[method + 'Property']
        reader = property_readers['Read' + method[5:] + 'Property']
        if fields['PROPERTY_TYPE'] != reader['PROPERTY_TYPE']:
            raise ValueError(f'{method} has inconsistent storage types')
        entry, body, array, scalar = (symbols[fields[key]][2] for key in
                                      ('WriteProperty', 'WriteByName', 'WriteArray', 'WriteScalar'))
        targets = db.execute('SELECT DISTINCT target FROM dispatch WHERE offset=?', (slot,))
        if {row[0] for row in targets} != {entry}:
            raise ValueError(f'Review overrides of {method} at offset {slot:X}')
        for caller, expected in ((entry, [body]), (body, [symbols[lookup][2], array, scalar])):
            calls = db.execute('SELECT target FROM call WHERE caller=? ORDER BY site', (caller,))
            if [row[0] for row in calls] != expected:
                raise ValueError(f'{method} call sequence differs at {caller:X}')
        db.execute('INSERT INTO writer VALUES (?,?,?,?,?,?)', (slot, method, entry, body, array, scalar))


def index_references(db):
    # Record basename occurrences and directly encoded class members. Do not
    # assign sequel addresses or use substring matches to rename EM1 symbols.
    files = re.compile(rb'(?:^|(?<=\x00))([\w./\\: -]+\.(?:cpp|h|hpp|inl|c))\x00')
    db.executemany('INSERT INTO prototype_file VALUES (?,?)',
                   ((m[1].decode(), m.start(1)) for m in files.finditer(prototype_module())))
    member = re.compile(rb'^([A-Za-z_]\w*?)__(?P<scope>Q2_9MouseTrap)?(\d+)([A-Za-z_]\w*)$')
    def methods():
        for table in wiiu_strings():
            for label in table.split(b'\x00'):
                m = member.match(label)
                if not m:
                    continue
                size = int(m[3])
                if size and m[4][size:].startswith((b'F', b'CF', b'SF')):
                    scope = 'MouseTrap::' if m['scope'] else ''
                    yield scope + m[4][:size].decode(), m[1].decode(), label.decode()
    db.executemany('INSERT OR IGNORE INTO wiiu_method VALUES (?,?,?)', methods())


def build(with_references):
    if verify(root):
        raise ValueError('Retail inputs differ from targets.json')
    DATABASE.parent.mkdir(exist_ok=True)
    db = sqlite3.connect(':memory:')
    db.executescript(SCHEMA)
    db.executemany('INSERT INTO symbol VALUES (?,?,?,?,?,?,?)', symbols())
    db.executemany('INSERT INTO binding VALUES (?,?,?)', bindings())
    db.executemany('INSERT INTO call VALUES (?,?,?,?)', calls(db))
    for section, refs in [('.text', reference()[2]), ('.data', descriptor_data()[1])]:
        db.executemany('INSERT INTO relocation VALUES (?,?,?,?,?,?)',
                       ((section, site + field, mod, slot, kind, value)
                        for site, (mod, slot, kind, value, field) in refs.items()))
    from tools.script_arguments import index_scripts
    index_scripts(db)
    components = list(component_rows())
    db.executemany('INSERT INTO dispatch VALUES (?,?,?,?)', dispatch_rows(components))
    check_context_factories(db)
    index_interface_dispatch(db)
    index_metadata(db)
    index_readers(db)
    index_writers(db)
    index_property_methods(db)
    index_value_descriptors(db)
    index_property_storage(db)
    index_property_constructors(db)
    index_property_overrides(db)
    if with_references:
        sources, instances = reference_names()
        index_references(db)
    for name, slot, getter, reader, storage, targets in components:
        evidence = (name in sources, name in instances) if with_references else (None, None)
        for target in targets or [None]:
            db.execute('INSERT INTO component VALUES (?,?,?,?,?,?,?,?)',
                       (name, slot, getter, reader, storage, target, *evidence))
    index_component_fields(db)
    unknown = db.execute('SELECT label FROM binding EXCEPT SELECT label FROM symbol').fetchall()
    if unknown:
        raise ValueError(f'Unknown linker labels {unknown}')
    invalid = db.execute("SELECT target FROM dispatch EXCEPT SELECT address FROM symbol WHERE kind='function'").fetchall()
    if invalid:
        raise ValueError(f'Unrecognized dispatch targets {invalid}')
    db.commit()
    for table in ('symbol', 'call', 'relocation', 'script_registration', 'script_check', 'component', 'dispatch', 'interface_forward', 'metadata', 'reader', 'writer', 'property_method', 'value_descriptor', 'property_storage', 'property_constructor', 'component_field', 'value_method', 'descriptor_method', 'property_override', 'prototype_file', 'wiiu_method', 'conflicts'):
        print(table, db.execute(f'SELECT count(*) FROM {table}').fetchone()[0])
    with sqlite3.connect(DATABASE) as output:
        db.backup(output)
    db.close()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--references', action='store_true', help='include prototype and Wii U evidence')
    queries = parser.add_mutually_exclusive_group()
    queries.add_argument('--component', help='show the recovered dispatch entries for one component')
    queries.add_argument('--query', help='run read-only SQL against the existing index')
    args = parser.parse_args()
    if args.component or args.query:
        with sqlite3.connect(DATABASE.resolve().as_uri() + '?mode=ro', uri=True) as db:
            if args.component:
                rows = db.execute("""SELECT printf('%X',base) AS data, printf('%X',offset) AS slot,
                                     printf('%X',target) AS code, coalesce(method, CASE offset WHEN 0x1EC THEN 'CopyName'
                                       ELSE label END) AS method, source
                                     FROM component_methods WHERE component=? AND source IS NOT NULL
                                     ORDER BY base, offset""", (args.component,))
            else:
                rows = db.execute(args.query)
            print(*(col[0] for col in rows.description), sep='\t')
            for row in rows:
                print(*row, sep='\t')
    else:
        build(args.references)
