#!/usr/bin/env python3
"""Trace live map-region calls in the original and readable executables."""

import argparse
import json
import threading
import time

import frida


SOURCE = r"""
const seconds = __SECONDS__;
const enabled = __ENABLED__;
const hooks = [];

function install(moduleName, offset, owner) {
  if (!enabled) return;
  const module = Process.findModuleByName(moduleName);
  if (module === null) {
    send({owner, error: "module not found: " + moduleName});
    return;
  }
  const target = module.base.add(offset);
  const listener = Interceptor.attach(target, {
    onEnter() {
      const next = this.context.esp;
      this.arguments = {
        object: this.context.ecx,
        x: next.add(4).readU32(),
        y: next.add(8).readU32(),
        width: next.add(12).readU32(),
        height: next.add(16).readU32(),
      };
    },
    onLeave() {
      const a = this.arguments;
      send({
        owner,
        object: a.object.toString(),
        x: a.x,
        y: a.y,
        width: a.width,
        height: a.height,
      });
    },
  });
  hooks.push(listener);
  send({owner, installed: target.toString(), module: module.name,
        moduleBase: module.base.toString()});
}

install("Ekd5.exe", 0x45218f, "original");
install("caocao_readable_host.dll", 0x46490, "readable");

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
        payload = message.get("payload", {})
        self.events.append(payload)
        if "installed" in payload or "error" in payload:
            self.ready.set()
        if payload.get("done"):
            self.done.set()


def attach(pid, seconds, enabled):
    trace = Trace()
    session = frida.attach(pid)
    script = session.create_script(
        SOURCE.replace("__SECONDS__", str(seconds))
              .replace("__ENABLED__", "true" if enabled else "false"))
    script.on("message", trace.on_message)
    script.load()
    trace.ready.wait(5)
    return session, trace


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("original_pid", type=int)
    parser.add_argument("readable_pid", type=int)
    parser.add_argument("--seconds", type=float, default=8.0)
    parser.add_argument("--original-only", action="store_true")
    parser.add_argument("--readable-only", action="store_true")
    args = parser.parse_args()

    requested = []
    if not args.original_only:
        requested.append((args.readable_pid, "readable"))
    if not args.readable_only:
        requested.append((args.original_pid, "original"))

    sessions = []
    traces = []
    for pid, owner in requested:
        session, trace = attach(pid, args.seconds, True)
        sessions.append((owner, session))
        traces.append(trace)

    deadline = time.monotonic() + args.seconds + 2
    for trace in traces:
        trace.done.wait(max(0, deadline - time.monotonic()))
    for owner, session in sessions:
        session.detach()

    result = []
    for (owner, _), trace in zip(sessions, traces):
        for event in trace.events:
            entry = dict(event)
            entry.setdefault("owner", owner)
            result.append(entry)
    print(json.dumps(result, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
