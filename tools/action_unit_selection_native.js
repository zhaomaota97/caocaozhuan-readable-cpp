const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let coordinateBlock = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function unitIndex(pointer) {
  return Number(pointer.sub(address(0x4b2c50))) / 0x24 & 0xff;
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
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function install(va, callback, argumentCount) {
  Interceptor.replace(
      address(va), makeThiscallCallbackWrapper(callback, argumentCount));
}

muteNativeAudioImports();

const state = new NativeCallback(record => {
  const index = unitIndex(record);
  const value = index === current.first ?
      current.state_first : current.state_second;
  event("state:" + hex8(index) + ":" + hex8(value));
  return value;
}, "uint8", ["pointer"], "mscdecl");

const coordinates = new NativeCallback(record => {
  const index = unitIndex(record);
  event("coords:" + hex8(index));
  return coordinateBlock.add(index * 2);
}, "pointer", ["pointer"], "mscdecl");

const store = new NativeCallback((record, direction) => {
  event("store:" + hex8(unitIndex(record)) + ":" + hex8(direction));
}, "void", ["pointer", "uint"], "mscdecl");

const refresh = new NativeCallback((record, stateValue) => {
  event("refresh:" + hex8(unitIndex(record)) + ":" + hex32(stateValue));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(state, coordinates, store, refresh);
install(0x43e320, state, 0);
install(0x403360, coordinates, 0);
install(0x406670, store, 1);
install(0x43fd34, refresh, 1);
Interceptor.flush();

const evaluate = new NativeFunction(
    address(0x4351da), "uint8",
    ["uint8", "uint8", "int", "int", "int"], "mscdecl");
const select = new NativeFunction(
    address(0x435829), "void", ["uint8", "uint8"], "mscdecl");
keepAlive.push(evaluate, select);

function snapshot(vector) {
  current = vector;
  events = "";
  coordinateBlock = Memory.alloc(0x200);
  coordinateBlock.writeByteArray(new Array(0x200).fill(0));
  coordinateBlock.add(vector.first * 2).writeU8(vector.first_x);
  coordinateBlock.add(vector.first * 2 + 1).writeU8(vector.first_y);
  coordinateBlock.add(vector.second * 2).writeU8(vector.second_x);
  coordinateBlock.add(vector.second * 2 + 1).writeU8(vector.second_y);

  let output = `name=${vector.name}`;
  if (vector.function === "4351da") {
    Interceptor.revert(address(0x4351da));
    Interceptor.flush();
    const result = evaluate(
        vector.first, vector.second, vector.parameter,
        vector.store_first, vector.store_second);
    output += ` result=${hex8(result)}`;
  } else {
    select(vector.first, vector.second);
  }
  output += ` events=${events}`;
  return output;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
