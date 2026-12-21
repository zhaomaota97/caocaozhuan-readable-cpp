const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let nativeReads = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0").toUpperCase(); }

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

function crc32(bytes) {
  let crc = 0xffffffff;
  for (const byte of bytes) {
    crc ^= byte;
    for (let bit = 0; bit < 8; bit += 1) {
      crc = (crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)));
    }
  }
  return (~crc) >>> 0;
}

muteNativeAudioImports();

Interceptor.attach(address(0x451b78), {
  onEnter() { nativeReads += "w"; },
});
Interceptor.attach(address(0x451b89), {
  onEnter() { nativeReads += "h"; },
});
Interceptor.flush();

function makeInitializationInvoker(target) {
  const code = [
    0x55,                         // push ebp
    0x89, 0xe5,                   // mov ebp, esp
    0x8b, 0x4d, 0x08,             // mov ecx, [ebp+8]
    0xff, 0x75, 0x18,             // push [ebp+24]
    0xff, 0x75, 0x14,             // push [ebp+20]
    0xff, 0x75, 0x10,             // push [ebp+16]
    0xff, 0x75, 0x0c,             // push [ebp+12]
    0xb8, 0, 0, 0, 0,             // mov eax, target
    0xff, 0xd0,                   // call eax
    0x89, 0xec,                   // mov esp, ebp
    0x5d,                         // pop ebp
    0xc3,                         // ret
  ];
  const stub = Memory.alloc(Process.pageSize);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(19).writeU32(target.toUInt32());
  keepAlive.push(stub);
  return new NativeFunction(
      stub, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
}

const initialize = makeInitializationInvoker(address(0x451ab5));
keepAlive.push(initialize);

function snapshot(vector) {
  nativeReads = "";
  const object = Memory.alloc(0x1b86);
  object.writeByteArray(Array(0x1b86).fill(0xa5));
  object.add(0x2c).writeU32(vector.origin2c);
  object.add(0x30).writeU32(vector.origin30);
  address(0x4b422c).writeU8(vector.width);
  address(0x4b422d).writeU8(vector.height);
  initialize(object, vector.field3c, vector.field40,
             vector.extent14, vector.extent18);
  keepAlive.push(object);
  const bytes = new Uint8Array(object.readByteArray(0x1b86));
  return vector.name + "\t" + hex8(object.add(0x24).readU32()) +
      "\t" + hex8(object.add(0x28).readU32()) +
      "\t" + hex8(object.add(0x34).readU32()) +
      "\t" + hex8(object.add(0x38).readU32()) +
      "\t" + hex8(object.add(0x1b85).readU8()) +
      "\t" + hex8(crc32(bytes)) + "\t" + nativeReads;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  throw new Error(String(error) + " reads=" + nativeReads);
}
