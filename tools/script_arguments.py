"""Index retail Lua names and check the writable argument counts independently."""
from collections import defaultdict
from pathlib import Path
import re
import sqlite3
from struct import unpack_from

from tools.rel_batch import literal_data
from tools.rel_diff import reference


def index_scripts(db):
    module, code, refs, _ = reference()
    pool = literal_data('.rodata')
    writable = literal_data('.data')

    def address(start, end, section):
        for site in range(end - 4, start - 1, -4):
            ref = refs.get(site)
            if ref and ref[:3] == (module, section, 6):
                return ref[3]
        raise ValueError(f'Missing script reference before .text+{end:X}')

    def literal(start, site):
        # Both addi and addis/addi forms use the low 16 bits of the pool offset.
        base = address(start, site, 2)
        offset = unpack_from('>H', code, site + 2)[0]
        return pool[base + offset:].split(b'\0', 1)[0].decode('ascii')

    db.execute('CREATE TABLE script_registration(caller INTEGER, site INTEGER PRIMARY KEY, name TEXT, callback INTEGER)')
    db.execute('CREATE INDEX registered_callback ON script_registration(callback)')
    for caller, site in db.execute('SELECT caller, site FROM call WHERE target=0x277D7C'):
        # r4 holds the registered Lua name and r5 holds the callback.
        name_site = site - 4 if code[site-4:site-2] == b'\x38\x84' else site - 8
        if code[name_site:name_site+2] != b'\x38\x84':
            raise ValueError(f'Unknown registration form at .text+{site:X}')
        callback = address(site - 36, site, 1)
        name = literal(site - 36, name_site)
        if not name or not name.isprintable():
            raise ValueError(f'Invalid registration at .text+{site:X}')
        db.execute('INSERT INTO script_registration VALUES (?,?,?,?)', (caller, site, name, callback))

    calls = defaultdict(dict)
    for caller, site, target in db.execute('''SELECT caller, site, target FROM call
            WHERE target IN (0x278298, 0x146020, 0x146B50, 0x2782A0) ORDER BY site'''):
        calls[caller].setdefault(target, site)
    db.execute('''CREATE TABLE script_check(callback INTEGER PRIMARY KEY, diagnostic TEXT,
                  minimum INTEGER, arguments INTEGER, storage INTEGER UNIQUE, alternate INTEGER)''')
    count_sites = {site for site, in db.execute('SELECT site FROM call WHERE target=0x278298')}
    for caller, sites in calls.items():
        if 0x278298 not in sites:
            continue
        compare = sites[0x278298] + 4
        instruction, count = unpack_from('>HH', code, compare)
        if 0x146B50 not in sites:
            # An optional final argument produces two Count calls. Either
            # successful comparison skips the same fixed diagnostic.
            error = sites.get(0x2782A0)
            if error != compare + 40 or compare + 12 not in count_sites:
                continue
            second, alternate, branch = unpack_from('>HHI', code, compare + 16)
            if (instruction, second, branch) != (0x2C03, 0x2C03, 0x41820018):
                continue
            if unpack_from('>I', code, compare + 4)[0] != 0x41820028:
                continue
            if literal(caller, error - 4) != 'Wrong number of arguments':
                continue
            db.execute('INSERT INTO script_check VALUES (?,NULL,0,?,NULL,?)',
                       (caller, count, alternate))
            continue
        append = sites[0x146B50]
        diagnostic = literal(caller, append - 4)
        init = sites[0x146020]
        fmt_site = next(i for i in range(init - 4, caller, -4) if code[i] == 0x38 and code[i+1] >> 5 == 6)
        fmt = literal(caller, fmt_site)
        minimum = fmt == 'Too few arguments passed to %s - got %d, needed %d'
        if not minimum and fmt != 'Wrong number of arguments passed to %s - got %d, expected %d':
            raise ValueError(f'Unknown count diagnostic for {diagnostic}')
        if instruction != (0x2803 if minimum else 0x2C03):
            raise ValueError(f'Unexpected count comparison for {diagnostic}')
        storage = address(append, sites[0x2782A0], 7)
        if unpack_from('>I', writable, storage)[0] != count:
            raise ValueError(f'Argument count disagrees with diagnostic for {diagnostic}')
        db.execute('INSERT INTO script_check VALUES (?,?,?,?,?,NULL)',
                   (caller, diagnostic, minimum, count, storage))

    # Match the declarations by their external symbol, including zero counts.
    source = Path('Code/Engine/Scripting/ScriptArguments.cpp')
    fields = dict(re.findall(r'^int (\w+) = (\d+);', source.read_text(), re.M))
    for name, count in db.execute("""SELECT b.name, c.arguments FROM script_check c
            JOIN symbol s ON s.address=c.storage AND s.section='.data' AND s.source=?
            JOIN binding b ON b.label=s.label WHERE b.unit LIKE 'Arguments_%'""", (source.as_posix(),)):
        if int(fields.pop(name)) != count:
            raise ValueError(f'Unexpected source count for {name}')
    if fields:
        raise ValueError(f'Unchecked argument counts: {list(fields)[:5]}')


def report(db):
    rows = db.execute("""SELECT r.name, r.callback, c.diagnostic, c.minimum, c.arguments, c.alternate, s.source
        FROM script_registration r LEFT JOIN script_check c ON r.callback=c.callback
        LEFT JOIN symbol s ON s.address=r.callback AND s.binary='REL' AND s.kind='function'
        ORDER BY r.name COLLATE NOCASE, r.site""").fetchall()
    lines = ['# Wii script registrations', '',
             f'The retail REL has {len(rows)} direct registration calls. Each row names the Lua binding and its callback offset in .text.',
             'A plus sign marks a minimum argument count. A dash means no count check was identified. Counts include any entity handle consumed by the script.',
             'The diagnostic column shows the name used in argument errors when it differs from the Lua binding.',
             '', 'Run `python -m tools.script_arguments` after rebuilding the engine index to refresh this table.', '',
             '| Lua binding | Arguments | Diagnostic | Callback | Source |',
             '|---|---:|---|---:|---|']
    for name, callback, diagnostic, minimum, count, alternate, source in rows:
        number = '-' if count is None else str(count) + ('+' if minimum else '')
        if alternate is not None:
            number = f'{count} or {alternate}'
        alias = f'`{diagnostic}`' if diagnostic and diagnostic != name else ''
        link = f'[{Path(source).name}](../{source})' if source else ''
        lines.append(f'| `{name}` | {number} | {alias} | `{callback:06X}` | {link} |')
    Path('docs/ScriptAPI.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


if __name__ == '__main__':
    from tools.engine_index import DATABASE
    with sqlite3.connect(DATABASE) as connection:
        report(connection)
