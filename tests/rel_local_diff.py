"""Smoke tests for the isolated REL local-symbol diagnostic."""
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from check_rel import section

from tools.rel_local_diff import compare
from tools.rel_diff import compare as linked_compare


class LocalRelDiffTests(unittest.TestCase):
    def test_lua_tail_is_code_exact(self):
        obj = Path('build/LuaTail.o')
        self.skipTest('build/LuaTail.o is required') if not obj.is_file() else None
        size, differences, issues = compare(obj, 0x3F7548, 0x3F7878)
        self.assertEqual(size, 0x330)
        self.assertEqual(differences, [])
        self.assertEqual(issues, [])

    def test_lua_push_integer_code_exact(self):
        obj = Path('build/LuaPushInteger.o')
        if not obj.is_file():
            self.skipTest('build/LuaPushInteger.o is required')
        size, differences, issues = linked_compare(
            obj, 0x3F6674, 0x3F66BC)
        self.assertEqual(size, 0x48)
        self.assertEqual(differences, [])
        self.assertEqual(issues, [])

    def test_wrong_integer_conversion_constant_is_rejected(self):
        obj = Path('build/LuaPushInteger.o')
        if not obj.is_file():
            self.skipTest('build/LuaPushInteger.o is required')
        data = bytearray(obj.read_bytes())
        literal = section(obj, b'.rodata')
        self.assertEqual(len(literal), 8)
        self.assertEqual(data.count(literal), 1)
        data[data.index(literal) + 7] ^= 1
        with TemporaryDirectory() as folder:
            changed = Path(folder) / obj.name
            changed.write_bytes(data)
            self.assertEqual(section(changed, b'.text'), section(obj, b'.text'))
            with self.assertRaisesRegex(ValueError, 'Wrong compiler literal'):
                linked_compare(changed, 0x3F6674, 0x3F66BC)


if __name__ == '__main__':
    unittest.main()
