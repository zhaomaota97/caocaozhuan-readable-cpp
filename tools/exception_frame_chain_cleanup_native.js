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

function makeCounter(counter) {
  const code = [
    0xb8, counter.toInt32() & 0xff, (counter.toInt32() >>> 8) & 0xff,
    (counter.toInt32() >>> 16) & 0xff, (counter.toInt32() >>> 24) & 0xff,
    0xff, 0x00, 0x31, 0xc0, 0xc3,
  ];
  const callback = Memory.alloc(32);
  Memory.patchCode(callback, code.length, cursor =>
      cursor.writeByteArray(code));
  keepAlive.push(callback);
  return callback;
}

const target = new NativeFunction(
    address(0x482170), 'void', ['pointer', 'pointer', 'pointer', 'int'],
    'mscdecl');
keepAlive.push(target);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const frame = Memory.alloc(0x40);
    const counters = Memory.alloc(0x20);
    counters.writeByteArray(new Array(0x20).fill(0));
    const entries = Memory.alloc(0x30);
    const descriptor = Memory.alloc(0x10);
    frame.add(8).writeS32(vector.initial);
    descriptor.writeU32(0);
    descriptor.add(4).writeS32(vector.count);
    descriptor.add(8).writePointer(entries);
    for (let index = 0; index < 3; index += 1) {
      entries.add(index * 8).writeS32(vector.next[index]);
      const callback = vector.callback[index] !== 0 ?
          makeCounter(counters.add(index * 4)) : ptr(0);
      entries.add(index * 8 + 4).writePointer(callback);
    }
    target(frame, ptr(0), descriptor, vector.stop);
    const final = frame.add(8).readS32() >>> 0;
    const counts = [0, 1, 2].map(index => counters.add(index * 4).readU32());
    return 'name=' + vector.name + ' final=' + hex32(final) + ' calls=' +
        counts.join(',');
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
