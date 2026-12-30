#!/usr/bin/env python3
"""Record original slot sequence command and state transitions."""

from __future__ import annotations

import argparse
import json
import os
import threading
import time
from pathlib import Path

import frida


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools" / "trace_original_slot_sequence_passive.js"


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--pid", type=int, required=True)
    parser.add_argument("--duration", type=float, default=60.0)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--detach-timeout", type=float, default=2.0)
    parser.add_argument("--max-sequence-commands", type=int, default=4096)
    parser.add_argument("--stable-cycle-repetitions", type=int, default=4)
    args = parser.parse_args()

    output_path = args.output
    if not output_path.is_absolute():
        output_path = ROOT / output_path
    output_path.parent.mkdir(parents=True, exist_ok=True)
    output = output_path.open("w", encoding="utf-8", newline="\n")

    def emit(message, _data) -> None:
        line = json.dumps(message, ensure_ascii=False)
        print(line, flush=True)
        output.write(line + "\n")
        output.flush()

    session = frida.get_local_device().attach(args.pid)
    try:
        script = session.create_script(
            SCRIPT.read_text(encoding="utf-8"), name=SCRIPT.name
        )
        script.on("message", emit)
        script.load()
        script.exports_sync.setcommandlimit(args.max_sequence_commands)
        script.exports_sync.setstablecycledetection(
            args.stable_cycle_repetitions)
        time.sleep(args.duration)
    finally:
        detached = threading.Event()

        def detach() -> None:
            try:
                session.detach()
            finally:
                detached.set()

        threading.Thread(target=detach, daemon=True).start()
        clean = detached.wait(args.detach_timeout)
        output.close()
        if not clean:
            print("trace output complete; Frida detach timed out", flush=True)
            os._exit(0)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
