const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actionTable = 0x004a1140;
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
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
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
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

muteNativeAudioImports();

const validate = new NativeCallback((source, action) => {
  event("validate:" + hex32(source) + ":" + hex8(action) + ":" +
        hex32(current.validation));
  return current.validation >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const band = new NativeCallback(entry => {
  const action = ((u32(entry) - actionTable) / 0x19) & 0xff;
  event("band:" + hex8(action) + ":" + hex8(current.band));
  return current.band & 0xff;
}, "uint8", ["pointer"], "mscdecl");

const remove = new NativeCallback((_receiver, value) => {
  event("remove:" + hex8(value) + ":" + hex32(current.removal));
  return current.removal >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const store = new NativeCallback((source, value, action, second, third) => {
  event("store:" + hex32(source) + ":" + hex8(value) + ":" + hex8(action) +
        ":" + hex8(second) + ":" + hex8(third));
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const notify = new NativeCallback((_receiver, value) => {
  event("notify:" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");

const word = new NativeCallback(source => {
  event("word:" + hex32(source) + ":" + hex32(current.word));
  return current.word >>> 0;
}, "uint", ["pointer"], "mscdecl");

const toggle = new NativeCallback(value => {
  event("toggle:" + hex32(value));
}, "void", ["uint"], "mscdecl");

keepAlive.push(validate, band, remove, store, notify, word, toggle);
install(0x407907, validate, 1);
install(0x40c6ea, band, 0);
install(0x468cdc, remove, 1);
install(0x407d78, store, 4);
install(0x46942a, notify, 1);
install(0x409500, word, 0);
Interceptor.replace(address(0x479a01), toggle);
Interceptor.flush();

const commit = new NativeFunction(
    address(0x468d7e), "uint", ["pointer", "pointer"], "thiscall");
keepAlive.push(commit);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x24);
  receiver.writeByteArray(Array(0x24).fill(0));
  receiver.add(0x20).writeU32(0x33333333);
  const record = Memory.alloc(4);
  record.writeByteArray([vector.action & 0xff, 0x7f,
                         vector.second & 0xff, vector.third & 0xff]);
  const result = commit(receiver, record);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
