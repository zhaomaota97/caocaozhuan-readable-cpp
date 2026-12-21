const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x1b88);
const unitBase = moduleBase.add(0x4b2c50 - 0x400000);
const flags4240 = moduleBase.add(0x4b4240 - 0x400000);
const coordinate4244 = moduleBase.add(0x4b4244 - 0x400000);
const cursor48 = moduleBase.add(0x4b4248 - 0x400000);
const edge4234 = moduleBase.add(0x4b4234 - 0x400000);
const selected5dd8 = moduleBase.add(0x4b5dd8 - 0x400000);
const gameWindow = moduleBase.add(0x4b6a68 - 0x400000);
const secondaryWindow = moduleBase.add(0x4b7508 - 0x400000);
let current = null;
let trace = "";

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex2(value) {
  return (value & 0xff).toString(16).toLowerCase().padStart(2, "0");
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

function nextOrLast(values, index) {
  if (!values || values.length === 0) return 0;
  const selected = values[Math.min(index, values.length - 1)];
  return selected >>> 0;
}

function advance(index, values) {
  return values && index + 1 < values.length ? index + 1 : index;
}

function unitIndexFromPointer(pointer) {
  return (pointer.sub(unitBase).toInt32() / 0x24) & 0xff;
}

const initializeEntry = new NativeCallback(pointer => {
  trace += pointer.equals(coordinate4244) ? "init:static;" : "init:scratch;";
  return pointer;
}, "pointer", ["pointer"], "mscdecl");
const exitEntry = new NativeCallback(callback => {
  trace += callback === 0x4544ce ? "exit:4544ce;" : "exit:other;";
  return 0;
}, "int", ["uint"], "mscdecl");
const sendMessageEntry = new NativeCallback((window, message, wparam, lparam) => {
  trace += "send:" + window.toUInt32() + ":" + message + ":" +
      wparam.toUInt32() + ":" + lparam.toInt32() + ";";
  return 0;
}, "int", ["pointer", "uint", "pointer", "pointer"], "stdcall");
const refreshStateEntry = new NativeCallback(() => {
  trace += "refresh-state;";
}, "void", ["pointer"], "mscdecl");
const refreshCursorEntry = new NativeCallback(() => {
  trace += "refresh-cursor;";
}, "void", ["pointer"], "mscdecl");
const updateCursorEntry = new NativeCallback(() => {
  const values = current.coordinates;
  if (values.length !== 0) {
    const value = values[Math.min(current.coordinateIndex, values.length - 1)];
    current.cursor[0] = value[0] & 0xff;
    current.cursor[1] = value[1] & 0xff;
  } else {
    current.cursor[0] = 0xff;
    current.cursor[1] = 0xff;
  }
  current.coordinateIndex = advance(current.coordinateIndex, values);
  cursor48.writeU8(current.cursor[0]);
  cursor48.add(1).writeU8(current.cursor[1]);
  trace += "update:" + hex2(current.cursor[0]) + ":" +
      hex2(current.cursor[1]) + ";";
  return ptr(cursor48);
}, "pointer", ["pointer"], "mscdecl");
const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  trace += "copy:" + hex2(source.readU8()) + ":" +
      hex2(source.add(1).readU8()) + ";";
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const occupantEntry = new NativeCallback(coordinate => {
  const value = nextOrLast(current.occupants, current.occupantIndex) & 0xff;
  current.occupantIndex = advance(current.occupantIndex, current.occupants);
  trace += "occupant:" + hex2(coordinate.readU8()) + ":" +
      hex2(coordinate.add(1).readU8()) + ":" + hex2(value) + ";";
  return value;
}, "uchar", ["pointer"], "mscdecl");
const interactionEntry = new NativeCallback(() => {
  const value = nextOrLast(current.interactions, current.interactionIndex);
  current.interactionIndex = advance(current.interactionIndex, current.interactions);
  trace += "query:" + value + ";";
  return value;
}, "uint", [], "mscdecl");
const pumpEntry = new NativeCallback(() => {
  trace += "pump;";
}, "void", [], "mscdecl");
const mapStateEntry = new NativeCallback(() => {
  const value = nextOrLast(current.mapStates, current.mapStateIndex);
  current.mapStateIndex = advance(current.mapStateIndex, current.mapStates);
  trace += "map-state:" + value + ";";
  return value;
}, "int", ["pointer"], "mscdecl");
const timingEntry = new NativeCallback(() => {
  const value = nextOrLast(current.timing, current.timingIndex);
  current.timingIndex = advance(current.timingIndex, current.timing);
  trace += "timing:" + value + ";";
  return value;
}, "int", ["pointer"], "mscdecl");
const incrementEntry = new NativeCallback(() => {
  trace += "increment;";
}, "void", ["pointer"], "mscdecl");
const refreshMapEntry = new NativeCallback(() => {
  trace += "refresh-map;";
}, "void", ["pointer"], "mscdecl");
const delayEntry = new NativeCallback(amount => {
  trace += "delay:" + amount + ";";
}, "void", ["int"], "mscdecl");

const configurationEntry = new NativeCallback(record => {
  const index = unitIndexFromPointer(record);
  trace += "config:" + hex2(index) + ";";
  return current.configurations[index] & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const lookupEntry = new NativeCallback((_object, offset, first, count) => {
  trace += "lookup:" + offset + ":" + first + ":" + count + ";";
  const value = nextOrLast(current.cells, current.cellIndex) & 0xff;
  current.cellIndex = advance(current.cellIndex, current.cells);
  cellAddress.writeU8(value);
  return ptr(current.cellAddress);
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const resetPanelEntry = new NativeCallback(record => {
  trace += "reset:" + hex2(unitIndexFromPointer(record)) + ";";
}, "void", ["pointer"], "mscdecl");
const renderPanelEntry = new NativeCallback((record, mode, unit, selected) => {
  trace += "render:" + hex2(unitIndexFromPointer(record)) + ":" +
      hex2(mode) + ":" + hex2(unit) + ":" + hex2(selected) + ";";
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");
const unitFlagEntry = new NativeCallback(record => {
  const index = unitIndexFromPointer(record);
  const value = current.unitGroups[index] & 0xff;
  trace += "flag:" + hex2(index) + ":" + hex2(value) + ";";
  return value;
}, "uint", ["pointer"], "mscdecl");
const visibleEntry = new NativeCallback(window => {
  trace += "visible:" + window.toUInt32() + ";";
  return current.visible & 0xff;
}, "int", ["pointer"], "stdcall");
const identityEntry = new NativeCallback(record => {
  const index = unitIndexFromPointer(record);
  const value = current.identities[index] >>> 0;
  trace += "identity:" + hex2(index) + ":" + value + ";";
  return value;
}, "uint", ["pointer"], "mscdecl");
const selectIdentityEntry = new NativeCallback(identity => {
  trace += "select:" + (identity >>> 0) + ";";
}, "void", ["uint"], "mscdecl");

const initializeWrapper = makeThiscallCallbackWrapper(initializeEntry, 0, 0);
const refreshStateWrapper = makeThiscallCallbackWrapper(refreshStateEntry, 0, 0);
const refreshCursorWrapper = makeThiscallCallbackWrapper(refreshCursorEntry, 0, 0);
const updateCursorWrapper = makeThiscallCallbackWrapper(updateCursorEntry, 0, 0);
const copyWrapper = makeThiscallCallbackWrapper(copyEntry, 1, 1);
const mapStateWrapper = makeThiscallCallbackWrapper(mapStateEntry, 0, 0);
const timingWrapper = makeThiscallCallbackWrapper(timingEntry, 0, 0);
const incrementWrapper = makeThiscallCallbackWrapper(incrementEntry, 0, 0);
const refreshMapWrapper = makeThiscallCallbackWrapper(refreshMapEntry, 0, 0);
const configurationWrapper = makeThiscallCallbackWrapper(configurationEntry, 0, 0);
const lookupWrapper = makeThiscallCallbackWrapper(lookupEntry, 3, 3);
const resetPanelWrapper = makeThiscallCallbackWrapper(resetPanelEntry, 0, 0);
const renderPanelWrapper = makeThiscallCallbackWrapper(renderPanelEntry, 3, 3);
const unitFlagWrapper = makeThiscallCallbackWrapper(unitFlagEntry, 0, 0);
const identityWrapper = makeThiscallCallbackWrapper(identityEntry, 0, 0);

keepAlive.push(initializeEntry, exitEntry, sendMessageEntry, refreshStateEntry,
    refreshCursorEntry, updateCursorEntry, copyEntry, occupantEntry,
    interactionEntry, pumpEntry, mapStateEntry, timingEntry, incrementEntry,
    refreshMapEntry, delayEntry, configurationEntry, lookupEntry,
    resetPanelEntry, renderPanelEntry, unitFlagEntry, visibleEntry,
    identityEntry, selectIdentityEntry, initializeWrapper,
    refreshStateWrapper, refreshCursorWrapper, updateCursorWrapper,
    copyWrapper, mapStateWrapper, timingWrapper, incrementWrapper,
    refreshMapWrapper, configurationWrapper, lookupWrapper,
    resetPanelWrapper, renderPanelWrapper, unitFlagWrapper, identityWrapper);

const cellAddress = Memory.alloc(4);
keepAlive.push(cellAddress);

muteNativeAudioImports();
Interceptor.replace(address(0x45f710), initializeWrapper);
Interceptor.replace(address(0x481100), exitEntry);
Interceptor.replace(address(0x453e32), refreshStateWrapper);
Interceptor.replace(address(0x453ea8), refreshCursorWrapper);
Interceptor.replace(address(0x454003), updateCursorWrapper);
Interceptor.replace(address(0x4065a0), copyWrapper);
Interceptor.replace(address(0x435884), occupantEntry);
Interceptor.replace(address(0x42c56b), interactionEntry);
Interceptor.replace(address(0x47eac4), pumpEntry);
Interceptor.replace(address(0x454709), mapStateWrapper);
Interceptor.replace(address(0x42f7f0), timingWrapper);
Interceptor.replace(address(0x406730), incrementWrapper);
Interceptor.replace(address(0x453b13), refreshMapWrapper);
Interceptor.replace(address(0x42c4cb), delayEntry);
Interceptor.replace(address(0x418c90), configurationWrapper);
Interceptor.replace(address(0x47fa40), lookupWrapper);
Interceptor.replace(address(0x44049e), resetPanelWrapper);
Interceptor.replace(address(0x4404bd), renderPanelWrapper);
Interceptor.replace(address(0x406710), unitFlagWrapper);
Interceptor.replace(address(0x45f670), identityWrapper);
Interceptor.replace(address(0x479795), selectIdentityEntry);
address(0x4862f4).writePointer(sendMessageEntry);
address(0x4862c8).writePointer(visibleEntry);

const selectInteraction = new NativeFunction(
    address(0x4541a9), "pointer",
    ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(selectInteraction);
Interceptor.flush();

function resetVectorState(vector) {
  current = vector;
  trace = "";
  current.interactionIndex = 0;
  current.timingIndex = 0;
  current.coordinateIndex = 0;
  current.occupantIndex = 0;
  current.cellIndex = 0;
  current.mapStateIndex = 0;
  current.cursor = [0xff, 0xff];
  current.cell = [0, 0, 0, 0];
  current.cursorAddress = cursor48;
  current.cellAddress = cellAddress;
  object.writeByteArray(new Array(0x1b88).fill(0));
  unitBase.writeByteArray(new Array(0x24 * 0x73).fill(0));
  flags4240.writeU8(vector.initializationFlags & 0xff);
  coordinate4244.writeU8(vector.coordinateX & 0xff);
  coordinate4244.add(1).writeU8(vector.coordinateY & 0xff);
  edge4234.writeU8(vector.edgeState & 0xff);
  selected5dd8.writeU8(vector.unitIndex & 0xff);
  gameWindow.writeU32(0x12345678);
  secondaryWindow.writeU32(0x87654321);
  address(0x4b422c).writeU16(0x140a);
  cursor48.writeU8(0xff);
  cursor48.add(1).writeU8(0xff);
  cellAddress.writeU32(0);
}

function snapshot(vector) {
  resetVectorState(vector);
  try {
    const returned = selectInteraction(object, vector.mode & 0xff,
        vector.selectedIndex & 0xff);
    let output = "name=" + vector.name + " trace=" + trace +
        " state=" + hex2(returned.readU8()) + ":" +
        hex2(returned.add(1).readU8()) + " flags=" +
        hex2(flags4240.readU8()) + " edge=" + hex2(edge4234.readU8()) +
        " unit=" + hex2(selected5dd8.readU8());
    if (!returned.equals(coordinate4244)) output += " return-mismatch;";
    return output;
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
