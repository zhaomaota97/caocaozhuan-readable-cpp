#!/usr/bin/env python3
"""Trace mouse messages accepted by the readable host input tracker."""

import argparse
import threading
import time

import frida


SOURCE = r"""
const host = Process.getModuleByName('caocao_readable_host.dll');
const target = host.base.add(0x512b0);
let count = 0;

Interceptor.attach(target, {
  onEnter() {
    const stack = this.context.esp;
    this.object = this.context.ecx;
    send({
      type: 'mouse-button',
      index: ++count,
      object: this.context.ecx.toString(),
      identifier: this.context.edx.toString(),
      message: stack.add(4).readU32(),
      coordinates: stack.add(8).readU32(),
      leftBefore: this.object.add(0x28).readU32(),
      rightBefore: this.object.add(0x30).readU32(),
    });
  },
  onLeave() {
    send({
      type: 'mouse-button-leave',
      index: count,
      leftAfter: this.object.add(0x28).readU32(),
      rightAfter: this.object.add(0x30).readU32(),
    });
  },
});

send({type: 'ready', moduleBase: host.base.toString()});
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--timeout", type=float, default=30.0)
    args = parser.parse_args()

    session = frida.attach(args.pid)
    errors = []
    finished = threading.Event()

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or
                          message.get("description", "Frida error"))
            finished.set()
            return
        payload = message.get("payload", {})
        print(payload, flush=True)

    script = session.create_script(SOURCE)
    script.on("message", on_message)
    script.on("destroyed", lambda *_: finished.set())
    script.load()
    deadline = time.monotonic() + args.timeout
    try:
        while not finished.wait(0.25) and time.monotonic() < deadline:
            pass
    except frida.InvalidOperationError:
        pass
    finally:
        try:
            session.detach()
        except frida.InvalidOperationError:
            pass
    if errors:
        raise RuntimeError(errors[0])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
