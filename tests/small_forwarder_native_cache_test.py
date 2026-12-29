#!/usr/bin/env python3
import importlib.util
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / 'tools' / 'run_small_forwarder_variants_differential.py'
SPEC = importlib.util.spec_from_file_location('small_forwarder_runner', RUNNER)
assert SPEC is not None and SPEC.loader is not None
runner = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(runner)


class SmallForwarderNativeCacheTest(unittest.TestCase):
  def test_vector_selection_uses_exact_operation_addresses(self):
    vectors = [
        {'operation': 0x41856A, 'case': 'first'},
        {'operation': 0x41885A, 'case': 'second'},
    ]
    self.assertEqual(
        [vectors[1]], runner.select_vectors(vectors, ['0x0041885A']))
    self.assertEqual(vectors, runner.select_vectors(vectors, []))

  def test_key_is_bound_to_vectors_image_and_working_directory(self):
    vectors = [{'operation': 0x41856A, 'argument0': 1}]
    working = Path(tempfile.gettempdir())
    key = runner.native_snapshot_key(vectors, 'image-a', working)
    self.assertEqual(
        key, runner.native_snapshot_key(vectors, 'image-a', working))
    self.assertNotEqual(
        key, runner.native_snapshot_key(
            [{'operation': 0x41856A, 'argument0': 2}],
            'image-a', working))
    self.assertNotEqual(
        key, runner.native_snapshot_key(vectors, 'image-b', working))
    self.assertNotEqual(
        key, runner.native_snapshot_key(vectors, 'image-a', ROOT))

  def test_snapshot_round_trips_only_for_the_exact_schema_and_key(self):
    rows = ['one', 'two']
    with tempfile.TemporaryDirectory() as temporary:
      path = Path(temporary) / 'snapshot.json'
      runner.store_native_snapshot(path, 'key', 'image', rows)
      self.assertEqual(rows, runner.load_native_snapshot(path, 'key'))
      self.assertIsNone(runner.load_native_snapshot(path, 'different'))
      document = path.read_text(encoding='utf-8')
      quote = chr(34)
      path.write_text(
          document.replace(
              quote + 'schemaVersion' + quote + ': 1',
              quote + 'schemaVersion' + quote + ': 2'),
          encoding='utf-8')
      self.assertIsNone(runner.load_native_snapshot(path, 'key'))


if __name__ == '__main__':
  unittest.main()
