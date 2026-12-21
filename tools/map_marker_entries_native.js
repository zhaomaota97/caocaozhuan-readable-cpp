const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const state = Memory.alloc(0x1b88);
const position = Memory.alloc(4);
const coordinates = Memory.alloc(2);
const markerBuffer = Memory.alloc(0x640);
keepAlive.push(state, position, coordinates, markerBuffer);
let events = "";
let width = 0;
let height = 0;
let current = null;
let capturingUnitCell = false;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value & 0xff).toString(16).toUpperCase().padStart(2, "0");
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

muteNativeAudioImports();

const clearEntry = new NativeCallback((buffer, count, value) => {
  if (!ptr(buffer).equals(markerBuffer))
    throw new Error("marker buffer address changed");
  if (count !== 0x640 || value !== 0)
    throw new Error("marker buffer clear contract changed");
  events += "clear,";
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const outlineEntry = new NativeCallback((outlineState, includeCenter) => {
  events += "outline:" + outlineState.add(0x1b85).readU8() + ":" +
      outlineState.add(0x1b86).readU8() + ":" +
      outlineState.add(0x1b87).readU8() + ":" +
      (includeCenter >>> 0) + ",";
}, "void", ["pointer", "uint"], "mscdecl");

const mapCellEntry = new NativeCallback(
    (container, index, offset, kind) => {
  if (!ptr(container).equals(address(0x4af4a8)))
    throw new Error("map container address changed");
  if (offset !== 0 || kind !== 4)
    throw new Error("map cell access contract changed");
  if (capturingUnitCell) {
    const cellX = (index >>> 0) % width;
    const cellY = Math.floor((index >>> 0) / width);
    events += "cell:" + cellX + ":" + cellY + ",";
  }
  return markerBuffer.add(index >>> 0);
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const unitCoordinatesEntry = new NativeCallback(record => {
  events += "unit:" + ((current.unit & 0xff) >>> 0) + ",";
  capturingUnitCell = true;
  const unitRecord = ptr(record);
  if (unitRecord.isNull()) throw new Error("coordinate record is null");
  unitRecord.add(6).writeU8(current.x & 0xff);
  unitRecord.add(7).writeU8(current.y & 0xff);
  return unitRecord.add(6);
}, "pointer", ["pointer"], "mscdecl");

const clearWrapper = clearEntry;
const outlineWrapper = makeThiscallCallbackWrapper(outlineEntry, 1, 1);
const unitCoordinatesWrapper =
    makeThiscallCallbackWrapper(unitCoordinatesEntry, 0, 0);
const mapCellWrapper = makeThiscallCallbackWrapper(mapCellEntry, 3, 3);
keepAlive.push(clearEntry, outlineEntry, mapCellEntry, unitCoordinatesEntry,
               outlineWrapper, unitCoordinatesWrapper, mapCellWrapper);
Interceptor.replace(address(0x47fd13), clearWrapper);
Interceptor.replace(address(0x452898), outlineWrapper);
Interceptor.replace(address(0x47fa40), mapCellWrapper);
Interceptor.replace(address(0x403360), unitCoordinatesWrapper);

const setMapOutline = new NativeFunction(
    address(0x4539dc), "void", ["pointer", "uint", "uint", "uint"],
    "thiscall");
const markUnitOutline = new NativeFunction(
    address(0x453a40), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(setMapOutline, markUnitOutline);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  width = vector.width & 0xff;
  height = vector.height & 0xff;
  address(0x4b422c).writeU8(width);
  address(0x4b422d).writeU8(height);
  state.writeByteArray(new Array(0x1b88).fill(0));
  position.writeU8(vector.x & 0xff);
  position.add(1).writeU8(vector.y & 0xff);
  position.add(2).writeU8(0xcc);
  position.add(3).writeU8(0xdd);
  events = "";
  capturingUnitCell = false;

  if (vector.function === 0x4539dc) {
    try {
      const packedPosition =
          (vector.x & 0xff) | ((vector.y & 0xff) << 8);
      setMapOutline(state, packedPosition, vector.pattern,
                    vector.includeCenter);
    } catch (error) {
      throw new Error(vector.name + ": " + error + " events=" + events);
    }
  } else if (vector.function === 0x453a40) {
    try {
      markUnitOutline(state, vector.unit);
    } catch (error) {
      throw new Error(vector.name + ": " + error + " events=" + events);
    }
  } else {
    throw new Error("unknown marker entry function");
  }

  return vector.name + "\t" + hex8(state.add(0x1b85).readU8()) +
      "\t" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
