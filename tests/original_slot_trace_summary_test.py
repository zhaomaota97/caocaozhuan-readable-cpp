#!/usr/bin/env python3
"""Regression tests for original save-slot trace summarization."""

import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import summarize_original_slot_traces as summary


class OriginalSlotTraceSummaryTest(unittest.TestCase):
    def test_summary_uses_confirmation_and_final_engine_byte(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            events = [
                {
                    "message": {
                        "type": "automation",
                        "action": "confirmation",
                        "result": {
                            "children": [
                                {"id": 1332, "text": "进度No. 9: 马超迎击战"},
                            ]
                        },
                    }
                },
                {
                    "message": {
                        "type": "send",
                        "payload": {
                            "type": "sequence-load-leave",
                            "result": 1,
                            "state": {"engineBytes": [0] * 7 + [63], "pending": 9},
                        },
                    }
                },
                {
                    "message": {
                        "type": "send",
                        "payload": {
                            "type": "sequence-refresh-leave",
                            "result": 1,
                            "state": {"engineBytes": [0] * 7 + [63], "pending": 7},
                        },
                    }
                },
            ]
            path = directory / "slot-map-9.jsonl"
            path.write_text(
                "".join(json.dumps(event) + "\n" for event in events),
                encoding="utf-8",
            )

            result = summary.summarize(path, 9)

            self.assertEqual(result["confirmationText"], "进度No. 9: 马超迎击战")
            self.assertEqual(result["engineByte7"], 63)
            self.assertEqual(result["sequenceIndex"], 31)
            self.assertEqual(result["sequenceName"], "S_31.EEX")
            self.assertEqual(result["pending"], 7)

    def test_summary_requires_sequence_evidence(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "slot-map-1.jsonl"
            path.write_text('{"message": {"type": "send"}}\n', encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "no sequence load/refresh"):
                summary.summarize(path, 1)


if __name__ == "__main__":
    unittest.main()
