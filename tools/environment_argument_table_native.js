const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function parseHex(text) {
  const result = [];
  for (let index = 0; index < text.length; index += 2) {
    result.push(parseInt(text.substring(index, index + 2), 16));
  }
  return result;
}

function hexText(pointer) {
  let result = '';
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

let trace = '';
let expectedEnvironment = null;
const allocator = new NativeCallback(size => {
  trace += 'alloc:' + (size >>> 0) + ';';
  const block = Memory.alloc(Math.max(size >>> 0, 1));
  keepAlive.push(block);
  return block;
}, 'pointer', ['uint'], 'mscdecl');
const freeCallback = new NativeCallback(pointer => {
  trace += pointer.equals(expectedEnvironment) ? 'free-env;' : 'free-other;';
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(allocator, freeCallback);

Interceptor.replace(address(0x482890), allocator);
Interceptor.replace(address(0x482940), freeCallback);
const buildTable = new NativeFunction(
    address(0x482fd0), 'void', [], 'mscdecl');
keepAlive.push(buildTable);
const environmentSlot = address(0x4bcc98);
const argumentTableSlot = address(0x4bcc74);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const bytes = parseHex(vector.environmentHex);
    const environment = Memory.alloc(Math.max(bytes.length, 1));
    environment.writeByteArray(bytes);
    keepAlive.push(environment);
    expectedEnvironment = environment;
    environmentSlot.writePointer(environment);
    argumentTableSlot.writePointer(ptr(0));
    trace = '';

    buildTable();

    const table = argumentTableSlot.readPointer();
    let argv = 'null';
    if (!table.isNull() && !table.readPointer().isNull()) {
      const values = [];
      for (let index = 0; ; index += 1) {
        const value = table.add(index * 4).readPointer();
        if (value.isNull()) break;
        values.push(hexText(value));
      }
      argv = values.join(',');
    }
    const environmentState = environmentSlot.readPointer().isNull()
        ? 'null' : 'live';
    return 'name=' + vector.name + ' trace=' + trace + ' argv=' + argv +
        ' env=' + environmentState;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
