const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiver = null;
let coordinateBytes = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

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
  Interceptor.replace(address(va),
      makeThiscallCallbackWrapper(callback, argumentCount));
}

function selectorFromRecord(record) {
  return ((u32(record) - 0x004b2c50) / 0x24) & 0xff;
}

muteNativeAudioImports();
coordinateBytes = Memory.alloc(2);

const unitClass = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  event("class:" + hex32(selector) + ":" + hex32(current.class_id));
  return current.class_id >>> 0;
}, "uint", ["pointer"], "mscdecl");

const coordinates = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  const pair = current.coordinates;
  coordinateBytes.writeU8(pair & 0xff);
  coordinateBytes.add(1).writeU8((pair >>> 8) & 0xff);
  event("coordinates:" + hex32(selector) + ":" + hex32(pair));
  return coordinateBytes;
}, "pointer", ["pointer"], "mscdecl");

const copy = new NativeCallback((destination, source) => {
  const first = source.readU8();
  const second = source.add(1).readU8();
  destination.writeU8(first);
  destination.add(1).writeU8(second);
  event("copy:" + hex32(first) + ":" + hex32(second));
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");

const special = new NativeCallback(record => {
  const actionClass = ((u32(record) - 0x004a1b68) / 0x48) >>> 0;
  const value = current.special & 0xff;
  event("special:" + hex32(actionClass) + ":" + hex32(value));
  return value;
}, "uint8", ["pointer"], "mscdecl");

const fill = new NativeCallback((output, count, value) => {
  const offset = u32(output) - u32(receiver);
  output.writeByteArray(new Array(u32(count)).fill(u32(value) & 0xff));
  event("fill:" + hex32(offset) + ":" + hex32(count) + ":" + hex32(value));
}, "void", ["pointer", "uint", "uint8"], "mscdecl");

const expand = new NativeCallback((_record, unit, flag, output, mode,
                                   first, second) => {
  const offset = u32(output) - u32(receiver);
  output.writeU8(current.expanded & 0xff);
  output.add(1).writeU8((current.expanded >>> 8) & 0xff);
  event("expand:" + hex32(u32(unit) & 0xff) + ":" +
        hex32(u32(flag) & 0xff) + ":" + hex32(offset) + ":" + hex32(mode) +
        ":" + hex32(first) + ":" + hex32(second));
  return output;
}, "pointer", ["pointer", "uint", "uint", "pointer", "uint", "uint", "uint"],
   "mscdecl");

const stateZero = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  event("state:" + hex32(selector) + ":" + hex32(current.state_zero));
  return current.state_zero >>> 0;
}, "uint", ["pointer"], "mscdecl");

const classBelow = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  event("below:" + hex32(selector) + ":" + hex32(current.class_below));
  return current.class_below >>> 0;
}, "uint", ["pointer"], "mscdecl");

const store = new NativeCallback((_object, value) => {
  event("store:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(unitClass, coordinates, copy, special, fill, expand, stateZero,
               classBelow, store);
install(0x45f670, unitClass, 0);
install(0x403360, coordinates, 0);
install(0x4065a0, copy, 1);
install(0x407818, special, 0);
Interceptor.replace(address(0x47fd13), fill);
install(0x43652e, expand, 6);
install(0x43ff54, stateZero, 0);
install(0x406710, classBelow, 0);
install(0x44f960, store, 1);
Interceptor.flush();

const initialize = new NativeFunction(
    address(0x4061fc), "void", ["pointer", "uint8", "uint8"], "thiscall");
keepAlive.push(initialize);

function run(vector) {
  current = vector;
  events = "";
  receiver = Memory.alloc(0x700);
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  initialize(receiver, vector.acting, vector.target);
  return "name=" + vector.name + " fields=" + hex32(receiver.readU8()) + ":" +
      hex32(receiver.add(1).readU8()) + ":" +
      hex32(receiver.add(4).readU32()) + ":" +
      hex32(receiver.add(0xc).readU32()) + ":" +
      hex32(receiver.add(0x424).readU8()) + ":" +
      hex32(receiver.add(0x425).readU8()) + ":" +
      hex32(receiver.add(0x426).readU8()) + ":" +
      hex32(receiver.add(0x10).readU8()) + ":" +
      hex32(receiver.add(0x11).readU8()) + ":" +
      hex32(receiver.add(0x12).readU8()) + ":" +
      hex32(receiver.add(0x83).readU8()) + ":" +
      hex32(receiver.add(0x84).readU8()) + ":" +
      hex32(receiver.add(0x253).readU8()) + ":" +
      hex32(receiver.add(0x254).readU8()) + ":" +
      hex32(receiver.add(0x428).readU32()) + ":" +
      hex32(receiver.add(0x42c).readU32()) + ":" +
      hex32(receiver.add(0x430).readU8()) + ":" +
      hex32(receiver.add(0x4a3).readU8()) + ":" +
      hex32(receiver.add(0x600).readU32()) + ":" +
      hex32(receiver.add(0x604).readU32()) + ":" +
      hex32(receiver.add(0x60c).readU32()) + ":" +
      hex32(receiver.add(0x610).readU32()) + " events=" + events;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
