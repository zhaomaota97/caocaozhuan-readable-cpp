#!/usr/bin/env python3
"""Trace the readable action-range propagation loop in a live process."""

import argparse
import json
import threading
import time

import frida


SOURCE = r"""
const host = Process.getModuleByName('caocao_readable_host.dll');
const functionAddress = host.base.add(0x85400);
const loopAddress = host.base.add(0x85610);
const decisionAddress = host.base.add(0x858c6);
let entries = 0;
let loopIterations = 0;
let decisionIterations = 0;
let lastLoop = null;
let lastDecision = null;
let entry = null;

function u8(address) {
  return address.readU8();
}

function bytes(address, count) {
  return Array.from(new Uint8Array(address.readByteArray(count)));
}

Interceptor.attach(functionAddress, {
  onEnter() {
    ++entries;
    const stack = this.context.esp;
    const start = stack.add(4).readPointer();
    entry = {
      type: 'entry',
      index: entries,
      object: this.context.ecx.toString(),
      start: start.toString(),
      startBytes: bytes(start, 2),
      objectBytes: bytes(this.context.ecx, 0x30),
      budget: stack.add(8).readU32(),
      flags: stack.add(12).readU32(),
      referenceX: stack.add(16).readU8(),
      referenceY: stack.add(20).readU8(),
      adjacencyMode: stack.add(24).readS32(),
    };
    send(entry);
  },
  onLeave(retval) {
    send({type: 'leave', index: entries, result: retval.toInt32() & 0xff});
  },
});

Interceptor.attach(loopAddress, {
  onEnter() {
    ++loopIterations;
    const ebp = this.context.ebp;
    lastLoop = {
      type: 'loop',
      iteration: loopIterations,
      layer: ebp.add(-0x24).readU8(),
      budget: ebp.add(0x0c).readU8(),
      progressed: ebp.add(-0x0d).readU8(),
      nextLayer: ebp.add(0x17).readU8(),
      nextDistance: ebp.add(0x1b).readU8(),
      width: ebp.add(-0x3c).readU32(),
      height: ebp.add(-0x44).readU32(),
    };
  },
});

Interceptor.attach(decisionAddress, {
  onEnter() {
    ++decisionIterations;
    const ebp = this.context.ebp;
    lastDecision = {
      type: 'decision',
      iteration: decisionIterations,
      layer: ebp.add(-0x24).readU8(),
      progressed: ebp.add(-0x0d).readU8(),
      nextLayer: ebp.add(0x17).readU8(),
      nextDistance: ebp.add(0x1b).readU8(),
      eax: this.context.eax.toString(),
      ebx: this.context.ebx.toString(),
      ecx: this.context.ecx.toString(),
      edx: this.context.edx.toString(),
    };
  },
});

setInterval(() => send({
  type: 'summary',
  entries,
  loopIterations,
  decisionIterations,
  lastLoop,
  lastDecision,
  threads: entries === 0 ? [] : Process.enumerateThreads().map(thread => {
    const context = thread.context;
    const pc = context.pc || context.eip;
    return {
      id: thread.id,
      state: thread.state,
      pc: pc ? pc.toString() : null,
      sp: context.sp || context.esp || null,
      bp: context.bp || context.ebp || null,
      backtrace: Thread.backtrace(context, Backtracer.FUZZY)
          .slice(0, 12).map(address => address.toString()),
    };
  }),
}), 1000);

send({type: 'ready', moduleBase: host.base.toString()});
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--timeout", type=float, default=60.0)
    args = parser.parse_args()

    session = frida.attach(args.pid)
    messages = []
    errors = []
    finished = threading.Event()

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or
                          message.get("description", "Frida error"))
            finished.set()
            return
        payload = message.get("payload", {})
        messages.append(payload)
        print(json.dumps(payload, ensure_ascii=False), flush=True)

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
    if not messages:
        raise RuntimeError("trace produced no messages")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
