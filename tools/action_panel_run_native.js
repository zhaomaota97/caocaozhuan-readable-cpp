const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let readyIndex = 0;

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

muteNativeAudioImports();

const initialize = new NativeCallback((receiver, acting, target) => {
  receiver.add(0x608).writeU8(0xa5);
  event("init:" + hex32(acting) + ":" + hex32(target));
}, "void", ["pointer", "uint8", "uint8"], "mscdecl");

const update = new NativeCallback(receiver => {
  event("update:" + hex32(receiver.add(0x608).readU8()));
}, "void", ["pointer"], "mscdecl");

const render = new NativeCallback(receiver => {
  event("render:" + hex32(receiver.add(0x608).readU8()));
}, "void", ["pointer"], "mscdecl");

const secondary = new NativeCallback(receiver => {
  event("secondary:" + hex32(receiver.add(0x608).readU8()));
}, "void", ["pointer"], "mscdecl");

const ready = new NativeCallback(receiver => {
  const index = receiver.add(0x608).readU8();
  const result = current.ready[readyIndex];
  readyIndex += 1;
  event("ready:" + hex32(index) + ":" + hex32(result));
  return result >>> 0;
}, "uint", ["pointer"], "mscdecl");

const finish = new NativeCallback(receiver => {
  event("finish:" + hex32(receiver.add(0x608).readU8()));
}, "void", ["pointer"], "mscdecl");

const tail = new NativeCallback(receiver => {
  event("tail:" + hex32(receiver.add(0x608).readU8()));
}, "void", ["pointer"], "mscdecl");

keepAlive.push(initialize, update, render, secondary, ready, finish, tail);
install(0x4061fc, initialize, 2);
install(0x405e03, update, 0);
install(0x405744, render, 0);
install(0x405889, secondary, 0);
install(0x406181, ready, 0);
install(0x405c6c, finish, 0);
install(0x40639a, tail, 0);
Interceptor.flush();

const run = new NativeFunction(
    address(0x4064f1), "void", ["pointer", "uint8", "uint8"], "thiscall");
keepAlive.push(run);

function snapshot(vector) {
  current = vector;
  events = "";
  readyIndex = 0;
  const receiver = Memory.alloc(0x620);
  receiver.writeByteArray(new Array(0x620).fill(0));
  receiver.add(0x608).writeU8(0x5a);
  run(receiver, vector.acting, vector.target);
  const byte608 = hex32(receiver.add(0x608).readU8());
  return `name=${vector.name} byte608=${byte608} events=${events}`;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
