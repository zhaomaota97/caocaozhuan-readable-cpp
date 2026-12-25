#!/usr/bin/env python3
"""Trace one live native function and optionally post a main-menu command."""

import argparse
import json
import threading
import time

import frida


SOURCE = r"""
const target = Process.getModuleByName(__MODULE__).base.add(__RVA__ - 0x400000);
const maxEvents = __MAX_EVENTS__;
const hwnd = ptr(__HWND__);
const leaveValue = __LEAVE_VALUE__;
const dumpOffset = __DUMP_OFFSET__;
const dumpSize = __DUMP_SIZE__;
const aggregate = __AGGREGATE__;
const peekOffset = __PEEK_OFFSET__;
let count = 0;
const valueCounts = {};
const recentValues = [];

function render(address) {
  const module = Process.findModuleByAddress(address);
  return module ? module.name + "+" + address.sub(module.base) : address.toString();
}

function hexBytes(address, size) {
  const bytes = new Uint8Array(address.readByteArray(size));
  return Array.from(bytes).map(value =>
      value.toString(16).padStart(2, "0")).join("");
}

function record(context) {
  if (count >= maxEvents) return;
  ++count;
  try {
    const stackArgument = context.esp.add(4).readPointer();
    const argument = Process.mainModule.name === 'Ekd5.exe'
        ? context.ecx : stackArgument;
    const packedWord = argument.add(0x0c).readPointer().readU16();
    const frames = Thread.backtrace(context, Backtracer.ACCURATE);
    let peek = null;
    if (peekOffset >= 0) {
      const cursor = argument.add(peekOffset).readPointer();
      peek = cursor.readU16();
    }
    send({
      type: "hit",
      index: count,
      target: target.toString(),
      argument0: argument.toString(),
      packedWord,
      stackArgument: stackArgument.toString(),
      registerArgument: context.ecx.toString(),
      peek,
      dump: dumpSize > 0 ? hexBytes(argument.add(dumpOffset), dumpSize) : null,
      backtrace: frames.slice(0, 24).map(address => address.toString()),
    });
  } catch (error) {
    send({type: "trace-error", error: error.stack || String(error)});
  }
}

Interceptor.attach(target, {
  onEnter() {
    if (!aggregate && leaveValue === null) record(this.context);
  },
  onLeave(retval) {
    const value = retval.toInt32() & 0xffff;
    if (aggregate) {
      valueCounts[value] = (valueCounts[value] || 0) + 1;
      recentValues.push(value);
      if (recentValues.length > 1024) recentValues.shift();
    } else if (leaveValue !== null &&
        (retval.toInt32() & 0xffff) === leaveValue) {
      record(this.context);
    }
  },
});

send({type: "ready", target: render(target)});
if (aggregate) {
  setInterval(() => send({
    type: "aggregate",
    counts: valueCounts,
    recent: recentValues.slice(),
  }), 1000);
}
if (!hwnd.isNull()) {
  try {
    const sendMessageA = new NativeFunction(
        Module.getGlobalExportByName("SendMessageA"), "int",
        ["pointer", "uint", "pointer", "pointer"]);
    setTimeout(() => sendMessageA(hwnd, 0x111, ptr(1027), ptr(0)), 1000);
  } catch (error) {
    send({type: "trigger-error", error: error.stack || String(error)});
  }
}
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--module", default="Ekd5.exe")
    parser.add_argument("--rva", type=lambda value: int(value, 0),
                        default=0x004148FE)
    parser.add_argument("--hwnd", type=lambda value: int(value, 0), default=0)
    parser.add_argument("--max-events", type=int, default=8)
    parser.add_argument("--leave-value", type=lambda value: int(value, 0))
    parser.add_argument("--dump-offset", type=lambda value: int(value, 0),
                        default=0)
    parser.add_argument("--dump-size", type=lambda value: int(value, 0),
                        default=0)
    parser.add_argument("--aggregate", action="store_true")
    parser.add_argument("--peek-offset", type=lambda value: int(value, 0),
                        default=-1)
    parser.add_argument("--timeout", type=float, default=120.0)
    args = parser.parse_args()
    source = (SOURCE.replace("__MODULE__", json.dumps(args.module))
              .replace("__RVA__", hex(args.rva))
              .replace("__MAX_EVENTS__", str(args.max_events))
              .replace("__LEAVE_VALUE__", "null" if args.leave_value is None
                       else str(args.leave_value))
              .replace("__DUMP_OFFSET__", str(args.dump_offset))
              .replace("__DUMP_SIZE__", str(args.dump_size))
              .replace("__AGGREGATE__", "true" if args.aggregate else "false")
              .replace("__PEEK_OFFSET__", str(args.peek_offset))
              .replace("__HWND__", hex(args.hwnd)))
    session = frida.attach(args.pid)
    finished = threading.Event()
    hits = 0
    errors = []

    def on_message(message, _data):
        nonlocal hits
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get("description"))
            finished.set()
            return
        payload = message.get("payload", {})
        print(json.dumps(payload, ensure_ascii=False), flush=True)
        if payload.get("type") == "hit":
            hits += 1
            if hits >= args.max_events:
                finished.set()
        if payload.get("type") == "trace-error":
            errors.append(payload.get("error", "trace failed"))
            finished.set()

    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    deadline = time.monotonic() + args.timeout
    try:
        while not finished.wait(0.25) and time.monotonic() < deadline:
            pass
    finally:
        session.detach()
    if errors:
        raise RuntimeError(errors[0])
    if hits == 0 and not args.aggregate:
        raise RuntimeError("target was not reached")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
