#!/usr/bin/env python3
'''Reusable storage for immutable native differential observations.'''

from __future__ import annotations

import hashlib
import json
import os
import tempfile
from pathlib import Path
from typing import Iterable


NATIVE_CACHE_SCHEMA = 1


def file_sha256(path: Path) -> str:
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for chunk in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(chunk)
  return digest.hexdigest()


def native_snapshot_key(
    *,
    executable_digest: str,
    working_directory: Path,
    vectors: object,
    input_paths: Iterable[Path],
) -> str:
  '''Fingerprint every input that can alter a native observation.'''
  inputs = sorted(
      (str(Path(path).resolve()), file_sha256(Path(path)))
      for path in input_paths
  )
  payload = {
      'schema': NATIVE_CACHE_SCHEMA,
      'nativeImageSha256': executable_digest,
      'workingDirectory': str(Path(working_directory).resolve()).lower(),
      'vectors': vectors,
      'inputs': inputs,
  }
  return hashlib.sha256(json.dumps(
      payload, sort_keys=True, separators=(',', ':')).encode('utf-8')
  ).hexdigest()


def load_native_snapshot(path: Path, key: str) -> list[str] | None:
  try:
    document = json.loads(Path(path).read_text(encoding='utf-8'))
  except (OSError, json.JSONDecodeError):
    return None
  if (document.get('schemaVersion') != NATIVE_CACHE_SCHEMA or
      document.get('key') != key):
    return None
  rows = document.get('rows')
  if not isinstance(rows, list) or not all(
      isinstance(row, str) for row in rows):
    return None
  return rows


def store_native_snapshot(
    path: Path, key: str, executable_digest: str, rows: list[str]
) -> None:
  path = Path(path)
  path.parent.mkdir(parents=True, exist_ok=True)
  document = {
      'schemaVersion': NATIVE_CACHE_SCHEMA,
      'key': key,
      'nativeImageSha256': executable_digest,
      'rowCount': len(rows),
      'rows': rows,
  }
  temporary = None
  try:
    with tempfile.NamedTemporaryFile(
        mode='w', encoding='utf-8', newline='\n',
        prefix=path.stem + '-', suffix='.tmp', dir=path.parent,
        delete=False) as stream:
      temporary = Path(stream.name)
      json.dump(document, stream, indent=2)
      stream.write('\n')
    os.replace(temporary, path)
  finally:
    if temporary is not None and temporary.exists():
      temporary.unlink()


def snapshot_path(cache_directory: Path, suite: str, key: str) -> Path:
  return Path(cache_directory) / suite / f'{key}.json'
