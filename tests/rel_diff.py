"""Exercise code, call target and import mismatches without changing the build."""
import tempfile
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_rel import section
from tools.rel_diff import compare
from tools.rel_batch import verify_writable


def test():
    obj = Path('build/BrushOrigin.o')
    start, end = 0xA8188, 0xA83A8
    assert compare(obj, start, end) == (end-start, [], [])
    original = obj.read_bytes()
    with tempfile.TemporaryDirectory() as directory:
        trial = Path(directory) / 'changed.o'
        code = section(obj, b'.text')
        pos = original.index(code)
        changed = bytearray(original)
        changed[pos] ^= 1
        trial.write_bytes(changed)
        assert compare(trial, start, end)[1] == [start]
        for old, new in [(b'OSDisableInterrupts', b'OSRestoreInterrupts'),
                         (b'fn_1_2987E8', b'fn_1_2970D0')]:
            assert old in original and len(old) == len(new)
            trial.write_bytes(original.replace(old, new))
            _, diff, issues = compare(trial, start, end)
            assert diff or issues
        # Swap the first two pointer targets without changing any data bytes.
        obj = Path('build/PropertyTables_1588.o')
        start, end = 0x1588, 0x15D8
        assert verify_writable(obj, start, end) is None
        changed = bytearray(obj.read_bytes())
        relocations = section(obj, b'.rela.data')
        first = changed.index(relocations) + 4
        second = first + 12
        changed[first:first+4], changed[second:second+4] = changed[second:second+4], changed[first:first+4]
        trial.write_bytes(changed)
        assert section(trial, b'.data') == section(obj, b'.data')
        assert 'Incorrect relocation' in verify_writable(trial, start, end)
    print('Rejected code, DOL import, REL branch and dispatch pointer mutations')


if __name__ == '__main__':
    test()
