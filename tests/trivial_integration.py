"""Test catalog integration without changing the workspace or retail inputs."""
import contextlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools import integrate_trivial
from tools.source_groups import source_for
from rebuild import split_key


def entry(address, size=4):
    return {'addr': hex(address), 'size': size, 'name': f'fn_{address:X}', 'kind': 'empty_blr'}


class IntegrationTests(unittest.TestCase):
    def test_split_key_includes_both_targets(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / 'config').mkdir()
            paths = ['config.yml', 'splits.txt', 'symbols.txt', 'rel-splits.txt', 'rel-symbols.txt']
            for name in paths:
                (root / 'config' / name).write_text('original')
            with patch('rebuild.Path', side_effect=lambda name: root / name):
                original = split_key()
                for name in paths:
                    path = root / 'config' / name
                    path.write_text('changed')
                    self.assertNotEqual(original, split_key())
                    path.write_text('original')
                    self.assertEqual(original, split_key())

    def test_adjacent_entries_share_range(self):
        groups = integrate_trivial.select_groups([entry(12), entry(4), entry(8), entry(20)], [])
        self.assertEqual([len(group) for group in groups], [3, 1])

    def test_overlap_at_either_end_is_excluded(self):
        items = [entry(0, 8), entry(8), entry(12, 8), entry(20)]
        self.assertEqual(integrate_trivial.select_groups(items, [(4, 16)]), [[entry(20)]])

    def test_touching_occupied_boundary_is_allowed(self):
        items = [entry(0), entry(8)]
        self.assertEqual(integrate_trivial.select_groups(items, [(4, 8)]), [[entry(0)], [entry(8)]])

    def test_overlapping_catalog_rejected(self):
        with self.assertRaises(ValueError):
            integrate_trivial.select_groups([entry(4, 8), entry(8)], [])

    def test_invalid_range_rejected(self):
        for row in [entry(1), entry(4, 0), entry(4, 5)]:
            with self.assertRaises(ValueError):
                integrate_trivial.select_groups([row], [])

    def test_source_ownership(self):
        for target in ('DOL', 'REL'):
            self.assertEqual(source_for(f'Code/AutoRecovered/Trivial{target}_00000004.cpp'),
                             f'Code/AutoRecovered/LinkedTrivial_{target}.cpp')

    def test_generation_is_idempotent_and_keeps_existing_ranges(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / 'config').mkdir()
            sources = root / 'Code/AutoRecovered'
            sources.mkdir(parents=True)
            original = 'Sections:\n    .text type:code align:4\n\nExisting.cpp:\n    .text start:0x8 end:0xC\n'
            splits = root / 'config/splits.txt'
            splits.write_text(original)
            (root / 'config/all_trivial_dol.json').write_text(json.dumps([entry(4), entry(8), entry(12)]))
            (root / 'config/symbols.txt').write_text('fn_C = .text:0xC; // type:function size:0x4 scope:local\n')
            (sources / 'AllTrivial_DOL_00.cpp').write_text(''.join(
                f'extern "C" void fn_{address:X}(void) {{}}\n' for address in (4, 8, 12)))
            generated = sources / 'LinkedTrivial_DOL.cpp'
            with patch.object(integrate_trivial, 'ROOT', root), contextlib.redirect_stdout(io.StringIO()):
                integrate_trivial.integrate('DOL', 'splits.txt')
                first = (splits.read_bytes(), generated.read_bytes())
                integrate_trivial.integrate('DOL', 'splits.txt')
                self.assertEqual(first, (splits.read_bytes(), generated.read_bytes()))
            self.assertTrue(splits.read_text().startswith(original))
            self.assertNotIn('void fn_8(', generated.read_text())
            self.assertIn('void fn_4(', generated.read_text())
            self.assertIn('void fn_C_0000000C(', generated.read_text())


if __name__ == '__main__':
    unittest.main()
