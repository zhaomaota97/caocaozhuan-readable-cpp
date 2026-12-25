#!/usr/bin/env python3
import argparse
import json
import threading

import frida


WINDOW_SOURCE = r"""
const user32 = Process.getModuleByName("user32.dll");
function native(name, result, argument_types) {
  return new NativeFunction(user32.getExportByName(name), result,
                            argument_types,
                            "stdcall");
}
const EnumWindows = native("EnumWindows", "int", ["pointer", "pointer"]);
const EnumChildWindows = native(
    "EnumChildWindows", "int", ["pointer", "pointer", "pointer"]);
const GetParent = native("GetParent", "pointer", ["pointer"]);
const GetWindow = native("GetWindow", "pointer", ["pointer", "uint"]);
const GetWindowTextLengthA = native(
    "GetWindowTextLengthA", "int", ["pointer"]);
const GetWindowTextA = native(
    "GetWindowTextA", "int", ["pointer", "pointer", "int"]);
const GetClassNameA = native(
    "GetClassNameA", "int", ["pointer", "pointer", "int"]);
const GetWindowLongA = native(
    "GetWindowLongA", "int", ["pointer", "int"]);
const IsWindowVisible = native(
    "IsWindowVisible", "int", ["pointer"]);
const IsWindowEnabled = native(
    "IsWindowEnabled", "int", ["pointer"]);
const GetWindowRect = native(
    "GetWindowRect", "int", ["pointer", "pointer"]);
const GetClientRect = native(
    "GetClientRect", "int", ["pointer", "pointer"]);

function handleText(handle) {
  return (handle.toUInt32() >>> 0).toString(16).padStart(8, "0");
}
function className(handle) {
  const buffer = Memory.alloc(256);
  GetClassNameA(handle, buffer, 256);
  return buffer.readAnsiString();
}
function windowText(handle) {
  const length = GetWindowTextLengthA(handle);
  if (length <= 0) return "";
  const buffer = Memory.alloc(length + 1);
  GetWindowTextA(handle, buffer, length + 1);
  return Array.from(new Uint8Array(buffer.readByteArray(length)),
                    value => value.toString(16).padStart(2, "0")).join("");
}
function rectangle(handle, getter) {
  const buffer = Memory.alloc(16);
  getter(handle, buffer);
  return [buffer.readS32(), buffer.add(4).readS32(),
          buffer.add(8).readS32(), buffer.add(12).readS32()];
}
function describe(handle) {
  return {
    hwnd: handleText(handle),
    parent: handleText(GetParent(handle)),
    owner: handleText(GetWindow(handle, 4)),
    class_name: className(handle),
    text: windowText(handle),
    visible: IsWindowVisible(handle),
    enabled: IsWindowEnabled(handle),
    style: GetWindowLongA(handle, -16) >>> 0,
    exstyle: GetWindowLongA(handle, -20) >>> 0,
    rect: rectangle(handle, GetWindowRect),
    client: rectangle(handle, GetClientRect)
  };
}

const roots = [];
const rootCallback = new NativeCallback(handle => {
  roots.push(handle);
  return 1;
}, "int", ["pointer"], "stdcall");
EnumWindows(rootCallback, ptr(0));

const seen = new Set();
const rows = [];
function walk(handle) {
  const key = handle.toUInt32() >>> 0;
  if (seen.has(key)) return;
  seen.add(key);
  rows.push(describe(handle));
  const childCallback = new NativeCallback(child => {
    walk(child);
    return 1;
  }, "int", ["pointer"], "stdcall");
  EnumChildWindows(handle, childCallback, ptr(0));
}
for (const root of roots) walk(root);
send({rows});
"""


def collect_rows(pid):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get(
                "description", "Frida worker failed"))
            finished.set()
            return
        if message.get("type") != "send":
            return
        payload = message.get("payload", {})
        if "error" in payload:
            errors.append(payload["error"])
        else:
            payloads.append(payload)
        finished.set()

    session = frida.attach(pid)
    try:
        script = session.create_script(WINDOW_SOURCE)
        script.on("message", on_message)
        script.load()
        if not finished.wait(15):
            raise TimeoutError(f"window-tree probe for pid {pid} timed out")
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError("window-tree probe returned no payload")
        return payloads[0]["rows"]
    finally:
        session.detach()


def game_subtree(rows):
    roots = [row for row in rows
             if row["parent"] == "00000000" and row["client"] == [0, 0, 640, 440]]
    if len(roots) != 1:
        raise RuntimeError(
            "expected one 640x440 game root, found "
            f"{[(row['class_name'], row['rect']) for row in roots]}")
    ids = {roots[0]["hwnd"]}
    changed = True
    while changed:
        changed = False
        for row in rows:
            if row["parent"] in ids and row["hwnd"] not in ids:
                ids.add(row["hwnd"])
                changed = True
    return [row for row in rows if row["hwnd"] in ids]


def normalized(rows):
    by_id = {row["hwnd"]: row for row in rows}
    signatures = []
    for row in rows:
        parent_class = by_id.get(row["parent"], {}).get("class_name", "")
        owner_class = by_id.get(row["owner"], {}).get("class_name", "")
        signatures.append((
            row["class_name"], row["text"], row["visible"], row["enabled"],
            row["style"], row["exstyle"], parent_class, owner_class,
            tuple(row["rect"]), tuple(row["client"])))
    return sorted(signatures)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("original_pid", type=int)
    parser.add_argument("readable_pid", type=int)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()

    original = normalized(game_subtree(collect_rows(args.original_pid)))
    readable = normalized(game_subtree(collect_rows(args.readable_pid)))
    differences = []
    for index in range(max(len(original), len(readable))):
        left = original[index] if index < len(original) else None
        right = readable[index] if index < len(readable) else None
        if left != right:
            differences.append({"index": index, "original": left,
                                "readable": right})
    result = {
        "originalPid": args.original_pid,
        "readablePid": args.readable_pid,
        "originalWindowCount": len(original),
        "readableWindowCount": len(readable),
        "match": not differences,
        "differences": differences,
    }
    if args.json or differences:
        print(json.dumps(result, indent=2))
    else:
        print(f"PASS: {len(original)} game windows match")
    return 0 if not differences else 1


if __name__ == "__main__":
    raise SystemExit(main())
