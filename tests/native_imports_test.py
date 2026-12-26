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
    def test_background_launcher_sets_mute_environment_before_start(self):
        launcher = (ROOT / 'tools/run-desktop-background.ps1').read_text(
            encoding='utf-8')
        mute_assignment = "$env:CAOCAO_MUTE_AUDIO = '1'"
        watcher_start = '$audioWatcher = Start-Process'
        self.assertIn("$GameArguments += '--mute'", launcher)
        self.assertLess(launcher.index(mute_assignment),
                        launcher.index(watcher_start))
        self.assertIn('Remove-Item Env:CAOCAO_MUTE_AUDIO', launcher)
        self.assertIn(
            '$env:CAOCAO_MUTE_AUDIO = $previousMuteEnvironment', launcher)

    def test_muted_host_intercepts_every_native_audio_import(self):
        manifest = json.loads(
            (ROOT / 'reference/manifests/reference-modules.json').read_text(
                encoding='utf-8'))
        game = next(module for module in manifest['modules']
                    if module['file'] == 'Ekd5.exe')
        imports = {entry['dll'].lower(): set(entry['symbols'])
                   for entry in game['imports']}
        audio_symbols = {'koeicda.dll': imports['koeicda.dll'],
                         'winmm.dll': imports['winmm.dll']}
        self.assertEqual(audio_symbols['winmm.dll'],
                         {'sndPlaySoundA', 'mciSendCommandA'})

        host = (ROOT / 'src/native/desktop_host.c').read_text(
            encoding='utf-8')
        resolver_start = host.index(
            'static FARPROC resolve_muted_audio_import(')
        resolver_end = host.index('\nenum {', resolver_start)
        resolver = host[resolver_start:resolver_end]
        for dll, symbols in audio_symbols.items():
            self.assertIn(f'_stricmp(dll_name, "{dll}")', resolver)
            for symbol in symbols:
                self.assertIn(
                    f'strcmp(import_name, "{symbol}")', resolver)
        self.assertIn(
            'address = host_audio_muted\n'
            '                          ? resolve_muted_audio_import(',
            host)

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
