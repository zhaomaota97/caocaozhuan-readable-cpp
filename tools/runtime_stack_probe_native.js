const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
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

function makeProbe(size) {
  const stub = Memory.alloc(64);
  const code = [
    0x53,
    0x89, 0xe3,
    0xb8, size & 0xff, (size >>> 8) & 0xff,
    (size >>> 16) & 0xff, (size >>> 24) & 0xff,
    0xe8, 0, 0, 0, 0,
    0x89, 0xd8,
    0x29, 0xe0,
    0x89, 0xdc,
    0x5b,
    0xc2, 0x04, 0x00,
  ];
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  const returnAddress = stub.add(13);
  const relative = address(0x481160).sub(returnAddress).toInt32();
  stub.add(9).writeS32(relative);
  keepAlive.push(stub);
  return new NativeFunction(stub, 'uint', ['uint'], 'stdcall');
}

muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const probe = makeProbe(vector.size >>> 0);
    keepAlive.push(probe);
    const delta = probe(vector.size >>> 0) >>> 0;
    return 'name=' + vector.name + ' delta=' + hex32(delta);
  });
  send({done: true, rows});
} catch (error) {
  send({error: String(error)});
}
