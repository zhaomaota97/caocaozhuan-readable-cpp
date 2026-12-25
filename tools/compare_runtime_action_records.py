#!/usr/bin/env python3
import argparse
import json
import threading

import frida


RECORD_COUNT = 0x201
RECORD_SIZE = 0x48
TABLE_COUNT = 0x201
SENTINEL_RECORD = 0x200

SOURCE = r"""
const base = Process.mainModule.base;
const records = base.add(0x4a1b68 - 0x400000);
const indices = base.add(0x4b6cf0 - 0x400000);
const selected = base.add(0x4b7504 - 0x400000);
const recordBytes = new Uint8Array(records.readByteArray(
    __RECORD_COUNT__ * __RECORD_SIZE__));
const tableBytes = new Uint8Array(indices.readByteArray(__TABLE_COUNT__ * 4));
const data = Memory.alloc(recordBytes.length + tableBytes.length);
data.writeByteArray(recordBytes);
data.add(recordBytes.length).writeByteArray(tableBytes);
send({recordCount: __RECORD_COUNT__, recordSize: __RECORD_SIZE__,
      tableCount: __TABLE_COUNT__, selected: selected.readU32()},
     data.readByteArray(recordBytes.length + tableBytes.length));
"""


def capture(pid):
    finished = threading.Event()
    result = {}

    def on_message(message, data):
        if message.get("type") == "error":
            result["error"] = message.get("stack") or message.get(
                "description", "Frida worker failed")
        elif message.get("type") == "send":
            result["metadata"] = message.get("payload", {})
            result["data"] = data
        finished.set()

    session = frida.attach(pid)
    try:
        source = (SOURCE
                  .replace("__RECORD_COUNT__", str(RECORD_COUNT))
                  .replace("__RECORD_SIZE__", str(RECORD_SIZE))
                  .replace("__TABLE_COUNT__", str(TABLE_COUNT)))
        script = session.create_script(source)
        script.on("message", on_message)
        script.load()
        if not finished.wait(15):
            raise TimeoutError(f"action-record probe for pid {pid} timed out")
        if "error" in result:
            raise RuntimeError(result["error"])
        metadata = result.get("metadata", {})
        expected = (metadata.get("recordCount", 0) *
                    metadata.get("recordSize", 0) +
                    metadata.get("tableCount", 0) * 4)
        data = result.get("data")
        if data is None or len(data) != expected:
            raise RuntimeError("action-record probe returned invalid data")
        return metadata, bytes(data)
    finally:
        session.detach()


def ranges(offsets):
    if not offsets:
        return []
    result = []
    start = offsets[0]
    previous = offsets[0]
    for offset in offsets[1:]:
        if offset != previous + 1:
            result.append([start, previous + 1])
            start = offset
        previous = offset
    result.append([start, previous + 1])
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("original_pid", type=int)
    parser.add_argument("readable_pid", type=int)
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--max-details", type=int, default=32)
    args = parser.parse_args()

    original_meta, original = capture(args.original_pid)
    readable_meta, readable = capture(args.readable_pid)
    if original_meta != readable_meta:
        raise RuntimeError(
            f"metadata mismatch: original={original_meta} readable={readable_meta}")

    record_length = RECORD_COUNT * RECORD_SIZE
    original_records = original[:record_length]
    readable_records = readable[:record_length]
    original_table = original[record_length:]
    readable_table = readable[record_length:]

    record_offsets = [index for index, pair in enumerate(
        zip(original_records, readable_records))
        if pair[0] != pair[1] and index // RECORD_SIZE != SENTINEL_RECORD]
    sentinel_offset = SENTINEL_RECORD * RECORD_SIZE
    sentinel_mismatched_bytes = sum(
        original_records[offset] != readable_records[offset]
        for offset in range(sentinel_offset, sentinel_offset + RECORD_SIZE))
    table_offsets = [index for index, pair in enumerate(
        zip(original_table, readable_table)) if pair[0] != pair[1]]
    details = []
    for offset in record_offsets[:args.max_details]:
        record = offset // RECORD_SIZE
        field = offset % RECORD_SIZE
        details.append({
            "record": record,
            "field": field,
            "original": original_records[offset],
            "readable": readable_records[offset],
        })

    result = {
        "originalPid": args.original_pid,
        "readablePid": args.readable_pid,
        "selected": original_meta["selected"],
        "mismatchedBytes": len(record_offsets),
        "mismatchedRecords": len(set(
            offset // RECORD_SIZE for offset in record_offsets)),
        "recordRanges": ranges(record_offsets),
        "mismatchedTableBytes": len(table_offsets),
        "sentinelExcluded": True,
        "sentinelMismatchedBytes": sentinel_mismatched_bytes,
        "details": details,
        "match": not record_offsets and not table_offsets,
    }
    if args.json or not result["match"]:
        print(json.dumps(result, indent=2))
    else:
        print(f"PASS: {RECORD_COUNT} action records and index table match")
    return 0 if result["match"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
