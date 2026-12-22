const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x280, {lifeTime: "script"});
const layoutStorage = Memory.alloc(12, {lifeTime: "script"});
let current = null;
let readIndex = 0;
let notifyIndex = 0;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function event(text) {
  if (trace.length !== 0) trace += "/";
  trace += text;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importDirectory = ntHeaders.add(20).add(0x68);
  const importRva = importDirectory.readU32();
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}
muteNativeAudioImports();

const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(current.left);
  rectangle.add(4).writeS32(0x11);
  rectangle.add(8).writeS32(current.right);
  rectangle.add(12).writeS32(0x22);
  event("rect:" + hex(current.left, 8) + ":" + hex(current.right, 8));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x1011) {
    const text = lparam.readUtf8String();
    if (text === "No.99") {
      event("measure:number:" + hex(current.numberWidth, 8));
      return current.numberWidth;
    }
    event("measure:level:" + hex(current.levelWidth, 8));
    return current.levelWidth;
  }
  if (message === 0x101b) {
    event("column:" + hex(wparam.toUInt32(), 8) + ":" +
          hex(lparam.add(4).readS32(), 8) + ":" +
          hex(lparam.add(8).readS32(), 8) + ":" +
          lparam.add(12).readPointer().readUtf8String());
    return 1;
  }
  event("send-other:" + hex(message, 8));
  return 0;
}, "int", ["pointer", "uint", "pointer", "pointer"], "stdcall");

function storeImport(rva, callback) {
  keepAlive.push(callback);
  const slot = address(rva);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(callback);
}
storeImport(0x4862ec, getClientRect);
storeImport(0x4862f4, sendMessage);

const assignLayout = new NativeCallback((receiver, count, values) => {
  event("layout:" + hex(count, 2));
  layoutStorage.writeByteArray(Array.from(new Uint8Array(
      values.readByteArray(count * 4))));
  for (let index = 0; index < count; index += 1) {
    event((index === 0 ? "" : ",") + hex(values.add(index * 4).readU32(), 8));
  }
  receiver.add(0x14).writeU8(count);
  receiver.add(0x18).writePointer(layoutStorage);
}, "void", ["pointer", "uint", "pointer"], "thiscall");

const openFile = new NativeCallback((file, path, mode) => {
  event("open:" + path.readUtf8String() + ":" + hex(mode, 4));
  file.writeU32(0x80000000);
  return 1;
}, "uint", ["pointer", "pointer", "uint"], "thiscall");

const readFile = new NativeCallback((file, output, byteCount) => {
  const row = Math.floor(readIndex / 2);
  output.writeByteArray(new Array(byteCount).fill(0));
  if (byteCount === 0x31) {
    const mode = current.modes[row];
    output.writeU8(mode);
    if (mode !== 0) {
      output.add(1).writeU8(row + 1);
      output.add(2).writeU8(current.types[row]);
      output.add(4).writeU8(current.indexes[row]);
      output.add(5).writeUtf8String("A" + row.toString().padStart(2, "0"));
      output.add(0x1b).writeUtf8String("B" + row.toString().padStart(2, "0"));
    }
    event("read:31:" + hex(mode, 2) + hex(current.types[row], 2) +
          hex(current.indexes[row], 2));
  } else if (byteCount === 0x32) {
    const bytes = [];
    for (let index = 0; index < byteCount; index += 1) bytes.push(row + index);
    bytes[2] = current.rounds[row];
    output.writeByteArray(bytes);
    event("read:32:" + hex(bytes[2], 2));
  } else {
    event("read-other:" + hex(byteCount, 8));
  }
  if (file.readU32() === 0) file.writeU32(0x80000000);
  readIndex += 1;
  return byteCount;
}, "uint", ["pointer", "pointer", "uint"], "thiscall");

const closeFile = new NativeCallback((file) => {
  event("close:" + hex(file.readU32(), 8));
  file.writeU32(0);
  return 1;
}, "uint", ["pointer"], "thiscall");

const loadRecord = new NativeCallback((output, recordIndex) => {
  event("record:" + hex(recordIndex, 8));
  const bytes = [];
  for (let index = 0; index < 201; index += 1) {
    bytes.push((recordIndex + index) & 0xff);
  }
  output.writeByteArray(bytes);
}, "void", ["pointer", "uint"], "mscdecl");

const formatText = new NativeCallback((output, format, first, second, round) => {
  const formatAddress = format.toUInt32();
  if (formatAddress === address(0x48b528).toUInt32()) {
    event("format:unused");
    output.writeUtf8String("U");
  } else if (formatAddress === address(0x48b538).toUInt32()) {
    event("format:round:" + first.readUtf8String() + ":" +
          second.readUtf8String() + ":" + hex(round, 8));
    output.writeUtf8String("R");
  } else if (formatAddress === address(0x48b550).toUInt32()) {
    event("format:battle:" + first.readUtf8String() + ":" +
          second.readUtf8String());
    output.writeUtf8String("B");
  } else {
    event("format:generic:" + first.readUtf8String() + ":" +
          second.readUtf8String());
    output.writeUtf8String("G");
  }
  return 1;
}, "int", ["pointer", "pointer", "pointer", "pointer", "uint"], "mscdecl");
storeImport(0x4862c0, formatText);

const initializeImageList = new NativeCallback((receiver) => {
  event("image-list");
}, "void", ["pointer"], "thiscall");

const notifyUpdated = new NativeCallback((receiver) => {
  const value = 0x100 + notifyIndex;
  event("notify:" + hex(value, 8));
  notifyIndex += 1;
  return value;
}, "int", ["pointer"], "thiscall");

const insertItem = new NativeCallback((receiver, item, value) => {
  event("insert:" + hex(item, 8) + ":" + hex(value.toUInt32(), 8));
  return 1;
}, "int", ["pointer", "uint", "pointer"], "thiscall");

const cleanupFile = new NativeCallback((file) => {
  event("cleanup:" + hex(file.readU32(), 8));
  file.writeU32(0);
  return 1;
}, "uint", ["pointer"], "thiscall");

for (const [rva, callback] of [
  [0x463cfb, assignLayout], [0x418f5c, openFile],
  [0x419167, readFile], [0x4192c5, closeFile],
  [0x40bfa4, loadRecord], [0x46436d, initializeImageList],
  [0x41c3c0, notifyUpdated], [0x463d83, insertItem],
  [0x418f49, cleanupFile],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}

const initialize = new NativeFunction(
    address(0x41a518), "void", ["pointer"], "thiscall");
keepAlive.push(initialize);

function snapshot(vector) {
  current = vector;
  readIndex = 0;
  notifyIndex = 0;
  trace = "";
  object.writeByteArray(new Array(0x280).fill(0xcc));
  object.add(0x10).writeU32(0x1234);
  initialize(object);
  const bytes = Array.from(new Uint8Array(object.add(0x50).readByteArray(0x21c)));
  return "case=" + vector.name + " object=" +
      bytes.map(value => hex(value, 2)).join("") +
      " trace=" + trace + " result=00000000";
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
