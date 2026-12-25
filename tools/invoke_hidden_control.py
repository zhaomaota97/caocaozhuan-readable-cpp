#!/usr/bin/env python3
import argparse
import json
import threading
import time

import frida

SOURCE = r"""
const user32 = Process.getModuleByName("user32.dll");
function native(name, returnType, argumentTypes) {
  return new NativeFunction(
      user32.getExportByName(name), returnType, argumentTypes, "stdcall");
}
const EnumWindows = native("EnumWindows", "int", ["pointer", "pointer"]);
const GetWindowThreadProcessId = native(
    "GetWindowThreadProcessId", "uint", ["pointer", "pointer"]);
const GetClassNameA = native(
    "GetClassNameA", "int", ["pointer", "pointer", "int"]);
const GetDlgItem = native("GetDlgItem", "pointer", ["pointer", "int"]);
const IsWindowVisible = native("IsWindowVisible", "int", ["pointer"]);
const SendMessageA = native(
    "SendMessageA", "int", ["pointer", "uint", "pointer", "pointer"]);

const processId = Process.id;
const wantedClass = __WINDOW_CLASS__;
const controlId = __CONTROL_ID__;
const message = __MESSAGE__;
const includeHidden = __INCLUDE_HIDDEN__;
const dryRun = __DRY_RUN__;
const invokeAll = __INVOKE_ALL__;
const matches = [];
const invoked = [];

function className(handle) {
  const buffer = Memory.alloc(256);
  const length = GetClassNameA(handle, buffer, 256);
  return Array.from(
      new Uint8Array(buffer.readByteArray(length)),
      value => String.fromCharCode(value)).join("");
}

const callback = new NativeCallback(handle => {
  const owner = Memory.alloc(4);
  GetWindowThreadProcessId(handle, owner);
  if (owner.readU32() !== processId) return 1;
  const windowClass = className(handle);
  if (wantedClass && windowClass !== wantedClass) return 1;
  const control = GetDlgItem(handle, controlId);
  if (control.isNull()) return 1;
  const visible = IsWindowVisible(handle) !== 0;
  if (!visible && !includeHidden) return 1;
  matches.push({
    window: handle.toString(),
    windowClass,
    visible,
    control: control.toString(),
  });
  return 1;
}, "int", ["pointer"], "stdcall");
EnumWindows(callback, ptr(0));

if (!dryRun && matches.length !== 0) {
  const selected = invokeAll ? matches : matches.slice(0, 1);
  for (const match of selected) {
    const result = SendMessageA(
        ptr(match.control), message, ptr(0), ptr(0));
    invoked.push({control: match.control, result});
  }
}
send({processId, controlId, message, matches, invoked});
"""


def invoke(pid, args):
    replacements = {
        "__WINDOW_CLASS__": json.dumps(args.window_class or ""),
        "__CONTROL_ID__": str(args.control_id),
        "__MESSAGE__": str(args.message),
        "__INCLUDE_HIDDEN__": "true" if args.include_hidden else "false",
        "__DRY_RUN__": "true" if args.dry_run else "false",
        "__INVOKE_ALL__": "true" if args.all else "false",
    }
    source = SOURCE
    for marker, value in replacements.items():
        source = source.replace(marker, value)

    finished = threading.Event()
    result = {}

    def on_message(message, _data):
        if message.get("type") == "error":
            result["error"] = message.get("stack") or message.get(
                "description", "Frida worker failed")
        elif message.get("type") == "send":
            result.update(message.get("payload", {}))
        finished.set()

    session = frida.attach(pid)
    try:
        script = session.create_script(source)
        script.on("message", on_message)
        script.load()
        if not finished.wait(args.timeout):
            raise TimeoutError(f"hidden-control probe for pid {pid} timed out")
        if "error" in result:
            raise RuntimeError(result["error"])
        if not result.get("matches"):
            raise RuntimeError(
                f"no matching control {args.control_id} was found")
        time.sleep(args.settle_seconds)
        return result
    finally:
        session.detach()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--control-id", type=lambda value: int(value, 0),
                        required=True)
    parser.add_argument("--window-class", default="#32770")
    parser.add_argument("--message", type=lambda value: int(value, 0),
                        default=0x00F5, help="BM_CLICK by default")
    parser.add_argument("--include-hidden", action="store_true")
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--all", action="store_true")
    parser.add_argument("--timeout", type=float, default=10.0)
    parser.add_argument("--settle-seconds", type=float, default=2.0,
                        help="keep Frida attached while native UI settles")
    args = parser.parse_args()
    print(json.dumps(invoke(args.pid, args), ensure_ascii=False, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
