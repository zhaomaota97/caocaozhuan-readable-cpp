const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let record = null;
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

muteNativeAudioImports();

const indexedCallback = new NativeCallback((pointer, index) => {
  const row = pointer.sub(address(0x4abfa0)).toUInt32() / 0x1b;
  const value = (current.lookup + row * 3 + index * 5) & 0xff;
  event("row:" + hex8(row) + ":" + hex8(index) + ":" + hex8(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

const tierCallback = new NativeCallback((pointer, index) => {
  const value = (current.tier + index * 11) & 0xff;
  event("tier:" + hex8(pointer.equals(record) ? 1 : 0) + ":" +
        hex8(index) + ":" + hex8(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

const subtractCallback = new NativeCallback((value, amount) => {
  const result = amount < value ? u32(value - amount) : 0;
  event("subtract:" + hex8(value) + ":" + hex8(amount) + ":" +
        hex8(result));
  return result;
}, "uint", ["uint", "uint"], "mscdecl");

Interceptor.replace(
    address(0x4095a0), makeThiscallCallbackWrapper(indexedCallback, 1, 1));
Interceptor.replace(
    address(0x4072fc), makeThiscallCallbackWrapper(tierCallback, 1, 1));
Interceptor.replace(address(0x47fa9e), subtractCallback);
Interceptor.flush();

const calculate = new NativeFunction(
    address(0x4089cb), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(calculate);

function snapshot(vector) {
  current = vector;
  events = "";
  record = Memory.alloc(0x40);
  record.writeByteArray(Array(0x40).fill(0));
  record.add(0x2b).writeU8(vector.row & 0xff);
  record.add(0x2c).writeU8(vector.progress & 0xff);
  const result = calculate(record, vector.index);
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error)});
}
