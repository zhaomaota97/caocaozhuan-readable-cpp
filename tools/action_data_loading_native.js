const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let sourceBuffer = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (stackArgumentCount + 1) * 4, 0xC9);
  if (cleanupArgumentCount === 0) code.push(0xC3);
  else code.push(0xC2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function sourceOffset(pointer) {
  return pointer.sub(sourceBuffer).toUInt32() >>> 0;
}

muteNativeAudioImports();

const decode = new NativeCallback((record, selector, source, variant) => {
  event("decode=" + hex8(record) + ":" + hex8(selector & 0xffff) + ":" +
        hex8(sourceOffset(source)) + ":" + hex8(variant));
  return source.add(0x20);
}, "pointer", ["pointer", "uint16", "pointer", "int"], "mscdecl");
const loadResource = new NativeCallback((resourceName, mode, _holder) => {
  event("load=" + hex8(mode) + ":" + hex8(resourceName));
  address(0x496f60).writePointer(current.loadSuccess ? sourceBuffer : ptr(0));
  return current.loadSuccess ? 1 : 0;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");
const parseHeader = new NativeCallback((record, source) => {
  event("parse=" + hex8(record) + ":" + hex8(sourceOffset(source)));
  return source.add(0x19);
}, "pointer", ["pointer", "pointer"], "mscdecl");
const copyPrefix = new NativeCallback((record, source) => {
  event("copy=" + hex8(record) + ":" + hex8(sourceOffset(source)));
  return source.add(0x1b);
}, "pointer", ["pointer", "pointer"], "mscdecl");
const copyBlocks = new NativeCallback((record, source) => {
  event("blocks=" + hex8(record) + ":" + hex8(sourceOffset(source)));
  return source.add(0x3c);
}, "pointer", ["pointer", "pointer"], "mscdecl");
const decodeHeader = new NativeCallback((record, source) => {
  event("header=" + hex8(record) + ":" + hex8(sourceOffset(source)));
  return source.add(0x24);
}, "pointer", ["pointer", "pointer"], "mscdecl");
const decodeBody = new NativeCallback((record, source) => {
  event("body=" + hex8(record) + ":" + hex8(sourceOffset(source)));
  return source.add(0x46);
}, "pointer", ["pointer", "pointer"], "mscdecl");
const initializeResource = new NativeCallback(receiver => {
  event("init=" + hex8(receiver));
  return 1;
}, "uint", ["pointer"], "mscdecl");
keepAlive.push(decode, loadResource, parseHeader, copyPrefix, copyBlocks,
               decodeHeader, decodeBody, initializeResource);

Interceptor.replace(
    address(0x408be3), makeThiscallCallbackWrapper(decode, 3, 3));
Interceptor.replace(address(0x41b51e), loadResource);
Interceptor.replace(
    address(0x40c537), makeThiscallCallbackWrapper(parseHeader, 1, 1));
Interceptor.replace(
    address(0x4093ef), makeThiscallCallbackWrapper(copyPrefix, 1, 1));
Interceptor.replace(
    address(0x40948a), makeThiscallCallbackWrapper(copyBlocks, 1, 1));
Interceptor.replace(
    address(0x40dcce), makeThiscallCallbackWrapper(decodeHeader, 1, 1));
Interceptor.replace(
    address(0x40ddaf), makeThiscallCallbackWrapper(decodeBody, 1, 1));
Interceptor.replace(
    address(0x40b088), makeThiscallCallbackWrapper(initializeResource, 0, 0));
Interceptor.flush();

const loadAction = new NativeFunction(
    address(0x41b606), "void", ["pointer", "int", "int"], "mscdecl");
const loadConditions = new NativeFunction(
    address(0x41b6cf), "void", [], "mscdecl");
const loadClasses = new NativeFunction(
    address(0x41b72f), "void", [], "mscdecl");
const loadUnits = new NativeFunction(
    address(0x41b666), "void", [], "mscdecl");
const loadBlocks = new NativeFunction(
    address(0x41b78f), "void", [], "mscdecl");
const loadHeaders = new NativeFunction(
    address(0x41b7ef), "void", [], "mscdecl");
const loadBodies = new NativeFunction(
    address(0x41b84f), "void", [], "mscdecl");
const loadTables = new NativeFunction(
    address(0x41b639), "void", [], "mscdecl");
keepAlive.push(loadAction, loadConditions, loadClasses, loadUnits, loadBlocks,
               loadHeaders, loadBodies, loadTables);

function snapshot(vector) {
  current = vector;
  events = "";
  sourceBuffer = Memory.alloc(0x8000);
  sourceBuffer.writeByteArray(Array(0x8000).fill(0x5a));
  address(0x496f60).writePointer(ptr(0));
  if (vector.operation === 0x41b606) {
    loadAction(sourceBuffer, vector.index | 0, vector.variant | 0);
  } else if (vector.operation === 0x41b6cf) {
    loadConditions();
  } else if (vector.operation === 0x41b72f) {
    loadClasses();
  } else if (vector.operation === 0x41b666) {
    loadUnits();
  } else if (vector.operation === 0x41b78f) {
    loadBlocks();
  } else if (vector.operation === 0x41b7ef) {
    loadHeaders();
  } else if (vector.operation === 0x41b84f) {
    loadBodies();
  } else if (vector.operation === 0x41b639) {
    loadTables();
  }
  return "name=" + vector.name + " result=void events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error)});
}
