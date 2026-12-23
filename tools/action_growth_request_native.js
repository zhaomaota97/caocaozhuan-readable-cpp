const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let controller = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function yes(value) { return value ? "1" : "0"; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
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

function expectedRecord(vector) {
  return (0x004a1b68 + Math.imul(vector.actionIndex, 0x48)) >>> 0;
}

muteNativeAudioImports();

function recordMatches(record) {
  return u32(record) === expectedRecord(current);
}

const configuration = new NativeCallback(receiver => {
  event("configuration=" + yes(u32(receiver) === u32(controller)));
  return current.configuration & 0xff;
}, "uint8", ["pointer"], "mscdecl");

const prepareRow = new NativeCallback((record, selector, decrement) => {
  event("prepare=" + yes(recordMatches(record)) + ":" + hex8(selector & 0xff) +
        ":" + hex8(decrement));
}, "void", ["pointer", "uint8", "int"], "mscdecl");

const fillRow = new NativeCallback((record, selector) => {
  event("fill=" + yes(recordMatches(record)) + ":" + hex8(selector));
}, "void", ["pointer", "uint8"], "mscdecl");

const selectValue = new NativeCallback(
    (record, selector, index, requested) => {
      event("select=" + yes(recordMatches(record)) + ":" +
            hex8(selector & 0xff) +
            ":" + hex8(index) + ":" + hex8(requested));
    }, "void", ["pointer", "uint8", "int", "uint8"], "mscdecl");

const toggleSelection = new NativeCallback(actionIndex => {
  event("toggle=" + hex8(actionIndex));
}, "void", ["uint"], "mscdecl");

keepAlive.push(configuration, prepareRow, fillRow, selectValue,
               toggleSelection);
Interceptor.replace(
    address(0x00418c90), makeThiscallCallbackWrapper(configuration, 0, 0));
Interceptor.replace(
    address(0x00407fe7), makeThiscallCallbackWrapper(prepareRow, 2, 2));
Interceptor.replace(
    address(0x00407dc4), makeThiscallCallbackWrapper(fillRow, 1, 1));
Interceptor.replace(
    address(0x00407dec), makeThiscallCallbackWrapper(selectValue, 3, 3));
Interceptor.replace(address(0x00479a01), toggleSelection);
Interceptor.flush();

const target = new NativeFunction(
    address(0x004429f9), "uint", ["pointer", "uint", "uint", "uint"],
    "thiscall");
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  events = "";
  controller = Memory.alloc(0x24);
  controller.writeByteArray(Array(0x24).fill(0xa5));
  controller.writeU32(vector.actionIndex);
  const result = target(controller, vector.selector, vector.index,
                        vector.requested);
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + events + " controller=" + hex8(controller.readU32());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
