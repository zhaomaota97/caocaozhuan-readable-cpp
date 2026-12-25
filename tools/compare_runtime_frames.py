#!/usr/bin/env python3
import argparse
import hashlib
import json
import threading

import frida


FRAME_SOURCE = r"""
const u = Process.getModuleByName("user32.dll");
const g = Process.getModuleByName("gdi32.dll");
function fn(module, name, result, types) {
  return new NativeFunction(module.getExportByName(name), result, types,
                            "stdcall");
}
const EnumWindows = fn(u, "EnumWindows", "int", ["pointer", "pointer"]);
const GetParent = fn(u, "GetParent", "pointer", ["pointer"]);
const GetClientRect = fn(u, "GetClientRect", "int", ["pointer", "pointer"]);
const GetDC = fn(u, "GetDC", "pointer", ["pointer"]);
const ReleaseDC = fn(u, "ReleaseDC", "int", ["pointer", "pointer"]);
const PrintWindow = fn(u, "PrintWindow", "int",
                       ["pointer", "pointer", "uint"]);
const CreateCompatibleDC = fn(g, "CreateCompatibleDC", "pointer", ["pointer"]);
const CreateCompatibleBitmap = fn(
    g, "CreateCompatibleBitmap", "pointer", ["pointer", "int", "int"]);
const SelectObject = fn(g, "SelectObject", "pointer",
                        ["pointer", "pointer"]);
const DeleteObject = fn(g, "DeleteObject", "int", ["pointer"]);
const DeleteDC = fn(g, "DeleteDC", "int", ["pointer"]);
const BitBlt = fn(g, "BitBlt", "int", [
  "pointer", "int", "int", "int", "int", "pointer", "int", "int", "uint"
]);
const GetDIBits = fn(g, "GetDIBits", "int", [
  "pointer", "pointer", "uint", "uint", "pointer", "pointer", "uint"
]);
const width = 640, height = 440, size = width * height * 4;
const roots = [];
const callback = new NativeCallback(handle => {
  if (GetParent(handle).isNull()) {
    const client = Memory.alloc(16);
    if (GetClientRect(handle, client) &&
        client.add(8).readS32() === width &&
        client.add(12).readS32() === height) roots.push(handle);
  }
  return 1;
}, "int", ["pointer"], "stdcall");
EnumWindows(callback, ptr(0));
if (roots.length !== 1) {
  send({error: "expected one 640x440 game root, found " + roots.length});
} else {
  const dc = CreateCompatibleDC(ptr(0));
  const bitmap = CreateCompatibleBitmap(dc, width, height);
  if (dc.isNull() || bitmap.isNull()) {
    send({error: "cannot create capture surface"});
  } else {
    const previous = SelectObject(dc, bitmap);
    const windowDc = GetDC(roots[0]);
    const copied = windowDc.isNull() ? 0 : BitBlt(
        dc, 0, 0, width, height, windowDc, 0, 0, 0x00cc0020);
    if (!windowDc.isNull()) ReleaseDC(roots[0], windowDc);
    const printed = copied || PrintWindow(roots[0], dc, 3);
    const info = Memory.alloc(64);
    info.writeU32(40);
    info.add(4).writeS32(width);
    info.add(8).writeS32(-height);
    info.add(12).writeU16(1);
    info.add(14).writeU16(32);
    info.add(20).writeU32(size);
    const pixels = Memory.alloc(size);
    const scanlines = GetDIBits(dc, bitmap, 0, height, pixels, info, 0);
    const root = (roots[0].toUInt32() >>> 0).toString(16).padStart(8, "0");
    SelectObject(dc, previous);
    DeleteObject(bitmap);
    DeleteDC(dc);
    send({root, width, height, printed, scanlines}, pixels.readByteArray(size));
  }
}
"""


class CaptureError(RuntimeError):
    pass


def capture(pid):
    finished = threading.Event()
    result = {}

    def on_message(message, data):
        if message.get("type") == "error":
            result["error"] = message.get("stack") or message.get(
                "description", "Frida worker failed")
        elif message.get("type") == "send":
            payload = message.get("payload", {})
            if "error" in payload:
                result["error"] = payload["error"]
            else:
                result["metadata"] = payload
                result["data"] = data
        finished.set()

    session = frida.attach(pid)
    try:
        script = session.create_script(FRAME_SOURCE)
        script.on("message", on_message)
        script.load()
        if not finished.wait(20):
            raise CaptureError(f"frame probe for pid {pid} timed out")
        if "error" in result:
            raise CaptureError(result["error"])
        data = result.get("data")
        metadata = result.get("metadata", {})
        expected = metadata.get("width", 0) * metadata.get("height", 0) * 4
        if data is None or len(data) != expected:
            raise CaptureError("frame probe returned invalid pixels")
        if not metadata.get("printed"):
            raise CaptureError("PrintWindow failed")
        if metadata.get("scanlines") != metadata.get("height"):
            raise CaptureError("GetDIBits returned incomplete scanlines")
        return metadata, bytes(data)
    finally:
        session.detach()


def rgb_image(bgra):
    rgb = bytearray(len(bgra) // 4 * 3)
    for source in range(0, len(bgra), 4):
        target = source // 4 * 3
        rgb[target] = bgra[source + 2]
        rgb[target + 1] = bgra[source + 1]
        rgb[target + 2] = bgra[source]
    return bytes(rgb)


def nonblack_pixels(rgb):
    return sum(bool(rgb[offset] or rgb[offset + 1] or rgb[offset + 2])
               for offset in range(0, len(rgb), 3))


def compare(left, right):
    changed = maximum = total = 0
    for offset in range(0, len(left), 3):
        differences = (abs(left[offset] - right[offset]),
                       abs(left[offset + 1] - right[offset + 1]),
                       abs(left[offset + 2] - right[offset + 2]))
        if any(differences):
            changed += 1
            total += sum(differences)
            maximum = max(maximum, *differences)
    return changed, len(left) // 3, maximum, total


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("original_pid", type=int)
    parser.add_argument("readable_pid", type=int)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()

    original_meta, original_bgra = capture(args.original_pid)
    readable_meta, readable_bgra = capture(args.readable_pid)
    original = rgb_image(original_bgra)
    readable = rgb_image(readable_bgra)
    original_nonblack = nonblack_pixels(original)
    readable_nonblack = nonblack_pixels(readable)
    pixel_count = original_meta["width"] * original_meta["height"]
    capture_valid = (
        original_nonblack * 1000 >= pixel_count and
        readable_nonblack * 1000 >= pixel_count)
    changed, total_pixels, maximum_delta, total_delta = compare(
        original, readable)
    result = {
        "originalPid": args.original_pid,
        "readablePid": args.readable_pid,
        "width": original_meta["width"],
        "height": original_meta["height"],
        "originalRoot": original_meta["root"],
        "readableRoot": readable_meta["root"],
        "originalNonblackPixels": original_nonblack,
        "readableNonblackPixels": readable_nonblack,
        "captureValid": capture_valid,
        "changedPixels": changed,
        "maximumChannelDelta": maximum_delta,
        "totalChannelDelta": total_delta,
        "originalSha256": hashlib.sha256(original).hexdigest(),
        "readableSha256": hashlib.sha256(readable).hexdigest(),
        "match": capture_valid and changed == 0,
    }
    if args.json or not result["match"]:
        print(json.dumps(result, indent=2))
    else:
        print(f"PASS: {total_pixels} frame pixels match")
    return 0 if result["match"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
