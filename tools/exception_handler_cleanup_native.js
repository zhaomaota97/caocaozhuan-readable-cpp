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

function makeCallback(counter, result) {
  const value = result >>> 0;
  const code = [
    0xb8, value & 0xff, (value >>> 8) & 0xff, (value >>> 16) & 0xff,
    (value >>> 24) & 0xff,
    0xb9, counter.toInt32() & 0xff, (counter.toInt32() >>> 8) & 0xff,
    (counter.toInt32() >>> 16) & 0xff, (counter.toInt32() >>> 24) & 0xff,
    0xff, 0x01, 0xc3,
  ];
  const callback = Memory.alloc(32);
  Memory.patchCode(callback, code.length, cursor =>
      cursor.writeByteArray(code));
  keepAlive.push(callback);
  return callback;
}

const target = new NativeFunction(
    address(0x4822e0), 'uint',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'uint', 'int'],
    'mscdecl');
keepAlive.push(target);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const counter = Memory.alloc(4);
    counter.writeU32(0);
    const callback = makeCallback(counter, vector.callbackResult);
    const frame = Memory.alloc(0x40);
    const frameObject = frame.add(4);
    frameObject.sub(4).writeU32(vector.savedFrameWord);
    const exceptionRecord = Memory.alloc(0x40);
    exceptionRecord.writeByteArray(new Array(0x40).fill(0));
    const recordBefore = address(0x4bcca4).readPointer();
    const typeBefore = address(0x4bcca8).readPointer();
    const result = target(exceptionRecord, frameObject, ptr(0), frameObject,
                          callback, vector.stateSeed, vector.callType | 0) >>> 0;
    const recordAfter = address(0x4bcca4).readPointer();
    const typeAfter = address(0x4bcca8).readPointer();
    return 'name=' + vector.name + ' result=' + hex32(result) + ' calls=' +
        counter.readU32() + ' frame=' + hex32(frameObject.sub(4).readU32()) +
        ' globals=' +
        (recordBefore.equals(recordAfter) && typeBefore.equals(typeAfter) ?
            'RESTORED' : 'CHANGED');
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
