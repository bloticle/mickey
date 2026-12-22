# Isolated REL code matching

`tools/rel_local_diff.py` compares an isolated REL object against its retail
`.text` interval. Defined object-local `.text` symbols are translated to the
retail interval before relocation checking. This lets intra-object branches and
calls be verified without linking the complete REL. Code-word equality and
relocation diagnostics are reported independently.

Check one object

```powershell
$env:PYTHONPATH='.;tools'
python tools/rel_local_diff.py build/LuaTail.o 0x3F7548 0x3F7878
```

Scan every built Lua split

```powershell
$env:PYTHONPATH='.;tools'
python tools/rel_local_diff.py --lua
```

An `exact code` result means every `.text` word matches. Relocation issues are
listed separately and still cause a single-object command to return failure.
