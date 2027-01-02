#!/usr/bin/env python3
'''Regression tests for runtime acceptance evidence identity grouping.'''

import sys
import json
import tempfile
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

    def test_checkpoint_slots_are_grouped_by_sequence_scenario(self):
        slots = acceptance.checkpoint_slots_by_scenario({
            'slots': [
                {'uiSlot': 9, 'sequenceIndex': 31},
                {'uiSlot': 2, 'sequenceIndex': 31},
                {'uiSlot': 10, 'sequenceIndex': 2},
            ]
        })

        self.assertEqual(slots, {31: [2, 9], 2: [10]})

    def test_checkpoint_slot_requires_valid_scenario(self):
        with self.assertRaisesRegex(ValueError, 'sequence index is invalid'):
            acceptance.checkpoint_slots_by_scenario({
                'slots': [{'uiSlot': 1, 'sequenceIndex': 58}]
            })

    def test_full_loaded_battle_counts_as_scenario_playthrough(self):
        evidence = {
            'result': 'pass',
            'exercise': {'loadedBattle': True, 'playthrough': False},
            'playthrough': {
                'scenario': 31,
                'terminalState': 2,
                'terminalEvent': 'return',
                'postEncounterCompleted': True,
                'attackCount': 1,
                'playerActions': 1,
                'objectiveUnits': [35],
                'defeatedObjectiveUnits': [35],
                'objectivesSatisfied': True,
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'scenario31-playthrough-runtime.json'
            path.write_text(json.dumps(evidence), encoding='utf-8')
            specifications, failures, scenarios = (
                acceptance.playthrough_specifications(Path(directory))
            )
        self.assertEqual(failures, {})
        self.assertEqual(scenarios, {31: path.name})
        _, predicates = specifications['playthrough-scenario-31']
        self.assertTrue(all(passed for passed, _ in predicates))


if __name__ == '__main__':
    unittest.main()
