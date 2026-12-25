#!/usr/bin/env python3
import argparse
import json
import threading

import frida


SOURCE = r"""
const base = Process.mainModule.base;
const address = base.add(__ADDRESS__ - 0x400000);
const bytes = address.readByteArray(__SIZE__);
send({module: Process.mainModule.name, address: address.toString(),
      size: __SIZE__}, bytes);
"""


def capture(pid, address, size):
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

    source = (SOURCE.replace("__ADDRESS__", str(address))
                    .replace("__SIZE__", str(size)))
    session = frida.attach(pid)
    try:
        script = session.create_script(source)
        script.on("message", on_message)
        script.load()
        if not finished.wait(15):
            raise TimeoutError(f"memory probe for pid {pid} timed out")
        if "error" in result:
            raise RuntimeError(result["error"])
        data = result.get("data")
        if data is None or len(data) != size:
            raise RuntimeError("memory probe returned invalid data")
        return result["metadata"], bytes(data)
    finally:
        session.detach()


def contiguous_ranges(offsets):
    ranges = []
    for offset in offsets:
        if ranges and offset == ranges[-1][1]:
            ranges[-1][1] = offset + 1
        else:
            ranges.append([offset, offset + 1])
    return ranges


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("original_pid", type=int)
    parser.add_argument("readable_pid", type=int)
    parser.add_argument("--address", required=True,
                        help="native absolute address, for example 0x00492F90")
    parser.add_argument("--size", required=True,
                        help="number of bytes, decimal or a 0x-prefixed value")
    parser.add_argument("--max-details", type=int, default=64)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()

    address = int(args.address, 0)
    size = int(args.size, 0)
    original_meta, original = capture(args.original_pid, address, size)
    readable_meta, readable = capture(args.readable_pid, address, size)
    offsets = [index for index, pair in enumerate(zip(original, readable))
               if pair[0] != pair[1]]
    details = [{
        "offset": offset,
        "original": original[offset],
        "readable": readable[offset],
    } for offset in offsets[:args.max_details]]
    result = {
        "originalPid": args.original_pid,
        "readablePid": args.readable_pid,
        "address": f"0x{address:08X}",
        "size": size,
        "originalModule": original_meta["module"],
        "readableModule": readable_meta["module"],
        "mismatchedBytes": len(offsets),
        "ranges": contiguous_ranges(offsets),
        "details": details,
        "match": not offsets,
    }
    if args.json or not result["match"]:
        print(json.dumps(result, indent=2))
    else:
        print(f"PASS: {size} bytes at 0x{address:08X} match")
    return 0 if result["match"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
