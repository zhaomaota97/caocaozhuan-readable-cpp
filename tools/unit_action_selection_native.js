const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x1b88);
const markerStorage = Memory.alloc(0x4000);
const rangeCoordinate = Memory.alloc(2);
const selectionCoordinate = Memory.alloc(2);
const unitBase = moduleBase.add(0x4b2c50 - 0x400000);
const classBase = moduleBase.add(0x4af4c0 - 0x400000);
const mapWidth = moduleBase.add(0x4b422c - 0x400000);
const fallbackAddress = moduleBase.add(0x4b2c28 - 0x400000);
const flagsAddress = moduleBase.add(0x4b4230 - 0x400000);
const selectedUnit = moduleBase.add(0x4b5dd8 - 0x400000);
keepAlive.push(markerStorage, rangeCoordinate, selectionCoordinate);

let current = null;
let trace = "";
let selectionIndex = 0;
let occupantIndex = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}
function hex2(value) {
  return (value & 0xff).toString(16).toLowerCase().padStart(2, "0");
}

function hex32(value) {
  return (value >>> 0).toString(16).toLowerCase().padStart(8, "0");
}

function makeThiscallCallbackWrapper(
    callback, stackArgumentCount, cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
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
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function unitIndexFromPointer(pointer) {
  return (pointer.sub(unitBase).toInt32() / 0x24) & 0xff;
}

const initializeEntry = new NativeCallback(pointer => {
  trace += "init;";
  return pointer;
}, "pointer", ["pointer"], "mscdecl");
const statusEntry = new NativeCallback(pointer => {
  const index = unitIndexFromPointer(pointer);
  const value = index === current.unitIndex ? current.status : 0;
  trace += "status:" + hex2(index) + ":" + hex2(value) + ";";
  return value;
}, "uint", ["pointer"], "mscdecl");
const flagsEntry = new NativeCallback(() => {
  trace += "flags:" + hex2(current.flags) + ";";
  return current.flags;
}, "uint", [], "mscdecl");
const fallbackEntry = new NativeCallback(() => {
  trace += "fallback:" + hex2(current.fallback) + ";";
  return current.fallback;
}, "uint", [], "mscdecl");
const coordinateEntry = new NativeCallback(pointer => {
  trace += "coord:" + hex2(unitIndexFromPointer(pointer)) + ";";
  rangeCoordinate.writeU8(current.rangeX);
  rangeCoordinate.add(1).writeU8(current.rangeY);
  return rangeCoordinate;
}, "pointer", ["pointer"], "mscdecl");
const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  trace += "copy:" + hex2(source.readU8()) + ":" +
      hex2(source.add(1).readU8()) + ";";
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const lookupEntry = new NativeCallback((_container, offset, _first, _count) => {
  trace += "lookup:" + hex32(offset) + ";";
  return markerStorage.add(offset);
}, "pointer", ["pointer", "pointer", "uint"], "mscdecl");
const fillEntry = new NativeCallback((output, count, value) => {
  trace += "fill:" + hex32(count) + ":" + hex2(value) + ";";
  for (let index = 0; index < count; index += 1)
    output.add(index).writeU8(value & 0xff);
  for (let index = 0; index < current.selections.length; index += 1) {
    const selection = current.selections[index];
    const offset = 0x12c0 + selection[0] + selection[1] * current.mapW;
    const marker = index < current.markers.length ? current.markers[index] : 0;
    markerStorage.add(offset).writeU8(marker);
  }
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const expandEntry = new NativeCallback(
    (_record, coordinates, mode, flags, blocked) => {
  trace += "expand:" + hex2(coordinates.readU8()) + ":" +
      hex2(coordinates.add(1).readU8()) + ":" + hex2(mode) + ":" +
      hex2(flags) + ":" + hex2(blocked) + ";";
  return current.expandResult;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
const outlineEntry = new NativeCallback((_state, packed, pattern, center) => {
  // The assembly reloads only CX from the two-byte local coordinate. Its
  // upper half comes from an unspecified live register, while 0x4539DC
  // consumes only the low word. Record the observable coordinate.
  trace += "outline:" + hex32(packed & 0xffff) + ":" + hex2(pattern) + ":" +
      hex2(center) + ";";
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");
const prepareEntry = new NativeCallback(_object => {
  trace += "prepare;";
}, "void", ["pointer"], "mscdecl");
const refreshEntry = new NativeCallback(_object => {
  trace += "refresh;";
}, "void", ["pointer"], "mscdecl");
const titleEntry = new NativeCallback((mode, text) => {
  trace += "title:" + hex32(mode) + ":" + hex32(text.toUInt32()) + ";";
  return 0;
}, "uint", ["uint", "pointer"], "mscdecl");
const specialEntry = new NativeCallback(pointer => {
  trace += "special:" + hex2(unitIndexFromPointer(pointer)) + ":" +
      hex2(current.specialClass) + ";";
  return current.specialClass;
}, "uint", ["pointer"], "mscdecl");
const classEntry = new NativeCallback(pointer => {
  const offset = pointer.sub(classBase).toInt32();
  trace += "class:" + hex32(offset) + ":" + hex2(current.classRecord) + ";";
  return current.classRecord;
}, "uint", ["pointer"], "mscdecl");
const selectEntry = new NativeCallback((_object, mode, selected) => {
  const selection = selectionIndex < current.selections.length
      ? current.selections[selectionIndex] : [0xff, 0xff];
  selectionCoordinate.writeU8(selection[0]);
  selectionCoordinate.add(1).writeU8(selection[1]);
  trace += "select:" + hex2(mode) + ":" + hex2(selected) + ":" +
      hex2(selection[0]) + ":" + hex2(selection[1]) + ";";
  selectionIndex += 1;
  return selectionCoordinate;
}, "pointer", ["pointer", "uint", "uint"], "mscdecl");
const pumpEntry = new NativeCallback(() => {
  trace += "pump;";
}, "void", [], "mscdecl");
const occupantEntry = new NativeCallback(coordinates => {
  const value = occupantIndex < current.occupants.length
      ? current.occupants[occupantIndex] : 0xff;
  trace += "occupant:" + hex2(coordinates.readU8()) + ":" +
      hex2(coordinates.add(1).readU8()) + ":" + hex2(value) + ";";
  occupantIndex += 1;
  return value;
}, "uint", ["pointer"], "mscdecl");
const soundEntry = new NativeCallback((_state, value, restart) => {
  trace += "sound:" + hex2(value) + ":" + hex2(restart) + ";";
}, "void", ["pointer", "int", "int"], "mscdecl");
const groupEntry = new NativeCallback(pointer => {
  const index = unitIndexFromPointer(pointer);
  const value = current.targetGroups[index] || 0;
  trace += "group:" + hex2(index) + ":" + hex2(value) + ";";
  return value;
}, "uint", ["pointer"], "mscdecl");
const waitEntry = new NativeCallback(() => {
  trace += "wait;";
}, "void", [], "mscdecl");
const cursorEntry = new NativeCallback(value => {
  trace += "cursor:" + hex32(value) + ";";
}, "void", ["int"], "mscdecl");

const initializeWrapper = makeThiscallCallbackWrapper(initializeEntry, 0, 0);
const statusWrapper = makeThiscallCallbackWrapper(statusEntry, 0, 0);
const coordinateWrapper = makeThiscallCallbackWrapper(coordinateEntry, 0, 0);
const copyWrapper = makeThiscallCallbackWrapper(copyEntry, 1, 1);
const lookupWrapper = makeThiscallCallbackWrapper(lookupEntry, 3, 3);
const expandWrapper = makeThiscallCallbackWrapper(expandEntry, 4, 4);
const outlineWrapper = makeThiscallCallbackWrapper(outlineEntry, 3, 3);
const prepareWrapper = makeThiscallCallbackWrapper(prepareEntry, 0, 0);
const refreshWrapper = makeThiscallCallbackWrapper(refreshEntry, 0, 0);
const specialWrapper = makeThiscallCallbackWrapper(specialEntry, 0, 0);
const classWrapper = makeThiscallCallbackWrapper(classEntry, 0, 0);
const selectWrapper = makeThiscallCallbackWrapper(selectEntry, 2, 2);
const soundWrapper = makeThiscallCallbackWrapper(soundEntry, 2, 2);
const groupWrapper = makeThiscallCallbackWrapper(groupEntry, 0, 0);
keepAlive.push(initializeEntry, statusEntry, flagsEntry, fallbackEntry,
    coordinateEntry, copyEntry, lookupEntry, fillEntry, expandEntry,
    outlineEntry, prepareEntry, refreshEntry, titleEntry, specialEntry,
    classEntry, selectEntry, pumpEntry, occupantEntry, soundEntry,
    groupEntry, waitEntry, cursorEntry, initializeWrapper, statusWrapper,
    coordinateWrapper, copyWrapper, lookupWrapper, expandWrapper,
    outlineWrapper, prepareWrapper, refreshWrapper, specialWrapper,
    classWrapper, selectWrapper, soundWrapper, groupWrapper);

muteNativeAudioImports();
Interceptor.replace(address(0x45f710), initializeWrapper);
Interceptor.replace(address(0x425ad0), statusWrapper);
Interceptor.replace(address(0x403360), coordinateWrapper);
Interceptor.replace(address(0x4065a0), copyWrapper);
Interceptor.replace(address(0x47fa40), lookupWrapper);
Interceptor.replace(address(0x47fd13), fillEntry);
Interceptor.replace(address(0x436586), expandWrapper);
Interceptor.replace(address(0x4539dc), outlineWrapper);
Interceptor.replace(address(0x45461c), prepareWrapper);
Interceptor.replace(address(0x453b13), refreshWrapper);
Interceptor.replace(address(0x42f699), titleEntry);
Interceptor.replace(address(0x43f917), specialWrapper);
Interceptor.replace(address(0x425b50), classWrapper);
Interceptor.replace(address(0x4541a9), selectWrapper);
Interceptor.replace(address(0x47eac4), pumpEntry);
Interceptor.replace(address(0x435884), occupantEntry);
Interceptor.replace(address(0x47467a), soundWrapper);
Interceptor.replace(address(0x406710), groupWrapper);
Interceptor.replace(address(0x42c600), waitEntry);
Interceptor.replace(address(0x42b81b), cursorEntry);
const selectUnitAction = new NativeFunction(
    address(0x45533d), "uint",
    ["pointer", "uint", "uint", "uint", "uint"], "thiscall");
keepAlive.push(selectUnitAction);
Interceptor.flush();

function resetVectorState(vector) {
  current = vector;
  trace = "";
  selectionIndex = 0;
  occupantIndex = 0;
  markerStorage.writeByteArray(new Array(0x4000).fill(0));
  rangeCoordinate.writeByteArray([0, 0]);
  selectionCoordinate.writeByteArray([0xff, 0xff]);
  object.writeByteArray(new Array(0x1b88).fill(0));
  object.add(0x61).writeU8(0x5a);
  object.add(0x1b78).writeU32(0x000000a5);
  unitBase.writeByteArray(new Array(0x24 * 0x73).fill(0));
  mapWidth.writeU8(vector.mapW & 0xff);
  flagsAddress.writeU8(vector.flags & 0xff);
  fallbackAddress.writeU8(vector.fallback & 0xff);
  selectedUnit.writeU8(0xee);
}

function snapshot(vector) {
  resetVectorState(vector);
  try {
    const result = selectUnitAction(object, vector.unitIndex & 0xff,
        vector.rangeMode & 0xff, vector.interactionMode & 0xff,
        vector.classIndex & 0xff);
    let markers = "";
    for (const selection of vector.selections) {
      const offset = 0x12c0 + selection[0] + selection[1] * vector.mapW;
      markers += hex2(markerStorage.add(offset).readU8());
    }
    return "name=" + vector.name + " trace=" + trace +
        " result=" + hex2(result) + " action=" + hex2(object.add(0x61).readU8()) +
        " interaction=" + hex32(object.add(0x1b78).readU32()) +
        " unit=" + hex2(selectedUnit.readU8()) + " markers=" + markers;
  } catch (error) {
    throw new Error(vector.name + ": " + error + " trace=" + trace);
  }
}

try {
  const rows = [];
  for (const vector of vectors) {
    send({progress: vector.name});
    rows.push(snapshot(vector));
  }
  send({done: true, rows});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
