const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(va) { return moduleBase.add(va - 0x400000); }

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

function hex(buffer) {
  const bytes = new Uint8Array(buffer.readByteArray(0x60));
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("");
}

function fillPattern(buffer, seed, stride) {
  const bytes = new Uint8Array(0x60);
  for (let index = 0; index < bytes.length; index += 1)
    bytes[index] = (seed + index * stride) & 0xff;
  buffer.writeByteArray(bytes);
}

muteNativeAudioImports();

const serialize = new NativeFunction(
    address(0x408f2e), "pointer", ["pointer", "pointer"], "thiscall");
const deserialize = new NativeFunction(
    address(0x409188), "pointer", ["pointer", "pointer"], "thiscall");
keepAlive.push(serialize, deserialize);

function snapshot(vector) {
  const record = Memory.alloc(0x60);
  const buffer = Memory.alloc(0x60);
  buffer.writeByteArray(Array(0x60).fill(0xcc));
  let result;
  if (vector.operation === 0x408f2e) {
    fillPattern(record, vector.seed, 13);
    result = serialize(record, buffer);
  } else {
    record.writeByteArray(Array(0x60).fill(0xcc));
    fillPattern(buffer, vector.seed, 29);
    result = deserialize(record, buffer);
  }
  return "name=" + vector.name +
      " result=" + (result.sub(buffer).toUInt32() >>> 0)
          .toString(16).padStart(8, "0") +
      " record=" + hex(record) + " buffer=" + hex(buffer);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error)});
}
