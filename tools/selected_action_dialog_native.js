const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiver = null;
let temporary = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function event(text) { events += text + ";"; }
function thiscall(callback, stackCount, cleanup) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3);
  else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function thiscallInvoker(target, stackCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 0x0c + index * 4);
  }
  code.push(0x8b, 0x4d, 0x08, 0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7 + stackCount * 3).writePointer(target);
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
      const name = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      target.add(index * 4).writePointer(
          name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio));
    }
  }
}

muteNativeAudioImports();

const construct = new NativeCallback(object => {
  temporary = object;
  object.add(0x2028).writeU8(0x5a);
  event("construct=1");
  return object;
}, "pointer", ["pointer"], "mscdecl");
const lookup = new NativeCallback((object, selection) => {
  event("lookup=" + (object.equals(receiver) ? "1" : "0") + ":" +
        hex(selection, 8) + ":" + hex(current.action, 8));
  return current.action >>> 0;
}, "uint", ["pointer", "int"], "mscdecl");
const open = new NativeCallback((object, parent, action) => {
  event("open=" + (object.equals(temporary) ? "1" : "0") + ":" +
        (parent.toUInt32() === (current.window >>> 0) ? "1" : "0") +
        ":" + hex(current.window, 8) + ":" + hex(action, 8));
  return 0;
}, "int", ["pointer", "pointer", "uint"], "mscdecl");
const destroy = new NativeCallback(object => {
  event("destroy=" + (object.equals(temporary) ? "1" : "0"));
}, "void", ["pointer"], "mscdecl");
keepAlive.push(construct, lookup, open, destroy);
Interceptor.replace(address(0x472960), thiscall(construct, 0, 0));
Interceptor.replace(address(0x463f9c), thiscall(lookup, 1, 1));
Interceptor.replace(address(0x47008d), thiscall(open, 2, 2));
Interceptor.replace(address(0x4729c0), thiscall(destroy, 0, 0));
Interceptor.flush();

const invoke = new NativeFunction(
    thiscallInvoker(address(0x465839), 1), "void",
    ["pointer", "int"], "mscdecl");
keepAlive.push(invoke);

function snapshot(vector) {
  current = vector;
  events = "";
  temporary = null;
  receiver = Memory.alloc(0x20);
  receiver.writeByteArray(new Array(0x20).fill(0));
  receiver.add(0x0c).writeU32(vector.window >>> 0);
  invoke(receiver, vector.selection | 0);
  return "name=" + vector.name + " events=" + events;
}

try { send({done: true, rows: vectors.map(snapshot)}); }
catch (error) { send({error: String(error) + "\n" + error.stack}); }
