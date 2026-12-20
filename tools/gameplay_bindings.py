"""Resolve engine imports and per-unit symbols for the retail Wii linker."""
import json
from pathlib import Path


def script_arguments(units):
    counts = {}
    for unit, bindings in units.items():
        if unit.startswith('Arguments_'):
            for name, label in bindings.items():
                if name in counts:
                    raise ValueError(f'Duplicate script count {name}')
                counts[name] = label
    return counts


def gameplay_bindings(engine=None):
    if engine is None:
        engine = json.loads(Path('config/engine_bindings.json').read_text())
    units = json.loads(Path('config/gameplay_bindings.json').read_text())
    counts = script_arguments(units)
    for unit, symbols in units.items():
        if '$argument' in symbols:
            symbols['expectedArgs'] = counts[symbols.pop('$argument')]
        # Each shared body uses one local spelling for the named constructor.
        prefix, _, component = unit.partition('_')
        if prefix in ('DefaultCtor', 'ContextCtor', 'ContextFactory'):
            suffix = '' if prefix == 'DefaultCtor' else 'WithContext'
            role = 'ConstructWithContext' if prefix == 'ContextFactory' else 'ConstructComponent'
            symbols[role] = symbols.pop('Construct' + component + suffix)
        for name in symbols.pop('$engine', '').split():
            if name in symbols:
                raise ValueError(f'Duplicate binding for {name} in {unit}')
            symbols[name] = engine[name]
    return units
