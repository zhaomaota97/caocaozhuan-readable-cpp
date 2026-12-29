#!/usr/bin/env python3
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

import native_snapshot_cache as cache


class NativeSnapshotCacheTest(unittest.TestCase):
  def test_key_is_bound_to_native_payload_and_trace_inputs(self):
    with tempfile.TemporaryDirectory() as temporary:
      root = Path(temporary)
      trace = root / 'trace.js'
      trace.write_text('first', encoding='utf-8')
      working = root / 'game'
      working.mkdir()
      vectors = [{'case': 'one', 'argument': 1}]
      key = cache.native_snapshot_key(
          executable_digest='image-a', working_directory=working,
          vectors=vectors, input_paths=[trace])
      self.assertEqual(key, cache.native_snapshot_key(
          executable_digest='image-a', working_directory=working,
          vectors=vectors, input_paths=[trace]))
      self.assertNotEqual(key, cache.native_snapshot_key(
          executable_digest='image-b', working_directory=working,
          vectors=vectors, input_paths=[trace]))
      self.assertNotEqual(key, cache.native_snapshot_key(
          executable_digest='image-a', working_directory=working,
          vectors=[{'case': 'one', 'argument': 2}],
          input_paths=[trace]))
      trace.write_text('second', encoding='utf-8')
      self.assertNotEqual(key, cache.native_snapshot_key(
          executable_digest='image-a', working_directory=working,
          vectors=vectors, input_paths=[trace]))

  def test_round_trip_requires_exact_key_and_schema(self):
    with tempfile.TemporaryDirectory() as temporary:
      path = Path(temporary) / 'snapshot.json'
      rows = ['one', 'two']
      cache.store_native_snapshot(path, 'key', 'image', rows)
      self.assertEqual(rows, cache.load_native_snapshot(path, 'key'))
      self.assertIsNone(cache.load_native_snapshot(path, 'other'))
      quote = chr(34)
      document = path.read_text(encoding='utf-8')
      path.write_text(document.replace(
          quote + 'schemaVersion' + quote + ': 1',
          quote + 'schemaVersion' + quote + ': 2'), encoding='utf-8')
      self.assertIsNone(cache.load_native_snapshot(path, 'key'))


if __name__ == '__main__':
  unittest.main()
