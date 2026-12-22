const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const coordinateStorage = Memory.alloc(2);
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex(value, width) {
  return u32(value).toString(16).padStart(width, "0");
}
function hex8(value) { return hex(u32(value) & 0xff, 2); }
function event(text) { events += text + ";"; }
function recordIndex(record) { return (u32(record) - 0x4b2c50) / 0x24; }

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
      const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeMethodWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

function install(va, callback, stackArgumentCount) {
  Interceptor.replace(address(va),
      makeMethodWrapper(callback, stackArgumentCount));
}

muteNativeAudioImports();

const status = new NativeCallback(record => {
  event("status:" + hex8(recordIndex(record)) + ":" +
        hex8(current.status));
  return current.status & 0xff;
}, "uint", ["pointer"], "mscdecl");
const coordinates = new NativeCallback(record => {
  const packed = current.packed & 0xffff;
  coordinateStorage.writeU16(packed);
  event("coordinates:" + hex8(recordIndex(record)) + ":" +
        hex8(packed));
  return coordinateStorage;
}, "pointer", ["pointer"], "mscdecl");
const expand = new NativeCallback((record, packed, mode, flags, blocked) => {
  const first = packed.readU8();
  const second = packed.add(1).readU8();
  event("expand:" + hex8(recordIndex(record)) + ":" +
        hex8(first) + ":" + hex8(second) +
        ":" + hex8(mode) + ":" + hex8(flags) + ":" + hex8(blocked));
  return current.expand_result & 0xff;
}, "uint", ["pointer", "pointer", "uint", "uint8", "uint8"], "mscdecl");

install(0x425ad0, status, 0);
install(0x403360, coordinates, 0);
install(0x436586, expand, 4);
Interceptor.flush();

const validate = new NativeFunction(
    address(0x43e273), "uint8", ["uint", "uint8", "uint8"], "mscdecl");
keepAlive.push(validate);

function run(vector) {
  current = vector;
  events = "";
  moduleBase.add(0x4b4230 - 0x400000).writeU8(vector.global_flags & 0xff);
  moduleBase.add(0x4b2c28 - 0x400000).writeU8(vector.fallback & 0xff);
  const result = validate(vector.unit_index >>> 0, vector.mode & 0xff,
                          vector.flags & 0xff);
  return `name=${vector.name} result=${hex8(result)} events=${events}`;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
