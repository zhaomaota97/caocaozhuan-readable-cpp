#!/usr/bin/env python3
"""Regression tests for precise affected-change planning and fallbacks."""

import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

import verify_affected as verifier


class VerifyAffectedTest(unittest.TestCase):
    def test_generic_support_fixture_does_not_map_every_suite(self):
        support = verifier.ROOT / 'tests' / 'support'
        self.assertFalse(verifier.support_file_belongs_to_suite(
            support / 'small_forwarder_variants_fixture.hpp',
            'file_io_helpers'))
        self.assertTrue(verifier.support_file_belongs_to_suite(
            support / 'small_forwarder_variants_fixture.hpp',
            'small_forwarder_variants'))
        self.assertTrue(verifier.support_file_belongs_to_suite(
            verifier.ROOT / 'tests' / 'file_io_helpers_test.cpp',
            'file_io_helpers'))

    def test_release_directory_supports_single_config_generators(self):
        with tempfile.TemporaryDirectory() as temporary:
            build = Path(temporary)
            (build / 'CMakeCache.txt').write_text(
                'CMAKE_GENERATOR:INTERNAL=Ninja\n', encoding='utf-8')
            self.assertEqual(verifier.release_directory(build), build)
            (build / 'CMakeCache.txt').write_text(
                'CMAKE_GENERATOR:INTERNAL=Visual Studio 17 2022\n',
                encoding='utf-8')
            self.assertEqual(
                verifier.release_directory(build), build / 'Release')

    def test_file_receipts_are_content_addressed_across_commits(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            relative = 'src/native/sample.cpp'
            source = root / relative
            source.parent.mkdir(parents=True)
            source.write_text(
                'int sample() { return 1; }\n', encoding='utf-8')
            build = root / 'build'
            build.mkdir()
            (build / 'CMakeCache.txt').write_text('cache\n', encoding='utf-8')
            (build / 'sample_test.exe').write_bytes(b'binary')
            native = root / 'Ekd5.exe'
            native.write_bytes(b'native')
            plan = verifier.Plan(
                changed=[relative],
                tests=['sample'],
                probes=['sample_probe'],
                build_targets=['sample_test'],
            )
            summary = {'pass': True}
            with mock.patch.object(verifier, 'ROOT', root):
                verifier.write_file_receipts(
                    [relative], build, native, 'head-a', plan, summary, [])
                receipt = verifier.file_receipt_hit(
                    relative, build, native)
                self.assertIsNotNone(receipt)
                self.assertIsNotNone(verifier.file_receipt_hit(
                    relative, build, native))
                (build / 'sample_test.exe').write_bytes(b'changed-binary')
                self.assertIsNone(verifier.file_receipt_hit(
                    relative, build, native))
                (build / 'sample_test.exe').write_bytes(b'binary')
                source.write_text(
                    'int sample() { return 2; }\n', encoding='utf-8')
                self.assertIsNone(verifier.file_receipt_hit(
                    relative, build, native))

    def test_file_receipts_require_their_test_artifact(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            relative = 'src/native/sample.cpp'
            source = root / relative
            source.parent.mkdir(parents=True)
            source.write_text(
                'int sample() { return 1; }\n', encoding='utf-8')
            build = root / 'build'
            build.mkdir()
            (build / 'CMakeCache.txt').write_text('cache\n', encoding='utf-8')
            native = root / 'Ekd5.exe'
            native.write_bytes(b'native')
            plan = verifier.Plan(
                changed=[relative], build_targets=['sample_test'])
            with mock.patch.object(verifier, 'ROOT', root):
                verifier.write_file_receipts(
                    [relative], build, native, 'head-a', plan,
                    {'pass': True}, [])
                self.assertIsNone(verifier.file_receipt_hit(
                    relative, build, native))
                (build / 'sample_test.exe').write_bytes(b'binary')
                verifier.write_file_receipts(
                    [relative], build, native, 'head-a', plan,
                    {'pass': True}, [])
                self.assertIsNotNone(verifier.file_receipt_hit(
                    relative, build, native))
                (build / 'sample_test.exe').write_bytes(b'changed-binary')
                self.assertIsNone(verifier.file_receipt_hit(
                    relative, build, native))

    def test_file_receipt_scope_is_auto_source_only(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            for relative in ('src/native/a.cpp', 'src/native/b.cpp'):
                path = root / relative
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text('\n', encoding='utf-8')
            header = root / 'src/native/a.hpp'
            header.write_text('\n', encoding='utf-8')
            diagnostic = root / 'tools/inspect_original_ui.py'
            diagnostic.parent.mkdir(parents=True)
            diagnostic.write_text('\n', encoding='utf-8')
            runner = root / 'tools/run_sample_differential.py'
            runner.write_text('\n', encoding='utf-8')
            with mock.patch.object(verifier, 'ROOT', root):
                self.assertTrue(verifier.file_receipt_eligible(
                    ['src/native/a.cpp', 'src/native/b.cpp'], 'auto', False))
                self.assertTrue(verifier.file_receipt_eligible(
                    ['src/native/a.cpp', 'src/native/b.cpp',
                     'tools/inspect_original_ui.py'], 'auto', False))
                self.assertEqual(
                    verifier.file_receipt_sources(
                        ['src/native/a.cpp', 'src/native/b.cpp',
                         'tools/inspect_original_ui.py']),
                    ['src/native/a.cpp', 'src/native/b.cpp'])
                self.assertFalse(verifier.file_receipt_eligible(
                    ['src/native/a.cpp', 'src/native/a.hpp'], 'auto', False))
                self.assertFalse(verifier.file_receipt_eligible(
                    ['src/native/a.cpp', 'src/native/b.cpp',
                     'tools/run_sample_differential.py'], 'auto', False))
                self.assertFalse(verifier.file_receipt_eligible(
                    ['src/native/a.cpp', 'src/native/b.cpp'], 'release', False))
                self.assertFalse(verifier.file_receipt_eligible(
                    ['src/native/a.cpp', 'src/native/b.cpp'], 'auto', True))

    def test_function_ranges_ignore_calls_comments_and_strings(self):
        source = '''// target_name( should not count
static int call_target() {
  const char* text = "target_name(";
  const char* raw = R"tag(target_name() { })tag";
  return target_name(1);
}

int target_name(int value) noexcept {
  if (value) {
    return value + 1;
  }
  return 0;
}

int other_name() { return 0; }
'''
        ranges = verifier.implementation_line_ranges(
            source, {'target_name', 'other_name'})
        self.assertEqual(ranges['target_name'], [(8, 13)])
        self.assertEqual(ranges['other_name'], [(15, 15)])
        self.assertEqual(
            verifier.symbols_for_lines(ranges, 10, 1), {'target_name'})
        self.assertEqual(verifier.symbols_for_lines(ranges, 2, 2), set())

    def test_function_ranges_do_not_treat_condition_calls_as_definitions(self):
        source = '''bool predicate();
int target_name() {
  if (predicate()) { return 1; }
  return 0;
}
'''
        ranges = verifier.implementation_line_ranges(
            source, {'predicate', 'target_name'})
        self.assertNotIn('predicate', ranges)
        self.assertEqual(ranges['target_name'], [(2, 5)])

    def test_exact_git_hunk_maps_only_the_changed_function(self):
        previous = '''int first_name(int value) {
  return value + 1;
}

int second_name(int value) {
  return value + 2;
}
'''
        current = previous.replace('value + 2', 'value + 3')
        changed_line = current[:current.index('value + 3')].count('\n') + 1
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'sample.cpp').write_text(current, encoding='utf-8')
            symbols = {'sample.cpp': {'first_name', 'second_name'}}
            hunk = verifier.DiffHunk(
                changed_line, 1, changed_line, 1)
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value=symbols), \
                    mock.patch.object(
                        verifier, 'git_diff_hunks', return_value=[hunk]), \
                    mock.patch.object(
                        verifier, 'git_text', return_value=previous):
                exact, structural = verifier.exact_changed_symbols(
                    ['sample.cpp'])
        self.assertEqual(exact, {'sample.cpp': {'second_name'}})
        self.assertEqual(structural, set())

    def test_change_outside_a_known_body_uses_structural_fallback(self):
        previous = '#define VALUE 1\nint first_name() { return VALUE; }\n'
        current = previous.replace('VALUE 1', 'VALUE 2')
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'sample.cpp').write_text(current, encoding='utf-8')
            hunk = verifier.DiffHunk(1, 1, 1, 1)
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value={'sample.cpp': {'first_name'}}), \
                    mock.patch.object(
                        verifier, 'git_diff_hunks', return_value=[hunk]), \
                    mock.patch.object(
                        verifier, 'git_text', return_value=previous):
                exact, structural = verifier.exact_changed_symbols(
                    ['sample.cpp'])
        self.assertEqual(exact, {})
        self.assertEqual(structural, {'sample.cpp'})

    def test_changed_body_is_owned_even_without_a_ledger_symbol(self):
        previous = '''int first_name(int value) {
  return value + 1;
}

int other_name() { return 3; }
'''
        current = previous.replace('value + 1', 'value + 2')
        changed_line = current[:current.index('value + 2')].count('\n') + 1
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'sample.cpp').write_text(current, encoding='utf-8')
            hunk = verifier.DiffHunk(
                changed_line, 1, changed_line, 1)
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value={'sample.cpp': {'other_name'}}), \
                    mock.patch.object(
                        verifier, 'git_diff_hunks', return_value=[hunk]), \
                    mock.patch.object(
                        verifier, 'git_text', return_value=previous):
                exact, structural = verifier.exact_changed_symbols(
                    ['sample.cpp'])
        self.assertEqual(exact, {'sample.cpp': {'first_name'}})
        self.assertEqual(structural, set())

    def test_include_hunk_uses_companion_body_owner(self):
        previous = '''#include <cstdint>
int first_name() { return 1; }
int other_name() { return 3; }
'''
        current = previous.replace(
            '#include <cstdint>\n',
            '#include <cstdint>\n#include <cstring>\n').replace(
                'return 1', 'return 2')
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'sample.cpp').write_text(current, encoding='utf-8')
            hunks = [
                verifier.DiffHunk(1, 0, 2, 1, ('#include <cstring>',)),
                verifier.DiffHunk(2, 1, 3, 1, ('int first_name() { return 2; }',)),
            ]
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value={
                            'sample.cpp': {'first_name', 'other_name'}
                        }), \
                    mock.patch.object(
                        verifier, 'git_diff_hunks', return_value=hunks), \
                    mock.patch.object(
                        verifier, 'git_text', return_value=previous):
                exact, structural = verifier.exact_changed_symbols(
                    ['sample.cpp'])
        self.assertEqual(exact, {'sample.cpp': {'first_name'}})
        self.assertEqual(structural, set())

    def test_standalone_include_change_uses_structural_fallback(self):
        previous = '''#include <cstdint>
int first_name() { return 1; }
'''
        current = previous.replace(
            '#include <cstdint>\n',
            '#include <cstdint>\n#include <cstring>\n')
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'sample.cpp').write_text(current, encoding='utf-8')
            hunk = verifier.DiffHunk(
                1, 0, 2, 1, ('#include <cstring>',))
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value={'sample.cpp': {'first_name'}}), \
                    mock.patch.object(
                        verifier, 'git_diff_hunks', return_value=[hunk]), \
                    mock.patch.object(
                        verifier, 'git_text', return_value=previous):
                exact, structural = verifier.exact_changed_symbols(
                    ['sample.cpp'])
        self.assertEqual(exact, {})
        self.assertEqual(structural, {'sample.cpp'})

    def test_selected_same_name_suite_covers_structural_fallback(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            source = root / 'sample.cpp'
            source.write_text('int sample() { return 1; }\n', encoding='utf-8')
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'cmake_targets',
                        return_value=({'sample'}, {'sample_test'})), \
                    mock.patch.object(
                        verifier, 'affected_code_files',
                        return_value={source}), \
                    mock.patch.object(
                        verifier, 'exact_changed_symbols',
                        return_value=({}, {'sample.cpp'})), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value={'sample.cpp': {'sample'}}), \
                    mock.patch.object(
                        verifier, 'suites_referencing_symbols',
                        return_value=[]), \
                    mock.patch.object(
                        verifier, 'translated_addresses_by_source',
                        return_value={}):
                plan = verifier.make_plan(['sample.cpp'])
        self.assertEqual(plan.tests, ['sample'])
        self.assertEqual(plan.uncovered, [])

    def test_structural_change_uses_same_suite_runner_address_filter(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            relative = 'src/native/sequence_command_dispatch.cpp'
            source = root / relative
            source.parent.mkdir(parents=True)
            source.write_text('int sample() { return 1; }\n', encoding='utf-8')
            runner = (
                root / 'tools' / 'run_sequence_runtime_differential.py')
            runner.parent.mkdir(parents=True)
            runner.write_text('# supports --address\n', encoding='utf-8')
            with mock.patch.object(verifier, 'ROOT', root), \
                    mock.patch.object(
                        verifier, 'cmake_targets',
                        return_value=(
                            {'sequence_runtime'},
                            {'sequence_runtime_test',
                             'sequence_runtime_probe'})), \
                    mock.patch.object(
                        verifier, 'affected_code_files',
                        return_value={source}), \
                    mock.patch.object(
                        verifier, 'exact_changed_symbols',
                        return_value=({}, {relative})), \
                    mock.patch.object(
                        verifier, 'behavior_symbols_by_source',
                        return_value={}), \
                    mock.patch.object(
                        verifier, 'suites_referencing_symbols',
                        return_value=[]), \
                    mock.patch.object(
                        verifier, 'translated_addresses_by_source',
                        return_value={
                            relative: {'0x004109ef'}}), \
                    mock.patch.object(
                        verifier, 'translated_addresses_by_behaviour',
                        return_value={}), \
                    mock.patch.object(
                        verifier, 'runner_supported_addresses',
                        return_value={'0x004109ef'}):
                plan = verifier.make_plan([relative])
        self.assertEqual(
            plan.differential_addresses,
            {'sequence_runtime': ['0x004109ef']})
        self.assertNotIn('sequence_runtime', plan.full_differentials)

    def test_runner_address_selector_accepts_operation_vectors(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            runner = root / 'tools' / 'run_sample_differential.py'
            runner.parent.mkdir(parents=True)
            runner.write_text(
                'DEFAULT_VECTORS = ROOT / "tests" / "vectors" / '
                '"sample.tsv"' + chr(10) + '# supports --address' + chr(10),
                encoding='utf-8')
            vectors = root / 'tests' / 'vectors' / 'sample.tsv'
            vectors.parent.mkdir(parents=True)
            vectors.write_text(
                'case' + chr(9) + 'operation' + chr(10) +
                'first' + chr(9) + '0x004109EF' + chr(10) +
                'short' + chr(9) + '0x418D60' + chr(10),
                encoding='utf-8')
            verifier._RUNNER_ADDRESSES.clear()
            with mock.patch.object(verifier, 'ROOT', root):
                addresses = verifier.runner_supported_addresses(runner)
            verifier._RUNNER_ADDRESSES.clear()
        self.assertEqual(addresses, {'0x004109ef', '0x00418d60'})

    def test_behaviour_join_maps_implementation_to_native_address(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'translations').mkdir()
            (root / 'reference' / 'manifests').mkdir(parents=True)
            behaviour = 'Dispatch the exact rebuilt function'
            (root / 'translations' / 'implementations.tsv').write_text(
                'implementation\tstate\tsource\tbehaviour\n'
                f'dispatch_exact\tdifferential-verified\tsrc/sample.cpp\t'
                f'{behaviour}\n',
                encoding='utf-8')
            (root / 'reference' / 'manifests' /
             'translation-ledger.tsv').write_text(
                'address\tstate\tsource\tbehaviour\n'
                f'0x004109EF\tdifferential-verified\tsrc/sample.cpp\t'
                f'{behaviour}\n',
                encoding='utf-8')
            with mock.patch.object(verifier, 'ROOT', root):
                addresses = verifier.translated_addresses_by_behaviour()
        self.assertEqual(addresses, {'dispatch_exact': {'0x004109ef'}})

    def test_prose_name_maps_to_unique_source_and_address(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'translations').mkdir()
            (root / 'reference' / 'manifests').mkdir(parents=True)
            (root / 'src' / 'native').mkdir(parents=True)
            (root / 'translations' / 'implementations.tsv').write_text(
                'implementation\tstate\tsource\tbehaviour\n',
                encoding='utf-8')
            (root / 'reference' / 'manifests' /
             'translation-ledger.tsv').write_text(
                'address\tstate\tsource\tbehaviour\n'
                '0x004109EF\tdifferential-verified\tsrc/native/sample.cpp\t'
                'Dispatch exactly\n',
                encoding='utf-8')
            (root / 'reference' / 'manifests' /
             'function-prose-names.tsv').write_text(
                'address\tname\tprovenance\n'
                '0X004109EF\tdispatch_exact\tnative-comment\n',
                encoding='utf-8')
            (root / 'src' / 'native' / 'sample.cpp').write_text(
                'int dispatch_exact() { return 1; }\n',
                encoding='utf-8')
            with mock.patch.object(verifier, 'ROOT', root):
                symbols = verifier.behavior_symbols_by_source()
                addresses = verifier.translated_addresses_by_behaviour()
        self.assertEqual(
            symbols, {'src/native/sample.cpp': {'dispatch_exact'}})
        self.assertEqual(addresses, {'dispatch_exact': {'0x004109ef'}})


if __name__ == '__main__':
    unittest.main()
