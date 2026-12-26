#!/usr/bin/env python3
"""Capture registers and native stacks for every thread in a live process."""

import argparse
import json
import pathlib

import frida


SOURCE = r"""
function render(address) {
  const module = Process.findModuleByAddress(address);
  return module
      ? module.name + "+0x" + address.sub(module.base).toString(16)
      : address.toString();
}

const threads = Process.enumerateThreads().map(thread => {
  const result = {
    id: thread.id,
    state: thread.state,
    contextKeys: Object.keys(thread.context),
    registers: {},
    backtrace: [],
    error: null,
  };
  for (const name of Object.keys(thread.context)) {
    const value = thread.context[name];
    if (value !== undefined && value !== null) {
      result.registers[name] = value.toString();
    }
  }
  try {
    result.backtrace = Thread.backtrace(
        thread.context, Backtracer.FUZZY).map(render);
  } catch (error) {
    result.error = error.stack || String(error);
  }
  return result;
});

send({type: "threads", pid: Process.id, threads});
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("output", type=pathlib.Path)
    args = parser.parse_args()

    session = frida.attach(args.pid)
    try:
        script = session.create_script(SOURCE)
        messages = []
        errors = []

        def on_message(message, _data):
            if message.get("type") == "error":
                errors.append(message.get("stack") or
                              message.get("description", "Frida error"))
                return
            messages.append(message.get("payload", {}))

        script.on("message", on_message)
        script.load()
    finally:
        try:
            session.detach()
        except frida.InvalidOperationError:
            pass

    if errors:
        raise RuntimeError(errors[0])
    if not messages:
        raise RuntimeError("thread snapshot produced no data")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(
        json.dumps(messages[-1], indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8")
    print(args.output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
