const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let selected = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function bytes(pointer, count) {
  let result = "";
  for (let index = 0; index < count; index += 1)
    result += hex8(pointer.add(index).readU8());
  return result;
}
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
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
function* importDescriptors() {
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    yield {descriptor,
           name: moduleBase.add(nameRva).readUtf8String().toLowerCase()};
  }
}
function replaceImport(dllName, importedName, replacement) {
  for (const {descriptor, name} of importDescriptors()) {
    if (name !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String();
      if (imported === importedName) {
        Memory.protect(target.add(index * 4), Process.pointerSize, "rw-");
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
  for (const {descriptor, name} of importDescriptors()) {
    if (name !== "winmm.dll" && name !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = imported.startsWith("mci") ? noMci :
          (imported.includes("sound") ? noSound : noAudio);
      Memory.protect(target.add(index * 4), Process.pointerSize, "rw-");
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const select = new NativeCallback((_receiver, index) => {
  event("select:" + hex32(index));
  return selected;
}, "pointer", ["pointer", "int"], "mscdecl");
const field = new NativeCallback(() => {
  event("field");
  return ptr(current.source);
}, "pointer", ["pointer"], "mscdecl");
const validate = new NativeCallback((source, action) => {
  event("validate:" + hex32(source) + ":" + hex8(action));
  return current.validation >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const fill = new NativeCallback((object, index) => {
  event("fill:" + hex32(object) + ":" + hex8(index));
}, "void", ["pointer", "uint"], "mscdecl");
const sound = new NativeCallback((state, soundIndex, restart) => {
  event("sound:" + hex32(state) + ":" + hex32(soundIndex) + ":" +
        hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");
const beginUpdate = new NativeCallback(() => {
  event("begin");
}, "void", ["pointer"], "mscdecl");
const sendMessage = new NativeCallback((window, message) => {
  event("send:" + hex32(window) + ":" + hex32(message));
  return current.primaryCount | 0;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");
const count = new NativeCallback(() => {
  event("count");
  return current.secondaryCount | 0;
}, "int", ["pointer"], "mscdecl");
const commit = new NativeCallback((_controller, record) => {
  event("commit:" + bytes(record, 8));
  return 1;
}, "uint", ["pointer", "pointer"], "mscdecl");
const deleteItem = new NativeCallback((_receiver, value) => {
  event("delete:" + hex32(ptr(value).readU32()));
  return 1;
}, "int", ["pointer", "uint"], "mscdecl");
const endUpdate = new NativeCallback(() => {
  event("end");
}, "void", ["pointer"], "mscdecl");
const layout = new NativeCallback(() => {
  event("layout");
}, "void", ["pointer"], "mscdecl");
const virtual10 = new NativeCallback(() => {
  event("virtual10");
  return current.virtualResult >>> 0;
}, "uint", ["pointer"], "mscdecl");
const virtual30 = new NativeCallback((_receiver, value) => {
  event("virtual30:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(select, field, validate, fill, sound, beginUpdate, sendMessage,
               count, commit, deleteItem, endUpdate, layout, virtual10,
               virtual30);
replaceImport("user32.dll", "SendMessageA", sendMessage);

Interceptor.replace(address(0x463f9c),
                    makeThiscallCallbackWrapper(select, 1, 1));
Interceptor.replace(address(0x472f30),
                    makeThiscallCallbackWrapper(field, 0, 0));
Interceptor.replace(address(0x407907),
                    makeThiscallCallbackWrapper(validate, 1, 1));
Interceptor.replace(address(0x40d4f3),
                    makeThiscallCallbackWrapper(fill, 1, 1));
Interceptor.replace(address(0x47467a),
                    makeThiscallCallbackWrapper(sound, 2, 2));
Interceptor.replace(address(0x463f36),
                    makeThiscallCallbackWrapper(beginUpdate, 0, 0));
Interceptor.replace(address(0x41c3c0),
                    makeThiscallCallbackWrapper(count, 0, 0));
Interceptor.replace(address(0x468d7e),
                    makeThiscallCallbackWrapper(commit, 1, 1));
Interceptor.replace(address(0x463dfa),
                    makeThiscallCallbackWrapper(deleteItem, 1, 1));
Interceptor.replace(address(0x463f67),
                    makeThiscallCallbackWrapper(endUpdate, 0, 0));
Interceptor.replace(address(0x4640cd),
                    makeThiscallCallbackWrapper(layout, 0, 0));
Interceptor.flush();

const virtual10Stub = makeThiscallCallbackWrapper(virtual10, 0, 0);
const virtual30Stub = makeThiscallCallbackWrapper(virtual30, 1, 1);
const submit = new NativeFunction(
    address(0x46bc8d), "void", ["pointer", "int"], "thiscall");
keepAlive.push(submit);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x700);
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  receiver.add(0x10).writePointer(ptr(0x52000010));

  const controller = Memory.alloc(0x40);
  controller.writeByteArray(new Array(0x40).fill(0));
  receiver.add(0x50).writePointer(controller);

  const vtable = Memory.alloc(0x40);
  vtable.writeByteArray(new Array(0x40).fill(0));
  vtable.add(0x10).writePointer(virtual10Stub);
  vtable.add(0x30).writePointer(virtual30Stub);
  receiver.writePointer(vtable);

  selected = Memory.alloc(8);
  const tail = vector.tail || [];
  selected.writeByteArray([vector.action & 0xff].concat(tail));
  submit(receiver, vector.index | 0);
  receiver.add(0x50).writeU32(0x73000050);
  return events + "record=" + bytes(selected, 8) + " state=" +
      hex32(fnv1a(receiver.add(4), 0x6fc));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
