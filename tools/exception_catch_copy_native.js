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

function makeCopyConstructor() {
  const code = [
    0xba, 0x24, 0x00, 0x00, 0x00,
    0x89, 0x11,
    0xc2, 0x04, 0x00,
  ];
  const callback = Memory.alloc(32);
  Memory.patchCode(callback, code.length, cursor =>
      cursor.writeByteArray(code));
  keepAlive.push(callback);
  return callback;
}

const copyConstructor = makeCopyConstructor();
const target = new NativeFunction(
    address(0x482460), 'void',
    ['pointer', 'pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(target);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const frame = Memory.alloc(0x100);
    frame.writeByteArray(new Array(0x100).fill(0));
    const record = Memory.alloc(0x80);
    record.writeByteArray(new Array(0x80).fill(0));
    const source = Memory.alloc(0x40);
    source.writeByteArray(new Array(0x40).fill(0));
    source.writeU32(vector.sourceValue);
    record.add(0x18).writePointer(source);
    const type = Memory.alloc(0x20);
    type.writeByteArray(new Array(0x20).fill(0));
    type.add(8).writeU8(vector.typePresent ? 1 : 0);
    const handler = Memory.alloc(0x20);
    handler.writeU32(vector.handlerFlags);
    handler.add(4).writePointer(type);
    handler.add(8).writeU32(vector.destinationOffset);
    const copy = Memory.alloc(0x30);
    copy.writeU32(vector.copyFlags);
    copy.add(4).writeU32(0);
    copy.add(8).writeU32(0);
    copy.add(12).writeU32(0xffffffff);
    copy.add(16).writeU32(0);
    copy.add(20).writeU32(vector.size);
    copy.add(24).writePointer(vector.copyFunctionPresent ? copyConstructor : ptr(0));
    target(record, frame, handler, copy);
    const destination = vector.destinationOffset ?
        frame.add(vector.destinationOffset + 0x0c).readU32() : 0;
    const shownDestination = (vector.handlerFlags & 8) !== 0 ?
        'ADJUSTED' : hex32(destination);
    return 'name=' + vector.name + ' dest=' + shownDestination + ' pointer=' +
        (destination === source.toUInt32() ? 'SOURCE' : 'OTHER');
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
