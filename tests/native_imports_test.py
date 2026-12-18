#!/usr/bin/env python3
'''Validate checked-in import definitions against the canonical PE imports.'''
import json
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def def_exports(path):
    exports = set()
    in_exports = False
    for raw_line in path.read_text(encoding='ascii').splitlines():
        line = raw_line.strip()
        if line == 'EXPORTS':
            in_exports = True
            continue
        if in_exports and line and not line.startswith(';'):
            exports.add(line.split()[0])
    return exports


class NativeImportsTest(unittest.TestCase):
    def test_private_dll_import_definitions_cover_native_imports(self):
        manifest = json.loads(
            (ROOT / 'reference/manifests/reference-modules.json').read_text(
                encoding='utf-8'))
        game = next(module for module in manifest['modules']
                    if module['file'] == 'Ekd5.exe')
        imports = {entry['dll'].lower(): set(entry['symbols'])
                   for entry in game['imports']}
        koeicda = def_exports(ROOT / 'reference/imports/koeicda.def')
        autodll = def_exports(ROOT / 'reference/imports/autodll.def')
        self.assertLessEqual(imports['koeicda.dll'], koeicda)
        self.assertLessEqual(imports['autodll.dll'], autodll)


if __name__ == '__main__':
    unittest.main()
