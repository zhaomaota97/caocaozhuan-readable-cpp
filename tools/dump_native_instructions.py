#!/usr/bin/env python3
import argparse
from pathlib import Path

import frida


FRIDA_SOURCE = r'''
const start = Process.getModuleByName("Ekd5.exe").base.add(__START__ - 0x400000);
let cursor = start;
const end = start.add(__SIZE__);
const output = [];
while (cursor.compare(end) < 0) {
  const instruction = Instruction.parse(cursor);
  output.push(instruction.address.sub(start).toInt32().toString(16).padStart(4, "0") +
      "  " + instruction.mnemonic.padEnd(8) + instruction.opStr);
  if (instruction.next.compare(cursor) <= 0) break;
  cursor = instruction.next;
}
send({done: true, output});
'''


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument("--exe", type=Path, required=True)
  parser.add_argument("--start", required=True)
  parser.add_argument("--size", required=True)
  args = parser.parse_args()
  executable = args.exe.resolve()
  source = (FRIDA_SOURCE
      .replace("__START__", str(int(args.start, 16)))
      .replace("__SIZE__", str(int(args.size, 16))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(executable.parent),
                     stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    payloads = []
    script.on("message", lambda message, _data: payloads.append(message))
    script.load()
    message = payloads[0]
    if message.get("type") != "send":
      raise RuntimeError(message)
    print("\n".join(message["payload"]["output"]))
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


if __name__ == "__main__":
  main()
