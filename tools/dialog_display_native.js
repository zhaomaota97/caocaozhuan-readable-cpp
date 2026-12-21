const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actionTable = 0x004a1b68;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

function replaceImport(dllName, importedName, replacement) {
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const imported = moduleBase.add(thunk + 2).readUtf8String();
      if (imported === importedName) {
        target.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
  throw new Error("import not found: " + dllName + "!" + importedName);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, "rw-");
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount,
                                  cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function installThiscall(addressValue, callback, argumentsCount) {
  Interceptor.replace(address(addressValue), makeThiscallCallbackWrapper(
      callback, argumentsCount, argumentsCount));
}

function installCdecl(addressValue, callback, argumentsCount) {
  Interceptor.replace(address(addressValue), makeCdeclCallbackWrapper(
      callback, argumentsCount, 0));
}

function recordPointer(vector) {
  return actionTable + (vector.actionIndex >>> 0) * 0x48;
}

function label(pointer) {
  if (pointer === null) return "00000000";
  if (pointer.isNull()) return "00000000";
  const value = pointer.toUInt32();
  if (current === null) return hex32(value);
  if (value === current.record) return "record";
  if (value === current.identity) return "identity";
  if (value >= 0x004b2c50 && value < 0x004b2c50 + 0x73 * 0x24 &&
      (value - 0x004b2c50) % 0x24 === 0) {
    return "unit:" + hex8((value - 0x004b2c50) / 0x24);
  }
  if (pointer.equals(current.text)) return "text";
  if (pointer.equals(current.coordinate)) return "coordinate";
  if (pointer.equals(current.metadata)) return "metadata";
  if (pointer.equals(current.resource)) return "resource";
  if (pointer.equals(current.arrow)) return "arrow";
  if (pointer.equals(current.saved)) return "saved";
  if (current.savedPointer !== null && !current.savedPointer.isNull() &&
      pointer.equals(current.savedPointer)) return "saved";
  if (pointer.equals(current.name)) return "name";
  if (value === 0x004b0770) return "action-state";
  if (value === 0x004b6930) return "dialog";
  if (value === 0x00492f38) return "text-cursor";
  if (value === 0x004b4250) return "camera";
  return hex32(value);
}

function transformLabel(pointer) {
  const result = label(pointer);
  return /^[0-9a-f]{8}$/.test(result) ? "arrow" : result;
}

function textPrefix(pointer) {
  const offset = pointer.sub(current.text).toUInt32();
  let result = "";
  for (let index = 0; index < 8; index += 1) {
    const position = offset + index;
    result += hex8(position < current.textLength
        ? current.text.add(position).readU8() : 0);
  }
  return result;
}

muteNativeAudioImports();

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("send:window=" + label(window) + ":message=" + hex32(message) +
        ":wparam=" + hex32(wparam) + ":lparam=" + hex32(lparam));
  return 0;
}, "int", ["pointer", "uint", "uint", "pointer"], "stdcall");
keepAlive.push(sendMessage);
replaceImport("user32.dll", "SendMessageA", sendMessage);

const lookupRecord = new NativeCallback(index => {
  const result = current.lookupNull ? ptr(0) : ptr(current.record);
  event("lookup:index=" + hex32(index) + ":result=" +
        (current.lookupNull ? "null" : "record"));
  return result;
}, "pointer", ["uint"], "mscdecl");
const cameraWidth = new NativeCallback(object => {
  event("camera-width:" + label(object) + ":result=" + hex32(current.width));
  return current.width;
}, "uint", ["pointer"], "mscdecl");
const cameraHeight = new NativeCallback(object => {
  event("camera-height:" + label(object) + ":result=" + hex32(current.height));
  return current.height;
}, "uint", ["pointer"], "mscdecl");
const cameraX = new NativeCallback(object => {
  event("camera-x:" + label(object) + ":result=" + hex32(current.cameraX));
  return current.cameraX;
}, "uint", ["pointer"], "mscdecl");
const cameraY = new NativeCallback(object => {
  event("camera-y:" + label(object) + ":result=" + hex32(current.cameraY));
  return current.cameraY;
}, "uint", ["pointer"], "mscdecl");
const viewportX = new NativeCallback(object => {
  event("viewport-x:" + label(object) + ":result=" + hex32(current.viewportX));
  return current.viewportX;
}, "uint", ["pointer"], "mscdecl");
const viewportY = new NativeCallback(object => {
  event("viewport-y:" + label(object) + ":result=" + hex32(current.viewportY));
  return current.viewportY;
}, "uint", ["pointer"], "mscdecl");
const unitIndex = new NativeCallback(identity => {
  event("unit-index:identity:result=" + hex8(current.unitIndex));
  return current.unitIndex & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const unitState = new NativeCallback(record => {
  event("unit-state:" + label(record) + ":result=" + hex8(current.unitState));
  return current.unitState & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const unitCoordinates = new NativeCallback(record => {
  event("unit-coordinates:" + label(record) + ":result=coordinate");
  return current.coordinate;
}, "pointer", ["pointer"], "mscdecl");
const statusCoordinates = new NativeCallback(record => {
  const result = current.statusNull ? ptr(0) : current.metadata;
  event("status-coordinates:" + label(record) + ":result=" + label(result));
  return result;
}, "pointer", ["pointer"], "mscdecl");
const statusClass = new NativeCallback(record => {
  event("status-class:" + label(record) + ":result=" + hex8(current.statusClass));
  return current.statusClass >>> 0;
}, "uint", ["pointer"], "mscdecl");
const globalMode = new NativeCallback(() => {
  event("global-mode:result=" + hex32(current.globalMode));
  return current.globalMode ? 1 : 0;
}, "int", [], "mscdecl");
const fixedZero = new NativeCallback(object => {
  event("fixed-zero:" + label(object) + ":result=" + hex32(current.fixedZero));
  return current.fixedZero ? 1 : 0;
}, "int", ["pointer"], "mscdecl");
const actionMode = new NativeCallback(object => {
  event("action-mode:" + label(object) + ":result=" + hex8(current.actionMode));
  return current.actionMode & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const actionFlags = new NativeCallback(object => {
  event("action-flags:action-state:result=" + hex32(current.actionFlags));
  return current.actionFlags & 0xffff;
}, "uint16", ["pointer"], "mscdecl");
const drain = new NativeCallback(() => event("drain"), "void", [], "mscdecl");
const retain = new NativeCallback(() => event("retain"), "void", [], "mscdecl");
const release = new NativeCallback(() => event("release"), "void", [], "mscdecl");
const textState = new NativeCallback((object, value) => event(
    "text-state:" + hex32(value)),
    "void", ["pointer", "uint"], "mscdecl");
const textTail = new NativeCallback((object, value) => event(
    "text-tail:" + hex32(value)),
    "void", ["pointer", "uint"], "mscdecl");
const textColor = new NativeCallback((object, value) => event(
    "text-color:" + hex32(value)),
    "void", ["pointer", "uint"], "mscdecl");
const moveText = new NativeCallback((object, x, y) => event(
    "move-text:x=" + hex32(x) + ":y=" + hex32(y)),
    "void", ["pointer", "uint", "int"], "mscdecl");
const dialog = new NativeCallback((object, x, y, width, height, style) => event(
    "dialog:" + label(object) + ":x=" + hex32(x) + ":y=" + hex32(y) +
    ":width=" + hex32(width) + ":height=" + hex32(height) +
    ":style=" + hex32(style)),
    "void", ["pointer", "uint", "uint", "uint", "uint", "uint"], "mscdecl");
const background = new NativeCallback((object, x, y, width, height, style, mode) => event(
    "background:" + label(object) + ":x=" + hex32(x) + ":y=" + hex32(y) +
    ":width=" + hex32(width) + ":height=" + hex32(height) +
    ":style=" + hex32(style) + ":mode=" + hex32(mode)),
    "void", ["pointer", "uint", "uint", "uint", "uint", "uint", "uint"],
    "mscdecl");
const topLayer = new NativeCallback(object => event("top-layer:" + label(object)),
                                    "void", ["pointer"], "mscdecl");
const fill = new NativeCallback((x, y, width, height, mode, color) => event(
    "fill:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
    ":height=" + hex32(height) + ":mode=" + hex32(mode) +
    ":color=" + hex32(color)),
    "void", ["int", "int", "int", "int", "int", "uint"], "mscdecl");
const configure = new NativeCallback((state, color, tail) => event(
    "configure:" + hex32(state) + ":" + hex32(color) + ":" + hex32(tail)),
    "void", ["uint", "uint", "uint"], "mscdecl");
const container = new NativeCallback((object, offset, first, count) => {
  event("container:" + label(object) + ":offset=" + hex32(offset) +
        ":first=" + hex32(first) + ":count=" + hex32(count) +
        ":result=resource");
  return current.resource;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const copy = new NativeCallback((source, destination, count) => event(
    "copy:source=" + label(source) + ":destination=" +
    transformLabel(destination) +
    ":count=" + hex32(count)),
    "void", ["pointer", "pointer", "uint"], "mscdecl");
const reverseVertical = new NativeCallback((pixels, width, height) => event(
    "reverse-vertical:" + transformLabel(pixels) + ":" + hex32(width) + ":" +
    hex32(height)), "void", ["pointer", "uint", "uint"], "mscdecl");
const reverseRows = new NativeCallback((width, rows, source, destination) => event(
    "reverse-rows:" + hex32(width) + ":" + hex32(rows) + ":" + label(source) +
    ":" + transformLabel(destination)),
    "void", ["uint16", "int", "pointer", "pointer"], "mscdecl");
const blit = new NativeCallback((x, y, width, height, pixels) => event(
    "blit:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
    ":height=" + hex32(height) + ":pixels=" + transformLabel(pixels)),
    "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, pixels) => {
  current.savedPointer = pixels;
  if (current.function === "map" &&
      (current.unitIndex === 0xff || current.unitState !== 2)) {
    event("capture-unpositioned:width=" + hex32(width) + ":height=" +
          hex32(height) + ":pixels=saved");
    return;
  }
  event("capture:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
        ":height=" + hex32(height) + ":pixels=saved");
},
    "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const recordWidth = new NativeCallback(record => {
  event("record-width:" + label(record) + ":result=" + hex32(current.recordWidth));
  return current.recordWidth | 0;
}, "int", ["pointer"], "mscdecl");
const cachedName = new NativeCallback((x, y, index) => event(
    "cached-name:x=" + hex32(x) + ":y=" + hex32(y) + ":index=" + hex32(index)),
    "void", ["int", "int", "uint"], "mscdecl");
const nondigitName = new NativeCallback(record => {
  event("nondigit-name:" + label(record) + ":result=name");
  return current.name;
}, "pointer", ["pointer"], "mscdecl");
const formatted = new NativeCallback((ignored, format, value) => event(
    "formatted:" + label(ignored) + ":" + label(format) + ":" + label(value)),
    "void", ["pointer", "pointer", "pointer"], "mscdecl");
const renderText = new NativeCallback((x, y, text, interactive) => {
  const consumed = current.consume.length === 0 ? 1 :
      current.consume[current.renderIndex % current.consume.length];
  event("render:x=" + hex32(x) + ":y=" + hex32(y) + ":prefix=" +
        textPrefix(text) + ":interactive=" + hex32(interactive) +
        ":consumed=" + hex32(consumed));
  current.renderIndex += 1;
  return consumed | 0;
}, "int", ["uint", "int", "pointer", "int"], "mscdecl");
const pump = new NativeCallback(object => event("pump:" + label(object)),
                                "void", ["pointer"], "mscdecl");
const delay = new NativeCallback(value => event("delay:" + hex32(value)),
                                 "void", ["int"], "mscdecl");
const hover = new NativeCallback(() => event("hover"), "void", [], "mscdecl");

installCdecl(0x40be60, lookupRecord, 1);
installThiscall(0x455e44, cameraWidth, 0);
installThiscall(0x455e6b, cameraHeight, 0);
installThiscall(0x451a93, cameraX, 0);
installThiscall(0x451aa4, cameraY, 0);
installThiscall(0x451a4f, viewportX, 0);
installThiscall(0x451a60, viewportY, 0);
installThiscall(0x477adc, unitIndex, 0);
installThiscall(0x418c90, unitState, 0);
installThiscall(0x403360, unitCoordinates, 0);
installCdecl(0x4289f8, statusCoordinates, 1);
installCdecl(0x428a69, statusClass, 1);
installCdecl(0x40b922, globalMode, 0);
installThiscall(0x41a0a4, fixedZero, 0);
installThiscall(0x41c330, actionMode, 0);
installCdecl(0x42a910, actionFlags, 1);
installCdecl(0x42c557, drain, 0);
installCdecl(0x41e5db, retain, 0);
installCdecl(0x41e5f6, release, 0);
installThiscall(0x40ed36, textState, 1);
installThiscall(0x40ecbc, textTail, 1);
installThiscall(0x40ec84, textColor, 1);
installThiscall(0x40ebd7, moveText, 2);
installThiscall(0x4735bb, dialog, 5);
installThiscall(0x473202, background, 6);
installThiscall(0x473623, topLayer, 0);
installCdecl(0x41e6a3, fill, 6);
installCdecl(0x47d1f1, configure, 3);
installThiscall(0x47fa40, container, 3);
installCdecl(0x47fcfd, copy, 3);
installCdecl(0x41ed5c, reverseVertical, 3);
installCdecl(0x41ee53, reverseRows, 4);
installCdecl(0x47e09b, blit, 5);
installCdecl(0x47e251, capture, 5);
installThiscall(0x4075a7, recordWidth, 0);
installCdecl(0x41e8e1, cachedName, 3);
installThiscall(0x407757, nondigitName, 0);
installCdecl(0x40faa0, formatted, 3);
installCdecl(0x42c8b0, renderText, 4);
installThiscall(0x426066, pump, 0);
installCdecl(0x42c646, delay, 1);
installCdecl(0x42c733, hover, 0);

const displayMap = new NativeFunction(
    address(0x42cb6d), "uint", ["pointer", "uint", "uint"], "mscdecl");
const displayDialog = new NativeFunction(
    address(0x42d5f1), "uint", ["pointer", "uint", "uint"], "mscdecl");
keepAlive.push(displayMap, displayDialog);
Interceptor.flush();

function snapshot(vector) {
  const text = Memory.alloc(64);
  text.writeByteArray(new Array(64).fill(0));
  for (let index = 0; index < vector.text.length; index += 1)
    text.add(index).writeU8(vector.text[index] & 0xff);
  const coordinate = Memory.alloc(2);
  coordinate.writeU16(vector.coordinate & 0xffff);
  const metadata = Memory.alloc(8);
  metadata.writeU32(vector.statusX);
  metadata.add(4).writeU32(vector.statusY);
  const resource = Memory.alloc(32);
  const arrow = Memory.alloc(0x100);
  const saved = Memory.alloc(0x100);
  const name = Memory.alloc(8);
  name.writeByteArray([0x41, 0x42, 0x43, 0, 0, 0, 0, 0]);
  current = Object.assign({}, vector, {
    text: text,
    textLength: vector.text.length,
    coordinate: coordinate,
    metadata: metadata,
    resource: resource,
    arrow: arrow,
    saved: saved,
    savedPointer: ptr(0),
    name: name,
    record: recordPointer(vector),
    identity: actionTable + (vector.actionIndex >>> 0) * 0x48,
    renderIndex: 0,
  });
  events = "";
  address(0x4b1b20).writeU32(vector.specialPrevMatch ? current.record : 0);
  address(0x48c818).writeU32(vector.initialSpecialFlip >>> 0);
  address(0x4b1b24).writeU32(vector.recordPrevMatch ? current.record : 0);
  address(0x48c81c).writeU32(vector.initialRecordFlip >>> 0);
  let result = 0;
  try {
    result = vector.function === "map"
        ? displayMap(text, vector.actionIndex, vector.flags)
        : displayDialog(text, vector.actionIndex, vector.flags);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
      events + "state=" + hex32(address(0x4b1b20).readU32()) + ":" +
      hex32(address(0x48c818).readU32()) + ":" +
      hex32(address(0x4b1b24).readU32()) + ":" +
      hex32(address(0x48c81c).readU32());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
