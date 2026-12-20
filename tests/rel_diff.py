"""Exercise code, call target and import mismatches without changing the build."""
import tempfile
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_rel import section
from tools.rel_diff import compare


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
    print('Rejected code, DOL import and REL branch mutations')


if __name__ == '__main__':
    test()
