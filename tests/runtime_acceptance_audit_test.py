#!/usr/bin/env python3
'''Regression tests for runtime acceptance evidence identity grouping.'''

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

import audit_runtime_acceptance as acceptance


def gate(revision, executable='exe-a', host='host-a', image='image-a', native='native-a'):
    return {
        'sourceRevision': revision,
        'executableSha256': executable,
        'hostLibrarySha256': host,
        'imageSha256': image,
        'nativeExecutableSha256': native,
    }


class RuntimeAcceptanceAuditTest(unittest.TestCase):
    def test_identity_is_grouped_by_source_revision(self):
        groups, failures = acceptance.identity_groups({
            'old-gate': gate('revision-a'),
            'new-gate': gate('revision-b', executable='exe-b', host='host-b'),
        })

        self.assertEqual(failures, [])
        self.assertEqual(groups['revision-a']['executableSha256'], 'exe-a')
        self.assertEqual(groups['revision-b']['executableSha256'], 'exe-b')
        self.assertEqual(groups['revision-b']['gates'], ['new-gate'])

    def test_identity_mismatch_within_revision_fails(self):
        groups, failures = acceptance.identity_groups({
            'gate-a': gate('revision-a'),
            'gate-b': gate('revision-a', executable='exe-b'),
        })

        self.assertIn('revision-a: readable executable hashes differ', failures)
        self.assertIsNone(groups['revision-a']['executableSha256'])

    def test_missing_identity_field_names_the_gate(self):
        evidence = gate('revision-a')
        evidence['hostLibrarySha256'] = None
        _, failures = acceptance.identity_groups({'broken-gate': evidence})

        self.assertEqual(
            failures,
            ['revision-a: readable host library hash is missing from broken-gate'],
        )


if __name__ == '__main__':
    unittest.main()
