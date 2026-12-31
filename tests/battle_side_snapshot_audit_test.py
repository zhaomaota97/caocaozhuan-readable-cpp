#!/usr/bin/env python3
"""Regression tests for native battle-side movement and collision auditing."""

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import audit_battle_side_snapshots as snapshots


def unit_row(boundary, unit, x, y, action_state=0, status=2):
    return (
        f"battle-side-unit-snapshot boundary={boundary} unit={unit} x={x} y={y} "
        f"config=2 action_state={action_state} flags=0 status={status} attack=100"
    )


def snapshot(boundary, rows):
    return "\n".join(
        [
            f"battle-side-unit-snapshot-start boundary={boundary}",
            *[unit_row(boundary, *row) for row in rows],
            f"battle-side-unit-snapshot-end boundary={boundary}",
        ]
    )


class BattleSideSnapshotAuditTest(unittest.TestCase):
    def test_inactive_duplicate_is_ignored_and_enemy_movement_passes(self):
        text = "\n".join(
            [
                snapshot(
                    "begin",
                    [
                        (0, 4, 4, 3, 2),
                        (1, 4, 4, 0, 7),
                        (40, 9, 9),
                    ],
                ),
                snapshot(
                    "begin",
                    [
                        (0, 4, 4, 3, 2),
                        (1, 4, 4, 0, 7),
                        (40, 10, 9),
                    ],
                ),
            ]
        )

        report = snapshots.audit_trace_text(text)

        self.assertEqual(report["result"], "pass")
        self.assertEqual(report["failureReasons"], [])
        self.assertGreater(report["ignoredInactiveDuplicateRowCount"], 0)
        self.assertEqual(report["movement"]["enemyMovedUnits"], [40])

    def test_status_seven_friendly_movement_is_counted(self):
        text = "\n".join(
            [
                snapshot("begin", [(1, 4, 4, 0, 7), (40, 9, 9)]),
                snapshot("begin", [(1, 5, 4, 0, 7), (40, 10, 9)]),
            ]
        )

        report = snapshots.audit_trace_text(text)

        self.assertEqual(report["result"], "pass")
        self.assertEqual(report["movement"]["friendlyMovedUnits"], [1])
        self.assertEqual(report["movement"]["enemyMovedUnits"], [40])
        self.assertEqual(report["movement"]["changedUnits"], [1, 40])
        self.assertEqual(report["movement"]["transitionCount"], 2)

    def test_boundary_streams_do_not_double_count_the_same_move(self):
        text = "\n".join(
            [
                snapshot("begin", [(1, 4, 4), (40, 9, 9)]),
                snapshot("assigned", [(1, 4, 4), (40, 9, 9)]),
                snapshot("begin", [(1, 5, 4), (40, 10, 9)]),
                snapshot("assigned", [(1, 5, 4), (40, 10, 9)]),
            ]
        )

        report = snapshots.audit_trace_text(text)

        self.assertEqual(report["movement"]["boundary"], "begin")
        self.assertEqual(report["movement"]["transitionCount"], 2)
        self.assertEqual(
            report["movement"]["byBoundary"]["assigned"]["transitionCount"],
            2,
        )

    def test_two_active_units_on_one_tile_fail(self):
        text = snapshot("begin", [(2, 5, 6), (41, 5, 6)])

        report = snapshots.audit_trace_text(text)

        self.assertEqual(report["result"], "fail")
        self.assertEqual(report["duplicateActiveTileCount"], 1)
        self.assertIn(
            "1 active tile collision(s) were found", report["failureReasons"]
        )

    def test_snapshot_without_end_marker_fails(self):
        text = "\n".join(
            [
                "battle-side-unit-snapshot-start boundary=begin",
                unit_row("begin", 40, 9, 9),
            ]
        )

        report = snapshots.audit_trace_text(text)

        self.assertEqual(report["result"], "fail")
        self.assertEqual(report["incompleteSnapshotCount"], 1)
        self.assertTrue(
            any("no matching end marker" in reason for reason in report["failureReasons"])
        )

    def test_native_occupancy_or_overlap_record_fails(self):
        text = "\n".join(
            [
                snapshot("begin", [(40, 9, 9)]),
                "battle-side-occupancy-mismatch point=begin unit=40 occupant=41 x=9 y=9",
                "battle-side-overlap point=begin first=40 second=41 x=9 y=9",
            ]
        )

        report = snapshots.audit_trace_text(text)

        self.assertEqual(report["result"], "fail")
        self.assertEqual(report["occupancyMismatchCount"], 1)
        self.assertEqual(report["explicitOverlapCount"], 1)


if __name__ == "__main__":
    unittest.main()
