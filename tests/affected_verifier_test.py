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


if __name__ == '__main__':
    unittest.main()
