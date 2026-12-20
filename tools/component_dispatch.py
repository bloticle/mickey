"""Specialize the common C++ dispatch layout with per-component method aliases."""
import json
from pathlib import Path
import re

SOURCE = Path('Code/Engine/Components/ComponentDispatch.cpp')


def prepare():
    config = json.loads(Path('config/component_dispatch.json').read_text())
    base = config['base']
    fields = re.findall(r'\bF\((\w+)\)', SOURCE.read_text())
    if ['Destroy', 'DeleteThis', *fields] != list(base):
        raise ValueError('Component dispatch fields differ from the shared layout')
    folder = Path('build/pooled/tables')
    folder.mkdir(parents=True, exist_ok=True)
    units = {}
    grouped = {item for members in config['groups'].values() for item in members}
    emitted = set()
    for component in config['components']:
        if component in grouped and component not in config['groups']:
            continue
        unit = 'Dispatch_' + component
        output = []
        for member in config['groups'].get(component, [component]):
            if member in emitted:
                raise ValueError(f'Duplicate dispatch table {member}')
            emitted.add(member)
            output.extend(table_source(config, member))
        path = folder / (unit + '.cpp')
        path.write_text('\n'.join(output) + '\n')
        units[unit] = str(path)
    if emitted != config['components'].keys() | config['neighbors'].keys():
        raise ValueError('Missing component dispatch table')
    return units


def table_source(config, component):
    neighbor = component in config['neighbors']
    if neighbor:
        methods, *others = config['neighbors'][component]
        spec = {'table': component, 'extra': methods, 'interfaces': others}
        slots = {}
    else:
        spec = config['components'][component]
        base = config['base']
        if spec['overrides'].keys() - base.keys():
            raise ValueError(f'Unknown dispatch override for {component}')
        slots = base | spec['overrides']
    declarations = {symbol for symbol in slots.values() if symbol}
    lines = [f"#define componentTable {spec['table']}"]
    lines.extend(f'#define Bind_{key} {symbol or 0}' for key, symbol in slots.items())
    groups = [('EXTRA', spec.get('extra', []))]
    interfaces = spec.get('interfaces', [])
    if len(interfaces) > 2:
        raise ValueError(f'Unexpected additional interfaces for {component}')
    groups.extend(zip(('FIRST', 'SECOND'), interfaces))
    for key, methods in groups:
        if methods:
            declarations.update(methods)
            lines.append(f'#define {key}_COUNT {len(methods)}')
            lines.append(f'#define {key}_METHODS ' + ', '.join(methods))
    if spec.get('padding'):
        lines.append('#define TRAILING_PADDING')
    lines.extend(f'extern "C" void {name}();' for name in sorted(declarations))
    lines.append('#include "ComponentDispatch.cpp"')
    if neighbor:
        lines.insert(0, '#define NEIGHBOR')
    cleanup = ['#undef ' + line.split()[1] for line in lines if line.startswith('#define ')]
    return ['namespace Range_' + component + ' {', *lines, '}', *cleanup]

FORWARD_SOURCE = SOURCE.with_name('InterfaceForwarding.cpp')


def forwarding_sources():
    """Share each forwarded method's binding with both sides of its dispatch table."""
    config = json.loads(Path('config/component_dispatch.json').read_text())
    folder = Path('build/pooled/tables')
    folder.mkdir(parents=True, exist_ok=True)
    units = {}
    seen = set()
    for unit, body in re.findall(r'#ifdef (Forward_\w+)\n(.*?)#endif', FORWARD_SOURCE.read_text(), re.S):
        lines = [f'#define {unit}']
        for owner, name in re.findall(r'FORWARD\((\w+), (\w+)\)', body):
            methods = config['base'] | config['components'][owner]['overrides']
            entry = methods['Via' + name]
            if entry in seen:
                raise ValueError(f'Duplicate interface forwarder {entry}')
            seen.add(entry)
            lines.append(f'#define {owner}_Via{name} {entry}')
            lines.append(f'#define {owner}_{name} {methods[name]}')
        lines.append('#include "InterfaceForwarding.cpp"')
        path = folder / (unit + '.cpp')
        path.write_text('\n'.join(lines) + '\n')
        units[unit] = str(path)
    return units
