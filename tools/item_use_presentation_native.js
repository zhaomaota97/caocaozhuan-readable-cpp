const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const imagePointer = 0x20004000;
const keepAlive = [];
let current = null;
let events = "";
let actionRecord = null;
let itemRecord = null;
let classRecord = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return (typeof value === "number" ? value : value.toUInt32()) >>> 0;
}
function hex(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function preferredVa(pointer) {
  if (pointer === null) return 0;
  return (pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0;
}
function pointerEquals(pointer, value) {
  return pointer !== null && pointer.equals(address(value));
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva);;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0;; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallWrapper(callback, stackCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (stackCount === 0) code.push(0xc3);
  else code.push(0xc2, stackCount * 4, 0);
  const stub = Memory.alloc(96);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function replaceThis(va, callback, stackCount) {
  Interceptor.replace(address(va),
                      makeThiscallWrapper(callback, stackCount));
}

function sourceName(pointer) {
  const va = preferredVa(pointer);
  if (va === 0x486b00) return "MAP";
  if (va === 0x486ae0) return "PHYSICAL";
  if (va === 0x486af0) return "MAGIC";
  return "UNKNOWN";
}

function formatName(pointer) {
  const va = preferredVa(pointer);
  if (va === 0x48b194) return "AVAILABILITY";
  if (va === 0x48b19c) return "ITEM_SUFFIX";
  if (va === 0x48b1a4) return "GRADE";
  if (va === 0x48b1ac) return "LEVEL";
  return pointer === null ? "NULL" : pointer.readAnsiString();
}

function writeAscii(pointer, text) {
  pointer.writeByteArray(Array.from(text).map(ch => ch.charCodeAt(0))
      .concat([0]));
}

function hashBytes(pointer, size) {
  let hash = 0x811C9DC5;
  for (let index = 0; index < size; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}

muteNativeAudioImports();

const drawTextCallback = new NativeCallback((_surface, format, argument) => {
  const name = formatName(format);
  const formattedArgument = name === "AVAILABILITY" || name === "GRADE" ||
      name === "LEVEL" ? argument : 0;
  event("text:" + name + ":" + hex(formattedArgument));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

const constructCallback = new NativeCallback(record => {
  actionRecord = record;
  event("construct");
  return record;
}, "pointer", ["pointer"], "mscdecl");

const destroyCallback = new NativeCallback(record => {
  event("destroy:" + (record.equals(actionRecord) ? "1" : "0"));
  return 0xABCD1234;
}, "uint", ["pointer"], "mscdecl");

const decodeCallback = new NativeCallback((resource, index, output) => {
  event("decode:resource=" + (resource.equals(actionRecord) ? "1" : "0") +
        ":index=" + hex(index) + ":output=" + hex(imagePointer));
  return 0x900;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");

const moveCallback = new NativeCallback((_layout, x, y) => {
  event("move:" + hex(x) + ":" + hex(y));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const surfaceCallback = new NativeCallback((state, color, tail) => {
  event("surface:" + hex(state) + ":" + hex(color) + ":" + hex(tail));
}, "void", ["uint", "uint", "uint"], "mscdecl");

const dataCallback = new NativeCallback((_container, offset, first, count) => {
  event("data:004ae4c8:" + hex(offset) + ":" + hex(first) +
        ":" + hex(count));
  return imagePointer;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");

const textStateCallback = new NativeCallback((_layout, value) => {
  event("text-state:" + hex(value));
}, "void", ["pointer", "uint"], "mscdecl");

const textLengthCallback = new NativeCallback(pointer => {
  return pointer.readAnsiString().length;
}, "uint", ["pointer"], "mscdecl");

const availabilityCallback = new NativeCallback((_record, _index) => {
  return current.availability & 0xff;
}, "uint", ["pointer", "uint"], "mscdecl");

const waitTimingCallback = new NativeCallback(() => {
  event("wait-timing");
}, "void", [], "mscdecl");

const copyStringCallback = new NativeCallback((destination, source) => {
  const name = sourceName(source);
  event("copy:" + name);
  writeAscii(destination, name);
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");

const conditionClassCallback = new NativeCallback(index => {
  event("condition-class:" + hex(index));
  return current.condition;
}, "uint", ["uint"], "mscdecl");

const soundCallback = new NativeCallback((_state, sound, restart) => {
  event("sound:004b69b0:" + hex(sound) + ":" + hex(restart));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const scaledCallback = new NativeCallback((_record, count) => {
  const signedByte = count & 0x80 ? (count & 0xff) - 0x100 : count & 0xff;
  event("scaled:" + hex(signedByte));
  return (current.availability + signedByte) & 0xff;
}, "uint", ["pointer", "int"], "mscdecl");

const releaseFrameCallback = new NativeCallback(() => {
  event("release-frame");
}, "void", [], "mscdecl");

const topLayerCallback = new NativeCallback(() => {
  event("top-layer");
}, "void", [], "mscdecl");

const configCallback = new NativeCallback(() => {
  return current.config !== 0 ? 1 : 0;
}, "int", [], "mscdecl");

const openCallback = new NativeCallback((_resource, path) => {
  event("open:" + path.readUtf8String());
  return 1;
}, "int", ["pointer", "pointer"], "mscdecl");

const retainFrameCallback = new NativeCallback(() => {
  event("retain-frame");
}, "void", [], "mscdecl");

const nondigitCallback = new NativeCallback(() => {
  event("nondigits");
  return itemRecord.add(0x37);
}, "pointer", [], "mscdecl");

const classSelectCallback = new NativeCallback((_record, _index) => {
  return current.classIndex & 0xff;
}, "uint", ["pointer", "uint"], "mscdecl");

const dialogCallback = new NativeCallback(
    (_dialog, x, y, width, height, style) => {
  event("dialog:" + hex(x) + ":" + hex(y) + ":" + hex(width) +
        ":" + hex(height) + ":" + hex(style));
}, "void", ["pointer", "uint", "uint", "uint", "uint", "uint"],
   "mscdecl");

const bitmapCallback = new NativeCallback((x, y, width, height) => {
  event("bitmap:" + hex(x) + ":" + hex(y) + ":" + hex(width) +
        ":" + hex(height));
}, "void", ["int", "int", "uint", "int"], "mscdecl");

const actionEventCallback = new NativeCallback((action, code, start, end) => {
  event("action:" + hex(action) + ":" + hex(code) + ":" +
        hex(start) + ":" + hex(end));
}, "void", ["uint", "uint", "uint", "uint"], "mscdecl");

const mapHeightCallback = new NativeCallback(() => current.mapHeight,
    "uint", [], "mscdecl");
const mapWidthCallback = new NativeCallback(() => current.mapWidth,
    "uint", [], "mscdecl");
const identityCallback = new NativeCallback(object => object,
    "pointer", ["pointer"], "mscdecl");

const titleCallback = new NativeCallback((mode, argumentsPointer) => {
  event("title:" + hex(mode) + ":" + hex(preferredVa(argumentsPointer)));
  return 1;
}, "uint", ["uint", "pointer"], "mscdecl");

const closeResourceCallback = new NativeCallback(() => {
  event("close-resource");
  return 1;
}, "uint", [], "mscdecl");

const cursorHoldCallback = new NativeCallback(amount => {
  event("cursor-hold:" + hex(amount));
}, "void", ["int"], "mscdecl");

const deadlineCallback = new NativeCallback((_timing, amount) => {
  event("deadline:" + hex(amount));
}, "void", ["pointer", "uint"], "mscdecl");

Interceptor.replace(address(0x40faa0), drawTextCallback);
replaceThis(0x4032b0, constructCallback, 0);
replaceThis(0x4032d0, destroyCallback, 0);
replaceThis(0x41fc89, decodeCallback, 2);
replaceThis(0x40ebd7, moveCallback, 2);
Interceptor.replace(address(0x47d1f1), surfaceCallback);
replaceThis(0x47fa40, dataCallback, 3);
replaceThis(0x40ec84, textStateCallback, 1);
Interceptor.replace(address(0x47fc5a), textLengthCallback);
replaceThis(0x4095e0, availabilityCallback, 1);
Interceptor.replace(address(0x42c4e0), waitTimingCallback);
Interceptor.replace(address(0x481190), copyStringCallback);
Interceptor.replace(address(0x40681a), conditionClassCallback);
replaceThis(0x47467a, soundCallback, 2);
replaceThis(0x40c674, scaledCallback, 1);
Interceptor.replace(address(0x41e5f6), releaseFrameCallback);
replaceThis(0x473623, topLayerCallback, 0);
Interceptor.replace(address(0x40b922), configCallback);
replaceThis(0x41fb35, openCallback, 1);
Interceptor.replace(address(0x41e5db), retainFrameCallback);
replaceThis(0x407757, nondigitCallback, 0);
replaceThis(0x4065f0, classSelectCallback, 1);
replaceThis(0x4735bb, dialogCallback, 5);
Interceptor.replace(address(0x47e09b), bitmapCallback);
Interceptor.replace(address(0x45778f), actionEventCallback);
replaceThis(0x455e6b, mapHeightCallback, 0);
replaceThis(0x455e44, mapWidthCallback, 0);
replaceThis(0x45f710, identityCallback, 0);
Interceptor.replace(address(0x42f699), titleCallback);
replaceThis(0x4192c5, closeResourceCallback, 0);
Interceptor.replace(address(0x42c646), cursorHoldCallback);
replaceThis(0x403340, deadlineCallback, 1);
replaceThis(0x40ed36, textStateCallback, 1);
replaceThis(0x40ed0a, textStateCallback, 1);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x4083ef), "void", ["pointer", "uint", "uint"],
    "thiscall");
keepAlive.push(invoke);

function snapshot(vector) {
  current = vector;
  events = "";
  actionRecord = null;
  itemRecord = Memory.alloc(0x48);
  itemRecord.writeByteArray(Array(0x48).fill(0));
  classRecord = address(0x4a1140 + vector.classIndex * 0x19);
  Memory.protect(classRecord, 0x19, "rw-");
  classRecord.writeByteArray(Array(0x19).fill(0));
  writeAscii(classRecord, "CLASS NAME");
  if (vector.item < 0x200) {
    itemRecord = address(0x4a1b68 + vector.item * 0x48);
    Memory.protect(itemRecord, 0x48, "rw-");
    itemRecord.writeByteArray(Array(0x48).fill(0));
    writeAscii(itemRecord.add(8), "111ITEM NAME");
    writeAscii(itemRecord.add(0x37), "ITEM NAME");
    itemRecord.add(0x2e).writeU8(vector.classIndex & 0xff);
    itemRecord.add(0x2f).writeU8(vector.availability & 0xff);
    itemRecord.add(0x31).writeU8(vector.classIndex & 0xff);
    itemRecord.add(0x32).writeU8(vector.availability & 0xff);
  }
  invoke(address(0x4b5df0), vector.item, vector.variant);
  const itemState = vector.item < 0x200 ? hashBytes(itemRecord, 0x48) : 0x6aefde65;
  const classState = hashBytes(classRecord, 0x19);
  return "events=" + hex(hashBytes(Memory.alloc(0), 0)) + " state=" +
      hex(itemState) + ":" + hex(classState);
}

try {
  const rows = [];
  const rawEvents = [];
  for (const vector of vectors) {
    let row;
    try {
      current = vector;
      events = "";
      actionRecord = null;
      itemRecord = Memory.alloc(0x48);
      itemRecord.writeByteArray(Array(0x48).fill(0));
      classRecord = address(0x4a1140 + vector.classIndex * 0x19);
      Memory.protect(classRecord, 0x19, "rw-");
      classRecord.writeByteArray(Array(0x19).fill(0));
      writeAscii(classRecord, "CLASS NAME");
      if (vector.item < 0x200) {
        itemRecord = address(0x4a1b68 + vector.item * 0x48);
        Memory.protect(itemRecord, 0x48, "rw-");
        itemRecord.writeByteArray(Array(0x48).fill(0));
        writeAscii(itemRecord.add(8), "111ITEM NAME");
        writeAscii(itemRecord.add(0x37), "ITEM NAME");
        itemRecord.add(0x2e).writeU8(vector.classIndex & 0xff);
        itemRecord.add(0x2f).writeU8(vector.availability & 0xff);
        itemRecord.add(0x31).writeU8(vector.classIndex & 0xff);
        itemRecord.add(0x32).writeU8(vector.availability & 0xff);
      }
      invoke(address(0x4b5df0), vector.item, vector.variant);
      const itemState = vector.item < 0x200 ? hashBytes(itemRecord, 0x48) : 0x6aefde65;
      const classState = hashBytes(classRecord, 0x19);
      const eventBuffer = Memory.allocUtf8String(events);
      row = "events=" + hex(hashBytes(eventBuffer, events.length)) +
          " state=" + hex(itemState) + ":" + hex(classState);
    } catch (error) {
      row = "error=" + String(error);
    }
    rows.push(row);
    rawEvents.push(events);
  }
  send({done: true, rows: rows, events: rawEvents});
} catch (error) {
  send({error: String(error)});
}
