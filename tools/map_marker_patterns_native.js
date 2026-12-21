const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";
let width = 0;
let height = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value & 0xff).toString(16).toUpperCase().padStart(2, "0");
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
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const markCellEntry = new NativeCallback((x, y) => {
  const cellX = x & 0xff;
  const cellY = y & 0xff;
  if (cellX < width && cellY < height) {
    events += cellX.toString() + ":" + cellY.toString() + ",";
  }
}, "void", ["uint", "uint"], "mscdecl");
keepAlive.push(markCellEntry);
Interceptor.replace(address(0x453840), markCellEntry);

const markAdjacent = new NativeFunction(
    address(0x45389f), "void", ["uint"], "mscdecl");
const markDiagonal = new NativeFunction(
    address(0x453913), "void", ["uint"], "mscdecl");
const markEntireMap = new NativeFunction(
    address(0x453978), "void", [], "mscdecl");
keepAlive.push(markAdjacent, markDiagonal, markEntireMap);
Interceptor.flush();

function snapshot(vector) {
  width = vector.width & 0xff;
  height = vector.height & 0xff;
  address(0x4b422c).writeU8(width);
  address(0x4b422d).writeU8(height);
  address(0x4b2c3c).writeU8(0);
  address(0x4b2c3d).writeU8(0);
  // The native coordinate object is normally initialized during CRT startup.
  // Mark the process-local object initialized without invoking suspended-process
  // atexit registration; its constructor only returns the object address.
  address(0x4b2c48).writeU8(1);
  events = "";

  if (vector.function === 0x45389f) {
    markAdjacent(vector.position >>> 0);
  } else if (vector.function === 0x453913) {
    markDiagonal(vector.position >>> 0);
  } else if (vector.function === 0x453978) {
    markEntireMap();
  } else {
    throw new Error("unknown marker function");
  }

  return vector.name + "\t" + events + "\t" +
      hex8(address(0x4b2c3c).readU8()) +
      hex8(address(0x4b2c3d).readU8());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
