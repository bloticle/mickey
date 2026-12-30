"""Verify the Wii writer descriptor and reject changes to both pointers and exports."""
from pathlib import Path
from struct import iter_unpack, pack_into
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_rel import section
from tools.check_tu import dol_slice
from tools.havok_reflection import verify


class ReflectionTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.obj = Path(directory.name) / 'HkReflection_hkOstream.o'
        self.data = bytearray((Path('build') / self.obj.name).read_bytes())
        self.obj.write_bytes(self.data)
        self.start = 0x8065C6D8
        self.expected = dol_slice(self.start, 48)
        self.assertEqual(verify(self.obj, self.start, self.expected), (48, 2))
        self.payload = section(self.obj, b'.rodata')

    def check_mutation(self, message):
        self.obj.write_bytes(self.data)
        self.assertEqual(section(self.obj, b'.rodata'), self.payload)
        with self.assertRaisesRegex(ValueError, message):
            verify(self.obj, self.start, self.expected)

    def test_pointer_swap(self):
        first = self.data.index(section(self.obj, b'.rela.rodata')) + 4
        second = first + 12
        self.data[first:first+4], self.data[second:second+4] = (
            self.data[second:second+4], self.data[first:first+4])
        self.check_mutation('Invalid reflection records')

    def test_export_offset(self):
        table = section(self.obj, b'.symtab')
        entries = iter_unpack('>IIIBBH', table)
        index, = [i for i, (_, off, _, info, _, area) in enumerate(entries)
                  if area and info == 0x11 and off == 8]
        pack_into('>I', self.data, self.data.index(table) + index * 16 + 4, 12)
        self.check_mutation('Incorrect placement')


if __name__ == '__main__':
    unittest.main()
