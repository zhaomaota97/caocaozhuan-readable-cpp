#!/usr/bin/env python3
'''Tests the dependency-free PE32 extractor on a controlled image.'''
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

from native_pe import PEImage, PEError


def synthetic_pe():
    data = bytearray(0x400)
    data[:2] = b'MZ'
    struct.pack_into('<I', data, 0x3c, 0x80)
    data[0x80:0x84] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', data, 0x84,
                     0x14c, 1, 0, 0, 0, 224, 0x102)
    optional = 0x98
    struct.pack_into('<H', data, optional, 0x10b)
    struct.pack_into('<I', data, optional + 16, 0x1000)
    struct.pack_into('<I', data, optional + 28, 0x400000)
    struct.pack_into('<II', data, optional + 32, 0x1000, 0x200)
    struct.pack_into('<II', data, optional + 56, 0x2000, 0x200)
    struct.pack_into('<I', data, optional + 92, 16)
    struct.pack_into('<II', data, optional + 96 + 8, 0x1100, 40)
    section = optional + 224
    data[section:section + 8] = b'.data\0\0\0'
    struct.pack_into('<IIII', data, section + 8, 0x1000, 0x1000, 0x200, 0x200)
    struct.pack_into('<I', data, section + 36, 0xc0000040)

    raw = 0x200
    struct.pack_into('<IIIII', data, raw + 0x100,
                     0x1140, 0, 0, 0x1130, 0x1150)
    data[raw + 0x130:raw + 0x139] = b'TEST.dll\0'
    struct.pack_into('<II', data, raw + 0x140, 0x1160, 0)
    struct.pack_into('<II', data, raw + 0x150, 0x1160, 0)
    struct.pack_into('<H', data, raw + 0x160, 7)
    data[raw + 0x162:raw + 0x167] = b'Test\0'
    return bytes(data)


class PEImageTest(unittest.TestCase):
    def test_layout_mapping_and_imports(self):
        pe = PEImage(synthetic_pe())
        self.assertEqual(pe.image_base, 0x400000)
        self.assertEqual(pe.entry_point, 0x1000)
        self.assertEqual(pe.sections[0].name, '.data')
        image = pe.mapped_image()
        self.assertEqual(len(image), 0x2000)
        self.assertEqual(image[0x1130:0x1139], b'TEST.dll\0')
        imports = pe.imports()
        self.assertEqual(imports[0]['dll'], 'TEST.dll')
        self.assertEqual(imports[0]['symbols'], [{'name': 'Test'}])

    def test_rejects_non_i386_image(self):
        data = bytearray(synthetic_pe())
        struct.pack_into('<H', data, 0x84, 0x8664)
        with self.assertRaises(PEError):
            PEImage(data)


if __name__ == '__main__':
    unittest.main()
