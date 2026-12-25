#!/usr/bin/env python3
"""Trace readable story-panel capture and bitmap drawing calls."""

import argparse
import json
import threading
import time

import frida


SOURCE = r"""
const seconds = __SECONDS__;
const module = Process.findModuleByName("caocao_readable_host.dll");
const events = [];
const hooks = [];

function u32(address) {
  try { return ptr(address).readU32(); } catch (_) { return null; }
}

function state() {
  const selected = u32(0x004bd044);
  return {
    selected,
    surfaceWidth: selected === null ? null : u32(0x004b9220 + selected * 4),
    surfaceHeight: selected === null ? null : u32(0x004b9ae0 + selected * 4),
    offsetX: selected === null ? null : u32(0x004b8598 + selected * 8),
    offsetY: selected === null ? null : u32(0x004b859c + selected * 8),
    clipLeft: selected === null ? null : u32(0x004b8be0 + selected * 16),
    clipTop: selected === null ? null : u32(0x004b8be4 + selected * 16),
    clipRight: selected === null ? null : u32(0x004b8be8 + selected * 16),
    clipBottom: selected === null ? null : u32(0x004b8bec + selected * 16),
    mode: selected === null ? null : u32(0x004b88b8 + selected * 4),
    state: selected === null ? null : u32(0x004ba3e0 + selected * 4),
  };
}

function sample(address, size) {
  if (address === null || address === 0) return null;
  try {
    const data = new Uint8Array(ptr(address).readByteArray(Math.min(size, 32)));
    return Array.from(data);
  } catch (_) { return null; }
}

function attach(offset, name, argumentReader) {
  hooks.push(Interceptor.attach(module.base.add(offset), {
    onEnter() {
      this.entry = {name, globals: state(), arguments: argumentReader(this.context)};
    },
    onLeave() {
      send(this.entry);
    },
  }));
}

function objectState(object) {
  const count = object.add(0x78).readU8();
  const layers = [];
  for (let index = 0; index < Math.min(count + 1, 6); ++index) {
    layers.push({
      x: object.add(index * 4).readU32(),
      y: object.add(0x18 + index * 4).readU32(),
      width: object.add(0x30 + index * 4).readU32(),
      height: object.add(0x48 + index * 4).readU32(),
      area: object.add(0x60 + index * 4).readU32(),
    });
  }
  return {count, layers};
}

function attachDialog(offset, name, argumentReader, leaveReader) {
  hooks.push(Interceptor.attach(module.base.add(offset), {
    onEnter() {
      this.entry = {name, globals: state(), arguments: argumentReader(this.context)};
    },
    onLeave() {
      if (leaveReader) leaveReader(this);
      this.entry.globalsAfter = state();
      send(this.entry);
    },
  }));
}

function attachNative(address, name, argumentReader, leaveReader) {
  hooks.push(Interceptor.attach(ptr(address), {
    onEnter() {
      this.entry = {name, globals: state(), arguments: argumentReader(this.context)};
    },
    onLeave() {
      if (leaveReader) leaveReader(this);
      this.entry.globalsAfter = state();
      send(this.entry);
    },
  }));
}

if (module !== null) {
  attachNative(0x004735bb, "draw_dialog_window", context => {
    const p = context.esp;
    const object = context.ecx;
    return {object: object.toString(), x: p.add(4).readU32(),
            y: p.add(8).readU32(), width: p.add(12).readU32(),
            height: p.add(16).readU32(), style: p.add(20).readU32(),
            before: objectState(object)};
  }, hook => {
    hook.entry.objectAfter = objectState(ptr(hook.entry.arguments.object));
  });
  attachNative(0x00473202, "draw_dialog_window_background", context => {
    const p = context.esp;
    return {object: context.ecx.toString(), x: p.add(4).readU32(),
            y: p.add(8).readU32(), width: p.add(12).readU32(),
            height: p.add(16).readU32(), style: p.add(20).readU32(),
            mode: p.add(24).readU32()};
  });
  attachNative(0x0047349c, "prepare_dialog_window", context => {
    const p = context.esp;
    const object = context.ecx;
    return {object: object.toString(), x: p.add(4).readU32(),
            y: p.add(8).readU32(), width: p.add(12).readU32(),
            height: p.add(16).readU32(), before: objectState(object)};
  }, hook => {
    hook.entry.objectAfter = objectState(ptr(hook.entry.arguments.object));
  });
  attachNative(0x00473623, "draw_dialog_window_top_layer", context => {
    const object = context.ecx;
    return {object: object.toString(), before: objectState(object)};
  }, hook => {
    hook.entry.objectAfter = objectState(ptr(hook.entry.arguments.object));
  });
  attachNative(0x0041e5f6, "release_render_frame", context => ({}));
  attachNative(0x0041e5db, "retain_render_frame", context => ({}));
  send({installed: true, moduleBase: module.base.toString()});
} else {
  send({error: "caocao_readable_host.dll was not loaded"});
}

setTimeout(() => {
  for (const hook of hooks) hook.detach();
  send({done: true});
}, seconds * 1000);
"""


class Trace:
    def __init__(self):
        self.events = []
        self.ready = threading.Event()
        self.done = threading.Event()

    def on_message(self, message, _data):
        if message.get("type") == "error":
            self.events.append({"error": message.get("stack") or
                                message.get("description", "Frida error")})
            self.done.set()
            return
        if message.get("type") != "send":
            return
        payload = dict(message.get("payload", {}))
        self.events.append(payload)
        if payload.get("installed") or payload.get("error"):
            self.ready.set()
        if payload.get("done"):
            self.done.set()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--seconds", type=float, default=30.0)
    args = parser.parse_args()

    trace = Trace()
    session = frida.attach(args.pid)
    script = session.create_script(
        SOURCE.replace("__SECONDS__", str(args.seconds)))
    script.on("message", trace.on_message)
    script.load()
    trace.ready.wait(5)
    trace.done.wait(args.seconds + 2)
    session.detach()
    print(json.dumps(trace.events, indent=2))
    return 0 if not any("error" in item for item in trace.events) else 1


if __name__ == "__main__":
    raise SystemExit(main())
