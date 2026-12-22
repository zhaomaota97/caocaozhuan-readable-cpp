const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";
let objectBase = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function bytes(pointer, count) {
  let result = "";
  for (let index = 0; index < count; index += 1)
    result += pointer.add(index).readU8().toString(16).padStart(2, "0");
  return result;
}
function normalizeObject(object) {
  const raw = u32(object);
  const base = u32(objectBase);
  return raw >= base ? (0x51000000 + raw - base) >>> 0 : raw;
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

const classHalf = new NativeCallback(state => {
  event("class:object=" + hex32(state));
  return current.classValue >>> 0;
}, "uint", ["pointer"], "mscdecl");
const field = new NativeCallback(entry => {
  event("field:object=" + hex32(entry));
  return current.fieldValue >>> 0;
}, "uint", ["pointer"], "mscdecl");
const create = new NativeCallback((receiver, parent, field24) => {
  event("create:object=" + hex32(normalizeObject(receiver)) +
        ":parent=" + hex32(parent) + ":field=" + hex32(field24));
  return ptr(current.createdWindow >>> 0);
}, "pointer", ["pointer", "pointer", "pointer"], "mscdecl");
const render = new NativeCallback((_receiver, text) => {
  event("render:text=" + hex32(text));
}, "void", ["pointer", "pointer"], "mscdecl");
const open = new NativeCallback((object, resource, parent) => {
  event("open:object=" + hex32(normalizeObject(object)) +
        ":resource=" + hex32(resource) + ":parent=" + hex32(parent));
  return current.result | 0;
}, "int", ["pointer", "uint", "pointer"], "mscdecl");
const pump = new NativeCallback(object => {
  event("pump:object=" + hex32(normalizeObject(object)));
}, "void", ["pointer"], "mscdecl");
const destroy = new NativeCallback(object => {
  event("destroy:object=" + hex32(normalizeObject(object)));
}, "void", ["pointer"], "mscdecl");
keepAlive.push(classHalf, field, create, render, open, pump, destroy);

Interceptor.replace(address(0x40d28f),
                    makeThiscallCallbackWrapper(classHalf, 0, 0));
Interceptor.replace(address(0x41a170),
                    makeThiscallCallbackWrapper(field, 0, 0));
Interceptor.replace(address(0x46d3d2),
                    makeThiscallCallbackWrapper(create, 2, 2));
Interceptor.replace(address(0x46d43a),
                    makeThiscallCallbackWrapper(render, 1, 1));
Interceptor.replace(address(0x46d098),
                    makeThiscallCallbackWrapper(open, 2, 2));
Interceptor.replace(address(0x46d4d7),
                    makeThiscallCallbackWrapper(pump, 0, 0));
Interceptor.replace(address(0x46d3f9),
                    makeThiscallCallbackWrapper(destroy, 0, 0));

const initializeDialog = new NativeFunction(address(0x46dc1c), "int",
    ["pointer", "uint", "pointer", "pointer", "uint"], "thiscall");
keepAlive.push(initializeDialog);

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x50);
  object.writeByteArray(new Array(0x50).fill(0xa5));
  object.add(0x38).writeU32(vector.receiver38);
  objectBase = object;
  const result = initializeDialog(object, vector.resource,
      ptr(vector.parent >>> 0), ptr(vector.text >>> 0), vector.flag >>> 0);
  return events + "result=" + hex32(result & 0xffffffff) +
      " buffer=" + bytes(object, 0x50);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
