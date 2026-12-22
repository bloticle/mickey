"""Smoke tests for the isolated REL local-symbol diagnostic."""
import unittest
from pathlib import Path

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
        candidates = list(Path('build/integrated').glob(
            '*/obj/Code/Engine/Scripting/Lua/LuaPushInteger.o'))
        if not candidates:
            self.skipTest('integrated LuaPushInteger object is required')
        size, differences, issues = linked_compare(
            candidates[0], 0x3F6674, 0x3F66BC)
        self.assertEqual(size, 0x48)
        self.assertEqual(differences, [])
        self.assertEqual(issues, [])


if __name__ == '__main__':
    unittest.main()
