#!/usr/bin/env python3
"""Trace campaign-transition boundaries in a live readable process."""

import argparse
import threading
import time

import frida


SPECS = (
    ("render_campaign_transition_flow_and_return_one", 0x34010),
    ("render_campaign_transition_flow", 0x66f20),
    ("prepare_campaign_transition", 0x7b770),
    ("query_campaign_transition", 0x7b920),
    ("render_campaign_transition_first_page", 0x7b9a0),
    ("render_campaign_transition_second_page", 0x7be40),
    ("render_campaign_transition_fourth_page", 0x7c400),
    ("render_campaign_transition_third_page", 0x7ce50),
    ("apply_restored_unit_action", 0x43070),
    ("display_positioned_dialog_text", 0x5ab20),
    ("begin_hover_toggle_wait", 0x4fae0),
)

SOURCE = r"""
const host = Process.getModuleByName('caocao_readable_host.dll');
const specs = [__SPECS__];
let depth = 0;
let sequence = 0;

for (const [name, offset] of specs) {
  Interceptor.attach(host.base.add(offset), {
    onEnter() {
      const current = ++sequence;
      this.traceSequence = current;
      this.traceDepth = ++depth;
      const payload = {
        type: 'enter',
        sequence: current,
        depth: this.traceDepth,
        name,
        esp: this.context.esp.toString(),
      };
      if (name === 'apply_restored_unit_action' ||
          name === 'display_positioned_dialog_text') {
        try {
          const stack = this.context.esp;
          payload.text = stack.add(4).readPointer().toString();
          payload.actionIndex = stack.add(8).readU32();
        } catch (_) {}
      }
      send(payload);
    },
    onLeave(retval) {
      send({
        type: 'leave',
        sequence: this.traceSequence,
        depth: this.traceDepth,
        name,
        result: retval.toString(),
      });
      --depth;
    },
  });
}

send({type: 'ready', moduleBase: host.base.toString()});
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--timeout", type=float, default=300)
    args = parser.parse_args()
    # MSVC map offsets are relative to the .text section, whose RVA is 0x1000.
    specs = ",".join(
        "['%s',0x%x]" % (name, offset + 0x1000)
        for name, offset in SPECS)
    session = frida.attach(args.pid)
    finished = threading.Event()
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get("description"))
            finished.set()
            return
        print(message.get("payload", {}), flush=True)

    script = session.create_script(SOURCE.replace("__SPECS__", specs))
    script.on("message", on_message)
    script.on("destroyed", lambda *_: finished.set())
    script.load()
    deadline = time.monotonic() + args.timeout
    try:
        while not finished.wait(0.25) and time.monotonic() < deadline:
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
