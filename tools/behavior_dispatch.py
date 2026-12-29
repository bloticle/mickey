"""Bind named behavior slots to REL methods, grouping adjacent records for alignment."""
import json
from pathlib import Path
import re

SOURCE = Path('Code/Game/AI/BehaviorDispatch.cpp')


def record(name, spec, defaults):
    fields = []
    values = []
    symbols = set()

    def methods(items):
        symbols.update(item for item in items if item)
        return '{' + ', '.join(item or '0' for item in items) + '}'

    if 'overrides' in spec:
        slots = defaults | spec['overrides']
        if slots.keys() != defaults.keys() or not all(slots.values()):
            raise ValueError(f'Invalid behavior slots for {name}')
        fields.append('BehaviorDispatch behavior')
        values.append('{{0, 0}, ' + methods(slots.values())[1:])
    else:
        fields.append('DispatchHeader header')
        values.append('{0, 0}')
    if extra := spec.get('extra'):
        fields.append(f'Method extra[{len(extra)}]')
        values.append(methods(extra))
    for index, interface in enumerate(spec.get('interfaces', [])):
        fields.append(f'Interface<{len(interface)}> secondary{index}')
        values.append('{{0, 0}, ' + methods(interface) + '}')
    if padding := spec.get('padding'):
        fields.append(f'unsigned padding[{padding}]')
        values.append('{0}')

    layout = 'Record_' + name
    return [
        *(f'extern "C" void {symbol}();' for symbol in sorted(symbols)),
        f'struct {layout} {{',
        *(f'    {field};' for field in fields),
        '};',
        'extern "C" {',
        f"{layout} {spec['table']} = {{",
        *(f'    {value},' for value in values),
        '};',
        '}',
    ]


def prepare():
    config = json.loads(Path('config/behavior_dispatch.json').read_text())
    source = SOURCE.read_text()
    if re.findall(r'    Method (\w+);', source) != list(config['defaults']):
        raise ValueError('Behavior dispatch fields differ from the shared layout')
    folder = Path('build/pooled/tables')
    folder.mkdir(parents=True, exist_ok=True)
    units = {}
    for group, records in config['groups'].items():
        key = 'BehaviorTable_' + group
        lines = [source]
        for name, spec in records.items():
            lines.extend(record(name, spec, config['defaults']))
        path = folder / (key + '.cpp')
        path.write_text('\n'.join(lines) + '\n')
        units[key] = str(path)
    return units
