"""Resolve engine imports and per-unit symbols for the retail Wii linker."""
import json
from pathlib import Path


def gameplay_bindings(engine=None):
    if engine is None:
        engine = json.loads(Path('config/engine_bindings.json').read_text())
    units = json.loads(Path('config/gameplay_bindings.json').read_text())
    for unit, symbols in units.items():
        for name in symbols.pop('$engine', '').split():
            if name in symbols:
                raise ValueError(f'Duplicate binding for {name} in {unit}')
            symbols[name] = engine[name]
    return units
