"""Exercise the layout checks on private copies of the current build."""
from pathlib import Path
from struct import pack_into, unpack_from
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from retail import manifest
from tools.linked_layout import check_dol, check_rel, elf_sections, source_storage, verify_layout


def changed_section(image, file_type, name, field, value):
    output = bytearray(image)
    index = elf_sections(image, file_type)[name][2]
    table, = unpack_from('>I', image, 32)
    pack_into('>I', output, table + index * 40 + field, value)
    return output


class LinkedLayout(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dol_regions, cls.rel_region = verify_layout()
        build = Path('build')
        rel, = [Path(n) for n in manifest if n.endswith('.rel')]
        cls.dol = (build / 'SEME4Q/sys/main.dol').read_bytes()
        cls.elf = (build / 'main.elf').read_bytes()
        cls.rel = (build / 'SEME4Q' / rel).read_bytes()
        cls.plf = (build / rel.with_suffix('.plf').name).read_bytes()

    def test_interior_bss_moved_inside_same_envelope(self):
        middle = self.dol_regions[1]
        image = changed_section(self.elf, 2, middle.name, 12, middle.address + 32)
        with self.assertRaisesRegex(ValueError, '_bss_init_info'):
            check_dol(image, self.dol)

    def test_shorter_bss_with_same_start(self):
        last = self.dol_regions[-1]
        image = changed_section(self.elf, 2, last.name, 20, last.size - 4)
        with self.assertRaisesRegex(ValueError, 'envelope'):
            check_dol(image, self.dol)

    def test_initialized_section_cut_inside_padding(self):
        # A one-byte length change can leave a padded DOL slot unchanged.
        text = elf_sections(self.elf, 2)['.text'][0]
        image = changed_section(self.elf, 2, '.text', 20, text.size - 1)
        with self.assertRaisesRegex(ValueError, '_rom_copy_info'):
            check_dol(image, self.dol)

    def test_wrong_elf_payload(self):
        image = bytearray(self.elf)
        image[elf_sections(image, 2)['.text'][3]] ^= 1
        with self.assertRaisesRegex(ValueError, 'contents'):
            check_dol(image, self.dol)

    def test_rel_offset_size_alignment_and_kind(self):
        for field, value in [(12, 32), (20, self.rel_region.size - 4), (32, 16), (4, 1)]:
            with self.subTest(field=field):
                image = changed_section(self.plf, 1, '.bss', field, value)
                with self.assertRaises(ValueError):
                    check_rel(image, self.rel)

    def test_rel_header_and_section_must_agree(self):
        image = bytearray(self.rel)
        pack_into('>I', image, 32, self.rel_region.size + 4)
        with self.assertRaisesRegex(ValueError, 'REL BSS'):
            check_rel(self.plf, image)

    def test_object_must_fit_its_assignment(self):
        sources = {'OSArena.c': Path('build/OSArena.o')}
        split = 'OSArena.c:\n    .sbss start:0x806FD418 end:0x806FD420\n'
        self.assertEqual(source_storage(split, sources, self.dol_regions)['.sbss'], 8)
        with self.assertRaisesRegex(ValueError, 'reservation'):
            source_storage(split.replace('D420', 'D41C'), sources, self.dol_regions)
        with self.assertRaisesRegex(ValueError, 'assignment'):
            source_storage(split * 2, sources, self.dol_regions)


if __name__ == '__main__':
    unittest.main()
