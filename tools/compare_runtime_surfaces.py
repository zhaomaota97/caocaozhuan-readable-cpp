#!/usr/bin/env python3
"""Compare the internal 8-bit renderer surfaces of two running game processes."""

from __future__ import annotations

import argparse
import hashlib
import json
import threading
from pathlib import Path

import frida


SURFACE_SOURCE = r"""
const moduleName = __MODULE_NAME__;
const includeContainers = __INCLUDE_CONTAINERS__;
const base = Process.getModuleByName(moduleName).base;
const gdi32 = Process.getModuleByName("gdi32.dll");
const getPaletteEntries = new NativeFunction(
    gdi32.getExportByName("GetPaletteEntries"), "uint",
    ["pointer", "uint", "uint", "pointer"], "stdcall");
const getObjectA = new NativeFunction(
    gdi32.getExportByName("GetObjectA"), "int",
    ["pointer", "int", "pointer"], "stdcall");

function address(value) {
  return base.add(value - 0x400000);
}

function container(value) {
  const pointer = address(value);
  const mode = pointer.add(0x10).readU8();
  const capacity = pointer.add(4).readU32();
  const base = pointer.add(0x0c).readPointer();
  let hash = 0x811c9dc5;
  let nonZero = 0;
  const sample = [];
  if ((mode === 1 || mode === 4) && capacity > 0) {
    const data = base.readByteArray(capacity);
    const view = new Uint8Array(data);
    for (let index = 0; index < view.length; ++index) {
      const value = view[index];
      if (value !== 0) ++nonZero;
      hash ^= value;
      hash = Math.imul(hash, 0x01000193);
      if (index < 32) sample.push(value);
    }
  }
  return {
    address: pointer.toString(),
    mode,
    capacity,
    base: base.toString(),
    hash: (hash >>> 0).toString(16).padStart(8, "0"),
    nonZero,
    sample,
  };
}

const requestedSurface = __SURFACE_INDEX__;
const selected = address(0x4bd044).readU32();
const count = address(0x4bc028).readU32();
const surfaceIndex = requestedSurface >= 0 ? requestedSurface : selected;
const width = address(0x4b9220 + surfaceIndex * 4).readU32();
const height = address(0x4b9ae0 + surfaceIndex * 4).readU32();
const orientation = address(0x4b8a48 + surfaceIndex * 4).readS32();
const bitmap = address(0x4b7750 + surfaceIndex * 4).readPointer();
const bitmapInfo = Memory.alloc(24);
bitmapInfo.writeByteArray(new Array(24).fill(0));
getObjectA(bitmap, 24, bitmapInfo);
const drawBase = bitmapInfo.add(20).readPointer();
const paletteHandle = address(0x4b8bdc).readPointer();
const entries = Memory.alloc(1024);
entries.writeByteArray(new Array(1024).fill(0));
const paletteCount = getPaletteEntries(paletteHandle, 0, 256, entries);
const conditionMode = address(0x4b3d08 + 5).readU8();
const renderer = {
  mode: address(0x4b88b8 + surfaceIndex * 4).readU32(),
  mask: address(0x4b8278 + surfaceIndex * 4).readU32(),
  primaryState: address(0x4ba3e0 + surfaceIndex * 4).readU32(),
  offsetX: address(0x4b8598 + surfaceIndex * 8).readS32(),
  offsetY: address(0x4b859c + surfaceIndex * 8).readS32(),
  stride: address(0x4ba570 + surfaceIndex * 4).readS32(),
  clip: [
    address(0x4bd120 + surfaceIndex * 16).readS32(),
    address(0x4bd124 + surfaceIndex * 16).readS32(),
    address(0x4bd128 + surfaceIndex * 16).readS32(),
    address(0x4bd12c + surfaceIndex * 16).readS32(),
  ],
  mapStateX: address(0x4b3d08 + 0x508).readU8(),
  mapStateY: address(0x4b3d08 + 0x509).readU8(),
  mapWidth: address(0x4b4250 + 0x34).readU32(),
  mapHeight: address(0x4b4250 + 0x38).readU32(),
  statusWord: address(0x4b0770).readU16(),
};
const palette = [];
for (let index = 0; index < 256; ++index) {
  palette.push([
    entries.add(index * 4).readU8(),
    entries.add(index * 4 + 1).readU8(),
    entries.add(index * 4 + 2).readU8(),
  ]);
}
const rawHeight = height + 16;
const rawSize = width * rawHeight;
const pixels = drawBase.readByteArray(rawSize);
send({
  selected,
  surfaceIndex,
  count,
  width,
  height,
  orientation,
  drawBase: drawBase.toString(),
  paletteHandle: paletteHandle.toString(),
  paletteCount,
  conditionMode,
  renderer,
  palette,
  containers: includeContainers ? {
    unitSprites: container(0x4aab80),
    minimapBitmap: container(0x4af478),
    mapBitmap: container(0x4ae4a8),
    texture: container(0x4aeb50),
  } : null,
  paletteBlock: Array.from(
      new Uint8Array(address(0x4b9548).readByteArray(1024))),
}, pixels);
"""


class CaptureError(RuntimeError):
    pass


def capture(pid: int, module_name: str, surface_index: int = -1,
            include_containers: bool = False):
    finished = threading.Event()
    result = {}

    def on_message(message, data):
        if message.get("type") == "error":
            result["error"] = message.get("stack") or message.get(
                "description", "Frida worker failed")
        elif message.get("type") == "send":
            result["metadata"] = message.get("payload", {})
            result["data"] = data
        finished.set()

    session = frida.attach(pid)
    try:
        source = SURFACE_SOURCE.replace(
            "__MODULE_NAME__", json.dumps(module_name)).replace(
            "__SURFACE_INDEX__", str(surface_index))
        source = source.replace(
            "__INCLUDE_CONTAINERS__",
            "true" if include_containers else "false")
        script = session.create_script(source)
        script.on("message", on_message)
        script.load()
        if not finished.wait(20):
            raise CaptureError(f"surface probe for pid {pid} timed out")
        if "error" in result:
            raise CaptureError(result["error"])
        metadata = result.get("metadata", {})
        data = result.get("data")
        expected = metadata.get("width", 0) * (
            metadata.get("height", 0) + 16)
        if data is None or len(data) != expected:
            raise CaptureError("surface probe returned invalid pixels")
        return metadata, bytes(data)
    finally:
        session.detach()


def visible_rgb(metadata, pixels):
    width = metadata["width"]
    height = metadata["height"]
    orientation = metadata["orientation"]
    palette = metadata["palette"]
    rgb = bytearray(width * height * 3)
    target = 0
    for y in range(height):
        source_y = height - y + 15 if orientation >= 0 else y
        row = source_y * width
        for x in range(width):
            red, green, blue = palette[pixels[row + x]]
            rgb[target] = red
            rgb[target + 1] = green
            rgb[target + 2] = blue
            target += 3
    return bytes(rgb)


def compare(left, right):
    changed = maximum = total = 0
    for offset in range(0, len(left), 3):
        differences = (
            abs(left[offset] - right[offset]),
            abs(left[offset + 1] - right[offset + 1]),
            abs(left[offset + 2] - right[offset + 2]),
        )
        if any(differences):
            changed += 1
            total += sum(differences)
            maximum = max(maximum, *differences)
    return changed, maximum, total


def save_images(output: Path, original_meta, original_rgb,
                readable_meta, readable_rgb):
    from PIL import Image

    output.mkdir(parents=True, exist_ok=True)
    width = original_meta["width"]
    height = original_meta["height"]
    Image.frombytes("RGB", (width, height), original_rgb).save(
        output / "surface-original.png")
    Image.frombytes("RGB", (width, height), readable_rgb).save(
        output / "surface-readable.png")
    difference = bytearray(width * height * 3)
    for offset in range(0, len(difference), 3):
        delta = max(
            abs(original_rgb[offset] - readable_rgb[offset]),
            abs(original_rgb[offset + 1] - readable_rgb[offset + 1]),
            abs(original_rgb[offset + 2] - readable_rgb[offset + 2]),
        )
        if delta:
            difference[offset] = min(255, 64 + delta)
            difference[offset + 1] = min(255, delta // 2)
            difference[offset + 2] = min(255, delta // 2)
    Image.frombytes("RGB", (width, height), bytes(difference)).save(
        output / "surface-difference.png")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("original_pid", type=int)
    parser.add_argument("readable_pid", type=int)
    parser.add_argument("--original-module", default="Ekd5.exe")
    parser.add_argument(
        "--readable-module", default="caocao_readable_remake.exe")
    parser.add_argument("--surface-index", type=int, default=-1)
    parser.add_argument("--containers", action="store_true")
    parser.add_argument("--output-dir", type=Path)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()

    original_meta, original_pixels = capture(
        args.original_pid, args.original_module, args.surface_index,
        args.containers)
    readable_meta, readable_pixels = capture(
        args.readable_pid, args.readable_module, args.surface_index,
        args.containers)
    if (
        original_meta["width"] != readable_meta["width"]
        or original_meta["height"] != readable_meta["height"]
    ):
        raise CaptureError("surface dimensions differ")
    original_rgb = visible_rgb(original_meta, original_pixels)
    readable_rgb = visible_rgb(readable_meta, readable_pixels)
    changed, maximum_delta, total_delta = compare(
        original_rgb, readable_rgb)
    palette_match = original_meta["palette"] == readable_meta["palette"]
    raw_match = original_pixels == readable_pixels
    result = {
        "originalPid": args.original_pid,
        "readablePid": args.readable_pid,
        "width": original_meta["width"],
        "height": original_meta["height"],
        "selectedOriginal": original_meta["selected"],
        "selectedReadable": readable_meta["selected"],
        "surfaceIndexOriginal": original_meta["surfaceIndex"],
        "surfaceIndexReadable": readable_meta["surfaceIndex"],
        "surfaceCountOriginal": original_meta["count"],
        "surfaceCountReadable": readable_meta["count"],
        "containersMatch": (
            original_meta["containers"] == readable_meta["containers"]),
        "containersOriginal": original_meta["containers"],
        "containersReadable": readable_meta["containers"],
        "conditionModeOriginal": original_meta["conditionMode"],
        "conditionModeReadable": readable_meta["conditionMode"],
        "rendererOriginal": original_meta["renderer"],
        "rendererReadable": readable_meta["renderer"],
        "orientationOriginal": original_meta["orientation"],
        "orientationReadable": readable_meta["orientation"],
        "paletteMatch": palette_match,
        "rawPixelMatch": raw_match,
        "changedPixels": changed,
        "totalPixels": original_meta["width"] * original_meta["height"],
        "maximumChannelDelta": maximum_delta,
        "totalChannelDelta": total_delta,
        "originalSha256": hashlib.sha256(original_rgb).hexdigest(),
        "readableSha256": hashlib.sha256(readable_rgb).hexdigest(),
        "match": palette_match and changed == 0,
    }
    if args.output_dir is not None:
        save_images(
            args.output_dir, original_meta, original_rgb,
            readable_meta, readable_rgb)
    if args.json or not result["match"]:
        print(json.dumps(result, indent=2))
    else:
        print(
            f"PASS: {result['totalPixels']} surface pixels and palette match")
    return 0 if result["match"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
