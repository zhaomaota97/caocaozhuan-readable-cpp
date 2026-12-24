const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const unitBaseVa = 0x4b2c50;
const unitBase = moduleBase.add(unitBaseVa - 0x400000);
const object = Memory.alloc(0x2d0);
const frame = Memory.alloc(0x2d00);
const frameSize = 0x2d00;
const keepAlive = [];
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) { return value >>> 0; }
function hex(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function frameTag(pointer) {
  const delta = pointer.sub(frame).toUInt32();
  if (delta < frameSize) return "frame+" + hex(delta);
  return hex(pointer.toUInt32());
}
function recordId(pointer) {
  return Math.floor(pointer.sub(unitBase).toUInt32() / 0x24);
}
function sequenceIndex(pointer) {
  const id = recordId(pointer);
  const index = current.links.findIndex(value => value === id);
  return index < 0 ? id : index;
}
function valueAt(pointer, values) {
  const index = sequenceIndex(pointer);
  if (index >= values.length) throw new Error("missing vector value " + index);
  return values[index];
}
function hashBytes(pointer, size) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < size; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}

const resetResource = new NativeCallback(function() {
  event("reset:resource");
  return this.context.ecx;
}, "pointer", [], "stdcall");

const openResource = new NativeCallback(function(path) {
  event("open:" + path.readUtf8String());
  return 1;
}, "uint8", ["pointer"], "stdcall");

const decodeResource = new NativeCallback(function(index, output) {
  output.writeU8((index ^ 0x5a) & 0xff);
  event("decode:" + hex(index) + ":" + frameTag(output));
  return 1;
}, "uint", ["int", "pointer"], "stdcall");

const closeResource = new NativeCallback(function() {
  event("close-resource");
  return 1;
}, "uint", [], "stdcall");

const releaseResource = new NativeCallback(function() {
  event("release-resource");
  return 1;
}, "uint", [], "stdcall");

const actionIcon = new NativeCallback(function(selector) {
  const record = this.context.ecx;
  const index = sequenceIndex(record);
  const icon = current.icons[index];
  event("icon:" + hex(index) + ":" + hex(selector) + ":" + hex(icon));
  return icon;
}, "uint8", ["uint"], "stdcall");

const recordState = new NativeCallback(function() {
  const record = this.context.ecx;
  const index = sequenceIndex(record);
  const state = current.states[index];
  event("state:" + hex(index) + ":" + hex(state));
  return state;
}, "uint8", [], "stdcall");

const recordMask = new NativeCallback(function(mask) {
  const record = this.context.ecx;
  const index = sequenceIndex(record);
  const result = (current.masks[index] & mask) !== 0 ? 1 : 0;
  event("mask:" + hex(index) + ":" + hex(mask) + ":" + hex(result));
  return result;
}, "uint", ["uint"], "stdcall");

const shade = new NativeCallback(function(pixels, width, height, amount) {
  pixels.writeU8(pixels.readU8() ^ 0x5a);
  event("shade:" + frameTag(pixels) + ":" + hex(width) + ":" +
        hex(height) + ":" + hex(amount));
}, "void", ["pointer", "int", "int", "uint"], "mscdecl");

const copyPrefix = new NativeCallback(function(source) {
  const destination = this.context.ecx;
  destination.writeU16(source.readU16());
  const delta = source.sub(unitBase).toUInt32();
  if (delta < 0x74 * 0x24) {
    const id = Math.floor(delta / 0x24);
    const index = current.links.findIndex(value => value === id);
    event("prefix:" + hex(index < 0 ? id : index) + ":" +
          hex(source.readU16()));
  } else {
    event("prefix:relative:" + hex(source.readU16()));
  }
  return destination;
}, "pointer", ["pointer"], "stdcall");

const tileOrigin = new NativeCallback(function(packed) {
  const x = (0x100 + packed) >>> 0;
  const y = (0x200 + packed * 2) >>> 0;
  event("origin:" + hex(packed) + ":" + hex(x) + ":" + hex(y));
  return BigInt(x) | (BigInt(y) << 32n);
}, "uint64", ["uint16"], "mscdecl");

const relativeTile = new NativeCallback(function(output, packed) {
  const result = (packed ^ 0x1f3) & 0xffff;
  output.writeU16(result);
  event("relative:" + hex(packed) + ":" + hex(result));
  return output;
}, "pointer", ["pointer", "uint"], "mscdecl");

const retainFrame = new NativeCallback(function() {
  event("retain-frame");
}, "void", [], "mscdecl");

const drawTile = new NativeCallback(function(x, y) {
  event("draw-tile:" + hex(x) + ":" + hex(y));
}, "void", ["int", "int"], "mscdecl");

const renderImage = new NativeCallback(function(
    x, y, width, height, unit, pixels) {
  const unitLow = Number(unit) & 0xff;
  event("render:" + hex(x) + ":" + hex(y) + ":" + hex(width) + ":" +
        hex(height) + ":" + hex(unitLow) + ":" + frameTag(pixels));
}, "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");

const drawCoordinate = new NativeCallback(function(
    unit, value, color, shadow) {
  event("label:" + hex(unit) + ":" + hex(value) + ":" + hex(color) + ":" +
        hex(shadow));
}, "void", ["uint", "uint", "uint8", "uint8"], "mscdecl");

const releaseFrame = new NativeCallback(function() {
  event("release-frame");
}, "void", [], "mscdecl");

const reverseRows = new NativeCallback(function(width, rows, source, target) {
  event("reverse:" + hex(width) + ":" + hex(rows) + ":" + frameTag(source) +
        ":" + frameTag(target));
}, "void", ["uint16", "int", "pointer", "pointer"], "mscdecl");

const replacements = [
  [0x4032b0, resetResource], [0x41fb35, openResource],
  [0x41fc89, decodeResource], [0x4192c5, closeResource],
  [0x4032d0, releaseResource], [0x43fc48, actionIcon],
  [0x43e320, recordState], [0x425af0, recordMask],
  [0x430480, shade], [0x4065a0, copyPrefix],
  [0x44fa7e, tileOrigin], [0x44fa1f, relativeTile],
  [0x41e5db, retainFrame], [0x4036f9, drawTile],
  [0x45137c, renderImage], [0x44faf1, drawCoordinate],
  [0x41e5f6, releaseFrame], [0x41ee53, reverseRows],
];
for (const [va, callback] of replacements) {
  keepAlive.push(callback);
  Interceptor.replace(address(va), callback);
}
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x421f04), "void", ["pointer", "uint", "pointer", "uint"],
    "thiscall");
keepAlive.push(invoke);

try {
  const rows = [];
  const rawEvents = [];
  for (const vector of vectors) {
    current = vector;
    events = "";
    object.writeByteArray(new Array(0x2d0).fill(0));
    frame.writeByteArray(new Array(frameSize).fill(0));
    object.add(0x254).writeU8(vector.selected);
    for (let index = 0; index < vector.links.length; index += 1) {
      const linked = vector.links[index];
      object.add(0x0d + index).writeU8(linked);
      object.add(0x255 + index).writeU8(vector.flags[index]);
      object.add(0x84 + index * 4).writeS32(vector.offsets[index]);
      if (linked !== 0xff) {
        const record = unitBase.add(linked * 0x24);
        record.writeByteArray(new Array(0x24).fill(0));
        record.add(6).writeU8(0x20 + index);
        record.add(7).writeU8(0x40 + index);
      }
    }
    invoke(object, vector.character, frame, vector.frameSelector);
    const row = "name=" + vector.name + " frame=" + hex(hashBytes(frame, frameSize)) +
        " events=" + events;
    rows.push(row);
    rawEvents.push(events);
  }
  send({done: true, rows: rows, events: rawEvents});
} catch (error) {
  send({error: String(error)});
}
