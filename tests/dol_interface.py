"""Check that a pointer-only change in a DOL object fails the interface audit."""
from pathlib import Path
import shutil
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_rel import section
from rebuild import interface_units
from tools.dol_interface import verify_interface


def test():
    with tempfile.TemporaryDirectory() as directory:
        folder = Path(directory)
        for unit in interface_units:
            shutil.copyfile(Path('build') / (unit + '.o'), folder / (unit + '.o'))
        verify_interface(folder)
        obj = folder / 'InterfaceDefaults.o'
        before = section(obj, b'.data')
        data = bytearray(obj.read_bytes())
        first = data.index(section(obj, b'.rela.data')) + 4
        second = first + 12
        data[first:first+4], data[second:second+4] = data[second:second+4], data[first:first+4]
        obj.write_bytes(data)
        assert section(obj, b'.data') == before
        try:
            verify_interface(folder)
        except ValueError as error:
            assert 'InterfaceDefaults .data differs' in str(error)
        else:
            raise AssertionError('DOL dispatch target swap was missed')
    print('Rejected swapped DOL dispatch targets')


if __name__ == '__main__':
    test()
