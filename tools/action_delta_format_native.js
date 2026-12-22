const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(va) { return moduleBase.add(va - 0x400000); }
function escaped(text) {
  return text.replace(/\\/g, "\\").replace(/;/g, "\\s") || "<empty>";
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
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const formatDelta = new NativeFunction(
    address(0x4693cd), "pointer", ["pointer", "pointer", "int"], "thiscall");
keepAlive.push(formatDelta);

function snapshot(vector) {
  const receiver = Memory.alloc(4);
  const buffer = Memory.alloc(32);
  buffer.writeByteArray(Array(32).fill(0x3f));
  const returned = formatDelta(receiver, buffer, vector.difference | 0);
  return "name=" + vector.name + " text=" +
      escaped(buffer.readUtf8String()) + " returned=" +
      (returned.equals(buffer) ? "1" : "0");
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error)});
}
